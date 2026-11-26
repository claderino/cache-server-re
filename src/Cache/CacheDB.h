// Cache - persistence layer. Original: CacheDB.cpp + the shared ODBC wrapper source\Db.cpp.
// Startup uses usp_LoadWorldCluster / usp_LoadWorldList / usp_RetrieveBuilderRight; the
// per-request handlers use the same {?=CALL dbo.usp_...(?,...)} escape via CacheDB_CallProc.
#pragma once
#include <cstdint>
#include <cstddef>
#include <vector>
#include <wchar.h>

namespace cached {

bool CacheDB_Init(const wchar_t* connectionString);

// Startup queries. Return 0 on success; the output is the value read from the procedure.
int CacheDB_LoadWorldCluster();
int CacheDB_LoadWorldList();
int CacheDB_RetrieveBuilderRight();
bool CacheDB_RepairPropertyTransaction();

// Generic stored procedure invocation. `sql` is the exact escape text; parameters are passed
// as wide strings (the caller formats numbers with swprintf_s). Returns the procedure's
// RETURN value (0 = success) and optionally executes a result-row callback.
typedef void (*RowCallback)(void* user, void* stmt);
int CacheDB_CallProc(const char* sql, const wchar_t** params, int paramCount,
                     RowCallback row, void* user);
// Variant with a single 32-bit input parameter (the original binds most proc arguments as int).
int CacheDB_CallProcInt(const char* sql, int param, RowCallback row, void* user);

extern int g_worldClusterId;
extern int g_worldCount;

} // namespace cached
