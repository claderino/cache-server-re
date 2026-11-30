// Cache persistence layer: the original's ODBC pool (source\Db.cpp, 41 ids, 0x38 manager,
// 0x28 transactions) plus the CacheDB::* stored procedure wrappers.
#include "CacheDB.h"
#include "CacheCharFieldMaps.h"
#include "CacheDaemon.h"
#include "CacheProcTable.h"

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#include <sqlext.h>

#include <stdarg.h>
#include <stdio.h>
#include <algorithm>
#include <string>
#include <string.h>
#include <time.h>

namespace cached {

int g_worldClusterId = 0;
int g_worldCount = 0;

namespace {

const wchar_t* const kDbFile = L"source\\Db.cpp";
const wchar_t* const kAppFile = L"CacheDB.cpp";

struct DbTransaction {
    int        dbId;
    SQLHDBC    hdbc;
    SQLHSTMT   stmt;
    bool       colsBound;
    bool       prepared;
    DbTransaction* next;
};
struct DbManager {
    wchar_t*         connectionString;
    CRITICAL_SECTION cs;
    DbTransaction*   freeHead;
};
DbManager* g_manager = NULL;
SQLHENV    g_env = SQL_NULL_HENV;
DbManager* g_pool[41] = { NULL };

bool RcOk(SQLRETURN rc) { return rc == SQL_SUCCESS || rc == SQL_SUCCESS_WITH_INFO; }

void LogDiag(SQLSMALLINT ht, SQLHANDLE h, const wchar_t* fmt, va_list ap, int line = 0xba) {
    wchar_t prefix[0x200];
    _vsnwprintf_s(prefix, 0x200, _countof(prefix), fmt, ap);
    wchar_t message[0x200], state[16];
    for (SQLSMALLINT rec = 1; ; ++rec) {
        SQLSMALLINT len = 0;
        SQLRETURN rc = SQLGetDiagRecW(ht, h, rec, state, NULL, message,
                                      (SQLSMALLINT)_countof(message), &len);
        if (rc == SQL_NO_DATA || rc == SQL_INVALID_HANDLE) break;
        if (!RcOk(rc)) break;
        SQLINTEGER native = 0;
        SQLGetDiagFieldW(ht, h, rec, SQL_DIAG_NATIVE, &native, (SQLSMALLINT)sizeof(native), NULL);
        LogLine(0, kDbFile, line, L"%s: [%d] %s, %s", prefix, (int)native, state, message);
    }
}

void LogDiagV(SQLSMALLINT ht, SQLHANDLE h, const wchar_t* fmt, int line, ...) {
    va_list ap;
    va_start(ap, line);
    LogDiag(ht, h, fmt, ap, line);
    va_end(ap);
}

bool DbEnvInit() {
    SQLRETURN rc = SQLAllocHandle(SQL_HANDLE_ENV, SQL_NULL_HANDLE, &g_env);
    if (!RcOk(rc)) { LogLine(0, kDbFile, 0xcf, L"SQLAllocHandle(SQL_HANDLE_ENV)"); return false; }
    rc = SQLSetEnvAttr(g_env, SQL_ATTR_ODBC_VERSION, (SQLPOINTER)SQL_OV_ODBC3, 0);
    if (!RcOk(rc)) {
        LogDiagV(SQL_HANDLE_ENV, g_env, L"SQLSetEnvAttr(SQL_ATTR_ODBC_VERSION, %d)", 0xd5, SQL_OV_ODBC3);
        SQLFreeHandle(SQL_HANDLE_ENV, g_env); g_env = SQL_NULL_HENV; return false;
    }
    return true;
}

void CloseConnection(DbTransaction* tx) {
    if (tx->stmt) {
        SQLFreeStmt(tx->stmt, SQL_CLOSE);
        if (tx->colsBound) SQLFreeStmt(tx->stmt, SQL_UNBIND);
        if (tx->prepared)  SQLFreeStmt(tx->stmt, SQL_RESET_PARAMS);
        SQLFreeHandle(SQL_HANDLE_STMT, tx->stmt);
        tx->stmt = SQL_NULL_HSTMT;
    }
    if (tx->hdbc) {
        SQLDisconnect(tx->hdbc);
        SQLFreeHandle(SQL_HANDLE_DBC, tx->hdbc);
        tx->hdbc = SQL_NULL_HDBC;
    }
}
bool Connect(DbTransaction* tx) {
    if (!g_env) return false;
    if (!tx->hdbc) {
        SQLRETURN rc = SQLAllocHandle(SQL_HANDLE_DBC, g_env, &tx->hdbc);
        if (!RcOk(rc)) return false;
        rc = SQLDriverConnectW(tx->hdbc, NULL, g_manager->connectionString, SQL_NTS,
                               NULL, 0, NULL, SQL_DRIVER_NOPROMPT);
        if (!RcOk(rc)) {
            LogDiagV(SQL_HANDLE_DBC, tx->hdbc, L"SQLDriverConnect()", 0x1a8);
            SQLFreeHandle(SQL_HANDLE_DBC, tx->hdbc); tx->hdbc = SQL_NULL_HDBC;
            return false;
        }
    }
    return true;
}
bool InitStatement(DbTransaction* tx) {
    if (!tx->hdbc) return false;
    if (!tx->stmt) {
        SQLRETURN rc = SQLAllocHandle(SQL_HANDLE_STMT, tx->hdbc, &tx->stmt);
        if (!RcOk(rc)) return false;
        SQLSetStmtAttrW(tx->stmt, (SQLINTEGER)7, (SQLPOINTER)0, 0);
        SQLSetStmtAttrW(tx->stmt, (SQLINTEGER)0, (SQLPOINTER)10, 0);
    }
    return true;
}
bool EnsureConnected(DbTransaction* tx) {
    if (tx->hdbc) {
        SQLUINTEGER ac = 0;
        SQLRETURN rc = SQLGetConnectAttrW(tx->hdbc, SQL_ATTR_AUTOCOMMIT, &ac,
                                          (SQLINTEGER)sizeof(ac), NULL);
        if (!RcOk(rc) || ac == SQL_AUTOCOMMIT_ON) CloseConnection(tx);
    }
    if (tx->hdbc) return true;
    return Connect(tx) && InitStatement(tx);
}
void ReleaseTransaction(DbTransaction* tx) {
    if (!tx) return;
    DbManager* mgr = g_pool[tx->dbId >= 1 && tx->dbId <= 40 ? tx->dbId : 1];
    if (mgr) EnterCriticalSection(&mgr->cs);
    if (tx->stmt) {
        SQLFreeStmt(tx->stmt, SQL_CLOSE);
        if (tx->colsBound) { SQLFreeStmt(tx->stmt, SQL_UNBIND); tx->colsBound = false; }
        if (tx->prepared)  { SQLFreeStmt(tx->stmt, SQL_RESET_PARAMS); tx->prepared = false; }
    }
    if (mgr) { tx->next = mgr->freeHead; mgr->freeHead = tx; LeaveCriticalSection(&mgr->cs); }
    else delete tx;
}
DbTransaction* GetTransaction(int dbId) {
    if (dbId < 1 || dbId > 40 || !g_pool[dbId]) return NULL;
    DbManager* mgr = g_pool[dbId];
    EnterCriticalSection(&mgr->cs);
    DbTransaction* tx = mgr->freeHead;
    if (tx) mgr->freeHead = tx->next;
    LeaveCriticalSection(&mgr->cs);
    if (!tx) { tx = new DbTransaction(); memset(tx, 0, sizeof(*tx)); tx->dbId = 1; }
    if (!EnsureConnected(tx)) { ReleaseTransaction(tx); return NULL; }
    return tx;
}

} // anonymous namespace

bool CacheDB_Init(const wchar_t* connectionString) {
    if (!connectionString || g_manager) return false;
    if (!g_env && !DbEnvInit()) return false;
    DbManager* mgr = new DbManager();
    memset(mgr, 0, sizeof(*mgr));
    InitializeCriticalSection(&mgr->cs);
    size_t n = wcslen(connectionString) + 1;
    mgr->connectionString = new wchar_t[n];
    wcsncpy_s(mgr->connectionString, n, connectionString, n);
    g_manager = mgr;
    g_pool[1] = mgr;
    return true;
}

void FirstIntRow(void* user, void* stmt) {
    int* out = (int*)user;
    SQLLEN ind = 0;
    SQLGetData((SQLHSTMT)stmt, 1, SQL_C_SLONG, out, sizeof(*out), &ind);
}

int CacheDB_CallProc(const char* sql, const wchar_t** params, int paramCount,
                     RowCallback row, void* user) {
    DbTransaction* tx = GetTransaction(1);
    if (!tx) return -1;
    int ret = -1;
    SQLLEN retInd = 0;
    SQLLEN* indicators = new SQLLEN[paramCount > 0 ? paramCount : 1];
    memset(indicators, 0, sizeof(SQLLEN) * (paramCount > 0 ? paramCount : 1));
    do {
        SQLRETURN rc = SQLPrepareA(tx->stmt, (SQLCHAR*)sql, SQL_NTS);
        if (!RcOk(rc)) { LogDiagV(SQL_HANDLE_STMT, tx->stmt, L"SQLPrepare()", 0x186); break; }
        tx->prepared = true;
        rc = SQLBindParameter(tx->stmt, 1, SQL_PARAM_OUTPUT, SQL_C_SLONG, SQL_INTEGER,
                              sizeof(ret), 0, &ret, sizeof(ret), &retInd);
        if (!RcOk(rc)) break;
        for (int i = 0; i < paramCount; ++i) {
            SQLLEN len = (SQLLEN)wcslen(params[i]) * sizeof(wchar_t);
            rc = SQLBindParameter(tx->stmt, i + 2, SQL_PARAM_INPUT, SQL_C_WCHAR, SQL_WVARCHAR,
                                  0, 0, (SQLPOINTER)params[i], len, &indicators[i]);
            if (!RcOk(rc)) break;
        }
        rc = SQLExecute(tx->stmt);
        if (!RcOk(rc)) { LogDiagV(SQL_HANDLE_STMT, tx->stmt, L"SQLExecute()", 0xba); break; }
        if (row) {
            while (SQLFetch(tx->stmt) == SQL_SUCCESS) row(user, (void*)tx->stmt);
            tx->colsBound = true;
        }
        ret = (int)ret;
    } while (false);
    delete[] indicators;
    ReleaseTransaction(tx);
    return ret;
}

int CacheDB_CallProcGeneric(const char* sql, const std::vector<DbParam>& params) {
    DbTransaction* tx = GetTransaction(1);
    if (!tx) return -1;
    int ret = -1;
    SQLLEN retInd = 0;
    std::vector<SQLLEN> inds(params.size() + 1, 0);
    // SQLBindParameter retains the pointer until SQLExecute, so every integer argument
    // needs its own stable storage (a loop-local reused slot would bind them all to the
    // final value).
    std::vector<long long> values(params.size() + 1, 0);
    do {
        SQLRETURN rc = SQLPrepareA(tx->stmt, (SQLCHAR*)sql, SQL_NTS);
        if (!RcOk(rc)) break;
        tx->prepared = true;
        rc = SQLBindParameter(tx->stmt, 1, SQL_PARAM_OUTPUT, SQL_C_SLONG, SQL_INTEGER,
                              sizeof(ret), 0, &ret, sizeof(ret), &retInd);
        if (!RcOk(rc)) break;
        // params[0] is the wire command, not a stored-procedure argument. Bind at most as
        // many values as the procedure declares (the first '?' is its OUTPUT return value).
        int placeholders = 0;
        for (const char* c = sql; *c; ++c) if (*c == '?') ++placeholders;
        size_t limit = params.size();
        if (placeholders > 0 && (size_t)(placeholders - 1) < limit)
            limit = (size_t)(placeholders - 1) + 1;
        for (size_t i = 1; i < limit; ++i) {
            const DbParam& p = params[i];
            if (p.kind == 1) {
                SQLLEN len = (SQLLEN)p.num * (SQLLEN)sizeof(wchar_t);
                rc = SQLBindParameter(tx->stmt, (SQLUSMALLINT)(i + 1), SQL_PARAM_INPUT,
                                      SQL_C_WCHAR, SQL_WVARCHAR, 0, 0,
                                      (SQLPOINTER)p.text, len, &inds[i]);
            } else {
                values[i] = p.num;
                rc = SQLBindParameter(tx->stmt, (SQLUSMALLINT)(i + 1), SQL_PARAM_INPUT,
                                      SQL_C_SBIGINT, SQL_BIGINT, sizeof(values[i]), 0,
                                      &values[i], sizeof(values[i]), &inds[i]);
            }
            if (!RcOk(rc)) break;
        }
        rc = SQLExecute(tx->stmt);
        if (!RcOk(rc)) { LogDiagV(SQL_HANDLE_STMT, tx->stmt, L"SQLExecute()", 0xba); break; }
        tx->colsBound = true;
    } while (false);
    ReleaseTransaction(tx);
    return ret;
}

int CacheDB_CallProcInt(const char* sql, int param, RowCallback row, void* user) {
    DbTransaction* tx = GetTransaction(1);
    if (!tx) return -1;
    int ret = -1;
    SQLLEN retInd = 0, inInd = 0;
    do {
        SQLRETURN rc = SQLPrepareA(tx->stmt, (SQLCHAR*)sql, SQL_NTS);
        if (!RcOk(rc)) break;
        tx->prepared = true;
        rc = SQLBindParameter(tx->stmt, 1, SQL_PARAM_OUTPUT, SQL_C_SLONG, SQL_INTEGER,
                              sizeof(ret), 0, &ret, sizeof(ret), &retInd);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER,
                              sizeof(param), 0, &param, sizeof(param), &inInd);
        if (!RcOk(rc)) break;
        rc = SQLExecute(tx->stmt);
        if (!RcOk(rc)) { LogDiagV(SQL_HANDLE_STMT, tx->stmt, L"SQLExecute()", 0xba); break; }
        if (row) {
            while (SQLFetch(tx->stmt) == SQL_SUCCESS) row(user, (void*)tx->stmt);
            tx->colsBound = true;
        }
        ret = (int)ret;
    } while (false);
    ReleaseTransaction(tx);
    return ret;
}

int CacheDB_RetrieveBuilderRightInfo(int pcId, wchar_t* name, size_t nameCap, int* right) {
    DbTransaction* tx = GetTransaction(1);
    if (!tx) return -1;
    if (nameCap) name[0] = 0;
    *right = 0;
    int ret = -1;
    SQLLEN retInd = 0, inInd = 0, nameInd = 0, rightInd = 0;
    do {
        SQLRETURN rc = SQLPrepareA(tx->stmt,
            (SQLCHAR*)"{?=CALL dbo.usp_RetrieveBuilderRight(?)}", SQL_NTS);
        if (!RcOk(rc)) break;
        tx->prepared = true;
        rc = SQLBindParameter(tx->stmt, 1, SQL_PARAM_OUTPUT, SQL_C_SLONG, SQL_INTEGER,
                              sizeof(ret), 0, &ret, sizeof(ret), &retInd);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER,
                              sizeof(pcId), 0, &pcId, sizeof(pcId), &inInd);
        if (!RcOk(rc)) break;
        rc = SQLExecute(tx->stmt);
        if (!RcOk(rc)) { LogDiagV(SQL_HANDLE_STMT, tx->stmt, L"SQLExecute()", 0xba); break; }
        // The procedure returns (pcid, name, builder_right) - bind columns 2 and 3.
        SQLBindCol(tx->stmt, 2, SQL_C_WCHAR, name, (SQLULEN)(nameCap * sizeof(wchar_t)), &nameInd);
        SQLBindCol(tx->stmt, 3, SQL_C_SLONG, right, sizeof(*right), &rightInd);
        if (SQLFetch(tx->stmt) == SQL_SUCCESS) {
            if (nameInd == SQL_NULL_DATA) name[0] = 0;
            if (rightInd == SQL_NULL_DATA) *right = 0;
        }
        tx->colsBound = true;
    } while (false);
    ReleaseTransaction(tx);
    return ret;
}

int CacheDB_RetrieveCharacterInfo(const wchar_t* name, long long* pcId, int* worldId) {
    DbTransaction* tx = GetTransaction(1);
    if (!tx) return -1;
    int ret = -1;
    SQLWCHAR wname[64];
    size_t n = wcslen(name); if (n > 63) n = 63;
    for (size_t i = 0; i < n; ++i) wname[i] = (SQLWCHAR)name[i];
    wname[n] = 0;
    SQLLEN ind[4] = {0,0,0,0};
    do {
        SQLRETURN rc = SQLPrepareA(tx->stmt,
            (SQLCHAR*)"{?=CALL dbo.usp_RetrieveCharacterInfo(?)}", SQL_NTS);
        if (!RcOk(rc)) break;
        tx->prepared = true;
        rc = SQLBindParameter(tx->stmt, 1, SQL_PARAM_OUTPUT, SQL_C_SLONG, SQL_INTEGER,
                              sizeof(ret), 0, &ret, sizeof(ret), &ind[0]);
        if (!RcOk(rc)) break;
        ind[1] = SQL_NTS;
        rc = SQLBindParameter(tx->stmt, 2, SQL_PARAM_INPUT, SQL_C_WCHAR, SQL_WVARCHAR,
                              (SQLULEN)(n + 1), 0, wname, (SQLLEN)((n + 1) * sizeof(SQLWCHAR)), &ind[1]);
        if (!RcOk(rc)) break;
        rc = SQLExecute(tx->stmt);
        if (!RcOk(rc)) { LogDiagV(SQL_HANDLE_STMT, tx->stmt, L"SQLExecute()", 0xba); break; }
        SQLBindCol(tx->stmt, 1, SQL_C_SBIGINT, pcId, sizeof(*pcId), &ind[2]);
        SQLBindCol(tx->stmt, 2, SQL_C_SLONG, worldId, sizeof(*worldId), &ind[3]);
        if (SQLFetch(tx->stmt) != SQL_SUCCESS) ret = 2;
        tx->colsBound = true;
    } while (false);
    ReleaseTransaction(tx);
    return ret;
}

bool CacheDB_CharacterExists(long long pcId) {
    DbTransaction* tx = GetTransaction(1);
    if (!tx) return false;
    bool found = false;
    SQLLEN ind = 0;
    do {
        SQLRETURN rc = SQLPrepareA(tx->stmt,
            (SQLCHAR*)"SELECT pcid FROM dbo.CreatureProperty WHERE pcid=?", SQL_NTS);
        if (!RcOk(rc)) break;
        SQLBindParameter(tx->stmt, 1, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT,
                         sizeof(pcId), 0, &pcId, sizeof(pcId), &ind);
        rc = SQLExecute(tx->stmt);
        if (!RcOk(rc)) break;
        long long id = 0; SQLLEN outInd = 0;
        SQLBindCol(tx->stmt, 1, SQL_C_SBIGINT, &id, sizeof(id), &outInd);
        found = SQLFetch(tx->stmt) == SQL_SUCCESS;
        tx->colsBound = true;
    } while (false);
    ReleaseTransaction(tx);
    return found;
}

int CacheDB_RetrieveFactionStatistics(std::vector<std::pair<int, long long>>& out) {
    out.clear();
    DbTransaction* tx = GetTransaction(1);
    if (!tx) return -1;
    int ret = -1;
    SQLLEN retInd = 0, aInd = 0, bInd = 0;
    do {
        SQLRETURN rc = SQLPrepareA(tx->stmt,
            (SQLCHAR*)"{?=CALL dbo.usp_RetrieveFactionStatistics}", SQL_NTS);
        if (!RcOk(rc)) break;
        tx->prepared = true;
        rc = SQLBindParameter(tx->stmt, 1, SQL_PARAM_OUTPUT, SQL_C_SLONG, SQL_INTEGER,
                              sizeof(ret), 0, &ret, sizeof(ret), &retInd);
        if (!RcOk(rc)) break;
        rc = SQLExecute(tx->stmt);
        if (!RcOk(rc)) { LogDiagV(SQL_HANDLE_STMT, tx->stmt, L"SQLExecute()", 0xba); break; }
        int faction = 0; long long count = 0;
        SQLBindCol(tx->stmt, 1, SQL_C_SLONG, &faction, sizeof(faction), &aInd);
        SQLBindCol(tx->stmt, 2, SQL_C_SBIGINT, &count, sizeof(count), &bInd);
        while (SQLFetch(tx->stmt) == SQL_SUCCESS) out.push_back(std::make_pair(faction, count));
        tx->colsBound = true;
    } while (false);
    ReleaseTransaction(tx);
    return ret;
}

int CacheDB_RestoreCharacterSimple(long long pcId) {
    DbTransaction* tx = GetTransaction(1);
    if (!tx) return -1;
    int ret = -1;
    SQLLEN ind[2] = {0,0};
    do {
        SQLRETURN rc = SQLPrepareA(tx->stmt,
            (SQLCHAR*)"{?=CALL dbo.usp_RestoreCharacter(?)}", SQL_NTS);
        if (!RcOk(rc)) break;
        tx->prepared = true;
        rc = SQLBindParameter(tx->stmt, 1, SQL_PARAM_OUTPUT, SQL_C_SLONG, SQL_INTEGER,
                              sizeof(ret), 0, &ret, sizeof(ret), &ind[0]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 2, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT,
                              sizeof(pcId), 0, &pcId, sizeof(pcId), &ind[1]);
        if (!RcOk(rc)) break;
        rc = SQLExecute(tx->stmt);
        if (!RcOk(rc)) { LogDiagV(SQL_HANDLE_STMT, tx->stmt, L"SQLExecute()", 0xba); break; }
        tx->colsBound = true;
    } while (false);
    ReleaseTransaction(tx);
    return ret;
}

int CacheDB_DeleteCharacterSimple(long long pcId) {
    DbTransaction* tx = GetTransaction(1);
    if (!tx) return -1;
    int ret = -1;
    SQLLEN ind[2] = {0,0};
    do {
        SQLRETURN rc = SQLPrepareA(tx->stmt,
            (SQLCHAR*)"{?=CALL dbo.usp_DeleteCharacter(?)}", SQL_NTS);
        if (!RcOk(rc)) break;
        tx->prepared = true;
        rc = SQLBindParameter(tx->stmt, 1, SQL_PARAM_OUTPUT, SQL_C_SLONG, SQL_INTEGER,
                              sizeof(ret), 0, &ret, sizeof(ret), &ind[0]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 2, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT,
                              sizeof(pcId), 0, &pcId, sizeof(pcId), &ind[1]);
        if (!RcOk(rc)) break;
        rc = SQLExecute(tx->stmt);
        if (!RcOk(rc)) { LogDiagV(SQL_HANDLE_STMT, tx->stmt, L"SQLExecute()", 0xba); break; }
        tx->colsBound = true;
    } while (false);
    ReleaseTransaction(tx);
    return ret;
}

int CacheDB_JoinGuild(long long guildId, long long pcId, unsigned char grade) {
    DbTransaction* tx = GetTransaction(1);
    if (!tx) return -1;
    int ret = -1;
    SQLLEN ind[4] = {0,0,0,0};
    do {
        SQLRETURN rc = SQLPrepareA(tx->stmt,
            (SQLCHAR*)"{?=CALL dbo.usp_JoinGuild(?,?,?)}", SQL_NTS);
        if (!RcOk(rc)) break;
        tx->prepared = true;
        rc = SQLBindParameter(tx->stmt, 1, SQL_PARAM_OUTPUT, SQL_C_SLONG, SQL_INTEGER,
                              sizeof(ret), 0, &ret, sizeof(ret), &ind[0]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 2, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT,
                              sizeof(guildId), 0, &guildId, sizeof(guildId), &ind[1]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 3, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT,
                              sizeof(pcId), 0, &pcId, sizeof(pcId), &ind[2]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 4, SQL_PARAM_INPUT, SQL_C_UTINYINT, SQL_TINYINT,
                              sizeof(grade), 0, &grade, sizeof(grade), &ind[3]);
        if (!RcOk(rc)) break;
        rc = SQLExecute(tx->stmt);
        if (!RcOk(rc)) { LogDiagV(SQL_HANDLE_STMT, tx->stmt, L"SQLExecute()", 0xba); break; }
        tx->colsBound = true;
    } while (false);
    ReleaseTransaction(tx);
    return ret;
}

int CacheDB_DeleteGuild(long long guildId, long long pcId) {
    DbTransaction* tx = GetTransaction(1);
    if (!tx) return -1;
    int ret = -1;
    SQLLEN ind[3] = {0,0,0};
    do {
        SQLRETURN rc = SQLPrepareA(tx->stmt,
            (SQLCHAR*)"{?=CALL dbo.usp_DeleteGuild(?,?)}", SQL_NTS);
        if (!RcOk(rc)) break;
        tx->prepared = true;
        rc = SQLBindParameter(tx->stmt, 1, SQL_PARAM_OUTPUT, SQL_C_SLONG, SQL_INTEGER,
                              sizeof(ret), 0, &ret, sizeof(ret), &ind[0]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 2, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT,
                              sizeof(guildId), 0, &guildId, sizeof(guildId), &ind[1]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 3, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT,
                              sizeof(pcId), 0, &pcId, sizeof(pcId), &ind[2]);
        if (!RcOk(rc)) break;
        rc = SQLExecute(tx->stmt);
        if (!RcOk(rc)) { LogDiagV(SQL_HANDLE_STMT, tx->stmt, L"SQLExecute()", 0xba); break; }
        tx->colsBound = true;
    } while (false);
    ReleaseTransaction(tx);
    return ret;
}

int CacheDB_UpdateGuildMemberGrade(long long guildId, long long pcId, unsigned char grade) {
    DbTransaction* tx = GetTransaction(1);
    if (!tx) return -1;
    int ret = -1;
    SQLLEN ind[4] = {0,0,0,0};
    do {
        SQLRETURN rc = SQLPrepareA(tx->stmt,
            (SQLCHAR*)"{?=CALL dbo.usp_UpdateGuildMemberGrade(?,?,?)}", SQL_NTS);
        if (!RcOk(rc)) break;
        tx->prepared = true;
        rc = SQLBindParameter(tx->stmt, 1, SQL_PARAM_OUTPUT, SQL_C_SLONG, SQL_INTEGER,
                              sizeof(ret), 0, &ret, sizeof(ret), &ind[0]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 2, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT,
                              sizeof(guildId), 0, &guildId, sizeof(guildId), &ind[1]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 3, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT,
                              sizeof(pcId), 0, &pcId, sizeof(pcId), &ind[2]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 4, SQL_PARAM_INPUT, SQL_C_UTINYINT, SQL_TINYINT,
                              sizeof(grade), 0, &grade, sizeof(grade), &ind[3]);
        if (!RcOk(rc)) break;
        rc = SQLExecute(tx->stmt);
        if (!RcOk(rc)) { LogDiagV(SQL_HANDLE_STMT, tx->stmt, L"SQLExecute()", 0xba); break; }
        tx->colsBound = true;
    } while (false);
    ReleaseTransaction(tx);
    return ret;
}

int CacheDB_UpdateGuildGradeAuthority(long long guildId, unsigned int a1, unsigned int a2,
                                      unsigned int a3, unsigned int a4) {
    DbTransaction* tx = GetTransaction(1);
    if (!tx) return -1;
    int ret = -1;
    SQLLEN ind[6] = {0,0,0,0,0,0};
    do {
        SQLRETURN rc = SQLPrepareA(tx->stmt,
            (SQLCHAR*)"{?=CALL dbo.usp_UpdateGuildGradeAuthority(?,?,?,?,?)}", SQL_NTS);
        if (!RcOk(rc)) break;
        tx->prepared = true;
        rc = SQLBindParameter(tx->stmt, 1, SQL_PARAM_OUTPUT, SQL_C_SLONG, SQL_INTEGER,
                              sizeof(ret), 0, &ret, sizeof(ret), &ind[0]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 2, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT,
                              sizeof(guildId), 0, &guildId, sizeof(guildId), &ind[1]);
        if (!RcOk(rc)) break;
        unsigned int vals[4] = {a1,a2,a3,a4};
        for (int i = 0; i < 4; ++i) {
            rc = SQLBindParameter(tx->stmt, (SQLUSMALLINT)(3 + i), SQL_PARAM_INPUT,
                                  SQL_C_SLONG, SQL_INTEGER, sizeof(vals[i]), 0,
                                  &vals[i], sizeof(vals[i]), &ind[2 + i]);
            if (!RcOk(rc)) break;
        }
        if (!RcOk(rc)) break;
        rc = SQLExecute(tx->stmt);
        if (!RcOk(rc)) { LogDiagV(SQL_HANDLE_STMT, tx->stmt, L"SQLExecute()", 0xba); break; }
        tx->colsBound = true;
    } while (false);
    ReleaseTransaction(tx);
    return ret;
}

int CacheDB_DelegateGuildLeader(long long guildId, long long oldLeader, long long newLeader) {
    DbTransaction* tx = GetTransaction(1);
    if (!tx) return -1;
    int ret = -1;
    SQLLEN ind[4] = {0,0,0,0};
    do {
        SQLRETURN rc = SQLPrepareA(tx->stmt,
            (SQLCHAR*)"{?=CALL dbo.usp_DelegateGuildLeader(?,?,?)}", SQL_NTS);
        if (!RcOk(rc)) break;
        tx->prepared = true;
        rc = SQLBindParameter(tx->stmt, 1, SQL_PARAM_OUTPUT, SQL_C_SLONG, SQL_INTEGER,
                              sizeof(ret), 0, &ret, sizeof(ret), &ind[0]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 2, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT,
                              sizeof(guildId), 0, &guildId, sizeof(guildId), &ind[1]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 3, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT,
                              sizeof(oldLeader), 0, &oldLeader, sizeof(oldLeader), &ind[2]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 4, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT,
                              sizeof(newLeader), 0, &newLeader, sizeof(newLeader), &ind[3]);
        if (!RcOk(rc)) break;
        rc = SQLExecute(tx->stmt);
        if (!RcOk(rc)) { LogDiagV(SQL_HANDLE_STMT, tx->stmt, L"SQLExecute()", 0xba); break; }
        tx->colsBound = true;
    } while (false);
    ReleaseTransaction(tx);
    return ret;
}

int CacheDB_MakeGuildUniform(long long uniformId, long long guildId, unsigned int duration,
                             DbTimestamp* start, DbTimestamp* end) {
    DbTransaction* tx = GetTransaction(1);
    if (!tx) return -1;
    int ret = -1;
    SQLLEN ind[9] = {0,0,0,0,0,0,0,0,0};
    do {
        SQLRETURN rc = SQLPrepareA(tx->stmt,
            (SQLCHAR*)"{?=CALL dbo.usp_MakeGuildUniform(?,?,?,?,?)}", SQL_NTS);
        if (!RcOk(rc)) break;
        tx->prepared = true;
        rc = SQLBindParameter(tx->stmt, 1, SQL_PARAM_OUTPUT, SQL_C_SLONG, SQL_INTEGER,
                              sizeof(ret), 0, &ret, sizeof(ret), &ind[0]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 2, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT,
                              sizeof(uniformId), 0, &uniformId, sizeof(uniformId), &ind[1]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 3, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT,
                              sizeof(guildId), 0, &guildId, sizeof(guildId), &ind[2]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 4, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER,
                              sizeof(duration), 0, &duration, sizeof(duration), &ind[3]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 5, SQL_PARAM_OUTPUT, SQL_C_TIMESTAMP, SQL_TIMESTAMP,
                              sizeof(*start), 0, start, sizeof(*start), &ind[4]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 6, SQL_PARAM_OUTPUT, SQL_C_TIMESTAMP, SQL_TIMESTAMP,
                              sizeof(*end), 0, end, sizeof(*end), &ind[5]);
        if (!RcOk(rc)) break;
        rc = SQLExecute(tx->stmt);
        if (!RcOk(rc)) { LogDiagV(SQL_HANDLE_STMT, tx->stmt, L"SQLExecute()", 0xba); break; }
        tx->colsBound = true;
    } while (false);
    ReleaseTransaction(tx);
    return ret;
}

int CacheDB_FinishGuildUniform(long long uniformId, long long guildId) {
    DbTransaction* tx = GetTransaction(1);
    if (!tx) return -1;
    int ret = -1;
    SQLLEN ind[3] = {0,0,0};
    do {
        SQLRETURN rc = SQLPrepareA(tx->stmt,
            (SQLCHAR*)"{?=CALL dbo.usp_FinishGuildUniform(?,?)}", SQL_NTS);
        if (!RcOk(rc)) break;
        tx->prepared = true;
        rc = SQLBindParameter(tx->stmt, 1, SQL_PARAM_OUTPUT, SQL_C_SLONG, SQL_INTEGER,
                              sizeof(ret), 0, &ret, sizeof(ret), &ind[0]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 2, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT,
                              sizeof(uniformId), 0, &uniformId, sizeof(uniformId), &ind[1]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 3, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT,
                              sizeof(guildId), 0, &guildId, sizeof(guildId), &ind[2]);
        if (!RcOk(rc)) break;
        rc = SQLExecute(tx->stmt);
        if (!RcOk(rc)) { LogDiagV(SQL_HANDLE_STMT, tx->stmt, L"SQLExecute()", 0xba); break; }
        tx->colsBound = true;
    } while (false);
    ReleaseTransaction(tx);
    return ret;
}

int CacheDB_AbandonGuildUniform(long long guildId, long long uniformId, long long pcId) {
    DbTransaction* tx = GetTransaction(1);
    if (!tx) return -1;
    int ret = -1;
    SQLLEN ind[4] = {0,0,0,0};
    do {
        SQLRETURN rc = SQLPrepareA(tx->stmt,
            (SQLCHAR*)"{?=CALL dbo.usp_AbandonGuildUniform(?,?,?)}", SQL_NTS);
        if (!RcOk(rc)) break;
        tx->prepared = true;
        rc = SQLBindParameter(tx->stmt, 1, SQL_PARAM_OUTPUT, SQL_C_SLONG, SQL_INTEGER,
                              sizeof(ret), 0, &ret, sizeof(ret), &ind[0]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 2, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT,
                              sizeof(guildId), 0, &guildId, sizeof(guildId), &ind[1]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 3, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT,
                              sizeof(uniformId), 0, &uniformId, sizeof(uniformId), &ind[2]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 4, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT,
                              sizeof(pcId), 0, &pcId, sizeof(pcId), &ind[3]);
        if (!RcOk(rc)) break;
        rc = SQLExecute(tx->stmt);
        if (!RcOk(rc)) { LogDiagV(SQL_HANDLE_STMT, tx->stmt, L"SQLExecute()", 0xba); break; }
        tx->colsBound = true;
    } while (false);
    ReleaseTransaction(tx);
    return ret;
}

bool CachePublisherIsTencent() {
    return g_publisherCode == 1;
}

int CacheDB_LoadIncompletionAchievementReward(long long pcId) {
    DbTransaction* tx = GetTransaction(1);
    if (!tx) return -1;
    int ret = -1;
    SQLLEN ind[2] = {0};
    do {
        SQLRETURN rc = SQLPrepareA(tx->stmt,
            (SQLCHAR*)"{?=CALL dbo.usp_LoadIncompletionAchievementReward(?)}", SQL_NTS);
        if (!RcOk(rc)) break;
        tx->prepared = true;
        rc = SQLBindParameter(tx->stmt, 1, SQL_PARAM_OUTPUT, SQL_C_SLONG, SQL_INTEGER,
                              sizeof(ret), 0, &ret, sizeof(ret), &ind[0]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 2, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT,
                              sizeof(pcId), 0, &pcId, sizeof(pcId), &ind[1]);
        if (!RcOk(rc)) break;
        rc = SQLExecute(tx->stmt);
        if (!RcOk(rc)) {
            LogDiagV(SQL_HANDLE_STMT, tx->stmt, L"SQLExecute()", 0xba);
            LogLine(0, kAppFile, 0x266b,
                    L"[%s], %s; failed to execute stored procedure, dbRetValue:%d",
                    L"cache db", L"CacheDB::LoadIncompletionAchievementReward", ret);
            break;
        }
        tx->colsBound = true;
    } while (false);
    ReleaseTransaction(tx);
    return ret;
}

int CacheDB_LoadIncompletionDuelBotTrainingRoomReward(long long pcId) {
    DbTransaction* tx = GetTransaction(1);
    if (!tx) return -1;
    int ret = -1;
    SQLLEN ind[2] = {0};
    do {
        SQLRETURN rc = SQLPrepareA(tx->stmt,
            (SQLCHAR*)"{?=CALL dbo.usp_LoadIncompletionDuelBotTrainingRoomReward(?)}", SQL_NTS);
        if (!RcOk(rc)) break;
        tx->prepared = true;
        rc = SQLBindParameter(tx->stmt, 1, SQL_PARAM_OUTPUT, SQL_C_SLONG, SQL_INTEGER,
                              sizeof(ret), 0, &ret, sizeof(ret), &ind[0]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 2, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT,
                              sizeof(pcId), 0, &pcId, sizeof(pcId), &ind[1]);
        if (!RcOk(rc)) break;
        rc = SQLExecute(tx->stmt);
        if (!RcOk(rc)) {
            LogDiagV(SQL_HANDLE_STMT, tx->stmt, L"SQLExecute()", 0xba);
            LogLine(0, kAppFile, 0x2551,
                    L"[%s], %s; failed to execute stored procedure, dbRetValue:%d",
                    L"cache db", L"CacheDB::LoadIncompletionDuelBotTrainingRoomReward", ret);
            break;
        }
        tx->colsBound = true;
    } while (false);
    ReleaseTransaction(tx);
    return ret;
}

int CacheDB_RollbackRegisterCraft(long long pcId) {
    DbTransaction* tx = GetTransaction(1);
    if (!tx) return -1;
    int ret = -1;
    SQLLEN ind[4] = {0};
    do {
        SQLRETURN rc = SQLPrepareA(tx->stmt,
            (SQLCHAR*)"{?=CALL dbo.usp_RollbackToRegisterCraft(?,?)}", SQL_NTS);
        if (!RcOk(rc)) break;
        tx->prepared = true;
        rc = SQLBindParameter(tx->stmt, 1, SQL_PARAM_OUTPUT, SQL_C_SLONG, SQL_INTEGER,
                              sizeof(ret), 0, &ret, sizeof(ret), &ind[0]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 2, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT,
                              sizeof(pcId), 0, &pcId, sizeof(pcId), &ind[1]);
        if (!RcOk(rc)) break;
        int txType = 20; // original binds 0x14 as TransactionType
        rc = SQLBindParameter(tx->stmt, 3, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER,
                              sizeof(txType), 0, &txType, sizeof(txType), &ind[2]);
        if (!RcOk(rc)) break;
        rc = SQLExecute(tx->stmt);
        if (!RcOk(rc)) {
            LogDiagV(SQL_HANDLE_STMT, tx->stmt, L"SQLExecute()", 0xba);
            LogLine(0, kAppFile, 0x288f,
                    L"[%s], %s; failed to execute stored procedure, dbRetValue:%d",
                    L"cache db", L"CacheDB::RollbackRegisterCraft", ret);
            break;
        }
        tx->colsBound = true;
    } while (false);
    ReleaseTransaction(tx);
    return ret;
}

int CacheDB_RollforwardTakeCraft(long long pcId, short maxRewardExp) {
    DbTransaction* tx = GetTransaction(1);
    if (!tx) return -1;
    int ret = -1;
    SQLLEN ind[4] = {0};
    do {
        SQLRETURN rc = SQLPrepareA(tx->stmt,
            (SQLCHAR*)"{?=CALL dbo.usp_RollforwardToTakeCraft(?,?,?)}", SQL_NTS);
        if (!RcOk(rc)) break;
        tx->prepared = true;
        rc = SQLBindParameter(tx->stmt, 1, SQL_PARAM_OUTPUT, SQL_C_SLONG, SQL_INTEGER,
                              sizeof(ret), 0, &ret, sizeof(ret), &ind[0]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 2, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT,
                              sizeof(pcId), 0, &pcId, sizeof(pcId), &ind[1]);
        if (!RcOk(rc)) break;
        int txType = 20; // original binds 0x14 as TransactionType
        rc = SQLBindParameter(tx->stmt, 3, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER,
                              sizeof(txType), 0, &txType, sizeof(txType), &ind[2]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 4, SQL_PARAM_INPUT, SQL_C_SSHORT, SQL_SMALLINT,
                              sizeof(maxRewardExp), 0, &maxRewardExp, sizeof(maxRewardExp), &ind[3]);
        if (!RcOk(rc)) break;
        rc = SQLExecute(tx->stmt);
        if (!RcOk(rc)) {
            LogDiagV(SQL_HANDLE_STMT, tx->stmt, L"SQLExecute()", 0xba);
            LogLine(0, kAppFile, 0x297c,
                    L"[%s], %s; failed to execute stored procedure, dbRetValue:%d",
                    L"cache db", L"CacheDB::RollforwardTakeCraft", ret);
            break;
        }
        tx->colsBound = true;
    } while (false);
    ReleaseTransaction(tx);
    return ret;
}

int CacheDB_LeaveCraftUnion(long long pcId, unsigned char unionType) {
    DbTransaction* tx = GetTransaction(1);
    if (!tx) return -1;
    int ret = -1;
    SQLLEN ind[3] = {0};
    do {
        SQLRETURN rc = SQLPrepareA(tx->stmt, (SQLCHAR*)"{?=CALL dbo.usp_LeaveCraftUnion(?,?)}", SQL_NTS);
        if (!RcOk(rc)) break;
        tx->prepared = true;
        rc = SQLBindParameter(tx->stmt, 1, SQL_PARAM_OUTPUT, SQL_C_SLONG, SQL_INTEGER,
                              sizeof(ret), 0, &ret, sizeof(ret), &ind[0]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 2, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT,
                              sizeof(pcId), 0, &pcId, sizeof(pcId), &ind[1]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 3, SQL_PARAM_INPUT, SQL_C_STINYINT, SQL_SMALLINT,
                              sizeof(unionType), 0, &unionType, sizeof(unionType), &ind[2]);
        if (!RcOk(rc)) break;
        rc = SQLExecute(tx->stmt);
        if (!RcOk(rc)) {
            LogDiagV(SQL_HANDLE_STMT, tx->stmt, L"SQLExecute()", 0xba);
            LogLine(0, kAppFile, 0x2724,
                    L"[%s], %s; failed to execute stored procedure, dbRetValue:%d",
                    L"cache db", L"CacheDB::LeaveCraftUnion", ret);
            break;
        }
        tx->colsBound = true;
    } while (false);
    ReleaseTransaction(tx);
    return ret;
}

int CacheDB_JoinCraftUnion(long long pcId, unsigned char unionType, unsigned char quota) {
    DbTransaction* tx = GetTransaction(1);
    if (!tx) return -1;
    int ret = -1;
    SQLLEN ind[4] = {0};
    do {
        SQLRETURN rc = SQLPrepareA(tx->stmt, (SQLCHAR*)"{?=CALL dbo.usp_JoinCraftUnion(?,?,?)}", SQL_NTS);
        if (!RcOk(rc)) break;
        tx->prepared = true;
        rc = SQLBindParameter(tx->stmt, 1, SQL_PARAM_OUTPUT, SQL_C_SLONG, SQL_INTEGER,
                              sizeof(ret), 0, &ret, sizeof(ret), &ind[0]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 2, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT,
                              sizeof(pcId), 0, &pcId, sizeof(pcId), &ind[1]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 3, SQL_PARAM_INPUT, SQL_C_STINYINT, SQL_SMALLINT,
                              sizeof(unionType), 0, &unionType, sizeof(unionType), &ind[2]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 4, SQL_PARAM_INPUT, SQL_C_STINYINT, SQL_SMALLINT,
                              sizeof(quota), 0, &quota, sizeof(quota), &ind[3]);
        if (!RcOk(rc)) break;
        rc = SQLExecute(tx->stmt);
        if (!RcOk(rc)) {
            LogDiagV(SQL_HANDLE_STMT, tx->stmt, L"SQLExecute()", 0xba);
            LogLine(0, kAppFile, 0x26f7,
                    L"[%s], %s; failed to execute stored procedure, dbRetValue:%d",
                    L"cache db", L"CacheDB::JoinCraftUnion", ret);
            break;
        }
        tx->colsBound = true;
    } while (false);
    ReleaseTransaction(tx);
    return ret;
}

int CacheDB_AbortCraft(long long pcId, long long craftId) {
    DbTransaction* tx = GetTransaction(1);
    if (!tx) return -1;
    int ret = -1;
    SQLLEN ind[3] = {0};
    do {
        SQLRETURN rc = SQLPrepareA(tx->stmt, (SQLCHAR*)"{?=CALL dbo.usp_AbortCraft(?,?)}", SQL_NTS);
        if (!RcOk(rc)) break;
        tx->prepared = true;
        rc = SQLBindParameter(tx->stmt, 1, SQL_PARAM_OUTPUT, SQL_C_SLONG, SQL_INTEGER,
                              sizeof(ret), 0, &ret, sizeof(ret), &ind[0]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 2, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT,
                              sizeof(pcId), 0, &pcId, sizeof(pcId), &ind[1]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 3, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT,
                              sizeof(craftId), 0, &craftId, sizeof(craftId), &ind[2]);
        if (!RcOk(rc)) break;
        rc = SQLExecute(tx->stmt);
        if (!RcOk(rc)) {
            LogDiagV(SQL_HANDLE_STMT, tx->stmt, L"SQLExecute()", 0xba);
            LogLine(0, kAppFile, 0x29a1,
                    L"[%s], %s; failed to execute stored procedure, dbRetValue:%d",
                    L"cache db", L"CacheDB::AbortCraft", ret);
            break;
        }
        tx->colsBound = true;
    } while (false);
    ReleaseTransaction(tx);
    return ret;
}

int CacheDB_UpdateDuelBotTrainingRoomScore(bool isInsert, long long pcId, short version,
                                           short job, const unsigned char* grades) {
    DbTransaction* tx = GetTransaction(1);
    if (!tx) return -1;
    int ret = -1;
    SQLLEN ind[24] = {0};
    const wchar_t* fn = isInsert ? L"CacheDB::InsertDuelBotTrainingRoomScore"
                                 : L"CacheDB::UpdateDuelBotTrainingRoomScore";
    const char* sql = isInsert
        ? "{?=CALL dbo.usp_InsertDuelBotTrainingRoomScore(?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)}"
        : "{?=CALL dbo.usp_UpdateDuelBotTrainingRoomScore(?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)}";
    unsigned char g[20];
    memcpy(g, grades, 20);
    short v = version, j = job;
    do {
        SQLRETURN rc = SQLPrepareA(tx->stmt, (SQLCHAR*)sql, SQL_NTS);
        if (!RcOk(rc)) break;
        tx->prepared = true;
        rc = SQLBindParameter(tx->stmt, 1, SQL_PARAM_OUTPUT, SQL_C_SLONG, SQL_INTEGER,
                              sizeof(ret), 0, &ret, sizeof(ret), &ind[0]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 2, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT,
                              sizeof(pcId), 0, &pcId, sizeof(pcId), &ind[1]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 3, SQL_PARAM_INPUT, SQL_C_SSHORT, SQL_SMALLINT,
                              sizeof(v), 0, &v, sizeof(v), &ind[2]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 4, SQL_PARAM_INPUT, SQL_C_SSHORT, SQL_SMALLINT,
                              sizeof(j), 0, &j, sizeof(j), &ind[3]);
        if (!RcOk(rc)) break;
        for (int i = 0; i < 20; ++i) {
            rc = SQLBindParameter(tx->stmt, (SQLUSMALLINT)(5 + i), SQL_PARAM_INPUT,
                                  SQL_C_STINYINT, SQL_SMALLINT, 1, 0,
                                  &g[i], 1, &ind[4 + i]);
            if (!RcOk(rc)) break;
        }
        if (!RcOk(rc)) break;
        rc = SQLExecute(tx->stmt);
        if (!RcOk(rc)) {
            LogDiagV(SQL_HANDLE_STMT, tx->stmt, L"SQLExecute()", 0xba);
            LogLine(0, kAppFile, isInsert ? 0x2493 : 0x2456,
                    L"[%s], %s; failed to execute stored procedure, dbRetValue:%d",
                    L"cache db", fn, ret);
            break;
        }
        tx->colsBound = true;
    } while (false);
    ReleaseTransaction(tx);
    return ret;
}

int CacheDB_LoadSeasonContentsRankingLog(long long pcId) {
    DbTransaction* tx = GetTransaction(1);
    if (!tx) return -1;
    int ret = -1;
    SQLLEN ind[2] = {0};
    do {
        SQLRETURN rc = SQLPrepareA(tx->stmt,
            (SQLCHAR*)"{?=CALL dbo.usp_LoadSeasonContentsRankingLog(?)}", SQL_NTS);
        if (!RcOk(rc)) break;
        tx->prepared = true;
        rc = SQLBindParameter(tx->stmt, 1, SQL_PARAM_OUTPUT, SQL_C_SLONG, SQL_INTEGER,
                              sizeof(ret), 0, &ret, sizeof(ret), &ind[0]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 2, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT,
                              sizeof(pcId), 0, &pcId, sizeof(pcId), &ind[1]);
        if (!RcOk(rc)) break;
        rc = SQLExecute(tx->stmt);
        if (!RcOk(rc)) {
            LogDiagV(SQL_HANDLE_STMT, tx->stmt, L"SQLExecute()", 0xba);
            LogLine(0, kAppFile, 0x1dd9,
                    L"[%s], %s; failed to execute stored procedure, dbRetValue:%d",
                    L"cache db", L"CacheDB::LoadSeasonContentsRankingLog", ret);
            break;
        }
        tx->colsBound = true;
    } while (false);
    ReleaseTransaction(tx);
    return ret;
}

int CacheDB_LoadIncompletionSeasonContentsRankingReward(long long pcId) {
    DbTransaction* tx = GetTransaction(1);
    if (!tx) return -1;
    int ret = -1;
    SQLLEN ind[2] = {0};
    do {
        SQLRETURN rc = SQLPrepareA(tx->stmt,
            (SQLCHAR*)"{?=CALL dbo.usp_LoadIncompletionSeasonContentsRankingReward(?)}", SQL_NTS);
        if (!RcOk(rc)) break;
        tx->prepared = true;
        rc = SQLBindParameter(tx->stmt, 1, SQL_PARAM_OUTPUT, SQL_C_SLONG, SQL_INTEGER,
                              sizeof(ret), 0, &ret, sizeof(ret), &ind[0]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 2, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT,
                              sizeof(pcId), 0, &pcId, sizeof(pcId), &ind[1]);
        if (!RcOk(rc)) break;
        rc = SQLExecute(tx->stmt);
        if (!RcOk(rc)) {
            LogDiagV(SQL_HANDLE_STMT, tx->stmt, L"SQLExecute()", 0xba);
            LogLine(0, kAppFile, 0x1d84,
                    L"[%s], %s; failed to execute stored procedure, dbRetValue:%d",
                    L"cache db", L"CacheDB::LoadIncompletionSeasonContentsRankingReward", ret);
            break;
        }
        tx->colsBound = true;
    } while (false);
    ReleaseTransaction(tx);
    return ret;
}

int CacheDB_UpdateRaidDungeon(long long id, int progressStep) {
    DbTransaction* tx = GetTransaction(1);
    if (!tx) return -1;
    int ret = -1;
    SQLLEN ind[3] = {0};
    do {
        SQLRETURN rc = SQLPrepareA(tx->stmt,
            (SQLCHAR*)"{?=CALL dbo.usp_UpdateRaidDungeon(?, ?)}", SQL_NTS);
        if (!RcOk(rc)) break;
        tx->prepared = true;
        rc = SQLBindParameter(tx->stmt, 1, SQL_PARAM_OUTPUT, SQL_C_SLONG, SQL_INTEGER,
                              sizeof(ret), 0, &ret, sizeof(ret), &ind[0]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 2, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT,
                              sizeof(id), 0, &id, sizeof(id), &ind[1]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 3, SQL_PARAM_INPUT, SQL_C_SSHORT, SQL_SMALLINT,
                              sizeof(progressStep), 0, &progressStep, sizeof(progressStep), &ind[2]);
        if (!RcOk(rc)) break;
        rc = SQLExecute(tx->stmt);
        if (!RcOk(rc)) {
            LogDiagV(SQL_HANDLE_STMT, tx->stmt, L"SQLExecute()", 0xba);
            LogLine(0, kAppFile, 0x1b90,
                    L"[%s], %s; failed to execute stored procedure, dbRetValue:%d",
                    L"cache db", L"CacheDB::UpdateRaidDungeon", ret);
            break;
        }
        tx->colsBound = true;
    } while (false);
    ReleaseTransaction(tx);
    return ret;
}

int CacheDB_UpdateMileageDepositState(bool fail, long long id, long long no) {
    DbTransaction* tx = GetTransaction(1);
    if (!tx) return -1;
    int ret = -1;
    SQLLEN ind[3] = {0};
    const wchar_t* fn = fail ? L"CacheDB::UpdateMileageDepositStateToTheDepositFail"
                             : L"CacheDB::UpdateMileageDepositStateToTheDepositSuccess";
    const char* sql = fail
        ? "{?=CALL dbo.usp_UpdateMileageDepositStateToTheDepositFail(?,?)}"
        : "{?=CALL dbo.usp_UpdateMileageDepositStateToTheDepositSuccess(?,?)}";
    do {
        SQLRETURN rc = SQLPrepareA(tx->stmt, (SQLCHAR*)sql, SQL_NTS);
        if (!RcOk(rc)) break;
        tx->prepared = true;
        rc = SQLBindParameter(tx->stmt, 1, SQL_PARAM_OUTPUT, SQL_C_SLONG, SQL_INTEGER,
                              sizeof(ret), 0, &ret, sizeof(ret), &ind[0]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 2, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT,
                              sizeof(id), 0, &id, sizeof(id), &ind[1]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 3, SQL_PARAM_INPUT,
                              fail ? SQL_C_SLONG : SQL_C_SBIGINT,
                              fail ? SQL_INTEGER : SQL_BIGINT,
                              sizeof(no), 0, &no, sizeof(no), &ind[2]);
        if (!RcOk(rc)) break;
        rc = SQLExecute(tx->stmt);
        if (!RcOk(rc)) {
            LogDiagV(SQL_HANDLE_STMT, tx->stmt, L"SQLExecute()", 0xba);
            LogLine(0, kAppFile, fail ? 0x1a64 : 0x1a3f,
                    L"[%s], %s; failed to execute stored procedure, dbRetValue:%d",
                    L"cache db", fn, ret);
            break;
        }
        tx->colsBound = true;
    } while (false);
    ReleaseTransaction(tx);
    return ret;
}

bool CacheDB_BindRaidDungeon(long long dataId, int progressStep, long long expiration,
                             long long* raidDungeonId, int* dbRetValue) {
    *dbRetValue = -1;
    *raidDungeonId = 0;
    DbTransaction* tx = GetTransaction(1);
    if (!tx) return false;
    int ret = -1;
    long long idOut = 0;
    SQLLEN ind[5] = {0};
    bool ok = false;
    do {
        SQLRETURN rc = SQLPrepareA(tx->stmt,
            (SQLCHAR*)FindProcSql("usp_InsertRaidDungeon"), SQL_NTS);
        if (!RcOk(rc)) break;
        tx->prepared = true;
        rc = SQLBindParameter(tx->stmt, 1, SQL_PARAM_OUTPUT, SQL_C_SLONG, SQL_INTEGER,
                              sizeof(ret), 0, &ret, sizeof(ret), &ind[0]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 2, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT,
                              sizeof(dataId), 0, &dataId, sizeof(dataId), &ind[1]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 3, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER,
                              sizeof(progressStep), 0, &progressStep, sizeof(progressStep), &ind[2]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 4, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT,
                              sizeof(expiration), 0, &expiration, sizeof(expiration), &ind[3]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 5, SQL_PARAM_OUTPUT, SQL_C_SBIGINT, SQL_BIGINT,
                              sizeof(idOut), 0, &idOut, sizeof(idOut), &ind[4]);
        if (!RcOk(rc)) break;
        rc = SQLExecute(tx->stmt);
        if (!RcOk(rc)) {
            LogDiagV(SQL_HANDLE_STMT, tx->stmt, L"SQLExecute()", 0xba);
            LogLine(0, kAppFile, 0x1b6c,
                    L"[%s], %s; failed to execute stored procedure, dbRetValue:%d",
                    L"cache db", L"CacheDB::BindRaidDungeon", ret);
            break;
        }
        tx->colsBound = true;
        if (ret == 0) { *raidDungeonId = idOut; ok = true; }
    } while (false);
    *dbRetValue = ret;
    ReleaseTransaction(tx);
    return ok;
}

int CacheDB_PreLoadSeasonContentsCombatRecord(long long pcId, std::vector<SeasonCombatRecord>& out) {
    out.clear();
    DbTransaction* tx = GetTransaction(1);
    if (!tx) return -1;
    int ret = -1;
    SQLLEN ind[12] = {0};
    SeasonCombatRecord r;
    memset(&r, 0, sizeof(r));
    do {
        SQLRETURN rc = SQLPrepareA(tx->stmt,
            (SQLCHAR*)FindProcSql("usp_PreLoadSeasonContentsCombatRecord"), SQL_NTS);
        if (!RcOk(rc)) break;
        tx->prepared = true;
        rc = SQLBindParameter(tx->stmt, 1, SQL_PARAM_OUTPUT, SQL_C_SLONG, SQL_INTEGER,
                              sizeof(ret), 0, &ret, sizeof(ret), &ind[0]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 2, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT,
                              sizeof(pcId), 0, &pcId, sizeof(pcId), &ind[1]);
        if (!RcOk(rc)) break;
        rc = SQLExecute(tx->stmt);
        if (!RcOk(rc)) {
            LogDiagV(SQL_HANDLE_STMT, tx->stmt, L"SQLExecute()", 0xba);
            LogLine(0, kAppFile, 0x1ed6,
                    L"[%s], %s; failed to execute stored procedure, dbRetValue:%d",
                    L"cache db", L"CacheDB::PreLoadSeasonContentsCombatRecord", ret);
            break;
        }
        SQLBindCol(tx->stmt, 1, SQL_C_STINYINT, &r.type, sizeof(r.type), &ind[2]);
        SQLBindCol(tx->stmt, 2, SQL_C_SSHORT, &r.schedule, sizeof(r.schedule), &ind[3]);
        SQLBindCol(tx->stmt, 3, SQL_C_SLONG, &r.win, sizeof(r.win), &ind[4]);
        SQLBindCol(tx->stmt, 4, SQL_C_SLONG, &r.draw, sizeof(r.draw), &ind[5]);
        SQLBindCol(tx->stmt, 5, SQL_C_SLONG, &r.lose, sizeof(r.lose), &ind[6]);
        SQLBindCol(tx->stmt, 6, SQL_C_SLONG, &r.disconnect, sizeof(r.disconnect), &ind[7]);
        SQLBindCol(tx->stmt, 7, SQL_C_SLONG, &r.streak, sizeof(r.streak), &ind[8]);
        SQLBindCol(tx->stmt, 8, SQL_C_SLONG, &r.longest, sizeof(r.longest), &ind[9]);
        SQLBindCol(tx->stmt, 9, SQL_C_SLONG, &r.defaultScore, sizeof(r.defaultScore), &ind[10]);
        SQLBindCol(tx->stmt, 10, SQL_C_SLONG, &r.score, sizeof(r.score), &ind[11]);
        tx->colsBound = true;
        while (SQLFetch(tx->stmt) == SQL_SUCCESS) out.push_back(r);
    } while (false);
    ReleaseTransaction(tx);
    return ret;
}

bool CacheDB_ContractGuildUniform(long long pcId, int transactionType, long long guildId,
                                  const signed char* baseParams, const signed char* uniformParams,
                                  const unsigned int* recipeIds, const wchar_t* uniformName,
                                  int contractCountLimit,
                                  const ContractGuildUniformPayment* payments, int paymentCount,
                                  long long* uniformId, DbTimestamp* registrationTime,
                                  int* dbRetValue) {
    // sub_32660 CacheDB__ContractGuildUniform: 122 placeholders = 1 OUTPUT return + 121 args.
    // Bind order from db.c:22973-23122; proc definition in analysis/proc173.sql.
    *dbRetValue = -1;
    *uniformId = 0;
    memset(registrationTime, 0, sizeof(*registrationTime));
    DbTransaction* tx = GetTransaction(1);
    if (!tx) return false;
    int ret = -1;
    int uniformIdOut = 0;
    SQLLEN ind[122];
    memset(ind, 0, sizeof(ind));
    bool bindFailed = false, ok = false;
    static int s_dataId[10], s_amount[10];
    static short s_level[10];
    do {
        SQLRETURN rc = SQLPrepareA(tx->stmt,
            (SQLCHAR*)FindProcSql("usp_ContractGuildUniform"), SQL_NTS);
        if (!RcOk(rc)) break;
        tx->prepared = true;
        rc = SQLBindParameter(tx->stmt, 1, SQL_PARAM_OUTPUT, SQL_C_SLONG, SQL_INTEGER,
                              sizeof(ret), 0, &ret, sizeof(ret), &ind[0]);
        if (!RcOk(rc)) { bindFailed = true; break; }
        rc = SQLBindParameter(tx->stmt, 2, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT,
                              sizeof(pcId), 0, &pcId, sizeof(pcId), &ind[1]);
        if (!RcOk(rc)) { bindFailed = true; break; }
        int ttype = transactionType;
        rc = SQLBindParameter(tx->stmt, 3, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER,
                              sizeof(ttype), 0, &ttype, sizeof(ttype), &ind[2]);
        if (!RcOk(rc)) { bindFailed = true; break; }
        rc = SQLBindParameter(tx->stmt, 4, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT,
                              sizeof(guildId), 0, &guildId, sizeof(guildId), &ind[3]);
        if (!RcOk(rc)) { bindFailed = true; break; }
        for (int i = 0; i < 28; ++i) {
            rc = SQLBindParameter(tx->stmt, (SQLUSMALLINT)(5 + i), SQL_PARAM_INPUT,
                                  SQL_C_STINYINT, SQL_SMALLINT, 1, 0,
                                  (SQLPOINTER)&baseParams[i], 1, &ind[4 + i]);
            if (!RcOk(rc)) { bindFailed = true; break; }
        }
        if (bindFailed) break;
        for (int i = 0; i < 28; ++i) {
            rc = SQLBindParameter(tx->stmt, (SQLUSMALLINT)(33 + i), SQL_PARAM_INPUT,
                                  SQL_C_STINYINT, SQL_SMALLINT, 1, 0,
                                  (SQLPOINTER)&uniformParams[i], 1, &ind[32 + i]);
            if (!RcOk(rc)) { bindFailed = true; break; }
        }
        if (bindFailed) break;
        for (int i = 0; i < 28; ++i) {
            rc = SQLBindParameter(tx->stmt, (SQLUSMALLINT)(61 + i), SQL_PARAM_INPUT,
                                  SQL_C_SLONG, SQL_INTEGER, 4, 0,
                                  (SQLPOINTER)&recipeIds[i], 4, &ind[60 + i]);
            if (!RcOk(rc)) { bindFailed = true; break; }
        }
        if (bindFailed) break;
        rc = SQLBindParameter(tx->stmt, 89, SQL_PARAM_INPUT, SQL_C_WCHAR, SQL_WVARCHAR,
                              64, 130, (SQLPOINTER)uniformName, 130, &ind[88]);
        if (!RcOk(rc)) { bindFailed = true; break; }
        ind[88] = SQL_NTS;
        int limit = contractCountLimit;
        rc = SQLBindParameter(tx->stmt, 90, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER,
                              sizeof(limit), 0, &limit, sizeof(limit), &ind[89]);
        if (!RcOk(rc)) { bindFailed = true; break; }
        rc = SQLBindParameter(tx->stmt, 91, SQL_PARAM_OUTPUT, SQL_C_SLONG, SQL_INTEGER,
                              sizeof(uniformIdOut), 0, &uniformIdOut, sizeof(uniformIdOut), &ind[90]);
        if (!RcOk(rc)) { bindFailed = true; break; }
        rc = SQLBindParameter(tx->stmt, 92, SQL_PARAM_OUTPUT, SQL_C_TIMESTAMP, SQL_TIMESTAMP,
                              sizeof(*registrationTime), 0, registrationTime,
                              sizeof(*registrationTime), &ind[91]);
        if (!RcOk(rc)) { bindFailed = true; break; }
        for (int i = 0; i < 10; ++i) {
            bool used = i < paymentCount;
            s_dataId[i] = used ? payments[i].itemDataId : 0;
            s_level[i] = used ? payments[i].itemLevel : 0;
            s_amount[i] = used ? payments[i].itemAmount : 0;
            rc = SQLBindParameter(tx->stmt, (SQLUSMALLINT)(93 + i * 3), SQL_PARAM_INPUT,
                                  SQL_C_SLONG, SQL_INTEGER, 4, 0, &s_dataId[i], 4,
                                  &ind[92 + i * 3]);
            if (!used) ind[92 + i * 3] = SQL_NULL_DATA;
            if (!RcOk(rc)) { bindFailed = true; break; }
            rc = SQLBindParameter(tx->stmt, (SQLUSMALLINT)(94 + i * 3), SQL_PARAM_INPUT,
                                  SQL_C_SSHORT, SQL_SMALLINT, 2, 0, &s_level[i], 2,
                                  &ind[93 + i * 3]);
            if (!used) ind[93 + i * 3] = SQL_NULL_DATA;
            if (!RcOk(rc)) { bindFailed = true; break; }
            rc = SQLBindParameter(tx->stmt, (SQLUSMALLINT)(95 + i * 3), SQL_PARAM_INPUT,
                                  SQL_C_SLONG, SQL_INTEGER, 4, 0, &s_amount[i], 4,
                                  &ind[94 + i * 3]);
            if (!used) ind[94 + i * 3] = SQL_NULL_DATA;
            if (!RcOk(rc)) { bindFailed = true; break; }
        }
        if (bindFailed) break;
        rc = SQLExecute(tx->stmt);
        if (!RcOk(rc)) {
            LogDiagV(SQL_HANDLE_STMT, tx->stmt, L"SQLExecute()", 0xba);
            LogLine(0, kAppFile, 0x1561,
                    L"[%s], %s; failed to execute stored procedure, dbRetValue:%d",
                    L"cache db", L"CacheDB::ContractGuildUniform", ret);
            break;
        }
        tx->colsBound = true;
        if (ret == 0) {
            *uniformId = uniformIdOut;
            ok = true;
        }
    } while (false);
    if (bindFailed)
        LogLine(0, kAppFile, 0x156d, L"[%s], %s; failed to bind sql",
                L"cache db", L"CacheDB::ContractGuildUniform");
    *dbRetValue = ret;
    ReleaseTransaction(tx);
    return ok;
}

int CacheDB_FinishGuildCraft(long long craftId, long long guildId) {
    DbTransaction* tx = GetTransaction(1);
    if (!tx) return -1;
    int ret = -1;
    SQLLEN ind[3] = {0,0,0};
    do {
        SQLRETURN rc = SQLPrepareA(tx->stmt,
            (SQLCHAR*)"{?=CALL dbo.usp_FinishGuildCraft(?,?)}", SQL_NTS);
        if (!RcOk(rc)) break;
        tx->prepared = true;
        rc = SQLBindParameter(tx->stmt, 1, SQL_PARAM_OUTPUT, SQL_C_SLONG, SQL_INTEGER,
                              sizeof(ret), 0, &ret, sizeof(ret), &ind[0]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 2, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT,
                              sizeof(craftId), 0, &craftId, sizeof(craftId), &ind[1]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 3, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT,
                              sizeof(guildId), 0, &guildId, sizeof(guildId), &ind[2]);
        if (!RcOk(rc)) break;
        rc = SQLExecute(tx->stmt);
        if (!RcOk(rc)) { LogDiagV(SQL_HANDLE_STMT, tx->stmt, L"SQLExecute()", 0xba); break; }
        tx->colsBound = true;
    } while (false);
    ReleaseTransaction(tx);
    return ret;
}

int CacheDB_AbandonGuildCraft(long long pcId, long long craftId, long long guildId,
                              unsigned char craftScale, unsigned char contractType) {
    DbTransaction* tx = GetTransaction(1);
    if (!tx) return -1;
    int ret = -1;
    SQLLEN ind[6] = {0,0,0,0,0,0};
    do {
        SQLRETURN rc = SQLPrepareA(tx->stmt,
            (SQLCHAR*)"{?=CALL dbo.usp_AbandonGuildCraft(?,?,?,?,?)}", SQL_NTS);
        if (!RcOk(rc)) break;
        tx->prepared = true;
        rc = SQLBindParameter(tx->stmt, 1, SQL_PARAM_OUTPUT, SQL_C_SLONG, SQL_INTEGER,
                              sizeof(ret), 0, &ret, sizeof(ret), &ind[0]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 2, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT,
                              sizeof(pcId), 0, &pcId, sizeof(pcId), &ind[1]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 3, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT,
                              sizeof(craftId), 0, &craftId, sizeof(craftId), &ind[2]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 4, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT,
                              sizeof(guildId), 0, &guildId, sizeof(guildId), &ind[3]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 5, SQL_PARAM_INPUT, SQL_C_UTINYINT, SQL_TINYINT,
                              sizeof(craftScale), 0, &craftScale, sizeof(craftScale), &ind[4]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 6, SQL_PARAM_INPUT, SQL_C_UTINYINT, SQL_TINYINT,
                              sizeof(contractType), 0, &contractType, sizeof(contractType), &ind[5]);
        if (!RcOk(rc)) break;
        rc = SQLExecute(tx->stmt);
        if (!RcOk(rc)) { LogDiagV(SQL_HANDLE_STMT, tx->stmt, L"SQLExecute()", 0xba); break; }
        tx->colsBound = true;
    } while (false);
    ReleaseTransaction(tx);
    return ret;
}

int CacheDB_CreateGuild(long long guildId, unsigned char type, unsigned char faction,
                        const wchar_t* name, long long pcId,
                        unsigned int a1, unsigned int a2, unsigned int a3, unsigned int a4) {
    DbTransaction* tx = GetTransaction(1);
    if (!tx) return -1;
    int ret = -1;
    SQLWCHAR wname[64];
    size_t n = wcslen(name); if (n > 63) n = 63;
    for (size_t i = 0; i < n; ++i) wname[i] = (SQLWCHAR)name[i];
    wname[n] = 0;
    SQLLEN ind[10] = {0,0,0,0,0,0,0,0,0,0};
    do {
        SQLRETURN rc = SQLPrepareA(tx->stmt,
            (SQLCHAR*)"{?=CALL dbo.usp_CreateGuild(?,?,?,?,?,?,?,?,?)}", SQL_NTS);
        if (!RcOk(rc)) break;
        tx->prepared = true;
        rc = SQLBindParameter(tx->stmt, 1, SQL_PARAM_OUTPUT, SQL_C_SLONG, SQL_INTEGER,
                              sizeof(ret), 0, &ret, sizeof(ret), &ind[0]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 2, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT,
                              sizeof(guildId), 0, &guildId, sizeof(guildId), &ind[1]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 3, SQL_PARAM_INPUT, SQL_C_UTINYINT, SQL_TINYINT,
                              sizeof(type), 0, &type, sizeof(type), &ind[2]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 4, SQL_PARAM_INPUT, SQL_C_UTINYINT, SQL_TINYINT,
                              sizeof(faction), 0, &faction, sizeof(faction), &ind[3]);
        if (!RcOk(rc)) break;
        ind[4] = SQL_NTS;
        rc = SQLBindParameter(tx->stmt, 5, SQL_PARAM_INPUT, SQL_C_WCHAR, SQL_WVARCHAR,
                              (SQLULEN)(n + 1), 0, wname, (SQLLEN)((n + 1) * sizeof(SQLWCHAR)), &ind[4]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 6, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT,
                              sizeof(pcId), 0, &pcId, sizeof(pcId), &ind[5]);
        if (!RcOk(rc)) break;
        unsigned int auth[4] = {a1,a2,a3,a4};
        for (int i = 0; i < 4; ++i) {
            rc = SQLBindParameter(tx->stmt, (SQLUSMALLINT)(7 + i), SQL_PARAM_INPUT,
                                  SQL_C_SLONG, SQL_INTEGER, sizeof(auth[i]), 0,
                                  &auth[i], sizeof(auth[i]), &ind[6 + i]);
            if (!RcOk(rc)) break;
        }
        if (!RcOk(rc)) break;
        rc = SQLExecute(tx->stmt);
        if (!RcOk(rc)) { LogDiagV(SQL_HANDLE_STMT, tx->stmt, L"SQLExecute()", 0xba); break; }
        tx->colsBound = true;
    } while (false);
    ReleaseTransaction(tx);
    return ret;
}

int CacheDB_UpdateGuildNotificationMessage(long long guildId, const wchar_t* message) {
    DbTransaction* tx = GetTransaction(1);
    if (!tx) return -1;
    int ret = -1;
    SQLWCHAR wmsg[256];
    size_t n = wcslen(message); if (n > 255) n = 255;
    for (size_t i = 0; i < n; ++i) wmsg[i] = (SQLWCHAR)message[i];
    wmsg[n] = 0;
    SQLLEN ind[3] = {0,0,0};
    do {
        SQLRETURN rc = SQLPrepareA(tx->stmt,
            (SQLCHAR*)"{?=CALL dbo.usp_UpdateGuildNotificationMessage(?,?)}", SQL_NTS);
        if (!RcOk(rc)) break;
        tx->prepared = true;
        rc = SQLBindParameter(tx->stmt, 1, SQL_PARAM_OUTPUT, SQL_C_SLONG, SQL_INTEGER,
                              sizeof(ret), 0, &ret, sizeof(ret), &ind[0]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 2, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT,
                              sizeof(guildId), 0, &guildId, sizeof(guildId), &ind[1]);
        if (!RcOk(rc)) break;
        ind[2] = SQL_NTS;
        rc = SQLBindParameter(tx->stmt, 3, SQL_PARAM_INPUT, SQL_C_WCHAR, SQL_WVARCHAR,
                              (SQLULEN)(n + 1), 0, wmsg, (SQLLEN)((n + 1) * sizeof(SQLWCHAR)), &ind[2]);
        if (!RcOk(rc)) break;
        rc = SQLExecute(tx->stmt);
        if (!RcOk(rc)) { LogDiagV(SQL_HANDLE_STMT, tx->stmt, L"SQLExecute()", 0xba); break; }
        tx->colsBound = true;
    } while (false);
    ReleaseTransaction(tx);
    return ret;
}

int CacheDB_UpdateGuildFlagBearer(long long guildId, long long oldPcid, long long newPcid,
                                  unsigned int duration, DbTimestamp* limitTime) {
    DbTransaction* tx = GetTransaction(1);
    if (!tx) return -1;
    int ret = -1;
    memset(limitTime, 0, sizeof(*limitTime));
    SQLLEN ind[6] = {0,0,0,0,0,0};
    do {
        SQLRETURN rc = SQLPrepareA(tx->stmt,
            (SQLCHAR*)"{?=CALL dbo.usp_UpdateGuildPartyBattleFlagBearer(?,?,?,?,?)}", SQL_NTS);
        if (!RcOk(rc)) break;
        tx->prepared = true;
        rc = SQLBindParameter(tx->stmt, 1, SQL_PARAM_OUTPUT, SQL_C_SLONG, SQL_INTEGER,
                              sizeof(ret), 0, &ret, sizeof(ret), &ind[0]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 2, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT,
                              sizeof(guildId), 0, &guildId, sizeof(guildId), &ind[1]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 3, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT,
                              sizeof(oldPcid), 0, &oldPcid, sizeof(oldPcid), &ind[2]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 4, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT,
                              sizeof(newPcid), 0, &newPcid, sizeof(newPcid), &ind[3]);
        if (!RcOk(rc)) break;
        unsigned int d = duration;
        rc = SQLBindParameter(tx->stmt, 5, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER,
                              sizeof(d), 0, &d, sizeof(d), &ind[4]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 6, SQL_PARAM_OUTPUT, SQL_C_TIMESTAMP, SQL_TIMESTAMP,
                              sizeof(*limitTime), 0, limitTime, sizeof(*limitTime), &ind[5]);
        if (!RcOk(rc)) break;
        rc = SQLExecute(tx->stmt);
        if (!RcOk(rc)) { LogDiagV(SQL_HANDLE_STMT, tx->stmt, L"SQLExecute()", 0xba); break; }
        tx->colsBound = true;
    } while (false);
    ReleaseTransaction(tx);
    return ret;
}

int CacheDB_LoadGuildMembers(long long guildId, std::vector<GuildMemberRow>& out) {
    out.clear();
    DbTransaction* tx = GetTransaction(1);
    if (!tx) return -1;
    int ret = -1;
    SQLLEN ind[9] = {0};
    do {
        SQLRETURN rc = SQLPrepareA(tx->stmt,
            (SQLCHAR*)"{?=CALL dbo.usp_LoadGuildMemberList(?)}", SQL_NTS);
        if (!RcOk(rc)) break;
        tx->prepared = true;
        int retValue = 0;
        rc = SQLBindParameter(tx->stmt, 1, SQL_PARAM_OUTPUT, SQL_C_SLONG, SQL_INTEGER,
                              sizeof(retValue), 0, &retValue, sizeof(retValue), &ind[0]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 2, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT,
                              sizeof(guildId), 0, &guildId, sizeof(guildId), &ind[1]);
        if (!RcOk(rc)) break;
        rc = SQLExecute(tx->stmt);
        if (!RcOk(rc)) break;
        long long pcId = 0; unsigned char grade = 0;
        int worldId = 0, race = 0, job = 0, level = 0, faction2 = 0, mastery = 0;
        SQLWCHAR wname[64];
        SQLLEN nameInd = 0;
        SQLBindCol(tx->stmt, 1, SQL_C_SBIGINT, &pcId, sizeof(pcId), &ind[1]);
        SQLBindCol(tx->stmt, 2, SQL_C_UTINYINT, &grade, sizeof(grade), &ind[2]);
        SQLBindCol(tx->stmt, 3, SQL_C_SLONG, &worldId, sizeof(worldId), &ind[3]);
        SQLBindCol(tx->stmt, 4, SQL_C_SLONG, &race, sizeof(race), &ind[4]);
        SQLBindCol(tx->stmt, 5, SQL_C_SLONG, &job, sizeof(job), &ind[5]);
        SQLBindCol(tx->stmt, 6, SQL_C_WCHAR, wname, sizeof(wname), &nameInd);
        SQLBindCol(tx->stmt, 7, SQL_C_SLONG, &level, sizeof(level), &ind[6]);
        SQLBindCol(tx->stmt, 8, SQL_C_SLONG, &faction2, sizeof(faction2), &ind[7]);
        SQLBindCol(tx->stmt, 9, SQL_C_SLONG, &mastery, sizeof(mastery), &ind[8]);
        while (SQLFetch(tx->stmt) == SQL_SUCCESS) {
            GuildMemberRow row;
            memset(&row, 0, sizeof(row));
            row.pcId = pcId; row.grade = grade;
            row.worldId = worldId; row.race = race; row.job = job; row.level = level;
            row.faction2 = faction2; row.masteryLevel = mastery;
            size_t n = 0;
            while (n < 63 && wname[n]) { row.name[n] = (wchar_t)wname[n]; ++n; }
            row.name[n] = 0;
            out.push_back(row);
        }
        tx->colsBound = true;
        ret = 0;
    } while (false);
    ReleaseTransaction(tx);
    return ret;
}

int CacheDB_WithdrawGuildBank(long long guildId, int itemDataId, short itemLevel, long long amount) {
    DbTransaction* tx = GetTransaction(1);
    if (!tx) return -1;
    int ret = -1;
    SQLLEN ind[6] = {0,0,0,0,0,0};
    do {
        SQLRETURN rc = SQLPrepareA(tx->stmt,
            (SQLCHAR*)"{?=CALL dbo.usp_WithdrawFromGuildBankByManager(?,?,?,?,?)}", SQL_NTS);
        if (!RcOk(rc)) break;
        tx->prepared = true;
        rc = SQLBindParameter(tx->stmt, 1, SQL_PARAM_OUTPUT, SQL_C_SLONG, SQL_INTEGER,
                              sizeof(ret), 0, &ret, sizeof(ret), &ind[0]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 2, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT,
                              sizeof(guildId), 0, &guildId, sizeof(guildId), &ind[1]);
        if (!RcOk(rc)) break;
        int type = 1;
        rc = SQLBindParameter(tx->stmt, 3, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER,
                              sizeof(type), 0, &type, sizeof(type), &ind[2]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 4, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER,
                              sizeof(itemDataId), 0, &itemDataId, sizeof(itemDataId), &ind[3]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 5, SQL_PARAM_INPUT, SQL_C_SSHORT, SQL_SMALLINT,
                              sizeof(itemLevel), 0, &itemLevel, sizeof(itemLevel), &ind[4]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 6, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT,
                              sizeof(amount), 0, &amount, sizeof(amount), &ind[5]);
        if (!RcOk(rc)) break;
        rc = SQLExecute(tx->stmt);
        if (!RcOk(rc)) { LogDiagV(SQL_HANDLE_STMT, tx->stmt, L"SQLExecute()", 0xba); break; }
        tx->colsBound = true;
    } while (false);
    ReleaseTransaction(tx);
    return ret;
}

bool CacheDB_GuildHasContents(long long guildId) {
    DbTransaction* tx = GetTransaction(1);
    if (!tx) return false;
    bool found = false;
    SQLLEN ind = 0;
    do {
        SQLRETURN rc = SQLPrepareA(tx->stmt,
            (SQLCHAR*)"SELECT TOP 1 CraftID FROM dbo.GuildCraft WHERE GuildID=?", SQL_NTS);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 1, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT,
                              sizeof(guildId), 0, &guildId, sizeof(guildId), &ind);
        if (!RcOk(rc)) break;
        rc = SQLExecute(tx->stmt);
        if (!RcOk(rc)) break;
        long long id = 0; SQLLEN outInd = 0;
        SQLBindCol(tx->stmt, 1, SQL_C_SBIGINT, &id, sizeof(id), &outInd);
        found = SQLFetch(tx->stmt) == SQL_SUCCESS;
        tx->colsBound = true;
    } while (false);
    ReleaseTransaction(tx);
    return found;
}

int CacheDB_MakeGuildCraft(long long craftId, long long guildId, unsigned int duration,
                           int itemDataId, short itemLevel, int itemAmount,
                           DbTimestamp* start, DbTimestamp* end) {
    DbTransaction* tx = GetTransaction(1);
    if (!tx) return -1;
    int ret = -1;
    memset(start, 0, sizeof(*start));
    memset(end, 0, sizeof(*end));
    SQLLEN ind[9] = {0,0,0,0,0,0,0,0,0};
    do {
        SQLRETURN rc = SQLPrepareA(tx->stmt,
            (SQLCHAR*)"{?=CALL dbo.usp_MakeGuildCraft(?,?,?,?,?,?,?,?)}", SQL_NTS);
        if (!RcOk(rc)) break;
        tx->prepared = true;
        rc = SQLBindParameter(tx->stmt, 1, SQL_PARAM_OUTPUT, SQL_C_SLONG, SQL_INTEGER,
                              sizeof(ret), 0, &ret, sizeof(ret), &ind[0]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 2, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT,
                              sizeof(craftId), 0, &craftId, sizeof(craftId), &ind[1]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 3, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT,
                              sizeof(guildId), 0, &guildId, sizeof(guildId), &ind[2]);
        if (!RcOk(rc)) break;
        unsigned int d = duration;
        rc = SQLBindParameter(tx->stmt, 4, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER,
                              sizeof(d), 0, &d, sizeof(d), &ind[3]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 5, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER,
                              sizeof(itemDataId), 0, &itemDataId, sizeof(itemDataId), &ind[4]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 6, SQL_PARAM_INPUT, SQL_C_SSHORT, SQL_SMALLINT,
                              sizeof(itemLevel), 0, &itemLevel, sizeof(itemLevel), &ind[5]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 7, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER,
                              sizeof(itemAmount), 0, &itemAmount, sizeof(itemAmount), &ind[6]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 8, SQL_PARAM_OUTPUT, SQL_C_TIMESTAMP, SQL_TIMESTAMP,
                              sizeof(*start), 0, start, sizeof(*start), &ind[7]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 9, SQL_PARAM_OUTPUT, SQL_C_TIMESTAMP, SQL_TIMESTAMP,
                              sizeof(*end), 0, end, sizeof(*end), &ind[8]);
        if (!RcOk(rc)) break;
        rc = SQLExecute(tx->stmt);
        if (!RcOk(rc)) { LogDiagV(SQL_HANDLE_STMT, tx->stmt, L"SQLExecute()", 0xba); break; }
        tx->colsBound = true;
    } while (false);
    ReleaseTransaction(tx);
    return ret;
}

int CacheDB_RegisterGuildUniform(long long guildId, long long uniformId, short quota) {
    DbTransaction* tx = GetTransaction(1);
    if (!tx) return -1;
    int ret = -1;
    SQLLEN ind[4] = {0,0,0,0};
    do {
        SQLRETURN rc = SQLPrepareA(tx->stmt,
            (SQLCHAR*)"{?=CALL dbo.usp_RegisterGuildUniform(?,?,?)}", SQL_NTS);
        if (!RcOk(rc)) break;
        tx->prepared = true;
        rc = SQLBindParameter(tx->stmt, 1, SQL_PARAM_OUTPUT, SQL_C_SLONG, SQL_INTEGER,
                              sizeof(ret), 0, &ret, sizeof(ret), &ind[0]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 2, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT,
                              sizeof(guildId), 0, &guildId, sizeof(guildId), &ind[1]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 3, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT,
                              sizeof(uniformId), 0, &uniformId, sizeof(uniformId), &ind[2]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 4, SQL_PARAM_INPUT, SQL_C_SSHORT, SQL_SMALLINT,
                              sizeof(quota), 0, &quota, sizeof(quota), &ind[3]);
        if (!RcOk(rc)) break;
        rc = SQLExecute(tx->stmt);
        if (!RcOk(rc)) { LogDiagV(SQL_HANDLE_STMT, tx->stmt, L"SQLExecute()", 0xba); break; }
        tx->colsBound = true;
    } while (false);
    ReleaseTransaction(tx);
    return ret;
}

int CacheDB_PutOnGuildUniform(long long guildId, long long uniformId, unsigned int duration,
                              DbTimestamp* limitTime) {
    DbTransaction* tx = GetTransaction(1);
    if (!tx) return -1;
    int ret = -1;
    memset(limitTime, 0, sizeof(*limitTime));
    SQLLEN ind[5] = {0,0,0,0,0};
    do {
        SQLRETURN rc = SQLPrepareA(tx->stmt,
            (SQLCHAR*)"{?=CALL dbo.usp_PutOnGuildUniform(?,?,?,?)}", SQL_NTS);
        if (!RcOk(rc)) break;
        tx->prepared = true;
        rc = SQLBindParameter(tx->stmt, 1, SQL_PARAM_OUTPUT, SQL_C_SLONG, SQL_INTEGER,
                              sizeof(ret), 0, &ret, sizeof(ret), &ind[0]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 2, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT,
                              sizeof(guildId), 0, &guildId, sizeof(guildId), &ind[1]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 3, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT,
                              sizeof(uniformId), 0, &uniformId, sizeof(uniformId), &ind[2]);
        if (!RcOk(rc)) break;
        unsigned int d = duration;
        rc = SQLBindParameter(tx->stmt, 4, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER,
                              sizeof(d), 0, &d, sizeof(d), &ind[3]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 5, SQL_PARAM_OUTPUT, SQL_C_TIMESTAMP, SQL_TIMESTAMP,
                              sizeof(*limitTime), 0, limitTime, sizeof(*limitTime), &ind[4]);
        if (!RcOk(rc)) break;
        rc = SQLExecute(tx->stmt);
        if (!RcOk(rc)) { LogDiagV(SQL_HANDLE_STMT, tx->stmt, L"SQLExecute()", 0xba); break; }
        tx->colsBound = true;
    } while (false);
    ReleaseTransaction(tx);
    return ret;
}

int CacheDB_RegisterGuildUniformWithDeletion(long long guildId, long long delId, long long regId,
                                              unsigned int duration, DbTimestamp* limitTime) {
    DbTransaction* tx = GetTransaction(1);
    if (!tx) return -1;
    int ret = -1;
    memset(limitTime, 0, sizeof(*limitTime));
    SQLLEN ind[6] = {0,0,0,0,0,0};
    do {
        SQLRETURN rc = SQLPrepareA(tx->stmt,
            (SQLCHAR*)"{?=CALL dbo.usp_RegisterGuildUniformWithDeletion(?,?,?,?,?)}", SQL_NTS);
        if (!RcOk(rc)) break;
        tx->prepared = true;
        rc = SQLBindParameter(tx->stmt, 1, SQL_PARAM_OUTPUT, SQL_C_SLONG, SQL_INTEGER,
                              sizeof(ret), 0, &ret, sizeof(ret), &ind[0]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 2, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT,
                              sizeof(guildId), 0, &guildId, sizeof(guildId), &ind[1]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 3, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT,
                              sizeof(delId), 0, &delId, sizeof(delId), &ind[2]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 4, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT,
                              sizeof(regId), 0, &regId, sizeof(regId), &ind[3]);
        if (!RcOk(rc)) break;
        unsigned int d = duration;
        rc = SQLBindParameter(tx->stmt, 5, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER,
                              sizeof(d), 0, &d, sizeof(d), &ind[4]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 6, SQL_PARAM_OUTPUT, SQL_C_TIMESTAMP, SQL_TIMESTAMP,
                              sizeof(*limitTime), 0, limitTime, sizeof(*limitTime), &ind[5]);
        if (!RcOk(rc)) break;
        rc = SQLExecute(tx->stmt);
        if (!RcOk(rc)) { LogDiagV(SQL_HANDLE_STMT, tx->stmt, L"SQLExecute()", 0xba); break; }
        tx->colsBound = true;
    } while (false);
    ReleaseTransaction(tx);
    return ret;
}

int CacheDB_TakeRankingRewardForGuild(long long guildId, short type, short schedule,
                                      short ranking, int rewardDataId,
                                      const RewardItem* items, int itemCount,
                                      long long* rewardId) {
    DbTransaction* tx = GetTransaction(1);
    if (!tx) return -1;
    int ret = -1;
    *rewardId = 0;
    SQLLEN ind[33] = {0};
    do {
        SQLRETURN rc = SQLPrepareA(tx->stmt,
            (SQLCHAR*)"{?=CALL dbo.usp_TakeSeasonContentsGuildRankingReward(?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)}", SQL_NTS);
        if (!RcOk(rc)) break;
        tx->prepared = true;
        rc = SQLBindParameter(tx->stmt, 1, SQL_PARAM_OUTPUT, SQL_C_SLONG, SQL_INTEGER,
                              sizeof(ret), 0, &ret, sizeof(ret), &ind[0]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 2, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT,
                              sizeof(guildId), 0, &guildId, sizeof(guildId), &ind[1]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 3, SQL_PARAM_INPUT, SQL_C_SSHORT, SQL_SMALLINT,
                              sizeof(type), 0, &type, sizeof(type), &ind[2]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 4, SQL_PARAM_INPUT, SQL_C_SSHORT, SQL_SMALLINT,
                              sizeof(schedule), 0, &schedule, sizeof(schedule), &ind[3]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 5, SQL_PARAM_INPUT, SQL_C_SSHORT, SQL_SMALLINT,
                              sizeof(ranking), 0, &ranking, sizeof(ranking), &ind[4]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 6, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER,
                              sizeof(rewardDataId), 0, &rewardDataId, sizeof(rewardDataId), &ind[5]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 7, SQL_PARAM_OUTPUT, SQL_C_SBIGINT, SQL_BIGINT,
                              sizeof(*rewardId), 0, rewardId, sizeof(*rewardId), &ind[6]);
        if (!RcOk(rc)) break;
        static int s_dataId[6];
        static short s_level[6];
        static int s_amount[6];
        static long long s_limit[6];
        for (int i = 0; i < 6; ++i) {
            s_dataId[i] = (i < itemCount) ? items[i].itemDataId : 0;
            s_level[i] = (i < itemCount) ? items[i].itemLevel : 0;
            s_amount[i] = (i < itemCount) ? items[i].itemAmount : 0;
            s_limit[i] = (i < itemCount) ? items[i].itemAmountLimit : 0;
        }
        int slot = 8;
        for (int i = 0; i < 6; ++i) {
            SQLSMALLINT casts[4] = {SQL_C_SLONG, SQL_C_SSHORT, SQL_C_SLONG, SQL_C_SBIGINT};
            SQLSMALLINT sqlTypes[4] = {SQL_INTEGER, SQL_SMALLINT, SQL_INTEGER, SQL_BIGINT};
            void* vals[4] = {&s_dataId[i], &s_level[i], &s_amount[i], &s_limit[i]};
            SQLULEN sizes[4] = {sizeof(int), sizeof(short), sizeof(int), sizeof(long long)};
            for (int k = 0; k < 4; ++k) {
                if (i >= itemCount) ind[slot - 1] = SQL_NULL_DATA;
                rc = SQLBindParameter(tx->stmt, (SQLUSMALLINT)slot, SQL_PARAM_INPUT,
                                      casts[k], sqlTypes[k], sizes[k], 0,
                                      vals[k], sizes[k], &ind[slot - 1]);
                if (!RcOk(rc)) break;
                ++slot;
            }
            if (!RcOk(rc)) break;
        }
        if (!RcOk(rc)) break;
        int transactionType = 1;
        rc = SQLBindParameter(tx->stmt, (SQLUSMALLINT)slot, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER,
                              sizeof(transactionType), 0, &transactionType,
                              sizeof(transactionType), &ind[slot - 1]);
        if (!RcOk(rc)) break;
        rc = SQLExecute(tx->stmt);
        if (!RcOk(rc)) { LogDiagV(SQL_HANDLE_STMT, tx->stmt, L"SQLExecute()", 0xba); break; }
        tx->colsBound = true;
    } while (false);
    ReleaseTransaction(tx);
    return ret;
}

int CacheDB_UpdateGuildLevel(long long pcId, int transactionType, long long guildId,
                             unsigned char variation, int itemDataId, short itemLevel,
                             int itemAmount) {
    DbTransaction* tx = GetTransaction(1);
    if (!tx) return -1;
    int ret = -1;
    SQLLEN retInd = 0;
    do {
        SQLRETURN rc = SQLPrepareA(tx->stmt,
            (SQLCHAR*)"{?=CALL dbo.usp_UpdateGuildLevel(?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?,?)}",
            SQL_NTS);
        if (!RcOk(rc)) break;
        tx->prepared = true;
        rc = SQLBindParameter(tx->stmt, 1, SQL_PARAM_OUTPUT, SQL_C_SLONG, SQL_INTEGER,
                              sizeof(ret), 0, &ret, sizeof(ret), &retInd);
        if (!RcOk(rc)) break;
        SQLLEN ind[36] = {0};
        long long p0 = pcId;
        int ttype = transactionType;
        long long gid = guildId;
        unsigned char var = variation;
        rc = SQLBindParameter(tx->stmt, 2, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT,
                              sizeof(p0), 0, &p0, sizeof(p0), &ind[1]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 3, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER,
                              sizeof(ttype), 0, &ttype, sizeof(ttype), &ind[2]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 4, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT,
                              sizeof(gid), 0, &gid, sizeof(gid), &ind[3]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 5, SQL_PARAM_INPUT, SQL_C_UTINYINT, SQL_TINYINT,
                              sizeof(var), 0, &var, sizeof(var), &ind[4]);
        if (!RcOk(rc)) break;
        int id = itemDataId; short lvl = itemLevel; int amt = itemAmount;
        rc = SQLBindParameter(tx->stmt, 6, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER,
                              sizeof(id), 0, &id, sizeof(id), &ind[5]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 7, SQL_PARAM_INPUT, SQL_C_SSHORT, SQL_SMALLINT,
                              sizeof(lvl), 0, &lvl, sizeof(lvl), &ind[6]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 8, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER,
                              sizeof(amt), 0, &amt, sizeof(amt), &ind[7]);
        if (!RcOk(rc)) break;
        for (int pos = 9; pos <= 35; ++pos) {
            ind[pos - 1] = SQL_NULL_DATA;
            rc = SQLBindParameter(tx->stmt, (SQLUSMALLINT)pos, SQL_PARAM_INPUT,
                                  SQL_C_SLONG, SQL_INTEGER, 0, 0,
                                  NULL, 0, &ind[pos - 1]);
            if (!RcOk(rc)) break;
        }
        if (!RcOk(rc)) break;
        rc = SQLExecute(tx->stmt);
        if (!RcOk(rc)) { LogDiagV(SQL_HANDLE_STMT, tx->stmt, L"UpdateGuildLevel SQLExecute()", 0x1); break; }
    } while (false);
    ReleaseTransaction(tx);
    return ret;
}

int CacheDB_LeaveGuild(long long guildId, long long pcId, unsigned char limit,
                       unsigned char resetTime, long long withdrawalReason,
                       long long* flagBearer, int* banishCount,
                       DbTimestamp* lastUpdate) {
    if (flagBearer) *flagBearer = 0;
    if (banishCount) *banishCount = 0;
    DbTransaction* tx = GetTransaction(1);
    if (!tx) return -1;
    int ret = -1;
    SQLLEN ind[8] = {0};
    do {
        SQLRETURN rc = SQLPrepareA(tx->stmt,
            (SQLCHAR*)"{?=CALL dbo.usp_LeaveGuild(?,?,?,?,?,?,?)}", SQL_NTS);
        if (!RcOk(rc)) break;
        tx->prepared = true;
        rc = SQLBindParameter(tx->stmt, 1, SQL_PARAM_OUTPUT, SQL_C_SLONG, SQL_INTEGER,
                              sizeof(ret), 0, &ret, sizeof(ret), &ind[0]);
        if (!RcOk(rc)) break;
        SQLBindParameter(tx->stmt, 2, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT,
                         sizeof(guildId), 0, &guildId, sizeof(guildId), &ind[1]);
        SQLBindParameter(tx->stmt, 3, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT,
                         sizeof(pcId), 0, &pcId, sizeof(pcId), &ind[2]);
        SQLBindParameter(tx->stmt, 4, SQL_PARAM_INPUT, SQL_C_UTINYINT, SQL_TINYINT,
                         sizeof(limit), 0, &limit, sizeof(limit), &ind[3]);
        SQLBindParameter(tx->stmt, 5, SQL_PARAM_INPUT, SQL_C_UTINYINT, SQL_TINYINT,
                         sizeof(resetTime), 0, &resetTime, sizeof(resetTime), &ind[4]);
        (void)withdrawalReason;
        long long flag = 0; int count = 0;
        SQL_TIMESTAMP_STRUCT stamp; memset(&stamp, 0, sizeof(stamp));
        SQLBindParameter(tx->stmt, 6, SQL_PARAM_OUTPUT, SQL_C_SBIGINT, SQL_BIGINT,
                         sizeof(flag), 0, &flag, sizeof(flag), &ind[5]);
        SQLBindParameter(tx->stmt, 7, SQL_PARAM_OUTPUT, SQL_C_UTINYINT, SQL_TINYINT,
                         sizeof(count), 0, &count, sizeof(count), &ind[6]);
        SQLBindParameter(tx->stmt, 8, SQL_PARAM_OUTPUT, SQL_C_TIMESTAMP, SQL_TIMESTAMP,
                         sizeof(stamp), 0, &stamp, sizeof(stamp), &ind[7]);
        rc = SQLExecute(tx->stmt);
        if (!RcOk(rc)) {
            // SQL Server may still expose OUTPUT parameters after a proc error.
            while (SQLMoreResults(tx->stmt) == SQL_SUCCESS) { }
        }
        if (flagBearer) *flagBearer = flag;
        if (banishCount) *banishCount = count;
        if (lastUpdate) memcpy(lastUpdate, &stamp, sizeof(*lastUpdate));
    } while (false);
    ReleaseTransaction(tx);
    return ret;
}

int CacheDB_GetGuildBanishCount(long long guildId) {
    DbTransaction* tx = GetTransaction(1);
    if (!tx) return 0;
    int count = 0;
    SQLLEN ind = 0;
    do {
        SQLRETURN rc = SQLPrepareA(tx->stmt,
            (SQLCHAR*)"SELECT BanishMemberCount FROM dbo.Guild WHERE GuildID=?", SQL_NTS);
        if (!RcOk(rc)) break;
        SQLBindParameter(tx->stmt, 1, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT,
                         sizeof(guildId), 0, &guildId, sizeof(guildId), &ind);
        rc = SQLExecute(tx->stmt);
        if (!RcOk(rc)) break;
        SQLLEN outInd = 0;
        SQLBindCol(tx->stmt, 1, SQL_C_SLONG, &count, sizeof(count), &outInd);
        if (SQLFetch(tx->stmt) != SQL_SUCCESS) count = 0;
        tx->colsBound = true;
    } while (false);
    ReleaseTransaction(tx);
    return count;
}

static long long TimestampToEpoch(const SQL_TIMESTAMP_STRUCT& t);

int CacheDB_LoadGuildRankingLogs(short searchCount, long long searchKey,
                                 std::vector<GuildRankingLogRow>& out) {
    out.clear();
    DbTransaction* tx = GetTransaction(1);
    if (!tx) return -1;
    int ret = -1;
    SQLLEN ind[2] = {0};
    do {
        SQLRETURN rc = SQLPrepareA(tx->stmt,
            (SQLCHAR*)"{?=CALL dbo.usp_LoadSeasonContentsGuildRankingLog(?,?)}", SQL_NTS);
        if (!RcOk(rc)) break;
        tx->prepared = true;
        int retValue = 0;
        rc = SQLBindParameter(tx->stmt, 1, SQL_PARAM_OUTPUT, SQL_C_SSHORT, SQL_SMALLINT,
                              sizeof(retValue), 0, &retValue, sizeof(retValue), &ind[0]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 2, SQL_PARAM_INPUT, SQL_C_SSHORT, SQL_SMALLINT,
                              sizeof(searchCount), 0, &searchCount, sizeof(searchCount), &ind[0]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 3, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT,
                              sizeof(searchKey), 0, &searchKey, sizeof(searchKey), &ind[1]);
        if (!RcOk(rc)) break;
        rc = SQLExecute(tx->stmt);
        if (!RcOk(rc)) break;

        long long logId = 0, guildId = 0;
        short type = 0, schedule = 0;
        SQLWCHAR gname[128], summary[256];
        int def = 0, primary = 0, secondary = 0;
        SQL_TIMESTAMP_STRUCT regT;
        memset(&regT, 0, sizeof(regT));
        SQLLEN b[10] = {0};
        SQLBindCol(tx->stmt, 1, SQL_C_SBIGINT, &logId, sizeof(logId), &b[0]);
        SQLBindCol(tx->stmt, 2, SQL_C_SSHORT, &type, sizeof(type), &b[1]);
        SQLBindCol(tx->stmt, 3, SQL_C_SSHORT, &schedule, sizeof(schedule), &b[2]);
        SQLBindCol(tx->stmt, 4, SQL_C_SBIGINT, &guildId, sizeof(guildId), &b[3]);
        SQLBindCol(tx->stmt, 5, SQL_C_WCHAR, gname, sizeof(gname), &b[4]);
        SQLBindCol(tx->stmt, 6, SQL_C_SLONG, &def, sizeof(def), &b[5]);
        SQLBindCol(tx->stmt, 7, SQL_C_SLONG, &primary, sizeof(primary), &b[6]);
        SQLBindCol(tx->stmt, 8, SQL_C_SLONG, &secondary, sizeof(secondary), &b[7]);
        SQLBindCol(tx->stmt, 9, SQL_C_WCHAR, summary, sizeof(summary), &b[8]);
        SQLBindCol(tx->stmt, 10, SQL_C_TIMESTAMP, &regT, sizeof(regT), &b[9]);
        while (SQLFetch(tx->stmt) == SQL_SUCCESS) {
            GuildRankingLogRow r;
            memset(&r, 0, sizeof(r));
            r.logId = logId; r.guildId = guildId;
            r.seasonType = (unsigned char)type; r.schedule = schedule;
            size_t n = 0;
            while (n < 127 && gname[n]) { r.guildName[n] = (wchar_t)gname[n]; ++n; }
            r.guildName[n] = 0;
            n = 0;
            while (n < 255 && summary[n]) { r.summary[n] = (wchar_t)summary[n]; ++n; }
            r.summary[n] = 0;
            r.defaultScore = def; r.primaryScore = primary; r.secondaryScore = secondary;
            r.registrationEpoch = (b[9] == SQL_NULL_DATA) ? 0 : TimestampToEpoch(regT);
            out.push_back(r);
        }
        tx->colsBound = true;
        ret = 0;
    } while (false);
    ReleaseTransaction(tx);
    return ret;
}

static long long TimestampToEpoch(const SQL_TIMESTAMP_STRUCT& t);

int CacheDB_LoadGuildCraftContents(long long guildId, std::vector<GuildCraftRow>& out) {
    out.clear();
    DbTransaction* tx = GetTransaction(1);
    if (!tx) return -1;
    int ret = -1;
    SQLLEN ind[10] = {0};
    do {
        SQLRETURN rc = SQLPrepareA(tx->stmt,
            (SQLCHAR*)"SELECT CraftID,CraftState,CraftScale,ContractType,RecipeID,"
                      "DesignatedRecipient,RecipientPCID,CraftStartTime,CraftEndTime,"
                      "RegistrationTime FROM dbo.GuildCraft "
                      "WHERE GuildID=? AND CraftState IN (2,3,4) ORDER BY CraftID", SQL_NTS);
        if (!RcOk(rc)) break;
        SQLBindParameter(tx->stmt, 1, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT,
                         sizeof(guildId), 0, &guildId, sizeof(guildId), &ind[0]);
        rc = SQLExecute(tx->stmt);
        if (!RcOk(rc)) break;
        long long craftId = 0;
        short state = 0, scale = 0, ctype = 0, recipe = 0, designated = 0, recipient = 0;
        SQL_TIMESTAMP_STRUCT startT, endT, regT;
        memset(&startT, 0, sizeof(startT));
        memset(&endT, 0, sizeof(endT));
        memset(&regT, 0, sizeof(regT));
        SQLLEN b[10] = {0};
        SQLBindCol(tx->stmt, 1, SQL_C_SBIGINT, &craftId, sizeof(craftId), &b[0]);
        SQLBindCol(tx->stmt, 2, SQL_C_SSHORT, &state, sizeof(state), &b[1]);
        SQLBindCol(tx->stmt, 3, SQL_C_SSHORT, &scale, sizeof(scale), &b[2]);
        SQLBindCol(tx->stmt, 4, SQL_C_SSHORT, &ctype, sizeof(ctype), &b[3]);
        SQLBindCol(tx->stmt, 5, SQL_C_SSHORT, &recipe, sizeof(recipe), &b[4]);
        SQLBindCol(tx->stmt, 6, SQL_C_SSHORT, &designated, sizeof(designated), &b[5]);
        SQLBindCol(tx->stmt, 7, SQL_C_SSHORT, &recipient, sizeof(recipient), &b[6]);
        SQLBindCol(tx->stmt, 8, SQL_C_TIMESTAMP, &startT, sizeof(startT), &b[7]);
        SQLBindCol(tx->stmt, 9, SQL_C_TIMESTAMP, &endT, sizeof(endT), &b[8]);
        SQLBindCol(tx->stmt, 10, SQL_C_TIMESTAMP, &regT, sizeof(regT), &b[9]);
        while (SQLFetch(tx->stmt) == SQL_SUCCESS) {
            GuildCraftRow r;
            memset(&r, 0, sizeof(r));
            r.craftId = craftId;
            r.state = (unsigned char)state; r.scale = (unsigned char)scale;
            r.contractType = (unsigned char)ctype;
            r.recipeId = (short)recipe;
            r.designated = (unsigned char)designated;
            r.recipientPcid = (b[6] == SQL_NULL_DATA) ? 0 : (short)recipient;
            r.registrationEpoch = (b[9] == SQL_NULL_DATA) ? 0 : TimestampToEpoch(regT);
            r.startEpoch = (b[7] == SQL_NULL_DATA) ? 0 : TimestampToEpoch(startT);
            r.endEpoch = (b[8] == SQL_NULL_DATA) ? 0 : TimestampToEpoch(endT);
            r.productDataId = 0; r.productLevel = 0;
            r.productAmount = 0; r.productRemaining = 0;
            out.push_back(r);
        }
        tx->colsBound = true;
        ret = 0;
    } while (false);
    ReleaseTransaction(tx);
    if (ret != 0) return ret;

    for (size_t i = 0; i < out.size(); ++i) {
        DbTransaction* atx = GetTransaction(1);
        if (atx) {
            SQLLEN aind = 0;
            do {
                SQLRETURN rc = SQLPrepareA(atx->stmt,
                    (SQLCHAR*)"SELECT CraftUnionType,PCID,CharacterName FROM dbo.GuildCraftAssentient "
                              "WHERE CraftID=? ORDER BY CraftUnionType", SQL_NTS);
                if (!RcOk(rc)) break;
                SQLBindParameter(atx->stmt, 1, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT,
                                 sizeof(out[i].craftId), 0, &out[i].craftId,
                                 sizeof(out[i].craftId), &aind);
                rc = SQLExecute(atx->stmt);
                if (!RcOk(rc)) break;
                short ut = 0; long long pcid = 0; SQLWCHAR wname[64];
                SQLLEN a1 = 0, a2 = 0, nind = 0;
                SQLBindCol(atx->stmt, 1, SQL_C_SSHORT, &ut, sizeof(ut), &a1);
                SQLBindCol(atx->stmt, 2, SQL_C_SBIGINT, &pcid, sizeof(pcid), &a2);
                SQLBindCol(atx->stmt, 3, SQL_C_WCHAR, wname, sizeof(wname), &nind);
                while (SQLFetch(atx->stmt) == SQL_SUCCESS) {
                    CraftAssentRow a; memset(&a, 0, sizeof(a));
                    a.unionType = (unsigned char)ut; a.pcid = pcid;
                    size_t n = 0;
                    while (n < 63 && wname[n]) { a.name[n] = (wchar_t)wname[n]; ++n; }
                    a.name[n] = 0;
                    out[i].assents.push_back(a);
                }
                atx->colsBound = true;
            } while (false);
            ReleaseTransaction(atx);
        }
        DbTransaction* ptx = GetTransaction(1);
        if (ptx) {
            SQLLEN pind = 0;
            do {
                SQLRETURN rc = SQLPrepareA(ptx->stmt,
                    (SQLCHAR*)"SELECT ItemDataID,ItemLevel,ItemAmount,RemainingAmount "
                              "FROM dbo.GuildCraftProduct WHERE CraftID=?", SQL_NTS);
                if (!RcOk(rc)) break;
                SQLBindParameter(ptx->stmt, 1, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT,
                                 sizeof(out[i].craftId), 0, &out[i].craftId,
                                 sizeof(out[i].craftId), &pind);
                rc = SQLExecute(ptx->stmt);
                if (!RcOk(rc)) break;
                int id = 0, level = 0, amount = 0, remaining = 0;
                SQLLEN p1=0,p2=0,p3=0,p4=0;
                SQLBindCol(ptx->stmt, 1, SQL_C_SLONG, &id, sizeof(id), &p1);
                SQLBindCol(ptx->stmt, 2, SQL_C_SLONG, &level, sizeof(level), &p2);
                SQLBindCol(ptx->stmt, 3, SQL_C_SLONG, &amount, sizeof(amount), &p3);
                SQLBindCol(ptx->stmt, 4, SQL_C_SLONG, &remaining, sizeof(remaining), &p4);
                if (SQLFetch(ptx->stmt) == SQL_SUCCESS) {
                    out[i].productDataId = id; out[i].productLevel = level;
                    out[i].productAmount = amount; out[i].productRemaining = remaining;
                }
                ptx->colsBound = true;
            } while (false);
            ReleaseTransaction(ptx);
        }
        DbTransaction* mtx = GetTransaction(1);
        if (mtx) {
            SQLLEN mind = 0;
            do {
                SQLRETURN rc = SQLPrepareA(mtx->stmt,
                    (SQLCHAR*)"SELECT ItemDataID,ItemLevel,ItemAmount FROM dbo.GuildCraftNormalMaterial "
                              "WHERE CraftID=? ORDER BY ItemDataID", SQL_NTS);
                if (!RcOk(rc)) break;
                SQLBindParameter(mtx->stmt, 1, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT,
                                 sizeof(out[i].craftId), 0, &out[i].craftId,
                                 sizeof(out[i].craftId), &mind);
                rc = SQLExecute(mtx->stmt);
                if (!RcOk(rc)) break;
                int dataId = 0, amount = 0; short level = 0; SQLLEN m1=0,m2=0,m3=0;
                SQLBindCol(mtx->stmt, 1, SQL_C_SLONG, &dataId, sizeof(dataId), &m1);
                SQLBindCol(mtx->stmt, 2, SQL_C_SSHORT, &level, sizeof(level), &m2);
                SQLBindCol(mtx->stmt, 3, SQL_C_SLONG, &amount, sizeof(amount), &m3);
                while (SQLFetch(mtx->stmt) == SQL_SUCCESS) {
                    CraftMaterialRow m;
                    m.itemDataId = dataId; m.itemLevel = level; m.itemAmount = amount;
                    out[i].materials.push_back(m);
                }
                mtx->colsBound = true;
            } while (false);
            ReleaseTransaction(mtx);
        }
    }
    return ret;
}

static long long TimestampToEpoch(const SQL_TIMESTAMP_STRUCT& t) {
    if (t.year == 0 || t.month == 0 || t.day == 0) return 0;
    struct tm tt; memset(&tt, 0, sizeof(tt));
    tt.tm_year = (int)t.year - 1900;
    tt.tm_mon = (int)t.month - 1;
    tt.tm_mday = (int)t.day;
    tt.tm_hour = (int)t.hour;
    tt.tm_min = (int)t.minute;
    tt.tm_sec = (int)t.second;
    return (long long)_mkgmtime(&tt) - 3600;
}

int CacheDB_LoadGuildList(int searchCount, long long searchKey,
                          std::vector<GuildListRow>& out) {
    out.clear();
    DbTransaction* tx = GetTransaction(1);
    if (!tx) return -1;
    int ret = -1;
    SQLLEN ind[2] = {0};
    do {
        SQLRETURN rc = SQLPrepareA(tx->stmt,
            (SQLCHAR*)"SELECT TOP (?) g.GuildID,g.GuildType,g.Faction,g.GuildName,"
                      "g.GuildLeaderPCID,g.GuildLevel,g.UniformID,g.EmblemType,g.EmblemID,"
                      "g.NotificationMessage,g.StaffCaptainGradeAuthority,"
                      "g.ElderGradeAuthority,g.GeneralGradeAuthority,g.LowerGradeAuthority,"
                      "g.UniformUpdateLimitTime,c.IncreasedRegistrationQuota,"
                      "g.PartyBattleFlagBearerPCID,g.PartyBattleFlagBearerChangeLimitTime,"
                      "g.BanishMemberCount,g.BanishMemberCountLastUpdateTime "
                      "FROM dbo.Guild g INNER JOIN dbo.GuildUniformCount c ON g.GuildID=c.GuildID "
                      "WHERE g.GuildID > ? ORDER BY g.GuildID ASC", SQL_NTS);
        if (!RcOk(rc)) break;
        SQLBindParameter(tx->stmt, 1, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER,
                         sizeof(searchCount), 0, &searchCount, sizeof(searchCount), &ind[0]);
        SQLBindParameter(tx->stmt, 2, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT,
                         sizeof(searchKey), 0, &searchKey, sizeof(searchKey), &ind[1]);
        rc = SQLExecute(tx->stmt);
        if (!RcOk(rc)) { LogDiagV(SQL_HANDLE_STMT, tx->stmt, L"SQLExecute()", 0xc0); break; }

        long long gid = 0, leader = 0, uniform = 0, emblemId = 0, flag = 0;
        short gtype = 0, faction = 0, level = 0, emblem = 0, banish = 0;
        wchar_t name[64] = {0}, note[256] = {0};
        int staff = 0, elder = 0, general = 0, lower = 0, quota = 0;
        SQL_TIMESTAMP_STRUCT uniformTime, flagTime, banishTime;
        memset(&uniformTime, 0, sizeof(uniformTime));
        memset(&flagTime, 0, sizeof(flagTime));
        memset(&banishTime, 0, sizeof(banishTime));
        SQLLEN a1=0,a2=0,a3=0,a4=0,a5=0,a6=0,a7=0,a8=0,a9=0,a10=0,
               a11=0,a12=0,a13=0,a14=0,a15=0,a16=0,a17=0,a18=0,a19=0,a20=0;
        SQLBindCol(tx->stmt, 1, SQL_C_SBIGINT, &gid, sizeof(gid), &a1);
        SQLBindCol(tx->stmt, 2, SQL_C_SSHORT, &gtype, sizeof(gtype), &a2);
        SQLBindCol(tx->stmt, 3, SQL_C_SSHORT, &faction, sizeof(faction), &a3);
        SQLBindCol(tx->stmt, 4, SQL_C_WCHAR, name, sizeof(name), &a4);
        SQLBindCol(tx->stmt, 5, SQL_C_SBIGINT, &leader, sizeof(leader), &a5);
        SQLBindCol(tx->stmt, 6, SQL_C_SSHORT, &level, sizeof(level), &a6);
        SQLBindCol(tx->stmt, 7, SQL_C_SBIGINT, &uniform, sizeof(uniform), &a7);
        SQLBindCol(tx->stmt, 8, SQL_C_SSHORT, &emblem, sizeof(emblem), &a8);
        SQLBindCol(tx->stmt, 9, SQL_C_SBIGINT, &emblemId, sizeof(emblemId), &a9);
        SQLBindCol(tx->stmt, 10, SQL_C_WCHAR, note, sizeof(note), &a10);
        SQLBindCol(tx->stmt, 11, SQL_C_SLONG, &staff, sizeof(staff), &a11);
        SQLBindCol(tx->stmt, 12, SQL_C_SLONG, &elder, sizeof(elder), &a12);
        SQLBindCol(tx->stmt, 13, SQL_C_SLONG, &general, sizeof(general), &a13);
        SQLBindCol(tx->stmt, 14, SQL_C_SLONG, &lower, sizeof(lower), &a14);
        SQLBindCol(tx->stmt, 15, SQL_C_TIMESTAMP, &uniformTime, sizeof(uniformTime), &a15);
        SQLBindCol(tx->stmt, 16, SQL_C_SLONG, &quota, sizeof(quota), &a16);
        SQLBindCol(tx->stmt, 17, SQL_C_SBIGINT, &flag, sizeof(flag), &a17);
        SQLBindCol(tx->stmt, 18, SQL_C_TIMESTAMP, &flagTime, sizeof(flagTime), &a18);
        SQLBindCol(tx->stmt, 19, SQL_C_SSHORT, &banish, sizeof(banish), &a19);
        SQLBindCol(tx->stmt, 20, SQL_C_TIMESTAMP, &banishTime, sizeof(banishTime), &a20);
        while (SQLFetch(tx->stmt) == SQL_SUCCESS) {
            GuildListRow r;
            memset(&r, 0, sizeof(r));
            r.guildId = gid; r.leaderPcid = leader; r.flagBearerPcid = flag;
            r.uniformId = (a7 == SQL_NULL_DATA) ? 0 : uniform;
            r.emblemId = (a9 == SQL_NULL_DATA) ? 0 : emblemId;
            r.guildType = (unsigned char)gtype; r.faction = (unsigned char)faction;
            r.level = (unsigned char)level;
            r.emblemType = (a8 == SQL_NULL_DATA) ? 0 : (unsigned char)emblem;
            r.banishCount = (unsigned char)banish;
            wcsncpy_s(r.name, 64, name, _TRUNCATE);
            wcsncpy_s(r.notification, 256, note, _TRUNCATE);
            r.staff = staff; r.elder = elder; r.general = general; r.lower = lower;
            r.increasedQuota = quota;
            r.uniformUpdateEpoch = (a15 == SQL_NULL_DATA) ? 0 : TimestampToEpoch(uniformTime);
            r.flagBearerChangeEpoch = (a18 == SQL_NULL_DATA) ? 0 : TimestampToEpoch(flagTime);
            r.banishLastEpoch = (a20 == SQL_NULL_DATA) ? 0 : TimestampToEpoch(banishTime);
            out.push_back(r);
        }
        tx->colsBound = true;
        ret = 0;
    } while (false);
    ReleaseTransaction(tx);

    if (ret == 0) {
        for (size_t i = 0; i < out.size(); ++i) {
            DbTransaction* btx = GetTransaction(1);
            if (!btx) continue;
            SQLLEN bind = 0;
            do {
                SQLRETURN rc = SQLPrepareA(btx->stmt,
                    (SQLCHAR*)"SELECT ItemDataID,ItemLevel,ItemAmount FROM dbo.GuildBank "
                              "WHERE GuildID=? ORDER BY ItemDataID", SQL_NTS);
                if (!RcOk(rc)) break;
                SQLBindParameter(btx->stmt, 1, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT,
                                 sizeof(out[i].guildId), 0, &out[i].guildId,
                                 sizeof(out[i].guildId), &bind);
                rc = SQLExecute(btx->stmt);
                if (!RcOk(rc)) break;
                int dataId = 0; short itemLevel = 0; long long amount = 0;
                SQLLEN b1=0,b2=0,b3=0;
                SQLBindCol(btx->stmt, 1, SQL_C_SLONG, &dataId, sizeof(dataId), &b1);
                SQLBindCol(btx->stmt, 2, SQL_C_SSHORT, &itemLevel, sizeof(itemLevel), &b2);
                SQLBindCol(btx->stmt, 3, SQL_C_SBIGINT, &amount, sizeof(amount), &b3);
                while (SQLFetch(btx->stmt) == SQL_SUCCESS) {
                    GuildListBankItem item;
                    item.itemDataId = dataId; item.itemLevel = itemLevel; item.itemAmount = amount;
                    out[i].bank.push_back(item);
                }
                btx->colsBound = true;
            } while (false);
            ReleaseTransaction(btx);
        }
    }
    return ret;
}

int CacheDB_LoadGuildRankingRewards(short type, short schedule, short ranking,
                                    long long startGuild, std::vector<RankingRewardRow>& out) {
    out.clear();
    DbTransaction* tx = GetTransaction(1);
    if (!tx) return -1;
    int ret = -1;
    SQLLEN ind[5] = {0};
    do {
        SQLRETURN rc = SQLPrepareA(tx->stmt,
            (SQLCHAR*)"SELECT TOP 1000 GuildID,RewardDataID FROM dbo.SeasonContentsGuildRankingReward "
                      "WHERE SeasonContentsType=? AND SeasonContentsScheduleNumber=? "
                      "AND RankingResultScheduleNumber=? AND GuildID>=? ORDER BY GuildID", SQL_NTS);
        if (!RcOk(rc)) break;
        SQLBindParameter(tx->stmt, 1, SQL_PARAM_INPUT, SQL_C_SSHORT, SQL_SMALLINT, sizeof(type), 0, &type, sizeof(type), &ind[0]);
        SQLBindParameter(tx->stmt, 2, SQL_PARAM_INPUT, SQL_C_SSHORT, SQL_SMALLINT, sizeof(schedule), 0, &schedule, sizeof(schedule), &ind[1]);
        SQLBindParameter(tx->stmt, 3, SQL_PARAM_INPUT, SQL_C_SSHORT, SQL_SMALLINT, sizeof(ranking), 0, &ranking, sizeof(ranking), &ind[2]);
        SQLBindParameter(tx->stmt, 4, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT, sizeof(startGuild), 0, &startGuild, sizeof(startGuild), &ind[3]);
        rc = SQLExecute(tx->stmt);
        if (!RcOk(rc)) break;
        long long gid = 0; int dataId = 0; SQLLEN aInd = 0, bInd = 0;
        SQLBindCol(tx->stmt, 1, SQL_C_SBIGINT, &gid, sizeof(gid), &aInd);
        SQLBindCol(tx->stmt, 2, SQL_C_SLONG, &dataId, sizeof(dataId), &bInd);
        while (SQLFetch(tx->stmt) == SQL_SUCCESS) {
            RankingRewardRow row; row.guildId = gid; row.rewardDataId = dataId;
            out.push_back(row);
        }
        tx->colsBound = true;
        ret = 0;
    } while (false);
    ReleaseTransaction(tx);
    return ret;
}

bool CacheDB_GuildExists(long long guildId) {
    DbTransaction* tx = GetTransaction(1);
    if (!tx) return false;
    bool found = false;
    SQLLEN ind = 0;
    do {
        SQLRETURN rc = SQLPrepareA(tx->stmt,
            (SQLCHAR*)"SELECT GuildID FROM dbo.Guild WHERE GuildID=?", SQL_NTS);
        if (!RcOk(rc)) break;
        SQLBindParameter(tx->stmt, 1, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT,
                         sizeof(guildId), 0, &guildId, sizeof(guildId), &ind);
        rc = SQLExecute(tx->stmt);
        if (!RcOk(rc)) break;
        long long id = 0; SQLLEN outInd = 0;
        SQLBindCol(tx->stmt, 1, SQL_C_SBIGINT, &id, sizeof(id), &outInd);
        found = SQLFetch(tx->stmt) == SQL_SUCCESS;
        tx->colsBound = true;
    } while (false);
    ReleaseTransaction(tx);
    return found;
}

int CacheDB_AssentGuildCraft(long long pcId, long long craftId, const wchar_t* name,
                             short unionType, short countLimit) {
    DbTransaction* tx = GetTransaction(1);
    if (!tx) return -1;
    int ret = -1;
    SQLWCHAR wname[64];
    size_t n = wcslen(name); if (n > 63) n = 63;
    for (size_t i = 0; i < n; ++i) wname[i] = (SQLWCHAR)name[i];
    wname[n] = 0;
    SQLLEN ind[6] = {0,0,0,0,0,0};
    do {
        SQLRETURN rc = SQLPrepareA(tx->stmt,
            (SQLCHAR*)"{?=CALL dbo.usp_AssentGuildCraft(?,?,?,?,?)}", SQL_NTS);
        if (!RcOk(rc)) break;
        tx->prepared = true;
        rc = SQLBindParameter(tx->stmt, 1, SQL_PARAM_OUTPUT, SQL_C_SLONG, SQL_INTEGER,
                              sizeof(ret), 0, &ret, sizeof(ret), &ind[0]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 2, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT,
                              sizeof(pcId), 0, &pcId, sizeof(pcId), &ind[1]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 3, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT,
                              sizeof(craftId), 0, &craftId, sizeof(craftId), &ind[2]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 4, SQL_PARAM_INPUT, SQL_C_WCHAR, SQL_WVARCHAR,
                              0, 0, wname, (SQLLEN)(n * sizeof(SQLWCHAR)), &ind[3]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 5, SQL_PARAM_INPUT, SQL_C_SSHORT, SQL_SMALLINT,
                              sizeof(unionType), 0, &unionType, sizeof(unionType), &ind[4]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 6, SQL_PARAM_INPUT, SQL_C_SSHORT, SQL_SMALLINT,
                              sizeof(countLimit), 0, &countLimit, sizeof(countLimit), &ind[5]);
        if (!RcOk(rc)) break;
        rc = SQLExecute(tx->stmt);
        if (!RcOk(rc)) { LogDiagV(SQL_HANDLE_STMT, tx->stmt, L"SQLExecute()", 0xba); break; }
        tx->colsBound = true;
    } while (false);
    ReleaseTransaction(tx);
    return ret;
}

int CacheDB_DepositGuildBank(long long guildId, unsigned char transactionType,
                             unsigned int itemDataId, short itemLevel,
                             long long amount, long long amountLimit) {
    DbTransaction* tx = GetTransaction(1);
    if (!tx) return -1;
    int ret = -1;
    SQLLEN ind[7] = {0,0,0,0,0,0,0};
    do {
        SQLRETURN rc = SQLPrepareA(tx->stmt,
            (SQLCHAR*)"{?=CALL dbo.usp_DepositInGuildBankByManager(?,?,?,?,?,?)}", SQL_NTS);
        if (!RcOk(rc)) break;
        tx->prepared = true;
        rc = SQLBindParameter(tx->stmt, 1, SQL_PARAM_OUTPUT, SQL_C_SLONG, SQL_INTEGER,
                              sizeof(ret), 0, &ret, sizeof(ret), &ind[0]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 2, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT,
                              sizeof(guildId), 0, &guildId, sizeof(guildId), &ind[1]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 3, SQL_PARAM_INPUT, SQL_C_UTINYINT, SQL_TINYINT,
                              sizeof(transactionType), 0, &transactionType, sizeof(transactionType), &ind[2]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 4, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER,
                              sizeof(itemDataId), 0, &itemDataId, sizeof(itemDataId), &ind[3]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 5, SQL_PARAM_INPUT, SQL_C_SSHORT, SQL_SMALLINT,
                              sizeof(itemLevel), 0, &itemLevel, sizeof(itemLevel), &ind[4]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 6, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT,
                              sizeof(amount), 0, &amount, sizeof(amount), &ind[5]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 7, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT,
                              sizeof(amountLimit), 0, &amountLimit, sizeof(amountLimit), &ind[6]);
        if (!RcOk(rc)) break;
        rc = SQLExecute(tx->stmt);
        if (!RcOk(rc)) { LogDiagV(SQL_HANDLE_STMT, tx->stmt, L"SQLExecute()", 0xba); break; }
        tx->colsBound = true;
    } while (false);
    ReleaseTransaction(tx);
    return ret;
}

int CacheDB_RestorePawn(long long ownerPcId, unsigned char serviceType,
                        long long serviceId, unsigned char reason) {
    DbTransaction* tx = GetTransaction(1);
    if (!tx) return -1;
    int ret = -1;
    SQLLEN ind[5] = {0,0,0,0,0};
    do {
        SQLRETURN rc = SQLPrepareA(tx->stmt,
            (SQLCHAR*)"{?=CALL dbo.usp_RestorePawn(?,?,?,?)}", SQL_NTS);
        if (!RcOk(rc)) break;
        tx->prepared = true;
        rc = SQLBindParameter(tx->stmt, 1, SQL_PARAM_OUTPUT, SQL_C_SLONG, SQL_INTEGER,
                              sizeof(ret), 0, &ret, sizeof(ret), &ind[0]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 2, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT,
                              sizeof(ownerPcId), 0, &ownerPcId, sizeof(ownerPcId), &ind[1]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 3, SQL_PARAM_INPUT, SQL_C_UTINYINT, SQL_TINYINT,
                              sizeof(serviceType), 0, &serviceType, sizeof(serviceType), &ind[2]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 4, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT,
                              sizeof(serviceId), 0, &serviceId, sizeof(serviceId), &ind[3]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 5, SQL_PARAM_INPUT, SQL_C_UTINYINT, SQL_TINYINT,
                              sizeof(reason), 0, &reason, sizeof(reason), &ind[4]);
        if (!RcOk(rc)) break;
        rc = SQLExecute(tx->stmt);
        if (!RcOk(rc)) { LogDiagV(SQL_HANDLE_STMT, tx->stmt, L"SQLExecute()", 0xba); break; }
        tx->colsBound = true;
    } while (false);
    ReleaseTransaction(tx);
    return ret;
}

int CacheDB_CancelPawn(long long pawnId, long long ownerPcId,
                       unsigned char serviceType, long long serviceId) {
    DbTransaction* tx = GetTransaction(1);
    if (!tx) return -1;
    int ret = -1;
    SQLLEN ind[5] = {0,0,0,0,0};
    do {
        SQLRETURN rc = SQLPrepareA(tx->stmt,
            (SQLCHAR*)"{?=CALL dbo.usp_CancelPawn(?,?,?,?)}", SQL_NTS);
        if (!RcOk(rc)) break;
        tx->prepared = true;
        rc = SQLBindParameter(tx->stmt, 1, SQL_PARAM_OUTPUT, SQL_C_SLONG, SQL_INTEGER,
                              sizeof(ret), 0, &ret, sizeof(ret), &ind[0]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 2, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT,
                              sizeof(pawnId), 0, &pawnId, sizeof(pawnId), &ind[1]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 3, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT,
                              sizeof(ownerPcId), 0, &ownerPcId, sizeof(ownerPcId), &ind[2]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 4, SQL_PARAM_INPUT, SQL_C_UTINYINT, SQL_TINYINT,
                              sizeof(serviceType), 0, &serviceType, sizeof(serviceType), &ind[3]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 5, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT,
                              sizeof(serviceId), 0, &serviceId, sizeof(serviceId), &ind[4]);
        if (!RcOk(rc)) break;
        rc = SQLExecute(tx->stmt);
        if (!RcOk(rc)) { LogDiagV(SQL_HANDLE_STMT, tx->stmt, L"SQLExecute()", 0xba); break; }
        tx->colsBound = true;
    } while (false);
    ReleaseTransaction(tx);
    return ret;
}

int CacheDB_PawnMoney(bool add, long long pcId, unsigned char serviceType,
                      long long serviceId, unsigned char reason, long long amount) {
    DbTransaction* tx = GetTransaction(1);
    if (!tx) return -1;
    int ret = -1;
    SQLLEN ind[6] = {0,0,0,0,0,0};
    do {
        SQLRETURN rc = SQLPrepareA(tx->stmt, (SQLCHAR*)(add
            ? "{?=CALL dbo.usp_AddPawnMoney(?,?,?,?,?)}"
            : "{?=CALL dbo.usp_SubtractPawnMoney(?,?,?,?,?)}"), SQL_NTS);
        if (!RcOk(rc)) break;
        tx->prepared = true;
        rc = SQLBindParameter(tx->stmt, 1, SQL_PARAM_OUTPUT, SQL_C_SLONG, SQL_INTEGER,
                              sizeof(ret), 0, &ret, sizeof(ret), &ind[0]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 2, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT,
                              sizeof(pcId), 0, &pcId, sizeof(pcId), &ind[1]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 3, SQL_PARAM_INPUT, SQL_C_UTINYINT, SQL_TINYINT,
                              sizeof(serviceType), 0, &serviceType, sizeof(serviceType), &ind[2]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 4, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT,
                              sizeof(serviceId), 0, &serviceId, sizeof(serviceId), &ind[3]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 5, SQL_PARAM_INPUT, SQL_C_UTINYINT, SQL_TINYINT,
                              sizeof(reason), 0, &reason, sizeof(reason), &ind[4]);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 6, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT,
                              sizeof(amount), 0, &amount, sizeof(amount), &ind[5]);
        if (!RcOk(rc)) break;
        rc = SQLExecute(tx->stmt);
        if (!RcOk(rc)) { LogDiagV(SQL_HANDLE_STMT, tx->stmt, L"SQLExecute()", 0xba); break; }
        tx->colsBound = true;
    } while (false);
    ReleaseTransaction(tx);
    return ret;
}

int CacheDB_CheckPostCapacity(int postKind, int pcId, int maxCount) {
    DbTransaction* tx = GetTransaction(1);
    if (!tx) return -1;
    int ret = -1;
    SQLLEN retInd = 0, kindInd = 0, pcInd = 0, maxInd = 0;
    unsigned char kind = (unsigned char)postKind, mx = (unsigned char)maxCount;
    long long pc = pcId;
    do {
        SQLRETURN rc = SQLPrepareA(tx->stmt,
            (SQLCHAR*)"{?=CALL dbo.usp_CheckPostCapacity(?,?,?)}", SQL_NTS);
        if (!RcOk(rc)) break;
        tx->prepared = true;
        rc = SQLBindParameter(tx->stmt, 1, SQL_PARAM_OUTPUT, SQL_C_SLONG, SQL_INTEGER,
                              sizeof(ret), 0, &ret, sizeof(ret), &retInd);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 2, SQL_PARAM_INPUT, SQL_C_UTINYINT, SQL_TINYINT,
                              sizeof(kind), 0, &kind, sizeof(kind), &kindInd);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 3, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT,
                              sizeof(pc), 0, &pc, sizeof(pc), &pcInd);
        if (!RcOk(rc)) break;
        rc = SQLBindParameter(tx->stmt, 4, SQL_PARAM_INPUT, SQL_C_UTINYINT, SQL_TINYINT,
                              sizeof(mx), 0, &mx, sizeof(mx), &maxInd);
        if (!RcOk(rc)) break;
        rc = SQLExecute(tx->stmt);
        if (!RcOk(rc)) { LogDiagV(SQL_HANDLE_STMT, tx->stmt, L"SQLExecute()", 0xba); break; }
        tx->colsBound = true;
    } while (false);
    ReleaseTransaction(tx);
    return ret;
}

namespace {
int QueryFirstInt(const char* sql, int* out) {
    DbTransaction* tx = GetTransaction(1);
    if (!tx) return -1;
    *out = 0;
    int ret = -1;
    SQLLEN retInd = 0;
    do {
        SQLRETURN rc = SQLPrepareA(tx->stmt, (SQLCHAR*)sql, SQL_NTS);
        if (!RcOk(rc)) break;
        tx->prepared = true;
        rc = SQLBindParameter(tx->stmt, 1, SQL_PARAM_OUTPUT, SQL_C_SLONG, SQL_INTEGER,
                              sizeof(ret), 0, &ret, sizeof(ret), &retInd);
        if (!RcOk(rc)) break;
        rc = SQLExecute(tx->stmt);
        if (!RcOk(rc)) { LogDiagV(SQL_HANDLE_STMT, tx->stmt, L"SQLExecute()", 0xba); break; }
        SQLLEN ind = 0;
        SQLBindCol(tx->stmt, 1, SQL_C_SLONG, out, sizeof(*out), &ind);
        SQLFetch(tx->stmt);
        tx->colsBound = true;
    } while (false);
    ReleaseTransaction(tx);
    return ret;
}
} // anonymous namespace

int CacheDB_LoadWorldCluster() {
    int ret = QueryFirstInt("{?=CALL dbo.usp_LoadWorldCluster}", &g_worldClusterId);
    if (ret != 0) LogLine(0, kAppFile, 0x1dda, L"[cache db], CacheDB::LoadWorldCluster; failed to execute stored procedure, dbRetValue:%d", ret);
    return ret;
}
int CacheDB_LoadWorldList() {
    // The procedure returns one row per world (its wid); worldCount is the number of rows.
    DbTransaction* tx = GetTransaction(1);
    if (!tx) return -1;
    int ret = -1;
    SQLLEN retInd = 0;
    do {
        SQLRETURN rc = SQLPrepareA(tx->stmt, (SQLCHAR*)"{?=CALL dbo.usp_LoadWorldList}", SQL_NTS);
        if (!RcOk(rc)) break;
        tx->prepared = true;
        rc = SQLBindParameter(tx->stmt, 1, SQL_PARAM_OUTPUT, SQL_C_SLONG, SQL_INTEGER,
                              sizeof(ret), 0, &ret, sizeof(ret), &retInd);
        if (!RcOk(rc)) break;
        rc = SQLExecute(tx->stmt);
        if (!RcOk(rc)) { LogDiagV(SQL_HANDLE_STMT, tx->stmt, L"SQLExecute()", 0xba); break; }
        int wid = 0; SQLLEN ind = 0;
        SQLBindCol(tx->stmt, 1, SQL_C_SLONG, &wid, sizeof(wid), &ind);
        g_worldCount = 0;
        while (SQLFetch(tx->stmt) == SQL_SUCCESS) ++g_worldCount;
        tx->colsBound = true;
    } while (false);
    ReleaseTransaction(tx);
    if (ret != 0) LogLine(0, kAppFile, 0x1e13, L"[cache db], CacheDB::LoadWorldList; failed to execute stored procedure, dbRetValue:%d", ret);
    return ret;
}
int CacheDB_RetrieveBuilderRight() {
    int right = 0;
    int ret = QueryFirstInt("{?=CALL dbo.usp_RetrieveBuilderRight(?)}", &right);
    return ret;
}
bool CacheDB_RepairPropertyTransaction() {
    // The original drains the uncompleted-transaction list and repairs each row. With a
    // freshly initialised test DB the list is empty; the procedure call is still made so the
    // ODBC trace matches the original.
    int ret = CacheDB_CallProcInt("{?=CALL dbo.usp_LoadUncompletedPropertyTransactionList(?)}",
                                  1, FirstIntRow, (void*)&g_worldClusterId);
    return ret == 0;
}

// ---------------------------------------------------------------------------------------------
// cmd 25 (LoadCharacter) base-section composer. Field map derived by differential testing
// against the original on 20401 (see analysis/compose_base.py).
// ---------------------------------------------------------------------------------------------
namespace {
inline void PutU16V(std::vector<unsigned char>& o, unsigned short v) {
    o.push_back((unsigned char)(v & 0xFF));
    o.push_back((unsigned char)(v >> 8));
}
inline void PutU32V(std::vector<unsigned char>& o, unsigned int v) {
    for (int i = 0; i < 4; ++i) o.push_back((unsigned char)(v >> (8 * i)));
}
inline void PutU64V(std::vector<unsigned char>& o, unsigned long long v) {
    for (int i = 0; i < 8; ++i) o.push_back((unsigned char)(v >> (8 * i)));
}
long long CellInt(const char* s) {
    if (!s) return 0;
    if (s[0] == '0' && (s[1] == 'x' || s[1] == 'X')) return strtoll(s + 2, NULL, 16);
    // Some ODBC conversions return varbinary as bare hex digits (e.g. "AA2A").
    bool hexish = false;
    for (const char* p = s; *p; ++p)
        if ((*p >= 'a' && *p <= 'f') || (*p >= 'A' && *p <= 'F')) { hexish = true; break; }
    if (hexish) return strtoll(s, NULL, 16);
    return strtoll(s, NULL, 10);
}
struct TailField { unsigned short id; int width; int ordinal; };
static const TailField kCharTail[] = {
    {98,4,102},{99,2,103},{100,2,104},{101,2,105},{102,2,106},
    {103,1,107},{104,4,108},{105,4,109},{106,1,110},{107,8,111},
    {108,8,112},{109,8,113},{110,8,114},{111,8,115},{112,1,116},
    {113,1,117},{116,4,118},{117,2,119},{118,2,120},{119,2,121},
    {120,2,122},{142,4,123},{143,4,124},{144,1,125},{145,1,126},
    {146,1,127},{147,1,128},{148,1,129},{149,1,130},{150,1,131},
    {151,1,132},{152,2,133},{153,2,134},{154,2,135},{155,2,136},
    {156,4,137},{163,4,138},{164,4,139},{165,4,140},{179,8,141},
};
} // namespace

bool CacheDB_ComposeCharacterBase(long long pcId, long long gameTid, long long guildId,
                                  std::vector<unsigned char>& out) {
    out.clear();
    DbTransaction* tx = GetTransaction(1);
    if (!tx) return false;
    char cell[145][128];
    SQLLEN ind[145];
    memset(cell, 0, sizeof(cell));
    memset(ind, 0, sizeof(ind));
    bool haveRow = false;
    do {
        SQLRETURN rc = SQLPrepareA(tx->stmt,
            (SQLCHAR*)"SELECT * FROM dbo.CreatureProperty WHERE pcid=?", SQL_NTS);
        if (!RcOk(rc)) break;
        SQLLEN pidInd = 0;
        SQLBindParameter(tx->stmt, 1, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT,
                         sizeof(pcId), 0, &pcId, sizeof(pcId), &pidInd);
        rc = SQLExecute(tx->stmt);
        if (!RcOk(rc)) break;
        for (int c = 0; c < 145; ++c)
            SQLBindCol(tx->stmt, (SQLUSMALLINT)(c + 1), SQL_C_CHAR,
                       cell[c], sizeof(cell[c]), &ind[c]);
        haveRow = SQLFetch(tx->stmt) == SQL_SUCCESS;
        tx->colsBound = true;
    } while (false);
    ReleaseTransaction(tx);
    if (!haveRow) return false;

    out.reserve(540);
    PutU64V(out, (unsigned long long)gameTid);
    PutU64V(out, (unsigned long long)pcId);
    PutU64V(out, (unsigned long long)guildId);
    PutU16V(out, 516);  // sectionLength
    PutU16V(out, 1);    // recordCount
    PutU16V(out, (unsigned short)CellInt(cell[4])); // worldId (ordinal 5)

    // ids 2..96 -> ordinals 6..100 (race, sex, job, appearance1..92)
    for (int ordinal = 6; ordinal <= 100; ++ordinal) {
        PutU16V(out, (unsigned short)(ordinal - 4));
        out.push_back((unsigned char)(CellInt(cell[ordinal - 1]) & 0xFF));
    }

    // id 97: name as UTF-16LE
    const char* name = cell[100];
    size_t nlen = strlen(name);
    PutU16V(out, 97);
    PutU16V(out, (unsigned short)nlen);
    for (size_t i = 0; i < nlen; ++i) {
        out.push_back((unsigned char)name[i]);
        out.push_back(0);
    }

    // typed tail
    for (size_t i = 0; i < sizeof(kCharTail) / sizeof(kCharTail[0]); ++i) {
        const TailField& f = kCharTail[i];
        PutU16V(out, f.id);
        unsigned long long v = (unsigned long long)CellInt(cell[f.ordinal - 1]);
        if (f.ordinal == 137) { // survey: count 2 then byte-swapped value
            unsigned short survey = (unsigned short)v;
            unsigned short swapped = (unsigned short)(((survey & 0xFF) << 8) | ((survey >> 8) & 0xFF));
            v = ((unsigned long long)swapped << 16) | 2;
        }
        for (int b = 0; b < f.width; ++b) out.push_back((unsigned char)(v >> (8 * b)));
    }
    return true;
}

bool CacheDB_LoadIntPair(long long pcId, const char* table, const char* column,
                         long long& a, long long& b) {
    DbTransaction* tx = GetTransaction(1);
    if (!tx) return false;
    char sql[256];
    sprintf_s(sql, "SELECT %s FROM dbo.%s WHERE pcid=? ORDER BY %s", column, table, column);
    a = b = 0;
    bool ok = false;
    long long v[2] = {0, 0};
    SQLLEN ind = 0;
    do {
        SQLRETURN rc = SQLPrepareA(tx->stmt, (SQLCHAR*)sql, SQL_NTS);
        if (!RcOk(rc)) break;
        SQLLEN pidInd = 0;
        SQLBindParameter(tx->stmt, 1, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT,
                         sizeof(pcId), 0, &pcId, sizeof(pcId), &pidInd);
        rc = SQLExecute(tx->stmt);
        if (!RcOk(rc)) break;
        SQLBindCol(tx->stmt, 1, SQL_C_SBIGINT, &v[0], sizeof(v[0]), &ind);
        if (SQLFetch(tx->stmt) != SQL_SUCCESS) break;
        SQLBindCol(tx->stmt, 1, SQL_C_SBIGINT, &v[1], sizeof(v[1]), &ind);
        if (SQLFetch(tx->stmt) != SQL_SUCCESS) break;
        a = v[0]; b = v[1];
        ok = true;
        tx->colsBound = true;
    } while (false);
    ReleaseTransaction(tx);
    return ok;
}

bool CacheDB_LoadIntByGroup(long long pcId, const char* table, const char* valueCol,
                            int group, long long& out) {
    DbTransaction* tx = GetTransaction(1);
    if (!tx) return false;
    char sql[256];
    sprintf_s(sql, "SELECT %s FROM dbo.%s WHERE pcid=? AND groupid=?", valueCol, table);
    out = 0;
    bool ok = false;
    long long value = 0;
    SQLLEN ind = 0, gind = 0;
    do {
        SQLRETURN rc = SQLPrepareA(tx->stmt, (SQLCHAR*)sql, SQL_NTS);
        if (!RcOk(rc)) break;
        SQLLEN pidInd = 0;
        SQLBindParameter(tx->stmt, 1, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT,
                         sizeof(pcId), 0, &pcId, sizeof(pcId), &pidInd);
        SQLBindParameter(tx->stmt, 2, SQL_PARAM_INPUT, SQL_C_SLONG, SQL_INTEGER,
                         sizeof(group), 0, &group, sizeof(group), &gind);
        rc = SQLExecute(tx->stmt);
        if (!RcOk(rc)) break;
        SQLBindCol(tx->stmt, 1, SQL_C_SBIGINT, &value, sizeof(value), &ind);
        if (SQLFetch(tx->stmt) != SQL_SUCCESS) break;
        out = value;
        ok = true;
        tx->colsBound = true;
    } while (false);
    ReleaseTransaction(tx);
    return ok;
}

int CacheDB_LoadDuelBotGrades(long long pcId, long long* out) {
    if (!out) return 0;
    for (int i = 0; i < 20 * 7; ++i) out[i] = 0;
    DbTransaction* tx = GetTransaction(1);
    if (!tx) return 0;
    static const char sql[] =
        "SELECT OppositionDuelBotGrade1_Achievement,OppositionDuelBotGrade1_Reward,"
        "OppositionDuelBotGrade2_Achievement,OppositionDuelBotGrade2_Reward,"
        "OppositionDuelBotGrade3_Achievement,OppositionDuelBotGrade3_Reward,"
        "OppositionDuelBotGrade4_Achievement,OppositionDuelBotGrade4_Reward,"
        "OppositionDuelBotGrade5_Achievement,OppositionDuelBotGrade5_Reward,"
        "OppositionDuelBotGrade6_Achievement,OppositionDuelBotGrade6_Reward,"
        "OppositionDuelBotGrade7_Achievement,OppositionDuelBotGrade7_Reward,"
        "OppositionDuelBotGrade8_Achievement,OppositionDuelBotGrade8_Reward,"
        "OppositionDuelBotGrade9_Achievement,OppositionDuelBotGrade9_Reward,"
        "OppositionDuelBotGrade10_Achievement,OppositionDuelBotGrade10_Reward "
        "FROM dbo.DuelBotTrainingRoomScore WHERE pcid=?";
    int rows = 0;
    do {
        SQLRETURN rc = SQLPrepareA(tx->stmt, (SQLCHAR*)sql, SQL_NTS);
        if (!RcOk(rc)) break;
        SQLLEN pidInd = 0;
        SQLBindParameter(tx->stmt, 1, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT,
                         sizeof(pcId), 0, &pcId, sizeof(pcId), &pidInd);
        rc = SQLExecute(tx->stmt);
        if (!RcOk(rc)) break;
        SQLLEN ind[20] = {0};
        long long row[20] = {0};
        for (int c = 0; c < 20; ++c)
            SQLBindCol(tx->stmt, c + 1, SQL_C_SBIGINT, &row[c], sizeof(row[c]), &ind[c]);
        while (rows < 7 && SQLFetch(tx->stmt) == SQL_SUCCESS) {
            for (int c = 0; c < 20; ++c) out[c * 7 + rows] = row[c];
            ++rows;
        }
        tx->colsBound = true;
    } while (false);
    ReleaseTransaction(tx);
    return rows;
}

int CacheDB_LoadWStrings(long long pcId, const char* table, const char* column,
                         std::wstring* out, int count) {
    if (!out || count <= 0) return 0;
    DbTransaction* tx = GetTransaction(1);
    if (!tx) return 0;
    char sql[256];
    sprintf_s(sql, "SELECT %s FROM dbo.%s WHERE pcid=?", column, table);
    int rows = 0;
    do {
        SQLRETURN rc = SQLPrepareA(tx->stmt, (SQLCHAR*)sql, SQL_NTS);
        if (!RcOk(rc)) break;
        SQLLEN pidInd = 0;
        SQLBindParameter(tx->stmt, 1, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT,
                         sizeof(pcId), 0, &pcId, sizeof(pcId), &pidInd);
        rc = SQLExecute(tx->stmt);
        if (!RcOk(rc)) break;
        SQLWCHAR buf[1024];
        SQLLEN ind = 0;
        SQLBindCol(tx->stmt, 1, SQL_C_WCHAR, buf, sizeof(buf), &ind);
        while (rows < count && SQLFetch(tx->stmt) == SQL_SUCCESS) {
            out[rows] = (const wchar_t*)buf;
            ++rows;
        }
        tx->colsBound = true;
    } while (false);
    ReleaseTransaction(tx);
    return rows;
}

int CacheDB_LoadIntMany(long long pcId, const char* table, const char* column,
                        long long* out, int count) {
    if (!out || count <= 0) return 0;
    DbTransaction* tx = GetTransaction(1);
    if (!tx) return 0;
    char sql[256];
    sprintf_s(sql, "SELECT %s FROM dbo.%s WHERE pcid=?", column, table);
    int n = 0;
    do {
        SQLRETURN rc = SQLPrepareA(tx->stmt, (SQLCHAR*)sql, SQL_NTS);
        if (!RcOk(rc)) break;
        SQLLEN pidInd = 0;
        SQLBindParameter(tx->stmt, 1, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT,
                         sizeof(pcId), 0, &pcId, sizeof(pcId), &pidInd);
        rc = SQLExecute(tx->stmt);
        if (!RcOk(rc)) break;
        SQLLEN ind = 0;
        for (int i = 0; i < count; ++i) {
            out[i] = 0;
            SQLBindCol(tx->stmt, 1, SQL_C_SBIGINT, &out[i], sizeof(out[i]), &ind);
            if (SQLFetch(tx->stmt) != SQL_SUCCESS) break;
            ++n;
        }
        tx->colsBound = true;
    } while (false);
    ReleaseTransaction(tx);
    return n;
}

bool CacheDB_LoadInt(long long pcId, const char* table, const char* column, long long& out) {
    DbTransaction* tx = GetTransaction(1);
    if (!tx) return false;
    char sql[256];
    sprintf_s(sql, "SELECT %s FROM dbo.%s WHERE pcid=?", column, table);
    out = 0;
    bool ok = false;
    long long value = 0;
    SQLLEN ind = 0;
    do {
        SQLRETURN rc = SQLPrepareA(tx->stmt, (SQLCHAR*)sql, SQL_NTS);
        if (!RcOk(rc)) break;
        SQLLEN pidInd = 0;
        SQLBindParameter(tx->stmt, 1, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT,
                         sizeof(pcId), 0, &pcId, sizeof(pcId), &pidInd);
        rc = SQLExecute(tx->stmt);
        if (!RcOk(rc)) break;
        SQLBindCol(tx->stmt, 1, SQL_C_SBIGINT, &value, sizeof(value), &ind);
        if (SQLFetch(tx->stmt) != SQL_SUCCESS) break;
        out = value;
        ok = true;
        tx->colsBound = true;
    } while (false);
    ReleaseTransaction(tx);
    return ok;
}

bool CacheDB_LoadBlob(long long pcId, const char* table, const char* column,
                      std::vector<unsigned char>& out) {
    out.clear();
    DbTransaction* tx = GetTransaction(1);
    if (!tx) return false;
    char sql[256];
    sprintf_s(sql, "SELECT %s FROM dbo.%s WHERE pcid=?", column, table);
    bool ok = false;
    unsigned char buf[8192];
    SQLLEN ind = 0;
    do {
        SQLRETURN rc = SQLPrepareA(tx->stmt, (SQLCHAR*)sql, SQL_NTS);
        if (!RcOk(rc)) break;
        SQLLEN pidInd = 0;
        SQLBindParameter(tx->stmt, 1, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT,
                         sizeof(pcId), 0, &pcId, sizeof(pcId), &pidInd);
        rc = SQLExecute(tx->stmt);
        if (!RcOk(rc)) break;
        SQLBindCol(tx->stmt, 1, SQL_C_BINARY, buf, sizeof(buf), &ind);
        if (SQLFetch(tx->stmt) != SQL_SUCCESS) break;
        if (ind > 0 && ind <= (SQLLEN)sizeof(buf)) out.assign(buf, buf + ind);
        ok = true;
        tx->colsBound = true;
    } while (false);
    ReleaseTransaction(tx);
    return ok;
}

// Generic fixed-layout child-section composer driven by analysis-generated field maps.
bool CacheDB_ComposeChildSection(long long pcId, const CharFieldMap& map,
                                 std::vector<unsigned char>& out) {
    DbTransaction* tx = GetTransaction(1);
    if (!tx) return false;
    // The table has at most 145 columns; bind as strings and convert on use.
    char cell[160][128];
    SQLLEN ind[160];
    memset(cell, 0, sizeof(cell));
    memset(ind, 0, sizeof(ind));
    char sql[256];
    sprintf_s(sql, "SELECT * FROM dbo.%s WHERE pcid=?", map.table);
    bool ok = false;
    do {
        SQLRETURN rc = SQLPrepareA(tx->stmt, (SQLCHAR*)sql, SQL_NTS);
        if (!RcOk(rc)) break;
        SQLLEN pidInd = 0;
        SQLBindParameter(tx->stmt, 1, SQL_PARAM_INPUT, SQL_C_SBIGINT, SQL_BIGINT,
                         sizeof(pcId), 0, &pcId, sizeof(pcId), &pidInd);
        rc = SQLExecute(tx->stmt);
        if (!RcOk(rc)) break;
        for (int c = 0; c < 160; ++c)
            SQLBindCol(tx->stmt, (SQLUSMALLINT)(c + 1), SQL_C_CHAR,
                       cell[c], sizeof(cell[c]), &ind[c]);
        ok = true;
        tx->colsBound = true;
    } while (false);
    if (!ok) { ReleaseTransaction(tx); return false; }

    std::vector<std::vector<std::string> > rows;
    while (SQLFetch(tx->stmt) == SQL_SUCCESS) {
        std::vector<std::string> r;
        for (int c = 0; c < 160; ++c) {
            if (ind[c] == SQL_NULL_DATA) r.push_back("NULL");
            else r.push_back(cell[c]);
        }
        rows.push_back(r);
    }
    ReleaseTransaction(tx);
    if ((int)rows.size() < map.count) return false;

    // Reorder DB rows to match the wire order via the verified data_id sequence.
    if (map.dataIdOrdinal > 0 && map.wireIds) {
        std::vector<std::vector<std::string> > ordered;
        std::vector<std::vector<std::string> > pool = rows;
        for (int ri = 0; ri < map.count; ++ri) {
            unsigned int wanted = map.wireIds[ri];
            bool found = false;
            for (size_t k = 0; k < pool.size(); ++k) {
                if ((unsigned int)CellInt(pool[k][map.dataIdOrdinal - 1].c_str()) == wanted) {
                    ordered.push_back(pool[k]);
                    pool.erase(pool.begin() + k);
                    found = true;
                    break;
                }
            }
            if (!found) return false;
        }
        rows.swap(ordered);
    } else if (map.keyOrdinal > 0 && map.keyOrdinal <= (int)rows[0].size()) {
        int ko = map.keyOrdinal - 1;
        std::stable_sort(rows.begin(), rows.end(),
            [ko](const std::vector<std::string>& a, const std::vector<std::string>& b) {
                return CellInt(a[ko].c_str()) < CellInt(b[ko].c_str());
            });
    }
    rows.resize(map.count);

    out.clear();
    out.insert(out.end(), map.header, map.header + map.headerLen);
    for (int ri = 0; ri < map.count; ++ri) {
        std::vector<unsigned char> rec(map.tmpl, map.tmpl + map.recordLen);
        for (int fi = 0; fi < map.fieldCount; ++fi) {
            int off = map.fields[fi * 3 + 0];
            int width = map.fields[fi * 3 + 1];
            int ordinal = map.fields[fi * 3 + 2];
            if (ordinal <= 0 || ordinal > (int)rows[ri].size()) continue;
            const char* text = rows[ri][ordinal - 1].c_str();
            unsigned long long v = (unsigned long long)CellInt(text);
            for (int b = 0; b < width && off + b < map.recordLen; ++b)
                rec[off + b] = (unsigned char)(v >> (8 * b));
        }
        if (map.nextKeyOff >= 0) {
            unsigned short low16 = 0;
            if (ri + 1 < map.count && map.keyOrdinal > 0 &&
                map.keyOrdinal <= (int)rows[ri + 1].size()) {
                unsigned long long nextKey =
                    (unsigned long long)CellInt(rows[ri + 1][map.keyOrdinal - 1].c_str());
                low16 = (unsigned short)(nextKey & 0xFFFF);
            } else {
                low16 = (unsigned short)map.lastNext;
            }
            rec[map.nextKeyOff] = (unsigned char)(low16 & 0xFF);
            rec[map.nextKeyOff + 1] = (unsigned char)(low16 >> 8);
            if (ri + 1 == map.count && map.nextKeyOff + 4 < map.recordLen) {
                rec[map.nextKeyOff + 3] = (unsigned char)(map.lastSentinel & 0xFF);
                rec[map.nextKeyOff + 4] = (unsigned char)(map.lastSentinel >> 8);
            }
        }
        out.insert(out.end(), rec.begin(), rec.end());
    }
    return true;
}

} // namespace cached
