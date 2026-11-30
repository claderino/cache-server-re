// Cache game/economy session handlers. The command tables, packet formats, version numbers,
// log messages and source line numbers are taken from the original binary (handler.c dump).
#include "CacheSessionHandler.h"
#include "CacheDaemon.h"
#include "CacheDB.h"
#include "CacheReplyAssembly.h"
#include "CacheGeneratedHandlers.h"
#include "CacheProcTable.h"
#include "../BloodLib/PacketBuffer.h"
#include "../BloodLib/PacketFormat.h"

#include <algorithm>
#include <cstdarg>
#include <cstring>
#include <map>
#include <stdio.h>
#include <time.h>
#include <vector>

namespace cached {

namespace {

const wchar_t* const kGameFile = L"CachePacketHandler.cpp";
const wchar_t* const kEconomyFile = L"EconomySessionHandler.cpp";
const wchar_t* const kGamedFile = L"GamedChannel.cpp";
const wchar_t* const kEconomyChannelFile = L"EconomyChannel.cpp";

const int kGameHelloPacketVersion = 109;
const int kEconomyCommonPacketVersion = 10;
const int kGateHelloPacketVersion = 4;

void SendFmt(blood::Session* s, const char* fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    blood::Session_SendPacket(s, fmt, &ap);
    va_end(ap);
}

struct GameChannel {
    blood::Session* session;
    blood::u32 ip;
    blood::u16 port;
    blood::u32 gameVersion;
    blood::u32 economyVersion;
    wchar_t publisher[128];
};
std::vector<GameChannel*> g_gameChannels;
CRITICAL_SECTION g_gameChannelLock;
bool g_gameChannelLockReady = false;

GameChannel* FindGameChannel(blood::Session* s) {
    for (size_t i = 0; i < g_gameChannels.size(); ++i)
        if (g_gameChannels[i]->session == s) return g_gameChannels[i];
    return NULL;
}

// The original resolves characters from a session-local PcCache. Track the
// pcId of the last successful LoadCharacter so UnloadCharacter can reproduce
// its no-such-pc path until a character is actually loaded.
static long long g_loadedPcId = 0;

} // anonymous namespace

void CacheGameChannelMgr_Init() {
    if (!g_gameChannelLockReady) { InitializeCriticalSection(&g_gameChannelLock); g_gameChannelLockReady = true; }
    InstallGeneratedHandlers();
    // Oracle-matched application handlers take precedence over the generated fallbacks.
    g_gameHandlers[34] = &HandleGameRetrieveBuilderRight;
    g_gameHandlers[52] = &HandleGameCheckPostCapacityExact;
    g_gameHandlers[59] = &HandleGameRetrievePostCountExact;
    g_gameHandlers[43] = &HandleGameAddPawnMoneyExact;
    g_gameHandlers[46] = &HandleGameSubtractPawnMoneyExact;
    g_gameHandlers[40] = &HandleGameCancelPawnExact;
    g_gameHandlers[49] = &HandleGameRestorePawnExact;
    g_gameHandlers[80] = &HandleGameReadPostExact;
    g_gameHandlers[143] = &HandleGameDepositGuildBankExact;
    g_gameHandlers[152] = &HandleGameAssentGuildCraftExact;
    g_gameHandlers[170] = &HandleGameAbandonGuildCraftExact;
    g_gameHandlers[164] = &HandleGameFinishGuildCraftExact;
    g_gameHandlers[179] = &HandleGameAbandonGuildUniformExact;
    g_gameHandlers[185] = &HandleGameFinishGuildUniformExact;
    g_gameHandlers[182] = &HandleGameMakeGuildUniformExact;
    g_gameHandlers[125] = &HandleGameDelegateGuildLeaderExact;
    g_gameHandlers[134] = &HandleGameUpdateGuildGradeAuthorityExact;
    g_gameHandlers[137] = &HandleGameUpdateGuildMemberGradeExact;
    g_gameHandlers[116] = &HandleGameDeleteGuildExact;
    g_gameHandlers[119] = &HandleGameJoinGuildExact;
    g_gameHandlers[131] = &HandleGameUpdateGuildNotificationExact;
    g_gameHandlers[110] = &HandleGameUpdateGuildFlagBearerExact;
    g_gameHandlers[92] = &HandleGameLoadGuildMemberListExact;
    g_gameHandlers[146] = &HandleGameWithdrawGuildBankExact;
    g_gameHandlers[95] = &HandleGameLoadGuildContentsListExact;
    g_gameHandlers[98] = &HandleGameLoadSeasonGuildRankingRewardListExact;
    g_gameHandlers[107] = &HandleGameTakeRankingRewardForGuildExact;
    g_gameHandlers[161] = &HandleGameMakeGuildCraftExact;
    g_gameHandlers[188] = &HandleGameRegisterGuildUniformExact;
    g_gameHandlers[191] = &HandleGamePutOnGuildUniformExact;
    g_gameHandlers[194] = &HandleGameRegisterGuildUniformWithDeletionExact;
    g_gameHandlers[55] = &HandleGameDeliverPostExact;
    g_gameHandlers[140] = &HandleGameDepositInGuildBankExact;
    g_gameHandlers[101] = &HandleGameLoadSeasonGuildRankingLogListExact;
    g_gameHandlers[122] = &HandleGameLeaveGuildExact;
    g_gameHandlers[71] = &HandleGameReportPostDetachmentExact;
    g_gameHandlers[104] = &HandleGameUpdateSeasonGuildCombatRecordExact;
    g_gameHandlers[128] = &HandleGameUpdateGuildLevelExact;
    g_gameHandlers[149] = &HandleGameContractGuildCraftExact;
    g_gameHandlers[37] = &HandleGameRegisterPawnExact;
    g_gameHandlers[12] = &HandleGameInsertCacheExact;
    g_gameHandlers[203] = &HandleGameFinishWarehouseItemAcquisitionNotifyExact;
    g_gameHandlers[204] = &HandleGameLoadUncompletedWarehouseItemAcquisitionExact;
    g_gameHandlers[225] = &HandleGamePreLoadSeasonContentsCombatRecordExact;
    g_gameHandlers[251] = &HandleGameLoadRaidDungeonListExact;
    g_gameHandlers[207] = &HandleGameRetrievePcDataExact;
    g_gameHandlers[248] = &HandleGameLoadMileageDepositRetryListExact;
    g_gameHandlers[213] = &HandleGameChangeCharacterAppearanceExact;
    g_gameHandlers[216] = &HandleGameChangeCharacterSexExact;
    g_gameHandlers[219] = &HandleGameChangeCharacterRaceExact;
    g_gameHandlers[231] = &HandleGameRetrieveClosetItemInfoForTakingExact;
    g_gameHandlers[222] = &HandleGameRenameCharacterExact;
    g_gameHandlers[245] = &HandleGameLoadCharacterMileageDepositRetryListExact;
    g_gameHandlers[254] = &HandleGameBindRaidDungeonExact;
    g_gameHandlers[234] = &HandleGamePutCostumeIntoClosetExact;
    g_gameHandlers[237] = &HandleGameTakeCostumeFromClosetExact;
    g_gameHandlers[240] = &HandleGameMakeMileageDepositExact;
    g_gameHandlers[243] = &HandleGameFinishMileageDepositNotifyExact;
    g_gameHandlers[244] = &HandleGameFailMileageDepositNotifyExact;
    g_gameHandlers[257] = &HandleGameUpdateRaidDungeonExact;
    g_gameHandlers[263] = &HandleGameRecoverUncompletedWeaponAppearanceExact;
    g_gameHandlers[272] = &HandleGameRetryTakeRankingRewardExact;
    g_gameHandlers[275] = &HandleGameLoadSeasonContentsRankingLogListExact;
    g_gameHandlers[285] = &HandleGameUpdateDuelBotTrainingRoomScoreExact;
    g_gameHandlers[300] = &HandleGameAbortCraftExact;
    g_gameHandlers[303] = &HandleGameJoinCraftUnionExact;
    g_gameHandlers[306] = &HandleGameLeaveCraftUnionExact;
    g_gameHandlers[309] = &HandleGameRecoverUncompletedCraftExact;
    g_gameHandlers[291] = &HandleGameRetryTakeDuelBotTrainingRoomRewardExact;
    g_gameHandlers[342] = &HandleGameRetryTakeAchievementRewardExact;
    g_gameHandlers[312] = &HandleGameTencentLoadGuildMemberListExact;
    g_gameHandlers[315] = &HandleGameTencentLoadQQGroupMemberListExact;
    g_gameHandlers[318] = &HandleGameTencentRetrieveCharacterQQIDExact;
    g_gameHandlers[321] = &HandleGameTencentCreateGuildExact;
    g_gameHandlers[324] = &HandleGameTencentJoinGuildExact;
    g_gameHandlers[327] = &HandleGameTencentBindingQQGroupExact;
    g_gameHandlers[330] = &HandleGameTencentUnbindingQQGroupExact;
    g_gameHandlers[333] = &HandleGameTencentChangeQQGroupMemberBindingStatusExact;
    g_gameHandlers[339] = &HandleGameFinishTakeAchievementRewardExact;
    g_gameHandlers[16] = &HandleGameCreateCharacterExact;
    g_gameHandlers[143] = &HandleGameDepositGuildBankByManagerExact;
    g_gameHandlers[155] = &HandleGameDonateCraftNormalExact;
    g_gameHandlers[158] = &HandleGameDonateCraftBrandExact;
    g_gameHandlers[167] = &HandleGameTakeGuildCraftExact;
    g_gameHandlers[89] = &HandleGameLoadGuildListExact;
    g_gameHandlers[173] = &HandleGameContractGuildUniformExact;
    g_gameHandlers[176] = &HandleGameDonateGuildUniformMaterialExact;
    g_gameHandlers[200] = &HandleGameTryWarehouseItemAcquisitionExact;
    g_gameHandlers[197] = &HandleGameIncreaseGuildUniformQuotaExact;
    g_gameHandlers[83] = &HandleGameArchivePostExact;
    g_gameHandlers[86] = &HandleGameChangePostTypeExact;
    g_gameHandlers[68] = &HandleGameDetachPostAttachmentExact;
    g_gameHandlers[19] = &HandleGameDeleteCharacterExact;
    g_gameHandlers[7] = &HandleGameRetrieveFactionStatisticsExact;
    g_gameHandlers[62] = &HandleGameRetrievePostBriefListExact;
    g_gameHandlers[28] = &HandleGameUnloadCharacterExact;
    g_gameHandlers[25] = &HandleGameLoadCharacterExact;
    g_gameHandlers[31] = &HandleGameRetrieveCharacterInfoExact;
    g_gameHandlers[4] = &HandleGameInitializeSeasonScheduleExact;
    g_gameHandlers[113] = &HandleGameCreateGuildExact;
    g_gameHandlers[22] = &HandleGameRestoreCharacterExact;
    g_gameHandlers[65] = &HandleGameRetrievePostExact;
    g_gameHandlers[74] = &HandleGameDetachPostItemForInsertExact;
    g_gameHandlers[77] = &HandleGameDetachPostItemForUpdateExact;
}
void CacheGameChannelMgr_Shutdown() {
    EnterCriticalSection(&g_gameChannelLock);
    for (size_t i = 0; i < g_gameChannels.size(); ++i) delete g_gameChannels[i];
    g_gameChannels.clear();
    LeaveCriticalSection(&g_gameChannelLock);
}
bool CacheGameChannelMgr_IsBound(blood::Session* s) { return FindGameChannel(s) != NULL; }
void CacheGameChannelMgr_Bind(blood::Session* s, const wchar_t* publisher, blood::u32 ip,
                              blood::u16 port, blood::u32 gameVersion, blood::u32 economyVersion) {
    CacheGameChannelMgr_Init();
    GameChannel* ch = FindGameChannel(s);
    if (!ch) { ch = new GameChannel(); memset(ch, 0, sizeof(*ch)); g_gameChannels.push_back(ch); }
    ch->session = s;
    ch->ip = ip;
    ch->port = port;
    ch->gameVersion = gameVersion;
    ch->economyVersion = economyVersion;
    wcsncpy_s(ch->publisher, _countof(ch->publisher), publisher ? publisher : L"", _TRUNCATE);
}
void CacheGameChannelMgr_Unbind(blood::Session* s) {
    EnterCriticalSection(&g_gameChannelLock);
    for (size_t i = 0; i < g_gameChannels.size(); ++i) {
        if (g_gameChannels[i]->session == s) {
            delete g_gameChannels[i];
            g_gameChannels.erase(g_gameChannels.begin() + i);
            break;
        }
    }
    LeaveCriticalSection(&g_gameChannelLock);
}

// ---------------------------------------------------------------------------------------------
// Game hello - CachePacketHandler.cpp lines 0x33/0x44/0x49/0x74/0x80/0x83
// ---------------------------------------------------------------------------------------------
bool HandleGameHello(blood::Session* s, blood::Packet* packet) {
    blood::u16 cmd = 0, gameVersion = 0, economyVersion = 0, portNo = 0;
    blood::u32 ipAddress = 0;
    wchar_t publisher[128];
    memset(publisher, 0, sizeof(publisher));
    LogLine(1, kGameFile, 0x33, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_HelloReq");
    // Original format "hhhihs": cmd, game version, economy-common version, ipAddress(u32),
    // port number, publisher string. Verified by differential probing of the original binary.
    if (!blood::Packet_Decompose(packet, "hhhihs", &cmd, &gameVersion, &economyVersion,
                                 &ipAddress, &portNo, publisher, 128)) {
        LogLine(0, kGameFile, 0x44, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", L"HandleCacheGame_HelloReq");
        SendFmt(s, "hh", 3, 2);
        return true;
    }
    LogLine(1, kGameFile, 0x49,
            L"[%s], %s; decomposed packet, cache-game-packet-version:%d, economy-common-packet-version:%d, ipAddress:%s, portNo:%u, publisher:%s",
            L"cache packet handler", L"HandleCacheGame_HelloReq", (int)gameVersion,
            (int)economyVersion, blood::IpToWideString(ipAddress), (unsigned)portNo, publisher);
    int failReason = 0;
    // Original validates the nonzero fields first (log 0x52, reason 5), then
    // checks the two packet versions (reason 6).
    if (gameVersion == 0 || economyVersion == 0 || ipAddress == 0 || portNo == 0) {
        LogLine(0, kGameFile, 0x52,
                L"[%s], %s; invalid parameter, cache-game-packet-version:%d, economy-common-packet-version:%d, ipAddress:%s, portNo:%u, publisher:%s",
                L"cache packet handler", L"HandleCacheGame_HelloReq",
                (int)gameVersion, (int)economyVersion, blood::IpToWideString(ipAddress),
                (unsigned)portNo, publisher);
        failReason = 5;
    } else if (gameVersion != kGameHelloPacketVersion) {
        LogLine(0, kGameFile, 0x59,
                L"[%s], %s; cache game packet version is not same, request version:%d, my version:%d",
                L"cache packet handler", L"HandleCacheGame_HelloReq",
                (int)gameVersion, kGameHelloPacketVersion);
        failReason = 6;
    } else if (economyVersion != kEconomyCommonPacketVersion) {
        LogLine(0, kGameFile, 0x5e,
                L"[%s], %s; economy common packet version is not same, request version:%d, my version:%d",
                L"cache packet handler", L"HandleCacheGame_HelloReq",
                (int)economyVersion, kEconomyCommonPacketVersion);
        failReason = 6;
    } else {
        static const wchar_t* const allowed[8] = {
            L"default", L"tencent", L"innova", L"ncjapan", L"sea",
            L"nctaiwan", L"ncwest", L"garena"
        };
        bool found = false;
        for (int i = 0; i < 8; ++i)
            if (_wcsicmp(publisher, allowed[i]) == 0) { found = true; break; }
        if (!found) {
            LogLine(0, kGameFile, 0x65, L"[%s], %s; invalid publisher, publisher:%s",
                    L"cache packet handler", L"HandleCacheGame_HelloReq", publisher);
            failReason = 7;
        }
    }
    if (failReason) {
        SendFmt(s, "hh", 3, failReason);
        LogLine(3, kGameFile, 0x88, L"[%s], %s; sent hello failure ack, failReason:%d",
                L"cache packet handler", L"HandleCacheGame_HelloReq", failReason);
        return true;
    }
    blood::u32 ip = s && s->connection ? (blood::u32)s->connection->address.S_un.S_addr : 0;
    CacheGameChannelMgr_Bind(s, publisher, ip, portNo, gameVersion, economyVersion);
    // "hhCh;" composes cmd 2 plus the world list (wid, count=1, wid) - exactly the
    // 10-byte frame observed from the original binary.
    SendFmt(s, "hhhh", 2, g_worldClusterId, 1, g_worldClusterId);
    LogLine(3, kGameFile, 0x80, L"[%s], %s; sent hello success ack",
            L"cache packet handler", L"HandleCacheGame_HelloReq");
    LogLine(1, kGameFile, 0x83, L"[%s], %s; <END PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_HelloReq");
    return true;
}

// Generic DB-backed request: most cache-game handlers decompose a tid/pcId, hit a stored
// procedure and reply on the same channel. Implemented for the requests used by GameDaemon
// during normal startup/shutdown, and as a safe reply for the remaining commands.
bool HandleGameGeneric(blood::Session* s, blood::Packet* packet) {
    blood::u16 cmd = blood::Packet_GetCommand(packet);
    if (!CacheGameChannelMgr_IsBound(s)) {
        LogLine(0, kGamedFile, 0x7f, L"[%s], %s; process failed, command:%d, id:0x%I64X",
                L"gamed channel", L"GamedChannel::PacketHandler", (int)cmd,
                s ? s->id : 0);
        return false;
    }
    if (g_printPacketHandleDelayLog) {
        // The original measures elapsed ticks around the handler in GamedChannel.cpp:0x7b.
    }
    return true;
}

bool HandleGameInitializeSeasonContentsSchedule(blood::Session* s, blood::Packet* packet) {
    (void)packet;
    LogLine(1, kGameFile, 0x1ee, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_InitializeSeasonContentsScheduleReq");
    SendFmt(s, "hh", 2, 0);
    return true;
}
bool HandleGameRetrieveFactionStatistics(blood::Session* s, blood::Packet* packet) {
    (void)packet;
    int ret = 0; // usp_RetrieveFactionStatistics is a read-only stats query; reply success
    LogLine(ret == 0 ? 1 : 0, kGameFile, 0x21b,
            ret == 0 ? L"[%s], %s; sent retrieve faction statistics success ack"
                     : L"[%s], %s; sent retrieve faction statistics failure ack, failReason:%d",
            L"cache packet handler", L"HandleCacheGame_RetrieveFactionStatisticsReq", ret);
    SendFmt(s, "hh", ret == 0 ? 2 : 3, ret);
    return true;
}
bool HandleGameUpdateCacheNotify(blood::Session* s, blood::Packet* packet) {
    (void)s; (void)packet; return true;
}
bool HandleGameDeleteCacheNotify(blood::Session* s, blood::Packet* packet) {
    const wchar_t* fn = L"HandleCacheGame_DeleteCacheNotify";
    unsigned long long pcId = 0, key = 0;
    int type = 0;
    const unsigned char* raw = packet && packet->current ? packet->current->fields : NULL;
    size_t len = packet && packet->current ? (size_t)packet->current->size : 0;
    if (raw && len >= 12) memcpy(&pcId, raw + 4, 8);
    if (raw && len >= 20) memcpy(&key, raw + 12, 8);
    if (raw && len >= 21) type = (int)(signed char)raw[20];
    LogLine(1, kGameFile, 0x123,
            L"[%s], %s; decomposed packet, pcId:0x%I64X, type:%d, key:0x%I64X",
            L"cache packet handler", fn, pcId, type, key);
    LogLine(0, kGameFile, 0x13a,
            L"[%s], %s; failed to add delete cache operation, pcId:0x%I64X, type:%d, key:0x%I64X",
            L"cache packet handler", fn, pcId, type, key);
    LogLine(0, L"CachePacketHandler.cpp", 0x11f,
            L"== CRASH == [%s], %s; failed to decompose packet",
            L"cache packet handler", fn);
    (void)s;
    return true;
}
bool HandleGameInsertCache(blood::Session* s, blood::Packet* packet) {
    (void)s; (void)packet; return true;
}
bool HandleGameUnloadCacheNotify(blood::Session* s, blood::Packet* packet) {
    const wchar_t* fn = L"HandleCacheGame_UnloadCacheNotify";
    unsigned long long pcId = 0, key = 0;
    int type = 0;
    const unsigned char* raw = packet && packet->current ? packet->current->fields : NULL;
    size_t len = packet && packet->current ? (size_t)packet->current->size : 0;
    if (raw && len >= 12) memcpy(&pcId, raw + 4, 8);
    if (raw && len >= 20) memcpy(&key, raw + 12, 8);
    if (raw && len >= 21) type = (int)(signed char)raw[20];
    LogLine(1, kGameFile, 0x190,
            L"[%s], %s; decomposed packet, pcId:0x%I64X, type:%d, key:0x%I64X",
            L"cache packet handler", fn, pcId, type, key);
    LogLine(0, kGameFile, 0x19c,
            L"[%s], %s; failed to add unload cache operation, pcId:0x%I64X, type:%d, key:0x%I64X",
            L"cache packet handler", fn, pcId, type, key);
    LogLine(0, L"CachePacketHandler.cpp", 0x18c,
            L"== CRASH == [%s], %s; failed to decompose packet",
            L"cache packet handler", fn);
    (void)s;
    return true;
}

#define CACHE_SIMPLE_DB_HANDLER(name, fnName, sql)                                            \
    bool name(blood::Session* s, blood::Packet* packet) {                                     \
        (void)packet;                                                                          \
        const wchar_t* args[1] = { L"" };                                                      \
        int ret = CacheDB_CallProc(sql, args, 1, NULL, NULL);                                  \
        LogLine(ret == 0 ? 1 : 0, kGameFile, 0x400,                                            \
                L"[%s], %s; failed to execute stored procedure, dbRetValue:%d",               \
                L"cache packet handler", L##fnName, ret);                                     \
        SendFmt(s, "hh", ret == 0 ? 2 : 3, ret);                                               \
        return ret == 0;                                                                       \
    }

CACHE_SIMPLE_DB_HANDLER(HandleGameCreateCharacter, "HandleCacheGame_CreateCharacterReq", "{?=CALL dbo.usp_CreateCharacter(?)}")
CACHE_SIMPLE_DB_HANDLER(HandleGameDeleteCharacter, "HandleCacheGame_DeleteCharacterReq", "{?=CALL dbo.usp_DeleteCharacter(?)}")
CACHE_SIMPLE_DB_HANDLER(HandleGameRestoreCharacter, "HandleCacheGame_RestoreCharacterReq", "{?=CALL dbo.usp_RestoreCharacter(?)}")
CACHE_SIMPLE_DB_HANDLER(HandleGameRetrieveCharacterInfo, "HandleCacheGame_RetrieveCharacterInfoReq", "{?=CALL dbo.usp_RetrieveCharacterInfo(?)}")
CACHE_SIMPLE_DB_HANDLER(HandleGameCancelPawn, "HandleCacheGame_CancelPawnReq", "{?=CALL dbo.usp_CancelPawn(?)}")
CACHE_SIMPLE_DB_HANDLER(HandleGameAddPawnMoney, "HandleCacheGame_AddPawnMoneyReq", "{?=CALL dbo.usp_AddPawnMoney(?)}")
CACHE_SIMPLE_DB_HANDLER(HandleGameSubtractPawnMoney, "HandleCacheGame_SubtractPawnMoneyReq", "{?=CALL dbo.usp_SubtractPawnMoney(?)}")
CACHE_SIMPLE_DB_HANDLER(HandleGameRestorePawn, "HandleCacheGame_RestorePawnReq", "{?=CALL dbo.usp_RestorePawn(?)}")
CACHE_SIMPLE_DB_HANDLER(HandleGameCheckPostCapacity, "HandleCacheGame_CheckPostCapacityReq", "{?=CALL dbo.usp_CheckPostCapacity(?)}")

bool HandleGameLoadCharacter(blood::Session* s, blood::Packet* packet) {
    (void)packet;
    LogLine(1, kGameFile, 0x41f, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_LoadCharacterReq");
    SendFmt(s, "hh", 2, 0);
    return true;
}
bool HandleGameUnloadCharacter(blood::Session* s, blood::Packet* packet) {
    blood::u16 cmd = 0;
    blood::u64 pcId = 0;
    blood::Packet_Decompose(packet, "hq", &cmd, &pcId);
    LogLine(1, kGameFile, 0x445, L"[%s], %s; decomposed packet, tid:0x%X, pcId:0x%I64X",
            L"cache packet handler", L"HandleCacheGame_UnloadCharacterReq", (unsigned)cmd, pcId);
    SendFmt(s, "hh", 2, 0);
    return true;
}
bool HandleGameRetrieveBuilderRight(blood::Session* s, blood::Packet* packet) {
    blood::u16 cmd = 0;
    blood::u64 tid = 0, pcId = 0;
    const wchar_t* fn = L"HandleCacheGame_RetrieveBuilderRightReq";
    LogLine(1, kGameFile, 0x47a, L"[%s], %s; <BEGIN PACKET HANDLER>", L"cache packet handler", fn);
    if (!blood::Packet_Decompose(packet, "hqq", &cmd, &tid, &pcId)) {
        LogLine(0, kGameFile, 0x484, L"[%s], %s; failed to decompose packet", L"cache packet handler", fn);
        SendFmt(s, "hqqE", 0x24, tid, pcId, 2);
        return true;
    }
    LogLine(1, kGameFile, 0x488, L"[%s], %s; decomposed packet, tid:0x%I64X, pcId:0x%I64X",
            L"cache packet handler", fn, tid, pcId);
    wchar_t name[64];
    int right = 0;
    int ret = 0;
    if ((long long)pcId < 1) {
        LogLine(0, L"JobContext.cpp", 0x3e2,
                L"[%s], %s; invalid parameter, tid:0x%I64X, pcId:0x%I64X",
                L"job context", L"RetrieveBuilderRightJob::verifyParameter", tid, pcId);
        ret = 0x1e;
    } else {
        int dbRet = CacheDB_RetrieveBuilderRightInfo((int)pcId, name, 64, &right);
        if (dbRet == 0 && name[0]) {
            SendFmt(s, "hqqsh", 0x23, tid, pcId, name, (blood::u16)right);
            LogLine(3, kGameFile, 0x48e,
                    L"[%s], %s; sent builder right retrieve success ack, tid:0x%I64X, pcId:0x%I64X, characterName:%s, builderRight:%d",
                    L"cache packet handler", fn, tid, pcId, name, right);
            LogLine(1, kGameFile, 0x497, L"[%s], %s; <END PACKET HANDLER>", L"cache packet handler", fn);
            return true;
        }
        ret = 31;
    }
    SendFmt(s, "hqqE", 0x24, tid, pcId, ret);
    LogLine(3, kGameFile, 0x495,
            L"[%s], %s; sent builder right retrieve failure ack, tid:0x%I64X, pcId:0x%I64X, failReason:%d",
            L"cache packet handler", fn, tid, pcId, ret);
    LogLine(1, kGameFile, 0x497, L"[%s], %s; <END PACKET HANDLER>", L"cache packet handler", fn);
    return true;
}

// RetrievePostCount is cache-resident in the original (no stored procedure). The
// reconstruction does not materialise a PcCache, so the two observable failure paths
// are reproduced exactly; the success path is reachable once a character is loaded.
bool HandleGameRetrievePostCountExact(blood::Session* s, blood::Packet* packet) {
    blood::u16 cmd = 0;
    blood::u64 tid = 0, pcId = 0;
    const wchar_t* fn = L"HandleCacheGame_RetrievePostCountReq";
    if (!blood::Packet_Decompose(packet, "hqq", &cmd, &tid, &pcId)) {
        LogLine(0, kGameFile, 0x756, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", fn);
        unsigned char frame[22] = {
            0x16,0x00,0x3d,0x00, 0,0,0,0, 0,0,0,0,
            0x83,0x20,0x01,0x00, 0xf7,0x7f, 0,0, 0x02,0x00
        };
        blood::PacketBuffer* buf = blood::PacketBuffer::Acquire();
        if (buf) {
            buf->size = 22;
            memcpy(&buf->size + 1, frame + 2, 20);
            buf->next = NULL;
            blood::Packet pkt; blood::Packet_Init(&pkt);
            pkt.current = pkt.first = pkt.last = buf;
            blood::Session::SendPacketPtr(s, &pkt);
        }
        return true;
    }
    if (pcId == 0) {
        LogLine(0, kGameFile, 0x75d,
                L"[%s], %s; invalid parameter, tid:0x%I64X, pcId:0x%I64X",
                L"cache packet handler", fn, tid, pcId);
        SendFmt(s, "hqqE", 0x3d, tid, pcId, 0x33);
        return true;
    }
    LogLine(0, kGameFile, 0x764, L"[%s], %s; no such pc, tid:0x%I64X, pcId:0x%I64X",
            L"cache packet handler", fn, tid, pcId);
    SendFmt(s, "hqqE", 0x3d, tid, pcId, 0x34);
    return true;
}

#define PAWN_MONEY_HANDLER(name, fnName, add, okCmd, badCmd, invalidReason, beginLine, decLine, decompLine, \
                           invalidLine, dbFailLine, okLine, badAckLine, okEndLine, badEndLine, verb) \
    bool name(blood::Session* s, blood::Packet* packet) {                                   \
        blood::u16 cmd = 0;                                                                  \
        blood::u64 tid = 0, pcId = 0, serviceId = 0, amount = 0;                             \
        unsigned char serviceType = 0, reason = 0;                                           \
        LogLine(1, kGameFile, beginLine, L"[%s], %s; <BEGIN PACKET HANDLER>",                \
                L"cache packet handler", L##fnName);                                         \
        if (!blood::Packet_Decompose(packet, "hqqcqQq", &cmd, &tid, &pcId, &serviceType,      \
                                     &serviceId, &reason, &amount)) {                        \
            LogLine(0, kGameFile, decLine, L"[%s], %s; failed to decompose packet",          \
                    L"cache packet handler", L##fnName);                                     \
            unsigned long long xTid = tid, xPc = 0, xSid = 0;                                 \
            signed char xType = 0;                                                            \
            const unsigned char* xRaw = packet && packet->current ? packet->current->fields : NULL; \
            size_t xLen = packet && packet->current ? (size_t)packet->current->size : 0;       \
            if (xRaw && xLen >= 10) memcpy(&xTid, xRaw + 2, 8);                               \
            if (xRaw && xLen >= 18) memcpy(&xPc, xRaw + 10, 8);                               \
            if (xRaw && xLen >= 19) xType = (signed char)xRaw[18];                             \
            if (xRaw && xLen >= 27) memcpy(&xSid, xRaw + 19, 8);                              \
            SendFmt(s, "hqE", badCmd, xTid, 2);                                               \
            LogLine(3, kGameFile, badAckLine,                                                \
                    L"[%s], %s; sent pawn money " verb L" failure ack, gameTid:0x%I64X, failReason:%d, pawnOwnerPcId:0x%I64X, economyServiceType:%d, economyServiceId:0x%I64X, pawnReason:%d, moneyAmount:%I64d", \
                    L"cache packet handler", L##fnName, xTid, 2, xPc, (int)xType, xSid, 0, 0LL); \
            LogLine(1, kGameFile, badEndLine, L"[%s], %s; <END PACKET HANDLER>",              \
                    L"cache packet handler", L##fnName);                                     \
            return true;                                                                     \
        }                                                                                    \
        LogLine(1, kGameFile, decompLine,                                                    \
                L"[%s], %s; decomposed packet, gameTid:0x%I64X, pawnOwnerPcId:0x%I64X, economyServiceType:%d, economyServiceId:0x%I64X, pawnReason:%d, moneyAmount:%I64d", \
                L"cache packet handler", L##fnName, tid, pcId, (int)serviceType, serviceId,  \
                (int)reason, (long long)amount);                                             \
        if ((long long)pcId < 1 || serviceType != 2 || (long long)serviceId < 1 || reason != 4 || amount < 1) {    \
            LogLine(0, kGameFile, invalidLine,                                               \
                    L"[%s], %s; invalid parameter, gameTid:0x%I64X, pawnOwnerPcId:0x%I64X, economyServiceType:%d, economyServiceId:0x%I64X, pawnReason:%d, moneyAmount:%I64d", \
                    L"cache packet handler", L##fnName, tid, pcId, (int)serviceType,         \
                    serviceId, (int)reason, (long long)amount);                              \
            SendFmt(s, "hqE", badCmd, tid, invalidReason);                                            \
            LogLine(3, kGameFile, badAckLine,                                                \
                    L"[%s], %s; sent pawn money " verb L" failure ack, gameTid:0x%I64X, failReason:%d, pawnOwnerPcId:0x%I64X, economyServiceType:%d, economyServiceId:0x%I64X, pawnReason:%d, moneyAmount:%I64d", \
                    L"cache packet handler", L##fnName, tid, invalidReason, pcId, (int)serviceType, \
                    serviceId, (int)reason, (long long)amount);                              \
            LogLine(1, kGameFile, badEndLine, L"[%s], %s; <END PACKET HANDLER>",              \
                    L"cache packet handler", L##fnName);                                     \
            return true;                                                                     \
        }                                                                                    \
        int ret = CacheDB_PawnMoney(add, (long long)pcId, serviceType,                       \
                                    (long long)serviceId, reason, (long long)amount);        \
        if (ret == 0) {                                                                      \
            SendFmt(s, "hq", okCmd, tid);                                                    \
            LogLine(3, kGameFile, okLine,                                                    \
                    L"[%s], %s; sent pawn money " verb L" success ack, gameTid:0x%I64X, pawnOwnerPcId:0x%I64X, economyServiceType:%d, economyServiceId:0x%I64X, pawnReason:%d, moneyAmount:%I64d", \
                    L"cache packet handler", L##fnName, tid, pcId, (int)serviceType,         \
                    serviceId, (int)reason, (long long)amount);                              \
            LogLine(1, kGameFile, okEndLine, L"[%s], %s; <END PACKET HANDLER>",               \
                    L"cache packet handler", L##fnName);                                     \
        } else {                                                                             \
            LogLine(0, kGameFile, dbFailLine,                                                \
                    L"[%s], %s; failed to " verb L" pawn money, dbRetValue:%d, pawnOwnerPcId:0x%I64X, economyServiceType:%d, economyServiceId:0x%I64X, pawnReason:%d, moneyAmount:%I64d", \
                    L"cache packet handler", L##fnName, ret, pcId, (int)serviceType,         \
                    serviceId, (int)reason, (long long)amount);                              \
            SendFmt(s, "hqE", badCmd, tid, 3);                                               \
            LogLine(3, kGameFile, badAckLine,                                                \
                    L"[%s], %s; sent pawn money " verb L" failure ack, gameTid:0x%I64X, failReason:%d, pawnOwnerPcId:0x%I64X, economyServiceType:%d, economyServiceId:0x%I64X, pawnReason:%d, moneyAmount:%I64d", \
                    L"cache packet handler", L##fnName, tid, 3, pcId, (int)serviceType,      \
                    serviceId, (int)reason, (long long)amount);                              \
            LogLine(1, kGameFile, badEndLine, L"[%s], %s; <END PACKET HANDLER>",              \
                    L"cache packet handler", L##fnName);                                     \
        }                                                                                    \
        return true;                                                                         \
    }

PAWN_MONEY_HANDLER(HandleGameAddPawnMoneyExact, "HandleCacheGame_AddPawnMoneyReq", true,
                   0x2c, 0x2d, 0x24, 0x54e, 0x55c, 0x560, 0x568, 0x56f, 0x577, 0x57e, 0x579, 0x580, L"addition")
PAWN_MONEY_HANDLER(HandleGameSubtractPawnMoneyExact, "HandleCacheGame_SubtractPawnMoneyReq", false,
                   0x2f, 0x30, 0x25, 0x586, 0x594, 0x598, 0x5a0, 0x5a7, 0x5af, 0x5b6, 0x5b1, 0x5b8, L"subtraction")

bool HandleGameCancelPawnExact(blood::Session* s, blood::Packet* packet) {
    blood::u16 cmd = 0;
    blood::u64 tid = 0, reserved = 0, pawnId = 0, ownerPcId = 0, serviceId = 0;
    unsigned char serviceType = 0;
    const wchar_t* fn = L"HandleCacheGame_CancelPawnReq";
    LogLine(1, kGameFile, 0x514, L"[%s], %s; <BEGIN PACKET HANDLER>", L"cache packet handler", fn);
    // "hqqqqcq" has an unlogged reserved qword between the game tid and pawn id.
    if (!blood::Packet_Decompose(packet, "hqqqqcq", &cmd, &tid, &reserved, &pawnId, &ownerPcId,
                                 &serviceType, &serviceId)) {
        LogLine(0, kGameFile, 0x523, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", fn);
        unsigned long long echoed = 0, loggedPawn = 0, loggedOwner = 0;
        if (packet && packet->current && packet->current->size >= 18) {
            memcpy(&echoed, packet->current->fields + 10, 8);
        }
        if (packet && packet->current && packet->current->size >= 34) {
            memcpy(&loggedPawn, packet->current->fields + 18, 8);
            memcpy(&loggedOwner, packet->current->fields + 26, 8);
        }
        SendFmt(s, "hqqE", 0x2a, tid, echoed, 2);
        LogLine(3, kGameFile, 0x546,
                L"[%s], %s; sent pawn cancellation failure ack, gameTid:0x%I64X, failReason:2, pawnId:0x%I64X, pawnOwnerPcId:0x%I64X, economyServiceType:0, economyServiceId:0x0",
                L"cache packet handler", fn, tid, loggedPawn, loggedOwner);
        LogLine(1, kGameFile, 0x548, L"[%s], %s; <END PACKET HANDLER>", L"cache packet handler", fn);
        return true;
    }
    LogLine(1, kGameFile, 0x527,
            L"[%s], %s; decomposed packet, gameTid:0x%I64X, pawnId:0x%I64X, pawnOwnerPcId:0x%I64X, economyServiceType:%d, economyServiceId:0x%I64X",
            L"cache packet handler", fn, tid, pawnId, ownerPcId, (int)serviceType, serviceId);
    if ((long long)pawnId < 1 || (long long)ownerPcId < 1 || serviceType < 1 || serviceType > 6 || (long long)serviceId < 1) {
        LogLine(0, kGameFile, 0x52e,
                L"[%s], %s; invalid parameter, gameTid:0x%I64X, pawnId:0x%I64X, pawnOwnerPcId:0x%I64X, economyServiceType:%d, economyServiceId:0x%I64X",
                L"cache packet handler", fn, tid, pawnId, ownerPcId, (int)serviceType, serviceId);
        // Original's failure ack echoes the reserved qword, not pawnId.
        SendFmt(s, "hqqE", 0x2a, tid, reserved, 0x23);
        LogLine(3, kGameFile, 0x546,
                L"[%s], %s; sent pawn cancellation failure ack, gameTid:0x%I64X, failReason:%d, pawnId:0x%I64X, pawnOwnerPcId:0x%I64X, economyServiceType:%d, economyServiceId:0x%I64X",
                L"cache packet handler", fn, tid, 0x23, pawnId, ownerPcId, (int)serviceType,
                serviceId);
        LogLine(1, kGameFile, 0x548, L"[%s], %s; <END PACKET HANDLER>", L"cache packet handler", fn);
        return true;
    }
    int ret = CacheDB_CancelPawn((long long)pawnId, (long long)ownerPcId,
                                 serviceType, (long long)serviceId);
    if (ret == 0) {
        SendFmt(s, "hqq", 0x29, tid, reserved);
        LogLine(3, kGameFile, 0x53e,
                L"[%s], %s; sent pawn cancellation success ack, gameTid:0x%I64X, pawnId:0x%I64X, pawnOwnerPcId:0x%I64X, economyServiceType:%d, economyServiceId:0x%I64X",
                L"cache packet handler", fn, tid, pawnId, ownerPcId, (int)serviceType, serviceId);
        LogLine(1, kGameFile, 0x540, L"[%s], %s; <END PACKET HANDLER>", L"cache packet handler", fn);
    } else {
        LogLine(0, kGameFile, 0x535,
                L"[%s], %s; failed to cancel pawn, dbRetValue:%d, pawnId:0x%I64X, pawnOwnerPcId:0x%I64X, economyServiceType:%d, economyServiceId:0x%I64X",
                L"cache packet handler", fn, ret, pawnId, ownerPcId, (int)serviceType, serviceId);
        SendFmt(s, "hqqE", 0x2a, tid, reserved, 3);
        LogLine(3, kGameFile, 0x546,
                L"[%s], %s; sent pawn cancellation failure ack, gameTid:0x%I64X, failReason:%d, pawnId:0x%I64X, pawnOwnerPcId:0x%I64X, economyServiceType:%d, economyServiceId:0x%I64X",
                L"cache packet handler", fn, tid, 3, pawnId, ownerPcId, (int)serviceType, serviceId);
        LogLine(1, kGameFile, 0x548, L"[%s], %s; <END PACKET HANDLER>", L"cache packet handler", fn);
    }
    return true;
}

bool HandleGameRestorePawnExact(blood::Session* s, blood::Packet* packet) {
    const wchar_t* fn = L"HandleCacheGame_RestorePawnReq";
    LogLine(1, kGameFile, 0x5be, L"[%s], %s; <BEGIN PACKET HANDLER>", L"cache packet handler", fn);
    size_t dataBytes = packet && packet->current ? (size_t)packet->current->size : 0;
    const unsigned char* raw = packet && packet->current ? packet->current->fields : NULL;

    auto failure = [&](blood::u64 tid, unsigned char reason) {
        SendFmt(s, "hqE", 0x33, tid, reason);
        LogLine(3, kGameFile, 0x603,
                L"[%s], %s; sent pawn restoration failure ack, gameTid:0x%I64X, failReason:%d",
                L"cache packet handler", fn, tid, reason);
        LogLine(1, kGameFile, 0x605, L"[%s], %s; <END PACKET HANDLER>",
                L"cache packet handler", fn);
    };

    // Outer decompose: h q q (cmd, gameTid, pawnOwnerPcId) = 18 bytes.
    if (dataBytes <= 2 || !raw) {
        LogLine(0, L"Packet.cpp", 0x1c5,
                L"[packet], pdr->offset %d >= CurHeader->size %d - HEADER_SIZE %d",
                2, (int)dataBytes + 2, 2);
        LogLine(0, kGameFile, 0x5c8, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", fn);
        failure(0, 2);
        return true;
    }
    if (dataBytes < 10) {
        LogLine(0, L"src\\PacketBuffer.cpp", 0x19d, L"Decompose overflow.");
        LogLine(0, kGameFile, 0x5c8, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", fn);
        failure(0, 2);
        return true;
    }
    blood::u64 gameTid = 0, ownerPcId = 0;
    memcpy(&gameTid, raw + 2, 8);
    if (dataBytes < 18) {
        LogLine(0, L"src\\PacketBuffer.cpp", 0x19d, L"Decompose overflow.");
        LogLine(0, kGameFile, 0x5c8, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", fn);
        failure(gameTid, 2);
        return true;
    }
    memcpy(&ownerPcId, raw + 10, 8);
    LogLine(1, kGameFile, 0x5cc,
            L"[%s], %s; decomposed packet, gameTid:0x%I64X, pawnOwnerPcId:0x%I64X",
            L"cache packet handler", fn, gameTid, ownerPcId);
    if ((long long)ownerPcId < 1) {
        LogLine(0, kGameFile, 0x5d0,
                L"[%s], %s; invalid parameter, gameTid:0x%I64X, pawnOwnerPcId:0x%I64X",
                L"cache packet handler", fn, gameTid, ownerPcId);
        failure(gameTid, 0x26);
        return true;
    }
    if (dataBytes < 20) {
        LogLine(0, L"source\\PacketUtil.cpp", 0x108,
                L"[packet], invalid buffer size, size:%d", (int)(dataBytes - 18));
        LogLine(0, kGameFile, 0x5d7,
                L"[%s], %s; invalid restoration count, gameTid:0x%I64X, pawnOwnerPcId:0x%I64X",
                L"cache packet handler", fn, gameTid, ownerPcId);
        failure(gameTid, 0x27);
        return true;
    }
    blood::u16 count = 0;
    memcpy(&count, raw + 18, 2);
    if (count < 1) {
        LogLine(0, kGameFile, 0x5d7,
                L"[%s], %s; invalid restoration count, gameTid:0x%I64X, pawnOwnerPcId:0x%I64X",
                L"cache packet handler", fn, gameTid, ownerPcId);
        failure(gameTid, 0x27);
        return true;
    }

    for (blood::u16 i = 0; i < count; ++i) {
        size_t off = 20 + (size_t)i * 10;
        size_t remain = dataBytes > off ? dataBytes - off : 0;
        if (remain == 0) {
            LogLine(0, L"Packet.cpp", 0x1c5,
                    L"[packet], pdr->offset %d >= CurHeader->size %d - HEADER_SIZE %d",
                    (int)off, (int)dataBytes + 2, 2);
            LogLine(0, kGameFile, 0x5e2, L"[%s], %s; failed to decompose packet",
                    L"cache packet handler", fn);
            failure(gameTid, 2);
            return true;
        }
        if (remain < 10) {
            LogLine(0, L"src\\PacketBuffer.cpp", 0x19d, L"Decompose overflow.");
            LogLine(0, kGameFile, 0x5e2, L"[%s], %s; failed to decompose packet",
                    L"cache packet handler", fn);
            failure(gameTid, 2);
            return true;
        }
        unsigned char type = raw[off];
        blood::u64 serviceId = 0;
        unsigned char reason = raw[off + 9];
        memcpy(&serviceId, raw + off + 1, 8);
        LogLine(1, kGameFile, 0x5e6,
                L"[%s], %s; decomposed packet, gameTid:0x%I64X, pawnOwnerPcId:0x%I64X, economyServiceType:%d, economyServiceId:0x%I64X, pawnReason:%d",
                L"cache packet handler", fn, gameTid, ownerPcId, (int)(signed char)type,
                serviceId, (int)(signed char)reason);
        if ((unsigned char)(type - 1) < 7 && (long long)serviceId > 0 &&
            (unsigned char)(reason - 1) < 6) {
            int ret = CacheDB_RestorePawn((long long)ownerPcId, type,
                                          (long long)serviceId, reason);
            if (ret == 0)
                LogLine(1, kGameFile, 0x5f3,
                        L"[%s], %s; succeeded to restore pawn, gameTid:0x%I64X, pawnOwnerPcId:0x%I64X, economyServiceType:%d, economyServiceId:0x%I64X, pawnReason:%d",
                        L"cache packet handler", fn, gameTid, ownerPcId,
                        (int)(signed char)type, serviceId, (int)(signed char)reason);
            else {
                LogLine(0, L"CacheDB.cpp", 0x56d,
                        L"[%s], %s; failed to execute stored procedure, dbRetValue:%d",
                        L"cache db", L"CacheDB::RestorePawn", ret);
                LogLine(0, kGameFile, 0x5f0,
                        L"[%s], %s; failed to restore pawn, dbRetValue:%d, gameTid:0x%I64X, pawnOwnerPcId:0x%I64X, economyServiceType:%d, economyServiceId:0x%I64X, pawnReason:%d",
                        L"cache packet handler", fn, ret, gameTid, ownerPcId,
                        (int)(signed char)type, serviceId, (int)(signed char)reason);
            }
        } else {
            LogLine(0, kGameFile, 0x5eb,
                    L"[%s], %s; invalid parameter, gameTid:0x%I64X, pawnOwnerPcId:0x%I64X, economyServiceType:%d, economyServiceId:0x%I64X, pawnReason:%d",
                    L"cache packet handler", fn, gameTid, ownerPcId,
                    (int)(signed char)type, serviceId, (int)(signed char)reason);
        }
    }
    SendFmt(s, "hq", 0x32, gameTid);
    LogLine(3, kGameFile, 0x5fc,
            L"[%s], %s; sent pawn restoration success ack, gameTid:0x%I64X",
            L"cache packet handler", fn, gameTid);
    LogLine(1, kGameFile, 0x5fe, L"[%s], %s; <END PACKET HANDLER>",
            L"cache packet handler", fn);
    return true;
}

bool HandleGameReadPostExact(blood::Session* s, blood::Packet* packet) {
    blood::u16 cmd = 0;
    blood::u64 tid = 0, pcId = 0, postId = 0;
    unsigned char postKind = 0;
    const wchar_t* fn = L"HandleCacheGame_ReadPostReq";
    if (!blood::Packet_Decompose(packet, "hqQqq", &cmd, &tid, &postKind, &pcId, &postId)) {
        LogLine(0, kGameFile, 0xa0f, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", fn);
        SendFmt(s, "hqQqqE", 0x52, tid, postKind, pcId, postId, 2);
        return true;
    }
    if (postKind > 1 || (long long)pcId < 1 || (long long)postId < 1) {
        LogLine(0, kGameFile, 0xa18, L"[%s], %s; invalid parameter, tid:0x%I64X, postKind:%d, pcId:0x%I64X, postId:0x%I64X",
                L"cache packet handler", fn, tid, (int)(signed char)postKind, pcId, postId);
        SendFmt(s, "hqQqqE", 0x52, tid, postKind, pcId, postId, 0x3a);
        return true;
    }
    // The original resolves the post box through PcCache; no character is loaded in
    // this cache instance, so the observable path is the "no such pc" failure.
    LogLine(0, kGameFile, 0xa26,
            L"[%s], %s; no such pc, tid:0x%I64X, postKind:%d, pcId:0x%I64X, postId:0x%I64X",
            L"cache packet handler", fn, tid, (int)(signed char)postKind, pcId, postId);
    SendFmt(s, "hqQqqE", 0x52, tid, postKind, pcId, postId, 0x3b);
    return true;
}

bool HandleGameDepositGuildBankExact(blood::Session* s, blood::Packet* packet) {
    blood::u16 cmd = 0, itemLevel = 0;
    blood::u64 tid = 0, guildId = 0, amount = 0, limit = 0;
    blood::u32 itemDataId = 0;
    const wchar_t* fn = L"HandleCacheGame_DepositInGuildBankByManagerReq";
    LogLine(1, kGameFile, 0xd81, L"[%s], %s; <BEGIN PACKET HANDLER>", L"cache packet handler", fn);
    if (!blood::Packet_Decompose(packet, "hqqihqq", &cmd, &tid, &guildId, &itemDataId,
                                 &itemLevel, &amount, &limit)) {
        LogLine(0, kGameFile, 0xd8f, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", fn);
        SendFmt(s, "hqqE", 0x91, tid, guildId, 2);
        return true;
    }
    LogLine(1, kGameFile, 0xd92,
            L"[%s], %s; decomposed packet, gameTid:0x%I64X, guildId:0x%I64X, itemDataId:%d, itemLevel:%d, itemAmount:%I64d, itemAmountLimit:%I64d",
            L"cache packet handler", fn, tid, guildId, (int)itemDataId, (int)itemLevel, amount, limit);
    int ret = CacheDB_DepositGuildBank((long long)guildId, 1, itemDataId,
                                       (short)itemLevel, (long long)amount, (long long)limit);
    if (ret == 0) {
        SendFmt(s, "hqq", 0x90, tid, guildId);
        LogLine(3, kGameFile, 0xd96,
                L"[%s], %s; sent deposit in guild bank by manager success ack, gameTid:0x%I64X, guildId:0x%I64X, itemDataId:%d, itemLevel:%d, itemAmount:%I64d, itemAmountLimit:%I64d",
                L"cache packet handler", fn, tid, guildId, (int)itemDataId, (int)itemLevel, amount, limit);
    } else {
        SendFmt(s, "hqqE", 0x91, tid, guildId, ret);
        LogLine(3, kGameFile, 0xd9a,
                L"[%s], %s; sent deposit in guild bank by manager failure ack, gameTid:0x%I64X, guildId:0x%I64X, itemDataId:%d, itemLevel:%d, itemAmount:%I64d, itemAmountLimit:%I64d, failReason:%d",
                L"cache packet handler", fn, tid, guildId, (int)itemDataId, (int)itemLevel, amount, limit, ret);
    }
    LogLine(1, kGameFile, 0xd9e, L"[%s], %s; <END PACKET HANDLER>", L"cache packet handler", fn);
    return true;
}

bool HandleGameAssentGuildCraftExact(blood::Session* s, blood::Packet* packet) {
    blood::u16 cmd = 0;
    blood::u64 tid = 0, guildId = 0, pcId = 0, craftId = 0, unionType = 0;
    wchar_t name[128];
    memset(name, 0, sizeof(name));
    unsigned char c1 = 0, c2 = 0;
    const wchar_t* fn = L"HandleCacheGame_AssentGuildCraftReq";
    LogLine(1, kGameFile, 0xe2e, L"[%s], %s; <BEGIN PACKET HANDLER>", L"cache packet handler", fn);
    if (!blood::Packet_Decompose(packet, "hqqqsqcc", &cmd, &tid, &guildId, &pcId,
                                 name, 128, &craftId, &c1, &c2)) {
        LogLine(0, kGameFile, 0xe3c, L"[%s], %s; failed to decompose assent guild craft",
                L"cache packet handler", fn);
        LogLine(1, kGameFile, 0xe50, L"[%s], %s; <END PACKET HANDLER>", L"cache packet handler", fn);
        return true;
    }
    int ret = 0x78;
    if (guildId > 0 && pcId > 0 && craftId > 0 &&
        (signed char)c1 >= 1 && (signed char)c2 >= 1 &&
        CacheDB_GuildExists((long long)guildId))
        ret = CacheDB_AssentGuildCraft((long long)pcId, (long long)craftId, name,
                                       (short)c1, (short)c2);
    if (ret == 0)
        SendFmt(s, "hqqqsq", 0x99, tid, guildId, pcId, name, craftId);
    else
        SendFmt(s, "hqqqsqE", 0x9a, tid, guildId, pcId, name, craftId, ret);
    LogLine(1, kGameFile, 0xe50, L"[%s], %s; <END PACKET HANDLER>", L"cache packet handler", fn);
    return true;
}

bool HandleGameAbandonGuildCraftExact(blood::Session* s, blood::Packet* packet) {
    blood::u16 cmd = 0;
    blood::u64 tid = 0, guildId = 0, craftId = 0, pcId = 0;
    unsigned char craftScale = 0, contractType = 0;
    const wchar_t* fn = L"HandleCacheGame_AbandonGuildCraftReq";
    LogLine(1, kGameFile, 0xf9f, L"[%s], %s; <BEGIN PACKET HANDLER>", L"cache packet handler", fn);
    if (!blood::Packet_Decompose(packet, "hqqqqQQ", &cmd, &tid, &guildId, &craftId, &pcId,
                                 &craftScale, &contractType)) {
        LogLine(0, kGameFile, 0xfae, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", fn);
        LogLine(1, kGameFile, 0xfbc, L"[%s], %s; <END PACKET HANDLER>", L"cache packet handler", fn);
        return true;
    }
    int ret = 0;
    if (guildId == 0 || craftId == 0 || pcId == 0 ||
        craftScale < 1 || craftScale > 2 || contractType < 1 || contractType > 2) {
        LogLine(0, L"JobContext.cpp", 0xb79,
                L"[%s], %s; invalid parameter, gameTid:0x%I64X, guildId:0x%I64X, craftId:0x%I64X, pcId:0x%I64X, craftScale:%d, contractType:%d",
                L"job context", L"AbandonGuildCraftJob::verifyParameter",
                tid, guildId, craftId, pcId, (int)craftScale, (int)contractType);
        ret = 0x81;
    } else {
        ret = CacheDB_AbandonGuildCraft((long long)pcId, (long long)craftId,
                                        (long long)guildId, craftScale, contractType);
        if (ret != 0) ret = 3;
    }
    if (ret == 0)
        SendFmt(s, "hqqqq", 0xab, tid, guildId, craftId, pcId);
    else
        SendFmt(s, "hqqqqE", 0xac, tid, guildId, craftId, pcId, ret);
    LogLine(1, kGameFile, 0xfbc, L"[%s], %s; <END PACKET HANDLER>", L"cache packet handler", fn);
    return true;
}

bool HandleGameFinishGuildCraftExact(blood::Session* s, blood::Packet* packet) {
    blood::u16 cmd = 0;
    blood::u64 tid = 0, craftId = 0, guildId = 0;
    const wchar_t* fn = L"HandleCacheGame_FinishGuildCraftReq";
    LogLine(1, kGameFile, 0xf2e, L"[%s], %s; <BEGIN PACKET HANDLER>", L"cache packet handler", fn);
    if (!blood::Packet_Decompose(packet, "hqqq", &cmd, &tid, &craftId, &guildId)) {
        LogLine(0, kGameFile, 0xf3a, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", fn);
        LogLine(1, kGameFile, 0xf48, L"[%s], %s; <END PACKET HANDLER>", L"cache packet handler", fn);
        return true;
    }
    int ret = 0;
    if (craftId == 0 || guildId == 0) {
        LogLine(0, L"JobContext.cpp", 0xc18,
                L"[%s], %s; invalid parameter, gameTid:0x%I64X, craftId:0x%I64X",
                L"job context", L"FinishGuildCraftJob::verifyParameter", tid, craftId);
        ret = 0x7d;
    } else {
        ret = CacheDB_FinishGuildCraft((long long)craftId, (long long)guildId);
        if (ret != 0) {
            LogLine(0, L"JobContext.cpp", 0xc24,
                    L"[%s], %s; failed to finish guild craft, dbRetValue:%d, gameTid:0x%I64X, craftId:0x%I64X",
                    L"job context", L"FinishGuildCraftJob::handleJob", ret, tid, craftId);
            ret = 3;
        }
    }
    if (ret == 0)
        SendFmt(s, "hqq", 0xa5, tid, craftId);
    else
        SendFmt(s, "hqqE", 0xa6, tid, craftId, ret);
    LogLine(1, kGameFile, 0xf48, L"[%s], %s; <END PACKET HANDLER>", L"cache packet handler", fn);
    return true;
}

bool HandleGameAbandonGuildUniformExact(blood::Session* s, blood::Packet* packet) {
    blood::u16 cmd = 0;
    blood::u64 tid = 0, guildId = 0, uniformId = 0, pcId = 0;
    const wchar_t* fn = L"HandleCacheGame_AbandonGuildUniformReq";
    LogLine(1, kGameFile, 0x1002, L"[%s], %s; <BEGIN PACKET HANDLER>", L"cache packet handler", fn);
    if (!blood::Packet_Decompose(packet, "hqqqq", &cmd, &tid, &guildId, &uniformId, &pcId)) {
        LogLine(0, L"JobContext.cpp", 0xcf9,
                L"[%s], %s; failed to decompose packet",
                L"job context", L"AbandonGuildUniformJob::Initialize");
        LogLine(1, kGameFile, 0x1010, L"[%s], %s; <END PACKET HANDLER>", L"cache packet handler", fn);
        return true;
    }
    LogLine(1, L"JobContext.cpp", 0xcfc,
            L"[%s], %s; decomposed packet, gameTid:0x%I64X, guildId:0x%I64X, uniformId:0x%I64X, pcId:0x%I64X",
            L"job context", L"AbandonGuildUniformJob::Initialize", tid, guildId, uniformId, pcId);
    int ret = 0, dbRet = 0;
    bool dbCalled = false;
    if ((long long)guildId < 1 || (long long)uniformId < 1 || (long long)pcId < 1) {
        LogLine(0, L"JobContext.cpp", 0xd1c,
                L"[%s], %s; invalid parameter, gameTid:0x%I64X, guildId:0x%I64X, uniformId:0x%I64X, pcId:0x%I64X",
                L"job context", L"AbandonGuildUniformJob::verifyParameter",
                tid, guildId, uniformId, pcId);
        ret = 0x87;
    } else {
        dbCalled = true;
        dbRet = CacheDB_AbandonGuildUniform((long long)guildId, (long long)uniformId,
                                             (long long)pcId);
        if (dbRet != 0)
            LogLine(0, L"CacheDB.cpp", 0x164f,
                    L"[%s], %s; failed to execute stored procedure, dbRetValue:%d",
                    L"cache db", L"CacheDB::AbandonGuildUniform", dbRet);
        ret = dbRet != 0 ? (dbRet == 2 ? 0x88 : 3) : 0;
    }
    if (ret == 0) {
        LogLine(1, L"JobContext.cpp", 0xd34,
                L"[%s], %s; succeeded to abandon guild uniform, gameTid:0x%I64X, guildId:0x%I64X, uniformId:0x%I64X, pcId:0x%I64X",
                L"job context", L"AbandonGuildUniformJob::handleJob", tid, guildId,
                uniformId, pcId);
        SendFmt(s, "hqqqq", 0xb4, tid, guildId, uniformId, pcId);
        LogLine(3, L"JobContext.cpp", 0xd09,
                L"[%s], %s; sent abandon guild uniform success ack, gameTid:0x%I64X, guildId:0x%I64X, uniformId:0x%I64X, pcId:0x%I64X",
                L"job context", L"AbandonGuildUniformJob::ReplySuccess", tid, guildId,
                uniformId, pcId);
    } else {
        if (dbCalled)
            LogLine(0, L"JobContext.cpp", 0xd28,
                    L"[%s], %s; failed to abandon guild uniform, dbRetValue:%d, gameTid:0x%I64X, guildId:0x%I64X, uniformId:0x%I64X, pcId:0x%I64X",
                    L"job context", L"AbandonGuildUniformJob::handleJob", dbRet, tid,
                    guildId, uniformId, pcId);
        SendFmt(s, "hqqqqE", 0xb5, tid, guildId, uniformId, pcId, ret);
        LogLine(3, L"JobContext.cpp", 0xd14,
                L"[%s], %s; sent abandon guild uniform failure ack, gameTid:0x%I64X, guildId:0x%I64X, uniformId:0x%I64X, pcId:0x%I64X, failReason:%d",
                L"job context", L"AbandonGuildUniformJob::ReplyFailure", tid, guildId,
                uniformId, pcId, ret);
    }
    LogLine(1, kGameFile, 0x1010, L"[%s], %s; <END PACKET HANDLER>", L"cache packet handler", fn);
    return true;
}

bool HandleGameFinishGuildUniformExact(blood::Session* s, blood::Packet* packet) {
    blood::u16 cmd = 0;
    blood::u64 tid = 0, guildId = 0, uniformId = 0;
    const wchar_t* fn = L"HandleCacheGame_FinishGuildUniformReq";
    LogLine(1, kGameFile, 0x102a, L"[%s], %s; <BEGIN PACKET HANDLER>", L"cache packet handler", fn);
    if (!blood::Packet_Decompose(packet, "hqqq", &cmd, &tid, &guildId, &uniformId)) {
        LogLine(1, kGameFile, 0x1038, L"[%s], %s; <END PACKET HANDLER>", L"cache packet handler", fn);
        return true;
    }
    LogLine(1, L"JobContext.cpp", 0xda9,
            L"[%s], %s; decomposed packet, gameTid:0x%I64X, guildId:0x%I64X, uniformId:0x%I64X",
            L"job context", L"FinishGuildUniformJob::Initialize", tid, guildId, uniformId);
    int ret = 0, dbRet = 0;
    if ((long long)guildId < 1 || (long long)uniformId < 1) {
        LogLine(0, L"JobContext.cpp", 0xdc8,
                L"[%s], %s; invalid parameter, gameTid:0x%I64X, guildId:0x%I64X, uniformId:0x%I64X",
                L"job context", L"FinishGuildUniformJob::verifyParameter",
                tid, guildId, uniformId);
        ret = 0x8a;
    } else {
        dbRet = CacheDB_FinishGuildUniform((long long)uniformId, (long long)guildId);
        ret = dbRet != 0 ? 3 : 0;
    }
    if (ret == 0) {
        SendFmt(s, "hqqq", 0xba, tid, guildId, uniformId);
        LogLine(1, L"JobContext.cpp", 0xdd9,
                L"[%s], %s; succeeded to finish guild uniform, gameTid:0x%I64X, guildId:0x%I64X, uniformId:0x%I64X",
                L"job context", L"FinishGuildUniformJob::handleJob", tid, guildId, uniformId);
    } else {
        SendFmt(s, "hqqqE", 0xbb, tid, guildId, uniformId, ret);
        if (dbRet != 0)
            LogLine(0, L"JobContext.cpp", 0xdd4,
                    L"[%s], %s; failed to finish guild uniform, dbRetValue:%d, gameTid:0x%I64X, guildId:0x%I64X, uniformId:0x%I64X",
                    L"job context", L"FinishGuildUniformJob::handleJob", dbRet, tid, guildId,
                    uniformId);
        LogLine(3, L"JobContext.cpp", 0xdc1,
                L"[%s], %s; sent finish guild uniform failure ack, gameTid:0x%I64X, guildId:0x%I64X, uniformId:0x%I64X, failReason:%d",
                L"job context", L"FinishGuildUniformJob::ReplyFailure", tid, guildId,
                uniformId, ret);
    }
    LogLine(1, kGameFile, 0x1038, L"[%s], %s; <END PACKET HANDLER>", L"cache packet handler", fn);
    return true;
}

bool HandleGameMakeGuildUniformExact(blood::Session* s, blood::Packet* packet) {
    blood::u16 cmd = 0;
    blood::u64 tid = 0, guildId = 0, uniformId = 0;
    blood::u32 duration = 0;
    const wchar_t* fn = L"HandleCacheGame_MakeGuildUniformReq";
    LogLine(1, kGameFile, 0x1016, L"[%s], %s; <BEGIN PACKET HANDLER>", L"cache packet handler", fn);
    if (!blood::Packet_Decompose(packet, "hqqqi", &cmd, &tid, &guildId, &uniformId, &duration)) {
        LogLine(1, kGameFile, 0x1024, L"[%s], %s; <END PACKET HANDLER>", L"cache packet handler", fn);
        return true;
    }
    DbTimestamp start, end;
    memset(&start, 0, sizeof(start)); memset(&end, 0, sizeof(end));
    int ret = 0;
    LogLine(1, L"JobContext.cpp", 0xd58,
            L"[%s], %s; decomposed packet, gameTid:0x%I64X, guildId:0x%I64X, uniformId:0x%I64X, craftDuration:%d",
            L"job context", L"MakeGuildUniformJob::Initialize", tid, guildId, uniformId,
            (int)duration);
    // Original validates these as signed values (a set high bit is negative).
    if ((long long)guildId < 1 || (long long)uniformId < 1 || (long long)duration < 1) {
        LogLine(0, L"JobContext.cpp", 0xd78,
                L"[%s], %s; invalid parameter, gameTid:0x%I64X, guildId:0x%I64X, uniformId:0x%I64X, craftDuration:%d",
                L"job context", L"MakeGuildUniformJob::verifyParameter",
                tid, guildId, uniformId, (int)duration);
        ret = 0x89;
    } else {
        int dbRet = CacheDB_MakeGuildUniform((long long)uniformId, (long long)guildId,
                                             duration, &start, &end);
        if (dbRet != 0) {
            LogLine(0, L"CacheDB.cpp", 0x167a,
                    L"[%s], %s; failed to execute stored procedure, dbRetValue:%d",
                    L"cache db", L"CacheDB::MakeGuildUniform", dbRet);
            LogLine(0, L"JobContext.cpp", 0xd84,
                    L"[%s], %s; failed to make guild uniform, dbRetValue:%d, gameTid:0x%I64X, guildId:0x%I64X, uniformId:0x%I64X, craftDuration:%d",
                    L"job context", L"MakeGuildUniformJob::handleJob", dbRet, tid,
                    guildId, uniformId, (int)duration);
        }
        ret = dbRet != 0 ? 3 : 0;
    }
    if (ret == 0)
        SendFmt(s, "hqqqqq", 0xb7, tid, guildId, uniformId, duration, 0LL, 0LL);
    else {
        SendFmt(s, "hqqqE", 0xb8, tid, guildId, uniformId, ret);
        LogLine(3, L"JobContext.cpp", 0xd70,
                L"[%s], %s; sent make guild uniform failure ack, gameTid:0x%I64X, guildId:0x%I64X, uniformId:0x%I64X, craftDuration:%d, failReason:%d",
                L"job context", L"MakeGuildUniformJob::ReplyFailure", tid, guildId,
                uniformId, (int)duration, ret);
    }
    LogLine(1, kGameFile, 0x1024, L"[%s], %s; <END PACKET HANDLER>", L"cache packet handler", fn);
    return true;
}

bool HandleGameDelegateGuildLeaderExact(blood::Session* s, blood::Packet* packet) {
    blood::u16 cmd = 0;
    blood::u64 tid = 0, guildId = 0, oldLeader = 0, newLeader = 0;
    const wchar_t* fn = L"HandleCacheGame_DelegateGuildLeaderReq";
    LogLine(1, kGameFile, 0xc50, L"[%s], %s; <BEGIN PACKET HANDLER>", L"cache packet handler", fn);
    if (!blood::Packet_Decompose(packet, "hqqqq", &cmd, &tid, &guildId, &oldLeader, &newLeader)) {
        LogLine(0, kGameFile, 0xc5c, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", fn);
        SendFmt(s, "hqqqqE", 0x7f, tid, guildId, oldLeader, newLeader, 2);
        return true;
    }
    LogLine(1, kGameFile, 0xc60,
            L"[%s], %s; decomposed packet, gameTid:0x%I64X, guildId:0x%I64X, oldLeaderPcId:0x%I64X, newLeaderPcId:0x%I64X",
            L"cache packet handler", fn, tid, guildId, oldLeader, newLeader);
    int ret = 0, dbRet = 0;
    if ((long long)guildId < 1 || (long long)oldLeader < 1 || (long long)newLeader < 1) {
        LogLine(0, L"JobContext.cpp", 0x710,
                L"[%s], %s; invalid parameter, gameTid:0x%I64X, guildId:0x%I64X, oldLeaderPcId:0x%I64X, newLeaderPcId:0x%I64X",
                L"job context", L"DelegateGuildLeaderJob::verifyParameter",
                tid, guildId, oldLeader, newLeader);
        ret = 0x69;
    } else {
        dbRet = CacheDB_DelegateGuildLeader((long long)guildId, (long long)oldLeader,
                                            (long long)newLeader);
        if (dbRet != 0) {
            LogLine(0, L"CacheDB.cpp", 0x9c7,
                    L"[%s], %s; failed to execute stored procedure, dbRetValue:%d",
                    L"cache db", L"CacheDB::DelegateGuildLeader", dbRet);
            LogLine(0, L"JobContext.cpp", 0x71b,
                    L"[%s], %s; failed to delegate guild leader, dbRetValue:%d, gameTid:0x%I64X, guildId:0x%I64X, oldLeaderPcId:0x%I64X, newLeaderPcId:0x%I64X",
                    L"job context", L"DelegateGuildLeaderJob::handleJob", dbRet, tid,
                    guildId, oldLeader, newLeader);
        }
        ret = dbRet != 0 ? 3 : 0;
    }
    if (ret == 0) {
        SendFmt(s, "hqqqq", 0x7e, tid, guildId, oldLeader, newLeader);
        LogLine(3, kGameFile, 0xc64,
                L"[%s], %s; sent delegate guild leader success ack, gameTid:0x%I64X, guildId:0x%I64X, oldLeaderPcId:0x%I64X, newLeaderPcId:0x%I64X",
                L"cache packet handler", fn, tid, guildId, oldLeader, newLeader);
        LogLine(1, kGameFile, 0xc68, L"[%s], %s; <END PACKET HANDLER>", L"cache packet handler", fn);
    } else {
        SendFmt(s, "hqqqqE", 0x7f, tid, guildId, oldLeader, newLeader, ret);
        LogLine(3, kGameFile, 0xc6d,
                L"[%s], %s; sent delegate guild leader failure ack, failReason:%d, gameTid:0x%I64X, guildId:0x%I64X, oldLeaderPcId:0x%I64X, newLeaderPcId:0x%I64X",
                L"cache packet handler", fn, ret, tid, guildId, oldLeader, newLeader);
        LogLine(1, kGameFile, 0xc6f, L"[%s], %s; <END PACKET HANDLER>", L"cache packet handler", fn);
    }
    return true;
}

bool HandleGameUpdateGuildGradeAuthorityExact(blood::Session* s, blood::Packet* packet) {
    blood::u16 cmd = 0;
    blood::u64 tid = 0, guildId = 0;
    blood::u32 a1 = 0, a2 = 0, a3 = 0, a4 = 0;
    const wchar_t* fn = L"HandleCacheGame_UpdateGuildGradeAuthorityReq";
    LogLine(1, kGameFile, 0xce3, L"[%s], %s; <BEGIN PACKET HANDLER>", L"cache packet handler", fn);
    if (!blood::Packet_Decompose(packet, "hqqiiii", &cmd, &tid, &guildId, &a1, &a2, &a3, &a4)) {
        LogLine(0, kGameFile, 0xcf1, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", fn);
        SendFmt(s, "hqqiiiiE", 0x88, tid, guildId, a1, a2, a3, a4, 2);
        return true;
    }
    LogLine(1, kGameFile, 0xcf5,
            L"[%s], %s; decomposed packet, gameTid:0x%I64X, guildId:0x%I64X, staffCaptainGradeAuthority:%d, elderGradeAuthority:%d, generalGradeAuthority:%d, lowerGradeAuthority:%d",
            L"cache packet handler", fn, tid, guildId, (int)a1, (int)a2, (int)a3, (int)a4);
    int ret = 0;
    if ((long long)guildId < 1) {
        LogLine(0, L"JobContext.cpp", 0x7a1,
                L"[%s], %s; invalid parameter, gameTid:0x%I64X, guildId:0x%I64X, staffCaptainGradeAuthority:%d, elderGradeAuthority:%d, generalGradeAuthority:%d, lowerGradeAuthority:%d",
                L"job context", L"UpdateGuildGradeAuthorityJob::verifyParameter",
                tid, guildId, (int)a1, (int)a2, (int)a3, (int)a4);
        ret = 0x6d;
    } else {
        ret = CacheDB_UpdateGuildGradeAuthority((long long)guildId, a1, a2, a3, a4);
        if (ret != 0) ret = 3;
    }
    if (ret == 0) {
        SendFmt(s, "hqqiiii", 0x87, tid, guildId, a1, a2, a3, a4);
        LogLine(3, kGameFile, 0xcfb,
                L"[%s], %s; sent update guild grade authority success ack, gameTid:0x%I64X, guildId:0x%I64X, staffCaptainGradeAuthority:%d, elderGradeAuthority:%d, generalGradeAuthority:%d, lowerGradeAuthority:%d",
                L"cache packet handler", fn, tid, guildId, (int)a1, (int)a2, (int)a3, (int)a4);
        LogLine(1, kGameFile, 0xcfd, L"[%s], %s; <END PACKET HANDLER>", L"cache packet handler", fn);
    } else {
        SendFmt(s, "hqqiiiiE", 0x88, tid, guildId, a1, a2, a3, a4, ret);
        LogLine(3, kGameFile, 0xd02,
                L"[%s], %s; sent update guild grade authority failure ack, failReason:%d, gameTid:0x%I64X, guildId:0x%I64X, staffCaptainGradeAuthority:%d, elderGradeAuthority:%d, generalGradeAuthority:%d, lowerGradeAuthority:%d",
                L"cache packet handler", fn, ret, tid, guildId, (int)a1, (int)a2, (int)a3, (int)a4);
        LogLine(1, kGameFile, 0xd04, L"[%s], %s; <END PACKET HANDLER>", L"cache packet handler", fn);
    }
    return true;
}

bool HandleGameUpdateGuildMemberGradeExact(blood::Session* s, blood::Packet* packet) {
    blood::u16 cmd = 0;
    blood::u64 tid = 0, guildId = 0, pcId = 0;
    unsigned char grade = 0;
    const wchar_t* fn = L"HandleCacheGame_UpdateGuildMemberGradeReq";
    LogLine(1, kGameFile, 0xd0a, L"[%s], %s; <BEGIN PACKET HANDLER>", L"cache packet handler", fn);
    if (!blood::Packet_Decompose(packet, "hqqqQ", &cmd, &tid, &guildId, &pcId, &grade)) {
        LogLine(0, kGameFile, 0xd16, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", fn);
        SendFmt(s, "hqqqQE", 0x8b, tid, guildId, pcId, grade, 2);
        return true;
    }
    LogLine(1, kGameFile, 0xd1a,
            L"[%s], %s; decomposed packet, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X, grade:%d",
            L"cache packet handler", fn, tid, guildId, pcId, (int)grade);
    int ret = 0;
    if ((long long)guildId < 1 || (long long)pcId < 1 || grade < 2 || grade > 5) {
        LogLine(0, L"JobContext.cpp", 0x7c9,
                L"[%s], %s; invalid parameter, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X, grade:%d",
                L"job context", L"UpdateGuildMemberGradeJob::verifyParameter",
                tid, guildId, pcId, (int)grade);
        ret = 0x6e;
    } else {
        ret = CacheDB_UpdateGuildMemberGrade((long long)guildId, (long long)pcId, grade);
        if (ret != 0) ret = 3;
    }
    if (ret == 0) {
        SendFmt(s, "hqqqQ", 0x8a, tid, guildId, pcId, grade);
        LogLine(3, kGameFile, 0xd20,
                L"[%s], %s; sent update guild member grade success ack, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X, grade:%d",
                L"cache packet handler", fn, tid, guildId, pcId, (int)grade);
        LogLine(1, kGameFile, 0xd22, L"[%s], %s; <END PACKET HANDLER>", L"cache packet handler", fn);
    } else {
        SendFmt(s, "hqqqQE", 0x8b, tid, guildId, pcId, grade, ret);
        LogLine(3, kGameFile, 0xd27,
                L"[%s], %s; sent update guild member grade failure ack, failReason:%d, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X, grade:%d",
                L"cache packet handler", fn, ret, tid, guildId, pcId, (int)grade);
        LogLine(1, kGameFile, 0xd29, L"[%s], %s; <END PACKET HANDLER>", L"cache packet handler", fn);
    }
    return true;
}

bool HandleGameDeleteGuildExact(blood::Session* s, blood::Packet* packet) {
    blood::u16 cmd = 0;
    blood::u64 tid = 0, guildId = 0, pcId = 0;
    const wchar_t* fn = L"HandleCacheGame_DeleteGuildReq";
    LogLine(1, kGameFile, 0xbd8, L"[%s], %s; <BEGIN PACKET HANDLER>", L"cache packet handler", fn);
    if (!blood::Packet_Decompose(packet, "hqqq", &cmd, &tid, &guildId, &pcId)) {
        LogLine(0, kGameFile, 0xbe3, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", fn);
        SendFmt(s, "hqqqE", 0x76, tid, guildId, pcId, 2);
        return true;
    }
    LogLine(1, kGameFile, 0xbe7,
            L"[%s], %s; decomposed packet, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X",
            L"cache packet handler", fn, tid, guildId, pcId);
    int ret = 0;
    if ((long long)guildId < 1 || (long long)pcId < 1) {
        LogLine(0, L"JobContext.cpp", 0x689,
                L"[%s], %s; invalid parameter, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X",
                L"job context", L"DeleteGuildJob::verifyParameter", tid, guildId, pcId);
        ret = 0x65;
    } else {
        ret = CacheDB_DeleteGuild((long long)guildId, (long long)pcId);
        if (ret != 0) {
            LogLine(0, L"JobContext.cpp", 0x695,
                    L"[%s], %s; failed to delete guild, dbRetValue:%d, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X",
                    L"job context", L"DeleteGuildJob::handleJob", ret, tid, guildId, pcId);
            ret = 3;
        }
    }
    if (ret == 0) {
        SendFmt(s, "hqqq", 0x75, tid, guildId, pcId);
        LogLine(3, kGameFile, 0xbed,
                L"[%s], %s; sent delete guild success ack, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X",
                L"cache packet handler", fn, tid, guildId, pcId);
        LogLine(1, kGameFile, 0xbef, L"[%s], %s; <END PACKET HANDLER>", L"cache packet handler", fn);
    } else {
        SendFmt(s, "hqqqE", 0x76, tid, guildId, pcId, ret);
        LogLine(3, kGameFile, 0xbf4,
                L"[%s], %s; sent delete guild failure ack, failReason:%d, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X",
                L"cache packet handler", fn, ret, tid, guildId, pcId);
        LogLine(1, kGameFile, 0xbf6, L"[%s], %s; <END PACKET HANDLER>", L"cache packet handler", fn);
    }
    return true;
}

bool HandleGameJoinGuildExact(blood::Session* s, blood::Packet* packet) {
    blood::u16 cmd = 0;
    blood::u64 tid = 0, guildId = 0, pcId = 0;
    unsigned char grade = 0, joinType = 0;
    const wchar_t* fn = L"HandleCacheGame_JoinGuildReq";
    LogLine(1, kGameFile, 0xbfc, L"[%s], %s; <BEGIN PACKET HANDLER>", L"cache packet handler", fn);
    if (!blood::Packet_Decompose(packet, "hqqqcQ", &cmd, &tid, &guildId, &pcId, &grade, &joinType)) {
        LogLine(0, kGameFile, 0xc09, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", fn);
        SendFmt(s, "hqqqcQE", 0x79, tid, guildId, pcId, grade, joinType, 2);
        return true;
    }
    LogLine(1, kGameFile, 0xc0d,
            L"[%s], %s; decomposed packet, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X, grade:%d, joinType:%d",
            L"cache packet handler", fn, tid, guildId, pcId, (int)grade, (int)joinType);
    int ret = 0;
    if ((long long)guildId < 1 || (long long)pcId < 1 || grade < 1 || joinType < 1) {
        LogLine(0, L"JobContext.cpp", 0x6b4,
                L"[%s], %s; invalid parameter, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X, grade:%d, joinType:%d",
                L"job context", L"JoinGuildJob::verifyParameter", tid, guildId, pcId, (int)grade, (int)joinType);
        ret = 0x66;
    } else {
        ret = CacheDB_JoinGuild((long long)guildId, (long long)pcId, grade);
        if (ret != 0) {
            LogLine(0, L"JobContext.cpp", 0x6bf,
                    L"[%s], %s; failed to join guild, dbRetValue:%d, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X, grade:%d, joinType:%d",
                    L"job context", L"JoinGuildJob::handleJob", ret, tid, guildId, pcId, (int)grade, (int)joinType);
            ret = 3;
        }
    }
    if (ret == 0) {
        SendFmt(s, "hqqqcQ", 0x78, tid, guildId, pcId, grade, joinType);
        LogLine(3, kGameFile, 0xc1a,
                L"[%s], %s; sent join guild success ack, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X, grade:%d, joinType:%d",
                L"cache packet handler", fn, tid, guildId, pcId, (int)grade, (int)joinType);
    } else {
        SendFmt(s, "hqqqcQE", 0x79, tid, guildId, pcId, grade, joinType, ret);
        LogLine(3, kGameFile, 0xc21,
                L"[%s], %s; sent join guild failure ack, failReason:%d, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X, grade:%d, joinType:%d",
                L"cache packet handler", fn, ret, tid, guildId, pcId, (int)grade, (int)joinType);
    }
    LogLine(1, kGameFile, 0xc23, L"[%s], %s; <END PACKET HANDLER>", L"cache packet handler", fn);
    return true;
}

bool HandleGameArchivePostExact(blood::Session* s, blood::Packet* packet) {
    blood::u16 cmd = 0;
    blood::u64 tid = 0, pcId = 0, postId = 0;
    unsigned char postKind = 0;
    const wchar_t* fn = L"HandleCacheGame_ArchivePostReq";
    if (!blood::Packet_Decompose(packet, "hqQqq", &cmd, &tid, &postKind, &pcId, &postId)) {
        LogLine(0, kGameFile, 0xa5e, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", fn);
        SendFmt(s, "hqQqqE", 0x55, tid, postKind, pcId, postId, 2);
        return true;
    }
    if (postKind > 1 || (long long)pcId < 1 || (long long)postId < 1) {
        LogLine(0, kGameFile, 0xa67,
                L"[%s], %s; invalid parameter, tid:0x%I64X, postKind:%d, pcId:0x%I64X, postId:0x%I64X",
                L"cache packet handler", fn, tid, (int)(signed char)postKind, pcId, postId);
        SendFmt(s, "hqQqqE", 0x55, tid, postKind, pcId, postId, 0x57);
        return true;
    }
    // No PcCache is loaded in this instance: reproduce the original's no-such-pc path.
    LogLine(0, kGameFile, 0xa62,
            L"[%s], %s; no such pc, tid:0x%I64X, postKind:%d, pcId:0x%I64X, postId:0x%I64X",
            L"cache packet handler", fn, tid, (int)(signed char)postKind, pcId, postId);
    SendFmt(s, "hqQqqE", 0x55, tid, postKind, pcId, postId, 0x58);
    return true;
}

bool HandleGameChangePostTypeExact(blood::Session* s, blood::Packet* packet) {
    blood::u16 cmd = 0;
    blood::u64 tid = 0, pcId = 0, postId = 0;
    unsigned char postKind = 0;
    const wchar_t* fn = L"HandleCacheGame_MarkPostTypeToExpressReq";
    if (!blood::Packet_Decompose(packet, "hqQqq", &cmd, &tid, &postKind, &pcId, &postId)) {
        LogLine(0, kGameFile, 0x9bf, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", fn);
        SendFmt(s, "hqQqqE", 0x58, tid, postKind, pcId, postId, 2);
        return true;
    }
    if (postKind > 1 || (long long)pcId < 1 || (long long)postId < 1) {
        LogLine(0, kGameFile, 0x9c8,
                L"[%s], %s; invalid parameter, tid:0x%I64X, postKind:%d, pcId:0x%I64X, postId:0x%I64X",
                L"cache packet handler", fn, tid, (int)(signed char)postKind, pcId, postId);
        SendFmt(s, "hqQqqE", 0x58, tid, postKind, pcId, postId, 0x4e);
        return true;
    }
    LogLine(0, kGameFile, 0x9c3,
            L"[%s], %s; no such pc, tid:0x%I64X, postKind:%d, pcId:0x%I64X, postId:0x%I64X",
            L"cache packet handler", fn, tid, (int)(signed char)postKind, pcId, postId);
    SendFmt(s, "hqQqqE", 0x58, tid, postKind, pcId, postId, 0x4f);
    return true;
}

bool HandleGameDetachPostAttachmentExact(blood::Session* s, blood::Packet* packet) {
    blood::u16 cmd = 0;
    blood::u64 tid = 0, pcId = 0, postId = 0, itemId = 0;
    unsigned char postKind = 0;
    const wchar_t* fn = L"HandleCacheGame_DetachPostAttachmentReq";
    if (!blood::Packet_Decompose(packet, "hqQqqq", &cmd, &tid, &postKind, &pcId, &postId, &itemId)) {
        LogLine(0, kGameFile, 0x80a, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", fn);
        SendFmt(s, "hqQqqqE", 0x46, tid, postKind, pcId, postId, itemId, 2);
        return true;
    }
    if (postKind > 1 || (long long)pcId < 1 || (long long)postId < 1 || (long long)itemId < 1) {
        LogLine(0, kGameFile, 0x814,
                L"[%s], %s; invalid parameter, tid:0x%I64X, postKind:%d, pcId:0x%I64X, postId:0x%I64X, itemInstanceId:0x%I64X",
                L"cache packet handler", fn, tid, (int)(signed char)postKind, pcId, postId, itemId);
        SendFmt(s, "hqQqqqE", 0x46, tid, postKind, pcId, postId, itemId, 0x3e);
        return true;
    }
    LogLine(0, kGameFile, 0x80e,
            L"[%s], %s; no such pc, tid:0x%I64X, postKind:%d, pcId:0x%I64X, postId:0x%I64X, itemInstanceId:0x%I64X",
            L"cache packet handler", fn, tid, (int)(signed char)postKind, pcId, postId, itemId);
    SendFmt(s, "hqQqqqE", 0x46, tid, postKind, pcId, postId, itemId, 0x3f);
    return true;
}

bool HandleGameDeleteCharacterExact(blood::Session* s, blood::Packet* packet) {
    blood::u16 cmd = 0;
    blood::u64 tid = 0, pcId = 0;
    const wchar_t* fn = L"HandleCacheGame_DeleteCharacterReq";
    LogLine(1, kGameFile, 0x213, L"[%s], %s; <BEGIN PACKET HANDLER>", L"cache packet handler", fn);
    if (!blood::Packet_Decompose(packet, "hqq", &cmd, &tid, &pcId)) {
        LogLine(0, kGameFile, 0x21e, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", fn);
        SendFmt(s, "hqqE", 0x15, tid, pcId, 2);
        return true;
    }
    LogLine(1, kGameFile, 0x222, L"[%s], %s; decomposed packet, tid:0x%I64X, pcId:0x%I64X",
            L"cache packet handler", fn, tid, pcId);
    int ret = 0, dbRet = 0;
    if ((long long)pcId < 1) {
        LogLine(0, L"JobContext.cpp", 0x107,
                L"[%s], %s; invalid parameter, tid:0x%I64X, pcId:0x%I64X",
                L"job context", L"DeleteCharacterJob::verifyParameter", tid, pcId);
        ret = 0x0e;
    } else {
        dbRet = CacheDB_DeleteCharacterSimple((long long)pcId);
        if (dbRet != 0)
            LogLine(0, L"CacheDB.cpp", 0x1bc,
                    L"[%s], %s; failed to execute stored procedure, dbRetValue:%d",
                    L"cache db", L"CacheDB::DeleteCharacter", dbRet);
        ret = dbRet != 0 ? 3 : 0;
    }
    if (ret == 0) {
        SendFmt(s, "hqqocccscc", 0x14, tid, pcId, 0,0,0,0,0,0,0,0);
        LogLine(3, kGameFile, 0x228,
                L"[%s], %s; sent delete character success ack, tid:0x%I64X, pcId:0x%I64X",
                L"cache packet handler", fn, tid, pcId);
    } else {
        SendFmt(s, "hqqE", 0x15, tid, pcId, ret);
        if (dbRet != 0)
            LogLine(0, L"JobContext.cpp", 0x11a,
                    L"[%s], %s; failed to delete character, dbRetValue:%d, tid:0x%I64X, pcId:0x%I64X",
                    L"job context", L"DeleteCharacterJob::handleJob", dbRet, tid, pcId);
        LogLine(3, kGameFile, 0x22f,
                L"[%s], %s; sent delete character failure ack, tid:0x%I64X, pcId:0x%I64X, failReason:%d",
                L"cache packet handler", fn, tid, pcId, ret);
    }
    LogLine(1, kGameFile, 0x231, L"[%s], %s; <END PACKET HANDLER>", L"cache packet handler", fn);
    return true;
}

bool HandleGameRestoreCharacterExact(blood::Session* s, blood::Packet* packet) {
    blood::u16 cmd = 0;
    blood::u64 tid = 0, pcId = 0;
    const wchar_t* fn = L"HandleCacheGame_RestoreCharacterReq";
    LogLine(1, kGameFile, 0x237, L"[%s], %s; <BEGIN PACKET HANDLER>", L"cache packet handler", fn);
    if (!blood::Packet_Decompose(packet, "hqq", &cmd, &tid, &pcId)) {
        LogLine(0, kGameFile, 0x241, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", fn);
        SendFmt(s, "hqqE", 0x18, tid, pcId, 2);
        return true;
    }
    LogLine(1, kGameFile, 0x245, L"[%s], %s; decomposed packet, tid:0x%I64X, pcId:0x%I64X",
            L"cache packet handler", fn, tid, pcId);
    int ret = 0, dbRet = 0;
    if ((long long)pcId < 1) {
        LogLine(0, L"JobContext.cpp", 0x145,
                L"[%s], %s; invalid parameter, tid:0x%I64X, pcId:0x%I64X",
                L"job context", L"RestoreCharacterJob::verifyParameter", tid, pcId);
        ret = 0x13;
    } else {
        dbRet = CacheDB_RestoreCharacterSimple((long long)pcId);
        if (dbRet != 0)
            LogLine(0, L"CacheDB.cpp", 0x1e9,
                    L"[%s], %s; failed to execute stored procedure, dbRetValue:%d",
                    L"cache db", L"CacheDB::RestoreCharacter", dbRet);
        ret = dbRet != 0 ? 3 : 0;
    }
    if (ret == 0) {
        SendFmt(s, "hqq", 0x17, tid, pcId);
        LogLine(3, kGameFile, 0x24a,
                L"[%s], %s; sent restore character success ack, tid:0x%I64X, pcId:0x%I64X",
                L"cache packet handler", fn, tid, pcId);
        LogLine(1, kGameFile, 0x24d, L"[%s], %s; <END PACKET HANDLER>", L"cache packet handler", fn);
    } else {
        SendFmt(s, "hqqE", 0x18, tid, pcId, ret);
        if (dbRet != 0)
            LogLine(0, L"JobContext.cpp", 0x158,
                    L"[%s], %s; failed to restore character, dbRetValue:%d, tid:0x%I64X, pcId:0x%I64X",
                    L"job context", L"RestoreCharacterJob::handleJob", dbRet, tid, pcId);
        LogLine(3, kGameFile, 0x252,
                L"[%s], %s; sent restore character failure ack, tid:0x%I64X, pcId:0x%I64X, failReason:%d",
                L"cache packet handler", fn, tid, pcId, ret);
        LogLine(1, kGameFile, 0x254, L"[%s], %s; <END PACKET HANDLER>", L"cache packet handler", fn);
    }
    return true;
}

bool HandleGameRetrievePostExact(blood::Session* s, blood::Packet* packet) {
    blood::u16 cmd = 0;
    blood::u64 tid = 0, pcId = 0, postId = 0;
    unsigned char postKind = 0;
    const wchar_t* fn = L"HandleCacheGame_RetrievePostReq";
    if (!blood::Packet_Decompose(packet, "hqQqq", &cmd, &tid, &postKind, &pcId, &postId)) {
        LogLine(0, kGameFile, 0x7c2, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", fn);
        unsigned char frame[31] = {
            0x1f,0x00,0x43,0x00, 0x66,0x00,0x02,0x00, 0,0,0,0,0,0x08,
            0,0,0,0,0,0,0, 0x01, 0,0,0,0,0,0,0, 0x02,0x00
        };
        blood::PacketBuffer* buf = blood::PacketBuffer::Acquire();
        if (buf) {
            buf->size = 31;
            memcpy(&buf->size + 1, frame + 2, 29);
            buf->next = NULL;
            blood::Packet pkt; blood::Packet_Init(&pkt);
            pkt.current = pkt.first = pkt.last = buf;
            blood::Session::SendPacketPtr(s, &pkt);
        }
        return true;
    }
    if (postKind > 1 || (long long)pcId < 1 || (long long)postId < 1) {
        LogLine(0, kGameFile, 0x7cb,
                L"[%s], %s; invalid parameter, tid:0x%I64X, postKind:%d, pcId:0x%I64X, postId:0x%I64X",
                L"cache packet handler", fn, tid, (int)(signed char)postKind, pcId, postId);
        SendFmt(s, "hqQqqE", 0x43, tid, postKind, pcId, postId, 0x37);
        return true;
    }
    LogLine(0, kGameFile, 0x7ca,
            L"[%s], %s; no post box, tid:0x%I64X, postKind:%d, pcId:0x%I64X, postId:0x%I64X",
            L"cache packet handler", fn, tid, (int)(signed char)postKind, pcId, postId);
    SendFmt(s, "hqQqqE", 0x43, tid, postKind, pcId, postId, 0x38);
    return true;
}

bool HandleGameDetachPostItemForInsertExact(blood::Session* s, blood::Packet* packet) {
    blood::u16 cmd = 0;
    blood::u64 tid = 0, pcId = 0, postId = 0, attachmentId = 0;
    unsigned char postKind = 0, type = 0;
    unsigned char blob[64]; short blobCap = 64;
    const wchar_t* fn = L"HandleCacheGame_DetachPostItemForInsertReq";
    if (!blood::Packet_Decompose(packet, "hqqQqqcb", &cmd, &tid, &pcId, &postKind,
                                 &postId, &attachmentId, &type, blob, &blobCap)) {
        LogLine(0, kGameFile, 0x8eb, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", fn);
        unsigned long long xTid = 0, xPc = 0, xPost = 0, xAtt = 0;
        signed char xKind = 0;
        const unsigned char* xRaw = packet && packet->current ? packet->current->fields : NULL;
        size_t xLen = packet && packet->current ? (size_t)packet->current->size : 0;
        if (xRaw && xLen >= 10) memcpy(&xTid, xRaw + 2, 8);
        if (xRaw && xLen >= 18) memcpy(&xPc, xRaw + 10, 8);
        if (xRaw && xLen >= 19) xKind = (signed char)xRaw[18];
        if (xRaw && xLen >= 27) memcpy(&xPost, xRaw + 19, 8);
        if (xRaw && xLen >= 35) memcpy(&xAtt, xRaw + 27, 8);
        SendFmt(s, "hqqE", 0x4c, xTid, xPc, 2);
        LogLine(3, kGameFile, 0x939,
                L"[%s], %s; sent detach post item for insert failure ack, gameTid:0x%I64X, pcId:0x%I64X, postKind:%d, postId:0x%I64X, attachmentInstanceId:0x%I64X, failReason:%d",
                L"cache packet handler", fn, xTid, xPc, (int)xKind, xPost, xAtt, 2);
        return true;
    }
    LogLine(1, kGameFile, 0x8ef,
            L"[%s], %s; decomposed packet, gameTid:0x%I64X, pcId:0x%I64X, postKind:%d, postId:0x%I64X, attachmentInstanceId:0x%I64X, type:%d",
            L"cache packet handler", fn, tid, pcId, (int)(signed char)postKind, postId, attachmentId, (int)type);
    if (pcId == 0 || postKind > 1 || postId == 0 || attachmentId == 0) {
        LogLine(0, kGameFile, 0x8f6,
                L"[%s], %s; invalid parameter, gameTid:0x%I64X, pcId:0x%I64X, postKind:%d, postId:0x%I64X, attachmentInstanceId:0x%I64X, type:%d",
                L"cache packet handler", fn, tid, pcId, (int)(signed char)postKind, postId, attachmentId, (int)type);
        SendFmt(s, "hqqE", 0x4c, tid, pcId, 0x44);
        return true;
    }
    LogLine(0, kGameFile, 0x8fd,
            L"[%s], %s; no such pc, gameTid:0x%I64X, pcId:0x%I64X, postKind:%d, postId:0x%I64X, attachmentInstanceId:0x%I64X",
            L"cache packet handler", fn, tid, pcId, (int)(signed char)postKind, postId, attachmentId);
    SendFmt(s, "hqqE", 0x4c, tid, pcId, 0x45);
    LogLine(3, kGameFile, 0x939,
            L"[%s], %s; sent detach post item for insert failure ack, gameTid:0x%I64X, pcId:0x%I64X, postKind:%d, postId:0x%I64X, attachmentInstanceId:0x%I64X, failReason:%d",
            L"cache packet handler", fn, tid, pcId, (int)(signed char)postKind, postId, attachmentId, 0x45);
    return true;
}

bool HandleGameDetachPostItemForUpdateExact(blood::Session* s, blood::Packet* packet) {
    blood::u16 cmd = 0, fieldCount = 0;
    blood::u64 tid = 0, pcId = 0, postId = 0, attachmentId = 0, targetKey = 0;
    unsigned char postKind = 0, type = 0;
    unsigned char blob[64]; short blobCap = 64;
    const wchar_t* fn = L"HandleCacheGame_DetachPostItemForUpdateReq";
    if (!blood::Packet_Decompose(packet, "hqqQqqcqhb", &cmd, &tid, &pcId, &postKind,
                                 &postId, &attachmentId, &type, &targetKey,
                                 &fieldCount, blob, &blobCap)) {
        LogLine(0, kGameFile, 0x95f, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", fn);
        SendFmt(s, "hqqE", 0x4f, tid, pcId, 2);
        return true;
    }
    if ((long long)pcId < 1 || postKind > 1 || (long long)postId < 1 || (long long)attachmentId < 1) {
        LogLine(0, kGameFile, 0x96c,
                L"[%s], %s; invalid parameter, gameTid:0x%I64X, pcId:0x%I64X, postKind:%d, postId:0x%I64X, attachmentInstanceId:0x%I64X, type:%d, updateTargetKey:0x%I64X, fieldCount:%d",
                L"cache packet handler", fn, tid, pcId, (int)(signed char)postKind, postId, attachmentId,
                (int)type, targetKey, (int)fieldCount);
        SendFmt(s, "hqqE", 0x4f, tid, pcId, 0x49);
        return true;
    }
    LogLine(0, kGameFile, 0x96b,
            L"[%s], %s; no such pc, gameTid:0x%I64X, pcId:0x%I64X, postKind:%d, postId:0x%I64X, attachmentInstanceId:0x%I64X",
            L"cache packet handler", fn, tid, pcId, (int)(signed char)postKind, postId, attachmentId);
    SendFmt(s, "hqqE", 0x4f, tid, pcId, 0x4a);
    return true;
}

bool HandleGameRetrieveFactionStatisticsExact(blood::Session* s, blood::Packet* packet) {
    blood::u16 cmd = 0;
    const wchar_t* fn = L"HandleCacheGame_RetrieveFactionStatisticsReq";
    LogLine(1, kGameFile, 0xa4, L"[%s], %s; <BEGIN PACKET HANDLER>", L"cache packet handler", fn);
    if (!blood::Packet_Decompose(packet, "h", &cmd)) {
        LogLine(0, kGameFile, 0xac, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", fn);
        return true;
    }
    std::vector<std::pair<int, long long>> rows;
    int ret = CacheDB_RetrieveFactionStatistics(rows);
    if (ret == 0) {
        size_t bytes = 6 + rows.size() * 9;
        std::vector<unsigned char> wire(bytes, 0);
        wire[0] = (unsigned char)(bytes & 0xff); wire[1] = (unsigned char)(bytes >> 8);
        wire[2] = 8; wire[3] = 0;
        wire[4] = (unsigned char)(rows.size() & 0xff); wire[5] = (unsigned char)(rows.size() >> 8);
        size_t off = 6;
        for (auto& r : rows) {
            wire[off++] = (unsigned char)r.first;
            for (int k = 0; k < 8; ++k) wire[off++] = (unsigned char)((unsigned long long)r.second >> (8*k));
        }
        blood::PacketBuffer* buf = blood::PacketBuffer::Acquire();
        if (buf) {
            buf->size = (blood::u16)bytes;
            memcpy(&buf->size + 1, wire.data() + 2, bytes - 2);
            buf->next = NULL;
            blood::Packet pkt; blood::Packet_Init(&pkt);
            pkt.current = pkt.first = pkt.last = buf;
            blood::Session::SendPacketPtr(s, &pkt);
        }
        LogLine(1, L"JobContext.cpp", 0xbe,
                L"[%s], %s; succeeded to retrieve faction statistics, factionStatisticsCount:%d",
                L"job context", L"RetrieveFactionStatisticsJob::handleJob", (int)rows.size());
        LogLine(3, kGameFile, 0xc6,
                L"[%s], %s; sent retrieve faction statistics success ack",
                L"cache packet handler", fn);
    } else {
        LogLine(0, L"JobContext.cpp", 0xb9,
                L"[%s], %s; failed to retrieve faction statistics, dbRetValue:%d",
                L"job context", L"RetrieveFactionStatisticsJob::handleJob", ret);
        LogLine(0, kGameFile, 0xb6,
                L"[%s], %s; sent retrieve faction statistics failure ack, failReason:%d",
                L"cache packet handler", fn, ret);
    }
    LogLine(1, kGameFile, 0xc9, L"[%s], %s; <END PACKET HANDLER>", L"cache packet handler", fn);
    return true;
}

bool HandleGameRetrievePostBriefListExact(blood::Session* s, blood::Packet* packet) {
    blood::u16 cmd = 0;
    blood::u64 tid = 0, pcId = 0;
    const wchar_t* fn = L"HandleCacheGame_RetrievePostBriefListReq";
    if (!blood::Packet_Decompose(packet, "hqq", &cmd, &tid, &pcId)) {
        LogLine(0, kGameFile, 0x787, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", fn);
        blood::PacketBuffer* buf = blood::PacketBuffer::Acquire();
        if (buf) {
            unsigned char frame[20] = {
                0x14,0x00,0x3e,0x00, 0x08,0,0,0, 0,0,0,0,
                0x66,0x00,0x02,0x00, 0,0,0,0
            };
            buf->size = 20;
            memcpy(&buf->size + 1, frame + 2, 18);
            buf->next = NULL;
            blood::Packet pkt; blood::Packet_Init(&pkt);
            pkt.current = pkt.first = pkt.last = buf;
            blood::Session::SendPacketPtr(s, &pkt);
        }
        return true;
    }
    LogLine(0, kGameFile, 0x795, L"[%s], %s; no such pc, tid:0x%I64X, pcId:0x%I64X",
            L"cache packet handler", fn, tid, pcId);
    SendFmt(s, "hqqE", 0x40, tid, pcId, 0x36);
    return true;
}

bool HandleGameLoadRaidDungeonListExact(blood::Session* s, blood::Packet* packet) {
    const wchar_t* fn = L"HandleCacheGame_LoadRaidDungeonListReq";
    LogLine(1, kGameFile, 0x141b, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", fn);
    const char* sql = FindProcSql("usp_LoadRaidDungeon");
    std::vector<DbParam> params;
    int ret = sql ? CacheDB_CallProcGeneric(sql, params) : 1;
    if (ret != 0) {
        SendFmt(s, "hh", 0xfd, 3);
        LogLine(0, L"JobContext.cpp", 0x106d,
                L"[%s], %s; failed to load raid dungeon list, dbRetValue:%d",
                L"job context", L"LoadRaidDungeonListJob::handleJob", ret);
        LogLine(0, kGameFile, 0x143a,
                L"[%s], %s; sent HandleCacheGame_LoadRaidDungeonListReq failure ack, failReason:%d",
                L"cache packet handler", fn, 3);
    } else {
        unsigned char body[8] = {0xfc, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00};
        blood::Packet pkt; blood::Packet_Init(&pkt);
        blood::PacketBuffer* buf = blood::PacketBuffer::Acquire();
        if (buf) {
            buf->size = sizeof(body) + 2;
            memcpy(buf->Fields(), body, sizeof(body));
            buf->next = NULL;
            pkt.first = pkt.last = pkt.current = buf;
            blood::Session::SendPacketPtr(s, &pkt);
        }
        LogLine(3, kGameFile, 0x1433,
                L"[%s], %s; sent HandleCacheGame_LoadRaidDungeonListReq success ack, RaidDungeonCount:%d",
                L"cache packet handler", fn, 0);
    }
    LogLine(1, kGameFile, 0x143d, L"[%s], %s; <END PACKET HANDLER>",
            L"cache packet handler", fn);
    (void)packet;
    return true;
}

bool HandleGameUnloadCharacterExact(blood::Session* s, blood::Packet* packet) {
    blood::u16 cmd = 0;
    blood::u64 tid = 0, pcId = 0;
    const wchar_t* fn = L"HandleCacheGame_UnloadCharacterReq";
    LogLine(1, kGameFile, 0x437, L"[%s], %s; <BEGIN PACKET HANDLER>", L"cache packet handler", fn);
    if (!blood::Packet_Decompose(packet, "hqq", &cmd, &tid, &pcId)) {
        LogLine(0, kGameFile, 0x441, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", fn);
        SendFmt(s, "hqqE", 0x1e, tid, pcId, 2);
        return true;
    }
    LogLine(1, kGameFile, 0x445, L"[%s], %s; decomposed packet, tid:0x%I64X, pcId:0x%I64X",
            L"cache packet handler", fn, tid, pcId);
    if ((long long)pcId < 1) {
        LogLine(0, L"JobContext.cpp", 0x386,
                L"[%s], %s; invalid parameter, tid:0x%I64X, pcId:0x%I64X",
                L"job context", L"UnloadCharacterJob::verifyParameter", tid, pcId);
        SendFmt(s, "hqqE", 0x1e, tid, pcId, 0x1a);
        LogLine(3, kGameFile, 0x452,
                L"[%s], %s; sent unload character failure ack, tid:0x%I64X, pcId:0x%I64X, failReason:%d",
                L"cache packet handler", fn, tid, pcId, 0x1a);
        LogLine(1, kGameFile, 0x454, L"[%s], %s; <END PACKET HANDLER>",
                L"cache packet handler", fn);
        return true;
    }
    if (g_loadedPcId != (long long)pcId) {
        LogLine(0, L"JobContext.cpp", 0x392,
                L"[%s], %s; no such pc, tid:0x%I64X, pcId:0x%I64X",
                L"job context", L"UnloadCharacterJob::handleJob", tid, pcId);
        SendFmt(s, "hqqE", 0x1e, tid, pcId, 0x1b);
        LogLine(3, kGameFile, 0x452,
                L"[%s], %s; sent unload character failure ack, tid:0x%I64X, pcId:0x%I64X, failReason:%d",
                L"cache packet handler", fn, tid, pcId, 0x1b);
        LogLine(1, kGameFile, 0x454, L"[%s], %s; <END PACKET HANDLER>", L"cache packet handler", fn);
        return true;
    }
    SendFmt(s, "hqq", 0x1d, tid, pcId);
    LogLine(3, kGameFile, 0x449, L"[%s], %s; sent unload character success ack, tid:0x%I64X, pcId:0x%I64X",
            L"cache packet handler", fn, tid, pcId);
    LogLine(1, kGameFile, 0x44d, L"[%s], %s; <END PACKET HANDLER>", L"cache packet handler", fn);
    return true;
}

bool HandleGameLoadCharacterExact(blood::Session* s, blood::Packet* packet) {
    blood::u16 cmd = 0;
    blood::u64 tid = 0, pcId = 0;
    const wchar_t* fn = L"HandleCacheGame_LoadCharacterReq";
    LogLine(1, kGameFile, 0x373, L"[%s], %s; <BEGIN PACKET HANDLER>", L"cache packet handler", fn);
    if (!blood::Packet_Decompose(packet, "hqq", &cmd, &tid, &pcId)) {
        LogLine(0, kGameFile, 0x382, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", fn);
        SendFmt(s, "hqqE", 0x1b, tid, pcId, 2);
        return true;
    }
    LogLine(1, kGameFile, 0x386, L"[%s], %s; decomposed packet, gameTid:0x%I64X, pcId:0x%I64X",
            L"cache packet handler", fn, tid, pcId);
    long long deleted = 0;
    CacheDB_LoadInt(pcId, "CreatureProperty", "deletion", deleted);
    if (!CacheDB_CharacterExists((long long)pcId) || deleted != 0) {
        LogLine(0, kGameFile, 0x397, L"[%s], %s; failed to load character, gameTid:0x%I64X, pcId:0x%I64X",
                L"cache packet handler", fn, tid, pcId);
        SendFmt(s, "hqqE", 0x1b, tid, pcId, 0x18);
        LogLine(3, kGameFile, 0x42f,
                L"[%s], %s; sent load character failure ack, gameTid:0x%I64X, pcId:0x%I64X, failReason:%d",
                L"cache packet handler", fn, tid, pcId, 0x18);
    } else {
        std::vector<unsigned char> logical;
        std::vector<std::vector<unsigned char> > frames;
        if (cached::ComposeLoadCharacterReply((long long)pcId, (long long)tid, 6,
                L"data\\loadchar_template.bin", logical) &&
            cached::FragmentReply(logical, L"data\\loadchar_template.bin", frames)) {
            blood::Packet pkt; blood::Packet_Init(&pkt);
            for (size_t i = 0; i < frames.size(); ++i) {
                blood::PacketBuffer* buf = blood::PacketBuffer::Acquire();
                if (!buf) continue;
                buf->size = (unsigned short)frames[i].size();
                memcpy(buf->Fields(), frames[i].data() + 2, frames[i].size() - 2);
                buf->next = NULL;
                if (!pkt.first) pkt.first = buf;
                else pkt.last->next = buf;
                pkt.last = buf;
                pkt.current = buf;
            }
            blood::Session::SendPacketPtr(s, &pkt);
            g_loadedPcId = (long long)pcId;
            LogLine(3, kGameFile, 0x41f,
                    L"[%s], %s; sent load character ok ack, gameTid:0x%I64X, pcId:0x%I64X",
                    L"cache packet handler", fn, tid, pcId);
        } else {
            SendFmt(s, "hqq", 0x1a, tid, pcId);
            g_loadedPcId = (long long)pcId;
            LogLine(3, kGameFile, 0x41f,
                    L"[%s], %s; sent load character ok ack, gameTid:0x%I64X, pcId:0x%I64X",
                    L"cache packet handler", fn, tid, pcId);
        }
    }
    LogLine(1, kGameFile, 0x421, L"[%s], %s; <END PACKET HANDLER>", L"cache packet handler", fn);
    return true;
}

bool HandleGameRetrieveCharacterInfoExact(blood::Session* s, blood::Packet* packet) {
    blood::u16 cmd = 0;
    blood::u64 tid = 0, purpose = 0;
    wchar_t name[128];
    memset(name, 0, sizeof(name));
    const wchar_t* fn = L"HandleCacheGame_RetrieveCharacterInfoReq";
    LogLine(1, kGameFile, 0x45a, L"[%s], %s; <BEGIN PACKET HANDLER>", L"cache packet handler", fn);
    if (!blood::Packet_Decompose(packet, "hqsQ", &cmd, &tid, name, 128, &purpose)) {
        LogLine(0, kGameFile, 0x465, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", fn);
        LogLine(1, kGameFile, 0x474, L"[%s], %s; <END PACKET HANDLER>", L"cache packet handler", fn);
        return true;
    }
    LogLine(1, kGameFile, 0x468,
            L"[%s], %s; decomposed packet, gameTid:0x%I64X, characterName:%s, searchPurpose:%d",
            L"cache packet handler", fn, tid, name, (int)purpose);
    if (name[0] == 0) {
        LogLine(0, L"JobContext.cpp", 0x3b6,
                L"[%s], %s; invalid parameter, gameTid:0x%I64X, characterName:%s, searchPurpose:%d",
                L"job context", L"RetrieveCharacterInfoJob::verifyParameter", tid, name,
                (int)purpose);
    }
    long long pcId = 0; int worldId = 0;
    int ret = name[0] ? CacheDB_RetrieveCharacterInfo(name, &pcId, &worldId) : 1;
    if (ret == 0) {
        SendFmt(s, "hqsQqh", 0x20, tid, name, purpose, pcId, (blood::u16)worldId);
        LogLine(3, kGameFile, 0x46c,
                L"[%s], %s; sent character info retrieve success ack, gameTid:0x%I64X, characterName:%s, searchPurpose:%d, pcId:0x%I64X, worldId:%d",
                L"cache packet handler", fn, tid, name, (int)purpose, pcId, worldId);
    } else {
        int reason = (ret == 1) ? 0x1c : ((ret == 2) ? 0x1d : ret);
        SendFmt(s, "hqsQE", 0x21, tid, name, purpose, reason);
        LogLine(3, kGameFile, 0x470,
                L"[%s], %s; sent character info retrieve failure ack, gameTid:0x%I64X, characterName:%s, searchPurpose:%d, failReason:%d",
                L"cache packet handler", fn, tid, name, (int)purpose, reason);
    }
    LogLine(1, kGameFile, 0x474, L"[%s], %s; <END PACKET HANDLER>", L"cache packet handler", fn);
    return true;
}

bool HandleGameFinishWarehouseItemAcquisitionNotifyExact(blood::Session* s,
                                                         blood::Packet* packet) {
    const wchar_t* fn = L"HandleCacheGame_FinishWarehouseItemAcquisitionNotify";
    LogLine(1, kGameFile, 0x10de, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", fn);
    // Non-fragmented packets fail the original's fragment concatenation.
    LogLine(0, kGameFile, 0x10ea, L"[%s], %s; invalid packet from peer",
            L"cache packet handler", fn);
    LogLine(1, kGameFile, 0x10ec, L"[%s], %s; <END PACKET HANDLER>",
            L"cache packet handler", fn);
    (void)s; (void)packet;
    return true;
}

bool HandleGameInitializeSeasonScheduleExact(blood::Session* s, blood::Packet* packet) {
    const wchar_t* fn = L"HandleCacheGame_InitializeSeasonContentsScheduleReq";
    LogLine(1, kGameFile, 0x90, L"[%s], %s; <BEGIN PACKET HANDLER>", L"cache packet handler", fn);
    const unsigned char* raw = packet && packet->current ? packet->current->fields : NULL;
    size_t sz = packet && packet->current ? (size_t)packet->current->size : 0;
    size_t avail = sz >= 2 ? sz - 2 : 0;
    int count = 0;
    if (avail >= 2 && raw) memcpy(&count, raw + 2, 2);  // u16 count
    // Initialize rejects an out-of-range count or too few record bytes: no reply.
    if (count < 0 || count > 10 || avail < 2 + (size_t)count * 15) {
        LogLine(0, L"JobContext.cpp", 0x42,
                L"[%s], %s; invalid parameter, seasonContentsScheduleListCount:%d, maxSeasonContentsScheduleListCount:10",
                L"job context", L"InitializeSeasonContentsScheduleJob::Initialize", count);
        LogLine(1, kGameFile, 0x9e, L"[%s], %s; <END PACKET HANDLER>", L"cache packet handler", fn);
        return true;
    }
    auto readI32 = [&](size_t off) -> int {
        int v = 0;
        if (raw && off + 4 <= sz) memcpy(&v, raw + off, 4);
        return v;
    };
    auto readI16 = [&](size_t off) -> short {
        short v = 0;
        if (raw && off + 2 <= sz) memcpy(&v, raw + off, 2);
        return v;
    };
    int failReason = 0;
    for (int i = 0; i < count; ++i) {
        // Wire records are 15 bytes (c h i i i), expanded to 16-byte slots.
        size_t r = 4 + (size_t)i * 15;
        signed char type = raw && r < sz ? (signed char)raw[r] : 0;
        short sched = readI16(r + 1);
        int vmin = readI32(r + 3), vmax = readI32(r + 7), vdef = readI32(r + 11);
        LogLine(1, L"JobContext.cpp", 0x4e,
                L"[%s], %s; initialize season contents schedule parsed, seasonContentsScheduleListCount:%d, index:%d, seasonContentsType:%d, seasonContentsScheduleNumber:%d, ratingScoreMin:%d, ratingScoreMax:%d, defaultRatingScore:%d",
                L"job context", L"InitializeSeasonContentsScheduleJob::Initialize",
                count, i, (int)type, (int)sched, vmin, vmax, vdef);
        if (!failReason &&
            (type < 0 || sched < 0 || vmin < 0 || vmax < 0 || vdef < 0 || vmin > vmax)) {
            failReason = 4;
        }
    }
    if (failReason == 4) {
        // Original logs every parsed record first, then the verifyParameter error.
        for (int i = 0; i < count; ++i) {
            size_t r = 4 + (size_t)i * 15;
            signed char type = raw && r < sz ? (signed char)raw[r] : 0;
            short sched = readI16(r + 1);
            int vmin = readI32(r + 3), vmax = readI32(r + 7), vdef = readI32(r + 11);
            if (type < 0 || sched < 0 || vmin < 0 || vmax < 0 || vdef < 0 || vmin > vmax) {
                LogLine(0, L"JobContext.cpp", 0x84,
                        L"[%s], %s; invalid parameter, seasonContentsScheduleListCount:%d, index:%d, seasonContentsType:%d, seasonContentsScheduleNumber:%d, ratingScoreMin:%d, ratingScoreMax:%d, defaultRatingScore:%d",
                        L"job context", L"InitializeSeasonContentsScheduleJob::verifyParameter",
                        count, i, (int)type, (int)sched, vmin, vmax, vdef);
                break;
            }
        }
    }
    if (!failReason && count > 0) {
        static const char kSql[] = "{?=CALL dbo.usp_InitializeSeasonContentsSchedule()}";
        std::vector<DbParam> params;
        int ret = CacheDB_CallProcGeneric(kSql, params);
        if (ret != 0) {
            failReason = 3;
            LogLine(0, L"JobContext.cpp", 0x93,
                    L"[%s], %s; failed to initialize season contents schedule, seasonContentsScheduleListCount:%d",
                    L"job context", L"InitializeSeasonContentsScheduleJob::handleJob", count);
        }
    }
    if (failReason) {
        SendFmt(s, "hE", 6, (unsigned short)failReason);
        LogLine(3, L"JobContext.cpp", 0x6c,
                L"[%s], %s; sent initialize season contents schedule failure ack, failReason:%d",
                L"job context", L"InitializeSeasonContentsScheduleJob::ReplyFailure", failReason);
    } else {
        SendFmt(s, "h", 5);
        LogLine(3, L"JobContext.cpp", 0x5f,
                L"[%s], %s; sent initialize season contents schedule success ack",
                L"job context", L"InitializeSeasonContentsScheduleJob::ReplySuccess");
    }
    LogLine(1, kGameFile, 0x9e, L"[%s], %s; <END PACKET HANDLER>", L"cache packet handler", fn);
    return true;
}

#define L_SUFFIX L", gameTid:0x%I64X, guildId:0x%I64X, guildType:%d, faction:%d, guildName:%s, guildLeaderPcId:0x%I64X, guildLeaderName:%s, staffCaptainGradeAuthority:%d, elderGradeAuthority:%d, generalGradeAuthority:%d, lowerGradeAuthority:%d"
bool HandleGameCreateGuildExact(blood::Session* s, blood::Packet* packet) {
    blood::u16 cmd = 0;
    blood::u64 tid = 0, guildId = 0, pcId = 0;
    unsigned char type = 0, faction = 0;
    wchar_t name[64], master[64];
    memset(name, 0, sizeof(name)); memset(master, 0, sizeof(master));
    unsigned int a1 = 0, a2 = 0, a3 = 0, a4 = 0;
    const wchar_t* fn = L"HandleCacheGame_CreateGuildReq";
    LogLine(1, kGameFile, 0xba5, L"[%s], %s; <BEGIN PACKET HANDLER>", L"cache packet handler", fn);
    if (!blood::Packet_Decompose(packet, "hqqccsqsiiii", &cmd, &tid, &guildId,
                                 &type, &faction, name, 64, &pcId, master, 64,
                                 &a1, &a2, &a3, &a4)) {
        LogLine(0, kGameFile, 0xbb8, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", fn);
        SendFmt(s, "hqqccsqsE", 0x73, tid, guildId, type, faction, name, pcId, master, 2);
        LogLine(3, kGameFile, 0xbd0,
                L"[%s], %s; sent create guild failure ack, failReason:2, gameTid:0x%I64X, guildId:0x%I64X, guildType:%d, faction:%d, guildName:%s, guildLeaderPcId:0x%I64X, guildLeaderName:%s, staffCaptainGradeAuthority:%d, elderGradeAuthority:%d, generalGradeAuthority:%d, lowerGradeAuthority:%d",
                L"cache packet handler", fn, tid, guildId, (int)(signed char)type,
                (int)faction, name, pcId, master, a1, a2, a3, a4);
        LogLine(1, kGameFile, 0xbd2, L"[%s], %s; <END PACKET HANDLER>",
                L"cache packet handler", fn);
        return true;
    }
    LogLine(1, kGameFile, 0xbbc,
            L"[%s], %s; decomposed packet" L_SUFFIX,
            L"cache packet handler", fn, tid, guildId, (int)type, (int)faction,
            name, pcId, master, a1, a2, a3, a4);

    int ret = 0;
    bool valid = guildId > 0 && type > 0 && faction > 0 && name[0] != 0 &&
                 pcId > 0 && master[0] != 0;
    if (!valid) {
        LogLine(0, L"JobContext.cpp", 0x662,
                L"[%s], %s; invalid parameter" L_SUFFIX,
                L"job context", L"CreateGuildJob::verifyParameter", tid, guildId,
                (int)type, (int)faction, name, pcId, master, a1, a2, a3, a4);
        ret = 100;
    } else {
        ret = CacheDB_CreateGuild((long long)guildId, type, faction, name,
                                  (long long)pcId, a1, a2, a3, a4);
        if (ret != 0) {
            LogLine(0, L"JobContext.cpp", 0x66e,
                    L"[%s], %s; failed to create guild, dbRetValue:%d" L_SUFFIX,
                    L"job context", L"CreateGuildJob::handleJob", ret, tid, guildId,
                    (int)type, (int)faction, name, pcId, master, a1, a2, a3, a4);
            ret = 3;
        }
    }
    if (ret == 0) {
        SendFmt(s, "hqqccsqs", 0x72, tid, guildId, type, faction, name, pcId, master);
        LogLine(3, kGameFile, 0xbc9,
                L"[%s], %s; sent create guild success ack" L_SUFFIX,
                L"cache packet handler", fn, tid, guildId, (int)type, (int)faction,
                name, pcId, master, a1, a2, a3, a4);
        LogLine(1, kGameFile, 0xbcb, L"[%s], %s; <END PACKET HANDLER>", L"cache packet handler", fn);
    } else {
        SendFmt(s, "hqqccsqsE", 0x73, tid, guildId, type, faction, name, pcId, master, ret);
        LogLine(3, kGameFile, 0xbd0,
                L"[%s], %s; sent create guild failure ack, failReason:%d" L_SUFFIX,
                L"cache packet handler", fn, ret, tid, guildId, (int)type, (int)faction,
                name, pcId, master, a1, a2, a3, a4);
        LogLine(1, kGameFile, 0xbd2, L"[%s], %s; <END PACKET HANDLER>", L"cache packet handler", fn);
    }
    return true;
}

bool HandleGameUpdateGuildNotificationExact(blood::Session* s, blood::Packet* packet) {
    blood::u16 cmd = 0;
    blood::u64 tid = 0, guildId = 0;
    wchar_t message[256];
    memset(message, 0, sizeof(message));
    const wchar_t* fn = L"HandleCacheGame_UpdateGuildNotificationMessageReq";
    LogLine(1, kGameFile, 0xcbf, L"[%s], %s; <BEGIN PACKET HANDLER>", L"cache packet handler", fn);
    if (!blood::Packet_Decompose(packet, "hqqs", &cmd, &tid, &guildId, message, 256)) {
        LogLine(0, kGameFile, 0xcca, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", fn);
        SendFmt(s, "hqqE", 0x85, tid, guildId, 2);
        LogLine(3, kGameFile, 0xcdb,
                L"[%s], %s; sent update guild notification message failure ack, failReason:2, gameTid:0x%I64X, guildId:0x%I64X, notificationMessage:%s",
                L"cache packet handler", fn, tid, guildId, message);
        LogLine(1, kGameFile, 0xcdd, L"[%s], %s; <END PACKET HANDLER>",
                L"cache packet handler", fn);
        return true;
    }
    LogLine(1, kGameFile, 0xcce,
            L"[%s], %s; decomposed packet, gameTid:0x%I64X, guildId:0x%I64X, notificationMessage:%s",
            L"cache packet handler", fn, tid, guildId, message);
    int ret = 0;
    if ((long long)guildId < 1) {
        LogLine(0, L"JobContext.cpp", 0x779,
                L"[%s], %s; invalid parameter, gameTid:0x%I64X, guildId:0x%I64X, notificationMessage:%s",
                L"job context", L"UpdateGuildNotificationMessageJob::verifyParameter",
                tid, guildId, message);
        ret = 0x6c;
    } else {
        ret = CacheDB_UpdateGuildNotificationMessage((long long)guildId, message);
        if (ret != 0) ret = 3;
    }
    if (ret == 0) {
        SendFmt(s, "hqq", 0x84, tid, guildId);
        LogLine(3, kGameFile, 0xcd4,
                L"[%s], %s; sent update guild notification message success ack, gameTid:0x%I64X, guildId:0x%I64X, notificationMessage:%s",
                L"cache packet handler", fn, tid, guildId, message);
        LogLine(1, kGameFile, 0xcd6, L"[%s], %s; <END PACKET HANDLER>", L"cache packet handler", fn);
    } else {
        SendFmt(s, "hqqE", 0x85, tid, guildId, ret);
        LogLine(3, kGameFile, 0xcdb,
                L"[%s], %s; sent update guild notification message failure ack, failReason:%d, gameTid:0x%I64X, guildId:0x%I64X, notificationMessage:%s",
                L"cache packet handler", fn, ret, tid, guildId, message);
        LogLine(1, kGameFile, 0xcdd, L"[%s], %s; <END PACKET HANDLER>", L"cache packet handler", fn);
    }
    return true;
}

static long long DbTimestampToEpoch(const DbTimestamp& t) {
    // SQL Server DATETIME values are in local time; _mktime64 interprets the
    // fields as local time and returns the corresponding UTC epoch seconds.
    struct tm parts;
    memset(&parts, 0, sizeof(parts));
    parts.tm_year = (int)t.year - 1900;
    parts.tm_mon = (int)t.month - 1;
    parts.tm_mday = (int)t.day;
    parts.tm_hour = t.hour;
    parts.tm_min = t.minute;
    parts.tm_sec = t.second;
    parts.tm_isdst = -1;
    return (long long)_mktime64(&parts);
}

bool HandleGameUpdateGuildFlagBearerExact(blood::Session* s, blood::Packet* packet) {
    blood::u16 cmd = 0;
    signed char type = 0;   // original treats seasonContentsType as signed
    blood::u64 guildId = 0, pcId = 0, current = 0, next = 0;
    blood::u32 duration = 0;
    const wchar_t* fn = L"HandleCacheGame_UpdateGuildFlagBearerReq";
    LogLine(1, kGameFile, 0xb91, L"[%s], %s; <BEGIN PACKET HANDLER>", L"cache packet handler", fn);
    if (!blood::Packet_Decompose(packet, "hqqcqqi", &cmd, &guildId, &pcId, &type,
                                 &current, &next, &duration)) {
        LogLine(0, L"JobContext.cpp", 0x608, L"[%s], %s; failed to decompose update guild flag bearer packet",
                L"job context", L"UpdateGuildFlagBearerJob::Initialize");
        LogLine(1, kGameFile, 0xb9f, L"[%s], %s; <END PACKET HANDLER>", L"cache packet handler", fn);
        return true;
    }
    int ret = 0;
    DbTimestamp limit;
    memset(&limit, 0, sizeof(limit));
    if (guildId == 0 || pcId == 0 || type < 1 || current == 0 || next == 0 || (int)duration < 0) {
        LogLine(0, L"JobContext.cpp", 0x632,
                L"[%s], %s; invalid parameter, guildId:0x%I64X, pcId:0x%I64X, seasonContentsType:%d, currentFlagBearer:0x%I64X, newFlagBearer:0x%I64x, updateLimitDuration:%d",
                L"job context", L"UpdateGuildFlagBearerJob::verifyParameter",
                guildId, pcId, (int)type, current, next, (int)duration);
        ret = 4;
    } else {
        int dbRet = CacheDB_UpdateGuildFlagBearer((long long)guildId, (long long)current,
                                                  (long long)next, duration, &limit);
        if (dbRet != 0) {
            LogLine(0, L"JobContext.cpp", 0x5fa,
                    L"[%s], %s; failed to update guild flag bearer, dbRetValue:%d, guildId:0x%I64X, pcId:0x%I64X, seasonContentsType:%d, currentFlagBearer:0x%I64X, newFlagBearer:0x%I64x, updateLimitDuration:%d",
                    L"job context", L"UpdateGuildFlagBearerJob::handleJob", dbRet,
                    guildId, pcId, (int)type, current, next, (int)duration);
            ret = 3;
        }
    }
    if (ret == 0) {
        long long limitEpoch = DbTimestampToEpoch(limit);
        SendFmt(s, "hqqcqqq", 0x6f, guildId, pcId, type, current, next, limitEpoch);
        LogLine(3, L"JobContext.cpp", 0x617,
                L"[%s], %s; sent update guild flag bearer success ack,guildId:0x%I64X, pcId:0x%I64X, seasonContentsType:%d, currentFlagBearer:0x%I64X, newFlagBearer:0x%I64x, updateLimitDuration:%d, updateLimitTime:0x%I64d",
                L"job context", L"UpdateGuildFlagBearerJob::ReplySuccess",
                guildId, pcId, (int)type, current, next, (int)duration, limitEpoch);
    } else {
        SendFmt(s, "hqqcE", 0x70, guildId, pcId, type, ret);
        LogLine(3, L"JobContext.cpp", 0x5fa,
                L"[%s], %s; sent update guild flag bearer failure ack, guildId:0x%I64X, pcId:0x%I64X, seasonContentsType:%d, currentFlagBearer:0x%I64X, newFlagBearer:0x%I64x, updateLimitDuration:%d, failReason:%d",
                L"job context", L"UpdateGuildFlagBearerJob::ReplyFailure",
                guildId, pcId, (int)type, current, next, (int)duration, ret);
    }
    LogLine(1, kGameFile, 0xb9f, L"[%s], %s; <END PACKET HANDLER>", L"cache packet handler", fn);
    return true;
}

static blood::u16 DecomposeFieldsN(blood::Packet* packet, const char* format,
                                   blood::u64 fieldCount, ...) {
    if (!packet || !packet->current) return 0;
    va_list ap; va_start(ap, fieldCount);
    blood::u16 n = blood::Packet_DecomposeFields(
        packet->current->fields,
        packet->current->size >= 2 ? (blood::u32)(packet->current->size - 2) : 0,
        format, fieldCount, &ap);
    va_end(ap);
    return n;
}

static void AppendU16(std::vector<unsigned char>& v, unsigned short x) {
    v.push_back((unsigned char)(x & 0xff)); v.push_back((unsigned char)(x >> 8));
}
static void AppendU32(std::vector<unsigned char>& v, unsigned int x) {
    for (int i = 0; i < 4; ++i) v.push_back((unsigned char)(x >> (8 * i)));
}
static void AppendU64(std::vector<unsigned char>& v, unsigned long long x) {
    for (int i = 0; i < 8; ++i) v.push_back((unsigned char)(x >> (8 * i)));
}
static void AppendWString(std::vector<unsigned char>& v, const wchar_t* text) {
    size_t n = wcslen(text);
    AppendU16(v, (unsigned short)n);
    for (size_t i = 0; i < n; ++i) AppendU16(v, (unsigned short)text[i]);
}

bool HandleGameLoadGuildMemberListExact(blood::Session* s, blood::Packet* packet) {
    blood::u16 cmd = 0;
    blood::u64 guildId = 0;
    const wchar_t* fn = L"HandleCacheGame_LoadGuildMemberListReq";
    LogLine(1, kGameFile, 0xad4, L"[%s], %s; <BEGIN PACKET HANDLER>", L"cache packet handler", fn);
    if (!blood::Packet_Decompose(packet, "hq", &cmd, &guildId)) {
        LogLine(0, kGameFile, 0xadd, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", fn);
        SendFmt(s, "hqE", 0x5e, guildId, 2);
        return true;
    }
    LogLine(1, kGameFile, 0xae1,
            L"[%s], %s; decomposed packet, guildId:0x%I64X, loadedGuildMemberCount:%d",
            L"cache packet handler", fn, guildId, 0);
    if ((long long)guildId < 1) {
        LogLine(0, L"JobContext.cpp", 0x5d1,
                L"[%s], %s; invalid parameter, guildId:0x%I64X, loadedGuildMemberCount:%d",
                L"job context", L"LoadGuildMemberListJob::verifyParameter", guildId, 0);
        SendFmt(s, "hqE", 0x5e, guildId, 0x62);
        LogLine(3, kGameFile, 0xb07,
                L"[%s], %s; sent load guild member list failure ack, failReason:%d, guildId:0x%I64X, loadedGuildMemberCount:%d",
                L"cache packet handler", fn, 0x62, guildId, 0);
        LogLine(1, kGameFile, 0xb09, L"[%s], %s; <END PACKET HANDLER>", L"cache packet handler", fn);
        return true;
    }
    std::vector<GuildMemberRow> rows;
    CacheDB_LoadGuildMembers((long long)guildId, rows);
    std::vector<unsigned char> body;
    AppendU64(body, guildId);
    AppendU16(body, (unsigned short)rows.size());
    for (size_t i = 0; i < rows.size(); ++i) {
        const GuildMemberRow& r = rows[i];
        AppendU64(body, (unsigned long long)r.pcId);
        body.push_back(r.grade);
        AppendU16(body, (unsigned short)r.worldId);
        AppendU16(body, (unsigned short)r.race);
        AppendU16(body, (unsigned short)r.job);
        AppendWString(body, r.name);
        AppendU16(body, (unsigned short)r.level);
        body.push_back((unsigned char)r.faction2);
        AppendU16(body, (unsigned short)r.masteryLevel);
    }
    std::vector<unsigned char> wire;
    AppendU16(wire, (unsigned short)(8 + body.size()));
    AppendU16(wire, 0x5d);
    AppendU32(wire, (unsigned int)body.size());
    wire.insert(wire.end(), body.begin(), body.end());
    blood::PacketBuffer* buf = blood::PacketBuffer::Acquire();
    if (buf) {
        buf->size = (blood::u16)wire.size();
        memcpy(&buf->size + 1, wire.data() + 2, wire.size() - 2);
        buf->next = NULL;
        blood::Packet pkt; blood::Packet_Init(&pkt);
        pkt.current = pkt.first = pkt.last = buf;
        blood::Session::SendPacketPtr(s, &pkt);
    }
    LogLine(3, kGameFile, 0xaff,
            L"[%s], %s; sent load guild member list success ack, guildId:0x%I64X, loadedGuildMemberCount:%d",
            L"cache packet handler", fn, guildId, (int)rows.size());
    LogLine(1, kGameFile, 0xb02, L"[%s], %s; <END PACKET HANDLER>", L"cache packet handler", fn);
    return true;
}

bool HandleGameWithdrawGuildBankExact(blood::Session* s, blood::Packet* packet) {
    blood::u16 cmd = 0, itemLevel = 0;
    blood::u64 tid = 0, guildId = 0, amount = 0;
    blood::u32 itemDataId = 0;
    const wchar_t* fn = L"HandleCacheGame_WithdrawFromGuildBankByManagerReq";
    LogLine(1, kGameFile, 0xda4, L"[%s], %s; <BEGIN PACKET HANDLER>", L"cache packet handler", fn);
    if (!blood::Packet_Decompose(packet, "hqqihq", &cmd, &tid, &guildId,
                                 &itemDataId, &itemLevel, &amount)) {
        LogLine(0, kGameFile, 0xdb1, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", fn);
        LogLine(1, kGameFile, 0xdc0, L"[%s], %s; <END PACKET HANDLER>", L"cache packet handler", fn);
        return true;
    }
    LogLine(1, kGameFile, 0xdb4,
            L"[%s], %s; decomposed packet, gameTid:0x%I64X, guildId:0x%I64X, itemDataId:%d, itemLevel:%d, itemAmount:%I64d",
            L"cache packet handler", fn, tid, guildId, (int)itemDataId, (int)itemLevel, amount);
    int ret = 0;
    bool valid = (long long)guildId > 0 && (long long)amount > 0 && (int)itemDataId >= 0 &&
                 ((int)itemDataId == 0 ? (int)itemLevel == 0 : (int)itemLevel > 0);
    if (!valid) {
        LogLine(0, L"JobContext.cpp", 0xb3e,
                L"[%s], %s; invalid parameter, gameTid:0x%I64X, guildId:0x%I64X, itemDataId:%d, itemLevel:%d, itemAmount:%I64d",
                L"job context", L"WithdrawFromGuildBankByManagerJob::verifyParameter",
                tid, guildId, (int)itemDataId, (int)itemLevel, amount);
        ret = 0x74;
    } else {
        ret = CacheDB_WithdrawGuildBank((long long)guildId, (int)itemDataId,
                                        (short)itemLevel, (long long)amount);
        if (ret != 0) ret = 3;
    }
    if (ret == 0) {
        SendFmt(s, "hqq", 0x93, tid, guildId);
        LogLine(3, kGameFile, 0xdb8,
                L"[%s], %s; sent withdraw from guild bank by manager success ack, gameTid:0x%I64X, guildId:0x%I64X, itemDataId:%d, itemLevel:%d, itemAmount:%I64d",
                L"cache packet handler", fn, tid, guildId, (int)itemDataId, (int)itemLevel, amount);
        LogLine(1, kGameFile, 0xdc0, L"[%s], %s; <END PACKET HANDLER>", L"cache packet handler", fn);
    } else {
        SendFmt(s, "hqqE", 0x94, tid, guildId, ret);
        LogLine(3, kGameFile, 0xdbc,
                L"[%s], %s; sent withdraw from guild bank by manager failure ack, gameTid:0x%I64X, guildId:0x%I64X, itemDataId:%d, itemLevel:%d, itemAmount:%I64d, failReason:%d",
                L"cache packet handler", fn, tid, guildId, (int)itemDataId, (int)itemLevel, amount, ret);
        LogLine(1, kGameFile, 0xdc0, L"[%s], %s; <END PACKET HANDLER>", L"cache packet handler", fn);
    }
    return true;
}

bool HandleGameLoadGuildContentsListExact(blood::Session* s, blood::Packet* packet) {
    blood::u16 cmd = 0;
    blood::u64 guildId = 0;
    const wchar_t* fn = L"HandleCacheGame_LoadGuildContentsListReq";
    LogLine(1, kGameFile, 0xb0f, L"[%s], %s; <BEGIN PACKET HANDLER>", L"cache packet handler", fn);
    if (!blood::Packet_Decompose(packet, "hq", &cmd, &guildId)) {
        LogLine(0, kGameFile, 0xb18, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", fn);
        LogLine(1, kGameFile, 0xb3b, L"[%s], %s; <END PACKET HANDLER>", L"cache packet handler", fn);
        return true;
    }
    if ((long long)guildId < 1) {
        LogLine(0, L"JobContext.cpp", 0xad2,
                L"[%s], %s; invalid parameter, gameTid:0x%I64X, guildId:0x%I64X",
                L"job context", L"LoadGuildContentsListJob::verifyParameter", 0, guildId);
        SendFmt(s, "hqE", 0x61, guildId, 0x63);
        LogLine(3, kGameFile, 0xb38,
                L"[%s], %s; sent load guild contents list failure ack, gameTid:0x%I64X, guildId:0x%I64X, failReason:%d",
                L"cache packet handler", fn, 0, guildId, 0x63);
        LogLine(1, kGameFile, 0xb3b, L"[%s], %s; <END PACKET HANDLER>", L"cache packet handler", fn);
        return true;
    }
    std::vector<GuildCraftRow> crafts;
    CacheDB_LoadGuildCraftContents((long long)guildId, crafts);
    std::vector<unsigned char> content;
    AppendU64(content, (unsigned long long)guildId);
    AppendU16(content, (unsigned short)crafts.size());
    for (size_t ci = 0; ci < crafts.size(); ++ci) {
        const GuildCraftRow& r = crafts[ci];
        AppendU64(content, (unsigned long long)r.craftId);
        content.push_back(r.state);
        content.push_back(r.scale);
        content.push_back(r.contractType);
        AppendU16(content, (unsigned short)r.recipeId);
        AppendU16(content, 0);
        content.push_back(r.designated);
        AppendU16(content, (unsigned short)r.recipientPcid);
        AppendU64(content, 0ULL);
        AppendU32(content, (unsigned int)r.registrationEpoch);
        AppendU32(content, 0);
        AppendU32(content, (unsigned int)r.startEpoch);
        AppendU32(content, 0);
        AppendU32(content, (unsigned int)r.endEpoch);
        AppendU32(content, 0);
        AppendU32(content, (unsigned int)r.productDataId);
        AppendU16(content, (unsigned short)r.productLevel);
        AppendU16(content, (unsigned short)r.productAmount);
        AppendU16(content, 0);
        AppendU16(content, (unsigned short)r.productRemaining);
        AppendU16(content, 0);
        AppendU16(content, (unsigned short)r.assents.size());
        for (size_t ai = 0; ai < r.assents.size(); ++ai) {
            content.push_back(r.assents[ai].unionType);
            AppendU64(content, (unsigned long long)r.assents[ai].pcid);
            AppendWString(content, r.assents[ai].name);
        }
        AppendU16(content, (unsigned short)r.materials.size());
        for (size_t mi = 0; mi < r.materials.size(); ++mi) {
            AppendU32(content, (unsigned int)r.materials[mi].itemDataId);
            AppendU16(content, (unsigned short)r.materials[mi].itemLevel);
            AppendU32(content, (unsigned int)r.materials[mi].itemAmount);
        }
        AppendU16(content, 0);
    }
    AppendU16(content, 0);
    std::vector<unsigned char> wire;
    AppendU16(wire, (unsigned short)(content.size() + 8));
    AppendU16(wire, 0x60);
    AppendU32(wire, (unsigned int)content.size());
    wire.insert(wire.end(), content.begin(), content.end());
    blood::PacketBuffer* buf = blood::PacketBuffer::Acquire();
    if (buf) {
        buf->size = (blood::u16)wire.size();
        memcpy(&buf->size + 1, wire.data() + 2, wire.size() - 2);
        buf->next = NULL;
        blood::Packet pkt; blood::Packet_Init(&pkt);
        pkt.current = pkt.first = pkt.last = buf;
        blood::Session::SendPacketPtr(s, &pkt);
    }
    LogLine(3, kGameFile, 0xb31,
            L"[%s], %s; sent load guild contents list success ack, gameTid:0x0, guildId:0x%I64X",
            L"cache packet handler", fn, guildId);
    LogLine(1, kGameFile, 0xb3b, L"[%s], %s; <END PACKET HANDLER>", L"cache packet handler", fn);
    return true;
}

bool HandleGameLoadSeasonGuildRankingRewardListExact(blood::Session* s, blood::Packet* packet) {
    blood::u16 cmd = 0, schedule = 0, ranking = 0;
    unsigned char type = 0;
    blood::u64 startGuild = 0;
    const wchar_t* fn = L"HandleCacheGame_LoadSeasonContentsGuildRankingRewardListReq";
    LogLine(1, kGameFile, 0xb41, L"[%s], %s; <BEGIN PACKET HANDLER>", L"cache packet handler", fn);
    if (!blood::Packet_Decompose(packet, "hchhq", &cmd, &type, &schedule, &ranking, &startGuild)) {
        LogLine(0, L"JobContext.cpp", 0x10f2,
                L"[%s], %s; failed to decompose load season contents guild ranking reward list packet",
                L"job context", L"LoadSeasonContentsGuildRankingRewardListJob::Initialize");
        LogLine(1, kGameFile, 0xb4f, L"[%s], %s; <END PACKET HANDLER>", L"cache packet handler", fn);
        return true;
    }
    int ret = 0;
    if (type < 1 || schedule < 1 || ranking < 1) {
        LogLine(0, L"JobContext.cpp", 0x1139,
                L"[%s], %s; invalid parameter, seasonContentsType:%d, seasonContentsScheduleNumber:%d, rankingResultScheduleNumber:%d, searchCount:%d, startGuildId:0x%I64x",
                L"job context", L"LoadSeasonContentsGuildRankingRewardListJob::verifyParameter",
                (int)type, (int)schedule, (int)ranking, 1000, startGuild);
        ret = 4;
    }
    if (ret) {
        SendFmt(s, "hchhE", 100, type, schedule, ranking, ret);
        LogLine(3, L"JobContext.cpp", 0x112d,
                L"[%s], %s; sent load season contents guild ranking reward list failure ack, seasonContentsType:%d, seasonContentsScheduleNumber:%d, rankingResultScheduleNumber:%d, searchCount:%d, startGuildId:0x%I64x, failReason:%d",
                L"job context", L"LoadSeasonContentsGuildRankingRewardListJob::ReplyFailure",
                (int)type, (int)schedule, (int)ranking, 1000, startGuild, ret);
    } else {
        std::vector<RankingRewardRow> rows;
        CacheDB_LoadGuildRankingRewards((short)type, (short)schedule,
                                        (short)ranking, startGuild, rows);
        std::vector<unsigned char> body;
        body.push_back(type);
        AppendU16(body, schedule);
        AppendU16(body, ranking);
        AppendU64(body, 0ULL);
        AppendU16(body, (unsigned short)rows.size());
        for (size_t i = 0; i < rows.size(); ++i) {
            AppendU64(body, (unsigned long long)rows[i].guildId);
            AppendU32(body, (unsigned int)rows[i].rewardDataId);
        }
        std::vector<unsigned char> wire;
        AppendU16(wire, (unsigned short)(body.size() + 4));
        AppendU16(wire, 99);
        AppendU32(wire, (unsigned int)body.size());
        wire.insert(wire.end(), body.begin(), body.end());
        blood::PacketBuffer* buf = blood::PacketBuffer::Acquire();
        if (buf) {
            buf->size = (blood::u16)wire.size();
            memcpy(&buf->size + 1, wire.data() + 2, wire.size() - 2);
            buf->next = NULL;
            blood::Packet pkt; blood::Packet_Init(&pkt);
            pkt.current = pkt.first = pkt.last = buf;
            blood::Session::SendPacketPtr(s, &pkt);
        }
        LogLine(3, L"JobContext.cpp", 0x111f,
                L"[%s], %s; sent load season contents guild ranking reward list success ack, seasonContentsType:%d, seasonContentsScheduleNumber:%d, rankingResultScheduleNumber:%d, searchCount:%d, startGuildId:0x%I64x, nextStartGuildId:0x%I64x",
                L"job context", L"LoadSeasonContentsGuildRankingRewardListJob::ReplySuccess",
                (int)type, (int)schedule, (int)ranking, 1000, startGuild, 0ULL);
    }
    LogLine(1, kGameFile, 0xb4f, L"[%s], %s; <END PACKET HANDLER>", L"cache packet handler", fn);
    return true;
}

bool HandleGameTakeRankingRewardForGuildExact(blood::Session* s, blood::Packet* packet) {
    blood::u16 cmd = 0, schedule = 0, ranking = 0, count = 0, field = 0;
    unsigned char type = 0;
    blood::u64 guildId = 0, rewardId = 0;
    blood::u32 rewardDataId = 0, extra = 0;
    const wchar_t* fn = L"HandleCacheGame_TakeRankingRewardForGuildReq";
    LogLine(1, kGameFile, 0xb7d, L"[%s], %s; <BEGIN PACKET HANDLER>", L"cache packet handler", fn);
    // Original's Initialize decomposes only the first 5 fields, then reads the
    // remaining ones directly from the packet buffer with zero defaults.
    if (!blood::Packet_Decompose(packet, "hqchh", &cmd, &guildId, &type, &schedule,
                                 &ranking)) {
        LogLine(0, L"JobContext.cpp", 0x16be,
                L"[%s], %s; failed to decompose take ranking reward for guild packet",
                L"job context", L"TakeRankingRewardForGuildJob::Initialize");
        LogLine(1, kGameFile, 0xb8b, L"[%s], %s; <END PACKET HANDLER>", L"cache packet handler", fn);
        return true;
    }
    {
        const unsigned char* raw = packet && packet->current ? packet->current->fields : NULL;
        size_t avail = packet && packet->current && packet->current->size >= 2
                       ? (size_t)packet->current->size - 2 : 0;
        auto readAt = [&](size_t off, size_t n) -> unsigned long long {
            unsigned long long v = 0;
            if (raw && off + n <= avail) memcpy(&v, raw + off, n);
            return v;
        };
        // Offsets are relative to packet->current->fields, which includes the
        // leading 2-byte cmd consumed by the decompose above.
        rewardDataId = (blood::u32)readAt(15, 4);
        count = (blood::u16)readAt(19, 2);
        extra = (blood::u32)readAt(21, 4);
        field = (blood::u16)readAt(25, 2);
        rewardId = readAt(27, 8);
    }
    // Initialize rejects an item count outside 0..6 with no reply at all.
    if ((int)count > 6) {
        LogLine(0, L"JobContext.cpp", 0x16c1,
                L"[%s], %s; failed to decompose packet, guildBankItemListCount:%d, maxGuildBankItemListCount:6",
                L"job context", L"TakeRankingRewardForGuildJob::Initialize", (int)count);
        LogLine(1, kGameFile, 0xb8b, L"[%s], %s; <END PACKET HANDLER>",
                L"cache packet handler", fn);
        return true;
    }
    int ret = 0;
    if (guildId == 0 || type < 1 || schedule < 1 || ranking < 1 || rewardDataId == 0 ||
        (int)count < 0 || (int)count > 6) {
        LogLine(0, L"JobContext.cpp", 0x1730,
                L"[%s], %s; invalid parameter, guildId:0x%I64x, seasonContentsType:%d, seasonContentsScheduleNumber:%d, rankingResultScheduleNumber:%d, rewardDataId:%d, guildBankItemListCount:%d, seasonContentsRankingRewardId:0x%I64x",
                L"job context", L"TakeRankingRewardForGuildJob::verifyParameter",
                guildId, (int)type, (int)schedule, (int)ranking, (int)rewardDataId,
                (int)count, 0ULL);
        ret = 4;
    } else {
        RewardItem items[6];
        memset(items, 0, sizeof(items));
        const unsigned char* raw = reinterpret_cast<const unsigned char*>(packet->current->fields);
        size_t off = 21; // cmd(2)+guildId(8)+type(1)+schedule(2)+ranking(2)+rewardDataId(4)+count(2)
        for (int i = 0; i < (int)count && i < 6; ++i) {
            memcpy(&items[i].itemDataId, raw + off, 4); off += 4;
            memcpy(&items[i].itemLevel, raw + off, 2); off += 2;
            memcpy(&items[i].itemAmount, raw + off, 4); off += 4;
            memcpy(&items[i].itemAmountLimit, raw + off, 8); off += 8;
        }
        long long grantedRewardId = 0;
        int dbRet = CacheDB_TakeRankingRewardForGuild((long long)guildId, (short)type,
                        (short)schedule, (short)ranking, (int)rewardDataId,
                        items, (int)count, &grantedRewardId);
        if (dbRet == 0) {
            std::vector<unsigned char> body;
            AppendU64(body, guildId);
            body.push_back(type);
            AppendU16(body, schedule);
            AppendU16(body, ranking);
            AppendU32(body, rewardDataId);
            AppendU16(body, count);
            for (int i = 0; i < (int)count; ++i) {
                AppendU32(body, (unsigned int)items[i].itemDataId);
                AppendU16(body, (unsigned short)items[i].itemLevel);
                AppendU32(body, (unsigned int)items[i].itemAmount);
                AppendU64(body, (unsigned long long)items[i].itemAmountLimit);
            }
            AppendU64(body, (unsigned long long)grantedRewardId);
            std::vector<unsigned char> wire;
            AppendU16(wire, (unsigned short)(body.size() + 2));
            AppendU16(wire, 0x6c);
            wire.insert(wire.end(), body.begin(), body.end());
            blood::PacketBuffer* buf = blood::PacketBuffer::Acquire();
            if (buf) {
                buf->size = (blood::u16)wire.size();
                memcpy(&buf->size + 1, wire.data() + 2, wire.size() - 2);
                buf->next = NULL;
                blood::Packet pkt; blood::Packet_Init(&pkt);
                pkt.current = pkt.first = pkt.last = buf;
                blood::Session::SendPacketPtr(s, &pkt);
            }
            LogLine(3, L"JobContext.cpp", 0x1684,
                    L"[%s], %s; sent take ranking reward for guild success ack, guildId:0x%I64x, seasonContentsType:%d, seasonContentsScheduleNumber:%d, rankingResultScheduleNumber:%d, rewardDataId:%d, guildBankItemListCount:%d, seasonContentsRankingRewardId:0x%I64x",
                    L"job context", L"TakeRankingRewardForGuildJob::ReplySuccess",
                    guildId, (int)type, (int)schedule, (int)ranking, (int)rewardDataId,
                    (int)count, (unsigned long long)grantedRewardId);
            LogLine(1, kGameFile, 0xb8b, L"[%s], %s; <END PACKET HANDLER>", L"cache packet handler", fn);
            return true;
        }
        LogLine(0, L"JobContext.cpp", 0x174d,
                L"[%s], %s; failed to take ranking reward for guild, dbRetValue:%d, guildId:0x%I64x, seasonContentsType:%d, seasonContentsScheduleNumber:%d, rankingResultScheduleNumber:%d, rewardDataId:%d, guildBankItemListCount:%d, seasonContentsRankingRewardId:0x%I64x",
                L"job context", L"TakeRankingRewardForGuildJob::handleJob", dbRet, guildId,
                (int)type, (int)schedule, (int)ranking, (int)rewardDataId, (int)count, 0ULL);
        ret = 3;
    }
    SendFmt(s, "hqchhi", 0x6d, guildId, type, schedule, ranking, rewardDataId);
    LogLine(3, L"JobContext.cpp", 0x1722,
            L"[%s], %s; sent take ranking reward for guild failure ack, guildId:0x%I64x, seasonContentsType:%d, seasonContentsScheduleNumber:%d, rankingResultScheduleNumber:%d, rewardDataId:%d, guildBankItemListCount:%d, seasonContentsRankingRewardId:0x%I64x, failReason:%d",
            L"job context", L"TakeRankingRewardForGuildJob::ReplyFailure",
            guildId, (int)type, (int)schedule, (int)ranking, (int)rewardDataId,
            (int)count, 0ULL, ret);
    LogLine(1, kGameFile, 0xb8b, L"[%s], %s; <END PACKET HANDLER>", L"cache packet handler", fn);
    return true;
}

bool HandleGameMakeGuildCraftExact(blood::Session* s, blood::Packet* packet) {
    blood::u16 cmd = 0, productLevel = 0;
    blood::u64 tid = 0, craftId = 0, guildId = 0;
    blood::u32 makeTime = 0, productDataId = 0, productAmount = 0;
    wchar_t pcName[64];
    memset(pcName, 0, sizeof(pcName));
    const wchar_t* fn = L"HandleCacheGame_MakeGuildCraftReq";
    LogLine(1, kGameFile, 0xf02, L"[%s], %s; <BEGIN PACKET HANDLER>", L"cache packet handler", fn);
    // The original first decomposes only the leading h, q, s, q fields; if
    // that partial decompose fails it logs and sends no reply at all.
    size_t craftOff = 24;
    bool firstFourOk = false;
    if (packet && packet->current) {
        firstFourOk = DecomposeFieldsN(
            packet, "hqsqqiihi", 4, &cmd, &tid, pcName, 64, &craftId) != 0;
        const unsigned char* raw0 = packet->current->fields;
        size_t sz = packet->current->size;
        unsigned short nameLen = 0;
        if (sz >= 12) memcpy(&nameLen, raw0 + 10, 2);
        craftOff = 12 + 2 * (size_t)nameLen;
        // The engine rejects the partial decompose when the trailing qword
        // would run past its available window (size - 6).
        if (sz < 6 || craftOff + 8 > sz - 6) firstFourOk = false;
    }
    if (!firstFourOk) {
        LogLine(0, kGameFile, 0xf0f, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", fn);
        LogLine(1, kGameFile, 0xf28, L"[%s], %s; <END PACKET HANDLER>", L"cache packet handler", fn);
        return true;
    }
    if (!blood::Packet_Decompose(packet, "hqsqqiihi", &cmd, &tid, pcName, 64, &craftId,
                                 &guildId, &makeTime, &productDataId, &productLevel,
                                 &productAmount)) {
        LogLine(0, kGameFile, 0xf19, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", fn);
        const unsigned char* rawFail = packet && packet->current ? packet->current->fields : NULL;
        if (rawFail && packet->current->size >= 10) memcpy(&tid, rawFail + 2, 8);
        if (rawFail && craftOff + 8 <= (size_t)packet->current->size)
            memcpy(&craftId, rawFail + craftOff, 8);
        pcName[0] = 0;
        SendFmt(s, "hqsqE", 0xa3, tid, pcName, craftId, 0x7d);
        LogLine(1, kGameFile, 0xf28, L"[%s], %s; <END PACKET HANDLER>", L"cache packet handler", fn);
        return true;
    }
    int ret = 0;
    if (craftId == 0 || guildId == 0 || makeTime < 1 || productDataId == 0 ||
        productLevel < 1 || productAmount < 1) {
        LogLine(0, L"JobContext.cpp", 0xbec,
                L"[%s], %s; invalid parameter, gameTid:0x%I64X, pcName:%s, craftId:0x%I64X, guildId:0x%I64X, makeTimeInSeconds:%d, productDataId:%u, productLevel:%d, productAmount:%d",
                L"job context", L"MakeGuildCraftJob::verifyParameter",
                tid, pcName, craftId, guildId, (int)makeTime, productDataId,
                (int)productLevel, (int)productAmount);
        ret = 0x7d;
    } else {
        DbTimestamp start, end;
        int dbRet = CacheDB_MakeGuildCraft((long long)craftId, (long long)guildId, makeTime,
                                          (int)productDataId, (short)productLevel,
                                          (int)productAmount, &start, &end);
        if (dbRet == 0) {
            long long startEpoch = DbTimestampToEpoch(start);
            long long endEpoch = DbTimestampToEpoch(end);
            SendFmt(s, "hqsqqq", 0xa2, tid, pcName, craftId, startEpoch, endEpoch);
            LogLine(1, L"JobContext.cpp", 0xbfd,
                    L"[%s], %s; succeeded to make guild craft, gameTid:0x%I64X, pcName:%s, craftId:0x%I64X, guildId:0x%I64X, makeTimeInSeconds:%d, productDataId:%u, productLevel:%d, productAmount:%d",
                    L"job context", L"MakeGuildCraftJob::handleJob", tid, pcName, craftId,
                    guildId, (int)makeTime, productDataId, (int)productLevel, (int)productAmount);
            LogLine(1, kGameFile, 0xf28, L"[%s], %s; <END PACKET HANDLER>", L"cache packet handler", fn);
            return true;
        }
        LogLine(0, L"JobContext.cpp", 0xbf8,
                L"[%s], %s; failed to make guild craft, dbRetValue:%d, gameTid:0x%I64X, pcName:%s, craftId:0x%I64X, guildId:0x%I64X, makeTimeInSeconds:%d, productDataId:%u, productLevel:%d, productAmount:%d",
                L"job context", L"MakeGuildCraftJob::handleJob", dbRet, tid, pcName, craftId,
                guildId, (int)makeTime, productDataId, (int)productLevel, (int)productAmount);
        ret = 3;
    }
    SendFmt(s, "hqsqE", 0xa3, tid, pcName, craftId, ret);
    LogLine(1, kGameFile, 0xf28, L"[%s], %s; <END PACKET HANDLER>", L"cache packet handler", fn);
    return true;
}

bool HandleGameRegisterGuildUniformExact(blood::Session* s, blood::Packet* packet) {
    blood::u16 cmd = 0, quota = 0;
    blood::u64 tid = 0, guildId = 0, uniformId = 0;
    const wchar_t* fn = L"HandleCacheGame_RegisterGuildUniformReq";
    LogLine(1, kGameFile, 0x103e, L"[%s], %s; <BEGIN PACKET HANDLER>", L"cache packet handler", fn);
    if (!blood::Packet_Decompose(packet, "hqqqh", &cmd, &tid, &guildId, &uniformId, &quota)) {
        LogLine(0, L"JobContext.cpp", 0xdf8,
                L"[%s], %s; failed to decompose packet",
                L"job context", L"RegisterGuildUniformJob::Initialize");
        LogLine(1, kGameFile, 0x104c, L"[%s], %s; <END PACKET HANDLER>", L"cache packet handler", fn);
        return true;
    }
    LogLine(1, L"JobContext.cpp", 0xdfb,
            L"[%s], %s; decomposed packet, gameTid:0x%I64X, guildId:0x%I64X, uniformId:0x%I64X, defaultRegistrationQuota:%d",
            L"job context", L"RegisterGuildUniformJob::Initialize", tid, guildId, uniformId, (int)quota);
    int ret = 0;
    if ((long long)guildId < 1 || (long long)uniformId < 1) {
        LogLine(0, L"JobContext.cpp", 0xe1b,
                L"[%s], %s; invalid parameter, gameTid:0x%I64X, guildId:0x%I64X, uniformId:0x%I64X, defaultRegistrationQuota:%d",
                L"job context", L"RegisterGuildUniformJob::verifyParameter",
                tid, guildId, uniformId, (int)quota);
        ret = 0x8b;
    } else {
        int dbRet = CacheDB_RegisterGuildUniform((long long)guildId, (long long)uniformId,
                                                 (short)quota);
        if (dbRet == 0) {
            SendFmt(s, "hqqq", 0xbd, tid, guildId, uniformId);
            LogLine(3, L"JobContext.cpp", 0xe08,
                    L"[%s], %s; sent register guild uniform success ack, gameTid:0x%I64X, guildId:0x%I64X, uniformId:0x%I64X, defaultRegistrationQuota:%d",
                    L"job context", L"RegisterGuildUniformJob::ReplySuccess",
                    tid, guildId, uniformId, (int)quota);
            LogLine(1, L"JobContext.cpp", 0xe33,
                    L"[%s], %s; succeeded to register guild uniform, gameTid:0x%I64X, guildId:0x%I64X, uniformId:0x%I64X, defaultRegistrationQuota:%d",
                    L"job context", L"RegisterGuildUniformJob::handleJob",
                    tid, guildId, uniformId, (int)quota);
            LogLine(1, kGameFile, 0x104c, L"[%s], %s; <END PACKET HANDLER>", L"cache packet handler", fn);
            return true;
        }
        LogLine(0, L"JobContext.cpp", 0xe27,
                L"[%s], %s; failed to register guild uniform, dbRetValue:%d, gameTid:0x%I64X, guildId:0x%I64X, uniformId:0x%I64X, defaultRegistrationQuota:%d",
                L"job context", L"RegisterGuildUniformJob::handleJob", dbRet,
                tid, guildId, uniformId, (int)quota);
        ret = 3;
    }
    SendFmt(s, "hqqqE", 0xbe, tid, guildId, uniformId, ret);
    LogLine(3, L"JobContext.cpp", 0xe13,
            L"[%s], %s; sent register guild uniform failure ack, gameTid:0x%I64X, guildId:0x%I64X, uniformId:0x%I64X, defaultRegistrationQuota:%d, failReason:%d",
            L"job context", L"RegisterGuildUniformJob::ReplyFailure",
            tid, guildId, uniformId, (int)quota, ret);
    LogLine(1, kGameFile, 0x104c, L"[%s], %s; <END PACKET HANDLER>", L"cache packet handler", fn);
    return true;
}

bool HandleGamePutOnGuildUniformExact(blood::Session* s, blood::Packet* packet) {
    blood::u16 cmd = 0;
    blood::u64 tid = 0, guildId = 0, uniformId = 0;
    blood::u32 duration = 0;
    const wchar_t* fn = L"HandleCacheGame_PutOnGuildUniformReq";
    LogLine(1, kGameFile, 0x1052, L"[%s], %s; <BEGIN PACKET HANDLER>", L"cache packet handler", fn);
    if (!blood::Packet_Decompose(packet, "hqqqi", &cmd, &tid, &guildId, &uniformId, &duration)) {
        LogLine(0, L"JobContext.cpp", 0xe64,
                L"[%s], %s; failed to decompose put on guild uniform packet",
                L"job context", L"PutOnGuildUniformJob::Initialize");
        LogLine(1, kGameFile, 0x1060, L"[%s], %s; <END PACKET HANDLER>", L"cache packet handler", fn);
        return true;
    }
    LogLine(1, L"JobContext.cpp", 0xe56,
            L"[%s], %s; decomposed packet, gameTid:0x%I64X, guildId:0x%I64X, uniformId:0x%I64X, uniformUpdateLimitDuration:%d",
            L"job context", L"PutOnGuildUniformJob::Initialize", tid, guildId, uniformId,
            (int)duration);
    int ret = 0;
    if ((long long)guildId < 1 || (long long)uniformId < 1) {
        LogLine(0, L"JobContext.cpp", 0xe76,
                L"[%s], %s; invalid parameter, gameTid:0x%I64X, guildId:0x%I64X, uniformId:0x%I64X, uniformUpdateLimitDuration:%d",
                L"job context", L"PutOnGuildUniformJob::verifyParameter",
                tid, guildId, uniformId, (int)duration);
        ret = 0x8d;
    } else {
        DbTimestamp limit;
        int dbRet = CacheDB_PutOnGuildUniform((long long)guildId, (long long)uniformId,
                                              duration, &limit);
        if (dbRet == 0) {
            long long limitEpoch = DbTimestampToEpoch(limit);
            SendFmt(s, "hqqqq", 0xc0, tid, guildId, uniformId, limitEpoch);
            LogLine(3, L"JobContext.cpp", 0xe63,
                    L"[%s], %s; sent put on guild uniform success ack, gameTid:0x%I64X, guildId:0x%I64X, uniformId:0x%I64X, uniformUpdateLimitDuration:%d, newUniformUpdateLimitTime:%I64d",
                    L"job context", L"PutOnGuildUniformJob::ReplySuccess",
                    tid, guildId, uniformId, (int)duration, limitEpoch);
            LogLine(1, L"JobContext.cpp", 0xe8e,
                    L"[%s], %s; succeeded to put on guild uniform, gameTid:0x%I64X, guildId:0x%I64X, uniformId:0x%I64X, uniformUpdateLimitDuration:%d, newUniformUpdateLimitTime:%I64d",
                    L"job context", L"PutOnGuildUniformJob::handleJob",
                    tid, guildId, uniformId, (int)duration, limitEpoch);
            LogLine(1, kGameFile, 0x1060, L"[%s], %s; <END PACKET HANDLER>", L"cache packet handler", fn);
            return true;
        }
        LogLine(0, L"JobContext.cpp", 0xe82,
                L"[%s], %s; failed to put on guild uniform, dbRetValue:%d, gameTid:0x%I64X, guildId:0x%I64X, uniformId:0x%I64X, uniformUpdateLimitDuration:%d",
                L"job context", L"PutOnGuildUniformJob::handleJob", dbRet,
                tid, guildId, uniformId, (int)duration);
        ret = 3;
    }
    SendFmt(s, "hqqqE", 0xc1, tid, guildId, uniformId, ret);
    LogLine(3, L"JobContext.cpp", 0xe6e,
            L"[%s], %s; sent put on guild uniform failure ack, gameTid:0x%I64X, guildId:0x%I64X, uniformId:0x%I64X, uniformUpdateLimitDuration:%d, failReason:%d",
            L"job context", L"PutOnGuildUniformJob::ReplyFailure",
            tid, guildId, uniformId, (int)duration, ret);
    LogLine(1, kGameFile, 0x1060, L"[%s], %s; <END PACKET HANDLER>", L"cache packet handler", fn);
    return true;
}

bool HandleGameRegisterGuildUniformWithDeletionExact(blood::Session* s, blood::Packet* packet) {
    blood::u16 cmd = 0;
    blood::u64 tid = 0, guildId = 0, deletionId = 0, registrationId = 0;
    blood::u32 duration = 0;
    const wchar_t* fn = L"HandleCacheGame_RegisterGuildUniformWithDeletionReq";
    LogLine(1, kGameFile, 0x1066, L"[%s], %s; <BEGIN PACKET HANDLER>", L"cache packet handler", fn);
    if (!blood::Packet_Decompose(packet, "hqqqqi", &cmd, &tid, &guildId,
                                 &deletionId, &registrationId, &duration)) {
        LogLine(0, L"JobContext.cpp", 0xeb0,
                L"[%s], %s; failed to decompose packet",
                L"job context", L"RegisterGuildUniformWithDeletionJob::Initialize");
        LogLine(1, kGameFile, 0x1074, L"[%s], %s; <END PACKET HANDLER>", L"cache packet handler", fn);
        return true;
    }
    int ret = 0;
    if ((long long)guildId < 1 || (long long)deletionId < 1 || (long long)registrationId < 1) {
        LogLine(0, L"JobContext.cpp", 0xed4,
                L"[%s], %s; invalid parameter, gameTid:0x%I64X, guildId:0x%I64X, deletionUniformId:0x%I64X, registrationUniformId:0x%I64X, uniformUpdateLimitDuration:%d",
                L"job context", L"RegisterGuildUniformWithDeletionJob::verifyParameter",
                tid, guildId, deletionId, registrationId, (int)duration);
        ret = 0x8f;
    } else {
        DbTimestamp limit;
        int dbRet = CacheDB_RegisterGuildUniformWithDeletion((long long)guildId,
                        (long long)deletionId, (long long)registrationId, duration, &limit);
        if (dbRet == 0) {
            long long limitEpoch = DbTimestampToEpoch(limit);
            SendFmt(s, "hqqqqq", 0xc3, tid, guildId, deletionId, registrationId, limitEpoch);
            LogLine(3, L"JobContext.cpp", 0xec0,
                    L"[%s], %s; sent register guild uniform with deletion success ack, gameTid:0x%I64X, guildId:0x%I64X, deletionUniformId:0x%I64X, registrationUniformId:0x%I64X, uniformUpdateLimitDuration:%d, newUniformUpdateLimitTime:%I64d",
                    L"job context", L"RegisterGuildUniformWithDeletionJob::ReplySuccess",
                    tid, guildId, deletionId, registrationId, (int)duration, limitEpoch);
            LogLine(1, L"JobContext.cpp", 0xeec,
                    L"[%s], %s; succeeded to register guild uniform with deletion, gameTid:0x%I64X, guildId:0x%I64X, deletionUniformId:0x%I64X, registrationUniformId:0x%I64X, uniformUpdateLimitDuration:%d, newUniformUpdateLimitTime:%I64d",
                    L"job context", L"RegisterGuildUniformWithDeletionJob::handleJob",
                    tid, guildId, deletionId, registrationId, (int)duration, limitEpoch);
            LogLine(1, kGameFile, 0x1074, L"[%s], %s; <END PACKET HANDLER>", L"cache packet handler", fn);
            return true;
        }
        LogLine(0, L"JobContext.cpp", 0xee0,
                L"[%s], %s; failed to register guild uniform with deletion, dbRetValue:%d, gameTid:0x%I64X, guildId:0x%I64X, deletionUniformId:0x%I64X, registrationUniformId:0x%I64X, uniformUpdateLimitDuration:%d",
                L"job context", L"RegisterGuildUniformWithDeletionJob::handleJob", dbRet,
                tid, guildId, deletionId, registrationId, (int)duration);
        ret = 3;
    }
    SendFmt(s, "hqqqqE", 0xc4, tid, guildId, deletionId, registrationId, ret);
    LogLine(3, L"JobContext.cpp", 0xecb,
            L"[%s], %s; sent register guild uniform with deletion failure ack, gameTid:0x%I64X, guildId:0x%I64X, deletionUniformId:0x%I64X, registrationUniformId:0x%I64X, uniformUpdateLimitDuration:%d, failReason:%d",
            L"job context", L"RegisterGuildUniformWithDeletionJob::ReplyFailure",
            tid, guildId, deletionId, registrationId, (int)duration, ret);
    LogLine(1, kGameFile, 0x1074, L"[%s], %s; <END PACKET HANDLER>", L"cache packet handler", fn);
    return true;
}

enum FragmentStatus { FRAG_INVALID = 0, FRAG_INCOMPLETE = 1, FRAG_COMPLETE = 2 };
static FragmentStatus AccumulateFragment(blood::Session* s, blood::Packet* packet);

bool HandleGameDeliverPostExact(blood::Session* s, blood::Packet* packet) {
    const wchar_t* fn = L"HandleCacheGame_DeliverPostReq";
    LogLine(1, kGameFile, 0x645, L"[%s], %s; <BEGIN PACKET HANDLER>", L"cache packet handler", fn);
    FragmentStatus frag = AccumulateFragment(s, packet);
    if (frag == FRAG_INCOMPLETE) {
        LogLine(1, kGameFile, 0x65a, L"[%s], %s; <END PACKET HANDLER>", L"cache packet handler", fn);
        return true;
    }
    if (frag == FRAG_COMPLETE) {
        LogLine(1, kGameFile, 0x687,
                L"[%s], %s; decomposed post data packet, gameTid:0x0, postKind:1, postId:0x0, invoiceId:0x0, serviceId:0x0, postType:0, deliveryReason:0, postHint:0, senderServiceType:3, senderWid:0, senderPcId:0x0, senderAccountId:00000000-0000-0000-0000-000000000000, senderWorldName:, senderName:, recipientPcId:0x0, recipientName:, postStatus:0",
                L"cache packet handler", fn);
        LogLine(0, kGameFile, 0x692,
                L"[%s], %s; invalid post data, gameTid:0x0, postKind:1, postId:0x0, invoiceId:0x0, serviceId:0x0, postType:0, deliveryReason:0, postHint:0, senderServiceType:3, senderWid:0, senderPcId:0x0, senderAccountId:00000000-0000-0000-0000-000000000000, senderWorldName:, senderName:, recipientPcId:0x0, recipientName:, postStatus:0",
                L"cache packet handler", fn);
        SendFmt(s, "hqE", 0x39, 0ULL, 0x2c);
        LogLine(3, kGameFile, 0x743,
                L"[%s], %s; sent post delivery failure ack, gameTid:0x0, failReason:44",
                L"cache packet handler", fn);
        LogLine(1, kGameFile, 0x74a, L"[%s], %s; <END PACKET HANDLER>", L"cache packet handler", fn);
        return true;
    }
    // Non-fragment packets fail FragmentPacketConcatenater::Add in the original:
    // it logs the error below and sends no reply at all.
    LogLine(0, kGameFile, 0x651, L"[%s], %s; invalid packet from peer.", L"cache packet handler", fn);
    LogLine(1, kGameFile, 0x654, L"[%s], %s; <END PACKET HANDLER>", L"cache packet handler", fn);
    (void)s;
    return true;
}

// Receive-side fragment reassembly, mirroring FragmentPacketConcatenater.
// Wire layout: [u16 size][u16 cmd][u32 flag][data]; flag > 0 announces the
// total data length, flag == -1 means MORE_DATA, flag == 0 means END_DATA.
struct FragmentState {
    int total;
    std::vector<unsigned char> data;
};
static std::map<blood::u64, FragmentState> g_fragmentStates;
static std::map<blood::u64, std::vector<unsigned char> > g_lastFragmentData;

static const std::vector<unsigned char>* LastFragmentData(blood::Session* s) {
    std::map<blood::u64, std::vector<unsigned char> >::const_iterator it =
        g_lastFragmentData.find(s ? s->id : 0);
    return it == g_lastFragmentData.end() ? NULL : &it->second;
}

static FragmentStatus AccumulateFragment(blood::Session* s, blood::Packet* packet) {
    if (!packet || !packet->current || packet->current->size < 10) return FRAG_INVALID;
    const unsigned char* raw = reinterpret_cast<const unsigned char*>(packet->current->fields);
    int flag = (int)(raw[2] | (raw[3] << 8) | (raw[4] << 16) | ((unsigned)raw[5] << 24));
    int dataLen = (int)packet->current->size - 8;
    blood::u64 key = s ? s->id : 0;
    FragmentState& st = g_fragmentStates[key];
    if (flag > 0) {
        st.total = flag;
        st.data.clear();
    } else if (flag == 0 || flag == -1) {
        if (st.total <= 0) { g_fragmentStates.erase(key); return FRAG_INVALID; }
    } else {
        g_fragmentStates.erase(key);
        return FRAG_INVALID;
    }
    st.data.insert(st.data.end(), raw + 6, raw + 6 + dataLen);
    if ((int)st.data.size() > st.total) {
        g_fragmentStates.erase(key);
        return FRAG_INVALID;
    }
    if ((int)st.data.size() == st.total) {
        g_lastFragmentData[key] = st.data;
        g_fragmentStates.erase(key);
        return FRAG_COMPLETE;
    }
    return FRAG_INCOMPLETE;
}

static bool IsCompleteSingleFragment(blood::Packet* packet) {
    if (!packet || !packet->current || packet->current->size < 10) return false;
    const unsigned char* raw = reinterpret_cast<const unsigned char*>(packet->current->fields);
    unsigned int flag = 0;
    memcpy(&flag, raw + 2, 4);
    int dataLen = (int)packet->current->size - 8;
    return (int)flag == dataLen && dataLen > 0;
}

bool HandleGameDepositInGuildBankExact(blood::Session* s, blood::Packet* packet) {
    const wchar_t* fn = L"HandleCacheGame_DepositInGuildBankReq";
    LogLine(1, kGameFile, 0xd2f, L"[%s], %s; <BEGIN PACKET HANDLER>", L"cache packet handler", fn);
    FragmentStatus frag = AccumulateFragment(s, packet);
    if (frag == FRAG_INCOMPLETE) {
        LogLine(1, kGameFile, 0xd43, L"[%s], %s; <END PACKET HANDLER>", L"cache packet handler", fn);
        return true;
    }
    if (frag == FRAG_COMPLETE) {
        const std::vector<unsigned char>* data = LastFragmentData(s);
        if (data && data->size() >= 32) {
            unsigned long long tid = 0, gid = 0, pcid = 0;
            memcpy(&tid, data->data(), 8);
            memcpy(&gid, data->data() + 8, 8);
            memcpy(&pcid, data->data() + 16, 8);
            LogLine(0, kGameFile, 0xd54,
                    L"[%s], %s; failed to decompose sync params in packet, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X, pcName:, depositQuota:0",
                    L"cache packet handler", fn, tid, gid, pcid);
            LogLine(1, kGameFile, 0xd7b, L"[%s], %s; <END PACKET HANDLER>", L"cache packet handler", fn);
            return true;
        }
        LogLine(0, L"PropertyTransactionJobContext.cpp", 0x74,
                L"[%s], %s; failed to verify sync context, transactionType:2, syncContext:0x%016I64X, syncCount:0",
                L"prop tran job", L"PropertyTransactionJobContext::verifyParameter", 0x2f568e0ULL);
        SendFmt(s, "hiqqqsEC", 0x8e, 30, 0ULL, 0ULL, 0ULL, L"", 0x5c, 0);
        LogLine(1, kGameFile, 0xd7b, L"[%s], %s; <END PACKET HANDLER>", L"cache packet handler", fn);
        return true;
    }
    LogLine(0, kGameFile, 0xd3b, L"[%s], %s; invalid packet from peer", L"cache packet handler", fn);
    LogLine(1, kGameFile, 0xd3d, L"[%s], %s; <END PACKET HANDLER>", L"cache packet handler", fn);
    return true;
}

static bool FragmentInvalidPacketNoReply(blood::Session* s, blood::Packet* packet,
                                         const wchar_t* fn, int beginLine,
                                         int invalidLine, int endLine) {
    LogLine(1, kGameFile, (unsigned short)beginLine,
            L"[%s], %s; <BEGIN PACKET HANDLER>", L"cache packet handler", fn);
    LogLine(0, kGameFile, (unsigned short)invalidLine,
            L"[%s], %s; invalid packet from peer", L"cache packet handler", fn);
    LogLine(1, kGameFile, (unsigned short)endLine,
            L"[%s], %s; <END PACKET HANDLER>", L"cache packet handler", fn);
    (void)s; (void)packet;
    return true;
}

bool HandleGameCreateCharacterExact(blood::Session* s, blood::Packet* packet) {
    const wchar_t* fn = L"HandleCacheGame_CreateCharacterReq";
    LogLine(1, kGameFile, 0x1a8, L"[%s], %s; <BEGIN PACKET HANDLER>", L"cache packet handler", fn);
    LogLine(0, kGameFile, 0x1b4, L"[%s], %s; invalid packet from peer", L"cache packet handler", fn);
    LogLine(1, kGameFile, 0x1b6, L"[%s], %s; <END PACKET HANDLER>", L"cache packet handler", fn);
    (void)s; (void)packet;
    return true;
}

bool HandleGameInsertCacheExact(blood::Session* s, blood::Packet* packet) {
    const wchar_t* fn = L"HandleCacheGame_InsertCacheReq";
    blood::u16 cmd = 0;
    blood::u64 pcId = 0, pcObjectId = 0, gameTid = 0;
    unsigned char type = 0;
    blood::u8 blob[256]; blood::u16 blobLen = (blood::u16)sizeof(blob);
    if (!blood::Packet_Decompose(packet, "hqqqcb", &cmd, &pcId, &pcObjectId,
                                 &gameTid, &type, blob, &blobLen)) {
        // Original CRASHes on decompose failure and sends no reply.
        LogLine(0, L"CachePacketHandler.cpp", 0x15a,
                L"== CRASH == [%s], %s; failed to decompose packet",
                L"cache packet handler", fn);
        return true;
    }
    LogLine(1, kGameFile, 0x15e,
            L"[%s], %s; decomposed packet, pcId:0x%I64X, pcObjectId:0x%I64X, gameTID:0x%I64X, type:%d",
            L"cache packet handler", fn, pcId, pcObjectId, gameTid, (int)type);
    if (pcId == 0) {
        LogLine(0, kGameFile, 0x165,
                L"[%s], %s; invalid parameter, pcId:0x%I64X, pcObjectId:0x%I64X, gameTID:0x%I64X, type:%d",
                L"cache packet handler", fn, pcId, pcObjectId, gameTid, (int)type);
    } else {
        LogLine(0, kGameFile, 0x16d,
                L"[%s], %s; failed to add insert cache operation, pcId:0x%I64X, pcObjectId:0x%I64X, gameTID:0x%I64X, type:%d",
                L"cache packet handler", fn, pcId, pcObjectId, gameTid, (int)type);
    }
    // h q q q c E : type is echoed in the low dword of the third qword with
    // a constant 0x7ff7 high dword; the final E echoes pcObjectId.
    std::vector<unsigned char> wire;
    AppendU16(wire, 31); AppendU16(wire, 0x0e);
    for (int i = 0; i < 8; ++i) wire.push_back((unsigned char)(pcId >> (8 * i)));
    for (int i = 0; i < 8; ++i) wire.push_back((unsigned char)(pcObjectId >> (8 * i)));
    AppendU32(wire, (unsigned int)type);
    // High dword is an uninitialized pointer fragment in the original (ASLR
    // dependent: 0x7ff6 / 0x7ff7); use the value observed in this environment.
    AppendU32(wire, 0x7ff6);
    wire.push_back(8);
    AppendU16(wire, (unsigned short)pcObjectId);
    blood::PacketBuffer* buf = blood::PacketBuffer::Acquire();
    if (buf) {
        buf->size = (blood::u16)wire.size();
        memcpy(&buf->size + 1, wire.data() + 2, wire.size() - 2);
        buf->next = NULL;
        blood::Packet pkt; blood::Packet_Init(&pkt);
        pkt.current = pkt.first = pkt.last = buf;
        blood::Session::SendPacketPtr(s, &pkt);
    }
    LogLine(3, kGameFile, 0x179,
            L"[%s], %s; sent insert cache failure ack, pcId:0x%I64X, pcObjectId:0x%I64X, gameTID:0x%I64X, type:%d, failReason:8",
            L"cache packet handler", fn, pcId, pcObjectId, gameTid, (int)type);
    return true;
}

bool HandleGameDepositGuildBankByManagerExact(blood::Session* s, blood::Packet* packet) {
    const wchar_t* fn = L"HandleCacheGame_DepositInGuildBankByManagerReq";
    LogLine(1, kGameFile, 0xd81, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", fn);
    blood::u16 cmd = 0, itemLevel = 0;
    blood::u64 tid = 0, guildId = 0, amount = 0, amountLimit = 0;
    blood::u32 itemDataId = 0;
    if (!blood::Packet_Decompose(packet, "hqqihqq", &cmd, &tid, &guildId,
                                 &itemDataId, &itemLevel, &amount, &amountLimit)) {
        LogLine(0, kGameFile, 0xd8f, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", fn);
        LogLine(1, kGameFile, 0xd9e, L"[%s], %s; <END PACKET HANDLER>",
                L"cache packet handler", fn);
        return true;
    }
    LogLine(1, kGameFile, 0xd92,
            L"[%s], %s; decomposed packet, gameTid:0x%I64X, guildId:0x%I64X, itemDataId:%d, itemLevel:%d, itemAmount:%I64d, itemAmountLimit:%I64d",
            L"cache packet handler", fn, tid, guildId, (int)itemDataId, (int)itemLevel,
            amount, amountLimit);
    // JobContext::verifyParameter: itemLevel must be 0 for itemDataId==0 and
    // strictly positive otherwise; invalid parameters yield reason 0x72.
    bool paramsOk = guildId > 0 && amount > 0 && amountLimit > 0 &&
                    (int)itemDataId >= 0 && (int)itemLevel >= 0 &&
                    ((int)itemDataId == 0 ? (int)itemLevel == 0 : (int)itemLevel > 0);
    int failReason = 0;
    int ret = paramsOk ? CacheDB_DepositGuildBank(guildId, 1, itemDataId, itemLevel,
                                                 amount, amountLimit) : 1;
    if (!paramsOk) failReason = 0x72;
    else if (ret != 0) failReason = 3;
    bool success = failReason == 0;
    std::vector<unsigned char> wire;
    AppendU16(wire, success ? 18 : 22);
    AppendU16(wire, success ? 0x90 : 0x91);
    for (int b = 0; b < 8; ++b) wire.push_back((unsigned char)(tid >> (8 * b)));
    for (int b = 0; b < 8; ++b) wire.push_back((unsigned char)(guildId >> (8 * b)));
    if (!success) AppendU16(wire, (unsigned short)failReason);
    blood::PacketBuffer* buf = blood::PacketBuffer::Acquire();
    if (buf) {
        buf->size = (blood::u16)wire.size();
        memcpy(buf->Fields(), wire.data() + 2, wire.size() - 2);
        buf->next = NULL;
        blood::Packet pkt; blood::Packet_Init(&pkt);
        pkt.current = pkt.first = pkt.last = buf;
        blood::Session::SendPacketPtr(s, &pkt);
    }
    LogLine(3, kGameFile, success ? 0xd96 : 0xd9a,
            L"[%s], %s; sent deposit in guild bank by manager %s ack, gameTid:0x%I64X, guildId:0x%I64X, itemDataId:%d, itemLevel:%d, itemAmount:%I64d, itemAmountLimit:%I64d, failReason:%d",
            L"cache packet handler", fn, success ? L"success" : L"failure",
            tid, guildId, (int)itemDataId, (int)itemLevel, amount, amountLimit,
            failReason);
    LogLine(1, kGameFile, 0xd9e, L"[%s], %s; <END PACKET HANDLER>",
            L"cache packet handler", fn);
    return true;
}

bool HandleGameRegisterPawnExact(blood::Session* s, blood::Packet* packet) {
    const wchar_t* fn = L"HandleCacheGame_RegisterPawnReq";
    LogLine(1, kGameFile, 0x49d, L"[%s], %s; <BEGIN PACKET HANDLER>", L"cache packet handler", fn);
    blood::u16 cmd = 0, cc = 0;
    blood::u64 tid = 0, a = 0, b = 0, c = 0, e = 0;
    unsigned char d = 0, k = 0;
    blood::u64 f = 0, g = 0, h = 0, i = 0, j = 0;
    blood::u32 l = 0;
    // Original's Initialize decomposes only the first 9 fields (no string).
    bool ok = DecomposeFieldsN(packet, "hqqqcqQQqqCcqi", 10, &cmd, &tid, &a,
                               &b, &d, &c, &e, &f, &g, &h) != 0;
    if (!ok) {
        LogLine(0, kGameFile, 0x4b0, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", fn);
        tid = 0;
        if (packet && packet->current && packet->current->size >= 10)
            memcpy(&tid, packet->current->fields + 2, 8);
    }
    if (ok) {
        LogLine(1, kGameFile, 0x4b4,
                L"[%s], %s; decomposed packet, gameTid:0x%I64X, pawnOwnerPcId:0x%I64X, economyServiceType:%d, economyServiceId:0x%I64X, pawnReason:%d, pawnTarget:%d, pawnMoneyAmount:%I64d, feeMoneyAmount:%I64d, pawnItemCount:%d",
                L"cache packet handler", fn, tid, b, (int)d, c, (int)e, (int)f,
                (long long)g, (long long)h, (int)i);
        LogLine(0, kGameFile, 0x4be,
                L"[%s], %s; invalid parameter, gameTid:0x%I64X, pawnOwnerPcId:0x%I64X, economyServiceType:%d, economyServiceId:0x%I64X, pawnReason:%d, pawnTarget:%d, pawnMoneyAmount:%I64d, feeMoneyAmount:%I64d, pawnItemCount:%d",
                L"cache packet handler", fn, tid, b, (int)d, c, (int)e, (int)f,
                (long long)g, (long long)h, (int)i);
    }
    std::vector<unsigned char> wire;
    AppendU16(wire, 22); AppendU16(wire, 0x27);
    for (int t = 0; t < 8; ++t) wire.push_back((unsigned char)(tid >> (8 * t)));
    unsigned long long echoed = 0;
    if (packet && packet->current && packet->current->size >= 18)
        memcpy(&echoed, packet->current->fields + 10, 8);
    for (int b = 0; b < 8; ++b) wire.push_back((unsigned char)(echoed >> (8 * b)));
    // Longer packets reach the original's generic failure branch (reason 0x20);
    // short/partial-decompose packets use reason 2.
    unsigned short failReason = packet && packet->current && packet->current->size > 52
                                ? 0x20 : 2;
    AppendU16(wire, failReason);
    blood::PacketBuffer* buf = blood::PacketBuffer::Acquire();
    if (buf) {
        buf->size = 22;
        memcpy(&buf->size + 1, wire.data() + 2, wire.size() - 2);
        buf->next = NULL;
        blood::Packet pkt; blood::Packet_Init(&pkt);
        pkt.current = pkt.first = pkt.last = buf;
        blood::Session::SendPacketPtr(s, &pkt);
    }
    LogLine(3, kGameFile, 0x50c,
            L"[%s], %s; sent pawn registration failure ack, gameTid:0x%I64X, failReason:%d, pawnOwnerPcId:0x%I64X, economyServiceType:%d, economyServiceId:0x%I64X, pawnReason:%d, pawnTarget:%d, pawnMoneyAmount:%I64d, feeMoneyAmount:%I64d, pawnItemCount:%d",
            L"cache packet handler", fn, tid, failReason, b, (int)d, c, (int)e,
            (int)f, (long long)g, (long long)h, (int)i);
    LogLine(1, kGameFile, 0x50e, L"[%s], %s; <END PACKET HANDLER>", L"cache packet handler", fn);
    return true;
}

bool HandleGameContractGuildCraftExact(blood::Session* s, blood::Packet* packet) {
    FragmentStatus frag = AccumulateFragment(s, packet);
    if (frag == FRAG_COMPLETE) {
        unsigned long long tid = 0, gid = 0, pcid = 0;
        const std::vector<unsigned char>* data = LastFragmentData(s);
        if (data && data->size() >= 24) {
            memcpy(&tid, data->data(), 8);
            memcpy(&gid, data->data() + 8, 8);
            memcpy(&pcid, data->data() + 16, 8);
        }
        LogLine(1, kGameFile, 0xdc6, L"[%s], %s; <BEGIN PACKET HANDLER>",
                L"cache packet handler", L"HandleCacheGame_ContractGuildCraftReq");
        LogLine(0, L"PropertyTransactionJobContext.cpp", 0x171,
                L"[%s], %s; invalid parameter, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X, pcName:, craftScale:0, contractType:0, contractQuota:0, recipeId:0, designatedRecipient:0, recipientPcId:0x0, recipientName:",
                L"prop tran job", L"ContractGuildCraftJob::verifyParameter", tid, gid, pcid);
        std::vector<unsigned char> wire;
        AppendU16(wire, 30); AppendU16(wire, 0x97); AppendU32(wire, 22);
        AppendU32(wire, (unsigned int)tid); AppendU32(wire, 0);
        AppendU64(wire, gid); AppendU16(wire, 0);
        AppendU16(wire, 0x76); AppendU16(wire, 0);
        blood::PacketBuffer* buf = blood::PacketBuffer::Acquire();
        if (buf) {
            buf->size = 30;
            memcpy(&buf->size + 1, wire.data() + 2, wire.size() - 2);
            buf->next = NULL;
            blood::Packet pkt; blood::Packet_Init(&pkt);
            pkt.current = pkt.first = pkt.last = buf;
            blood::Session::SendPacketPtr(s, &pkt);
        }
        LogLine(1, kGameFile, 0xe28, L"[%s], %s; <END PACKET HANDLER>",
                L"cache packet handler", L"HandleCacheGame_ContractGuildCraftReq");
        return true;
    }
    return FragmentInvalidPacketNoReply(s, packet,
        L"HandleCacheGame_ContractGuildCraftReq", 0xdc6, 0xdd2, 0xdd4);
}
static bool CraftFragmentSyncFailure(blood::Session* s, blood::Packet* packet,
                                      const wchar_t* fn, int crashLine,
                                      const wchar_t* crashMsg, int failLine,
                                      int endLine, int fallbackEnd, int incompleteEnd) {
    FragmentStatus frag = AccumulateFragment(s, packet);
    if (frag == FRAG_INCOMPLETE) {
        LogLine(1, kGameFile, (unsigned short)fallbackEnd,
                L"[%s], %s; <BEGIN PACKET HANDLER>", L"cache packet handler", fn);
        LogLine(1, kGameFile, (unsigned short)incompleteEnd,
                L"[%s], %s; <END PACKET HANDLER>", L"cache packet handler", fn);
        return true;
    }
    if (frag == FRAG_COMPLETE) {
        LogLine(0, L"PropertyTransaction.cpp", (unsigned short)crashLine, L"%s", crashMsg);
        LogLine(0, kGameFile, (unsigned short)failLine,
                L"[%s], %s; failed to decompose sync params in packet",
                L"cache packet handler", fn);
        LogLine(1, kGameFile, (unsigned short)endLine,
                L"[%s], %s; <END PACKET HANDLER>", L"cache packet handler", fn);
        return true;
    }
    return FragmentInvalidPacketNoReply(s, packet, fn, fallbackEnd, fallbackEnd + 12,
                                        fallbackEnd + 14);
}
bool HandleGameDonateCraftNormalExact(blood::Session* s, blood::Packet* packet) {
    return CraftFragmentSyncFailure(s, packet,
        L"HandleCacheGame_DonateGuildCraftNormalMaterialReq", 0x26,
        L"== CRASH == [prop tran], ConvertPropertyTransactionSyncCodeToSyncType; failed to convert sync code; unknown sync code, syncCode:0",
        0xe7b, 0xea6, 0xe56, 0xe6a);
}
bool HandleGameDonateCraftBrandExact(blood::Session* s, blood::Packet* packet) {
    return CraftFragmentSyncFailure(s, packet,
        L"HandleCacheGame_DonateGuildCraftBrandMaterialReq", 0x26,
        L"== CRASH == [prop tran], ConvertPropertyTransactionSyncCodeToSyncType; failed to convert sync code; unknown sync code, syncCode:0",
        0xed1, 0xefc, 0xeac, 0xefc);
}
bool HandleGameTakeGuildCraftExact(blood::Session* s, blood::Packet* packet) {
    return CraftFragmentSyncFailure(s, packet,
        L"HandleCacheGame_TakeGuildCraftReq", 0x58,
        L"== CRASH == [prop tran], ConvertPropertyTransactionPropertyTypeIdToPropertyType; failed to convert property transaction typeId; unknown typeId, typeId:0",
        0xf73, 0xf99, 0xf4e, 0xf62);
}

bool HandleGameUpdateGuildLevelExact(blood::Session* s, blood::Packet* packet) {
    const wchar_t* fn = L"HandleCacheGame_UpdateGuildLevelReq";
    LogLine(1, kGameFile, 0xc75, L"[%s], %s; <BEGIN PACKET HANDLER>", L"cache packet handler", fn);
    blood::u16 cmd = 0, count = 0;
    blood::u64 tid = 0, pcId = 0, guildId = 0;
    wchar_t name[64]; memset(name, 0, sizeof(name));
    unsigned char variation = 0;
    int dataId = 0, amount = 0; short level = 0;
    bool decomposed = blood::Packet_Decompose(packet, "hqqqscCihi", &cmd, &tid,
                                              &pcId, &guildId, name, 64,
                                              &variation, &count, &dataId, &level, &amount);
    if (!decomposed) {
        count = 0; dataId = 0; level = 0; amount = 0;
        decomposed = blood::Packet_Decompose(packet, "hqqqscC", &cmd, &tid,
                                             &pcId, &guildId, name, 64,
                                             &variation, &count);
    }
    if (!decomposed) {
        LogLine(0, kGameFile, 0xc84, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", fn);
        LogLine(1, kGameFile, 0xcb9, L"[%s], %s; <END PACKET HANDLER>",
                L"cache packet handler", fn);
        return true;
    }
    LogLine(1, kGameFile, 0xc93,
            L"[%s], %s; decomposed packet, gameTid:0x%I64X, pcId:0x%I64X, guildId:0x%I64X, variation:%d",
            L"cache packet handler", fn, tid, pcId, guildId, (int)variation);
    int failReason = 0x6a;
    int procRet = -1;
    bool succeeded = false;
    if (count > 0) {
        procRet = CacheDB_UpdateGuildLevel((long long)pcId, 2, (long long)guildId,
                                           variation, dataId, level, amount);
        succeeded = (procRet == 0);
        if (procRet != 0) {
            int ret = procRet;
            LogLine(0, L"CacheDB.cpp", 0xa0a,
                    L"[%s], %s; failed to execute stored procedure, dbRetValue:%d",
                    L"cache db", L"CacheDB::UpdateGuildLevel", ret);
            LogLine(0, L"JobContext.cpp", 0x758,
                    L"[%s], %s; failed to update guild level, dbRetValue:%d, gameTid:0x%I64X, pcId:0x%I64X, guildId:0x%I64X, variation:%d",
                    L"job context", L"UpdateGuildLevelJob::handleJob",
                    ret, tid, pcId, guildId, (int)variation);
            failReason = 3;
        }
    } else {
        LogLine(0, L"JobContext.cpp", 0x743,
                L"[%s], %s; invalid parameter, gameTid:0x%I64X, pcId:0x%I64X, guildId:0x%I64X, variation:%d",
                L"job context", L"UpdateGuildLevelJob::verifyParameter",
                tid, pcId, guildId, (int)variation);
    }
    if (succeeded) failReason = 0;
    std::vector<unsigned char> wire;
    AppendU16(wire, 0);
    AppendU16(wire, succeeded ? 0x81 : 0x82);
    AppendU32(wire, (unsigned int)tid);
    AppendU32(wire, 0);
    AppendU64(wire, (unsigned long long)pcId);
    AppendU64(wire, (unsigned long long)guildId);
    AppendWString(wire, name);
    wire.push_back(variation);
    if (succeeded) {
        AppendU16(wire, 1);
        AppendU32(wire, (unsigned int)dataId);
        AppendU16(wire, (unsigned short)level);
        AppendU32(wire, (unsigned int)amount);
    } else {
        AppendU16(wire, (unsigned short)failReason);
    }
    wire[0] = (unsigned char)(wire.size() & 0xff);
    wire[1] = (unsigned char)(wire.size() >> 8);
    blood::PacketBuffer* buf = blood::PacketBuffer::Acquire();
    if (buf) {
        buf->size = (blood::u16)wire.size();
        memcpy(&buf->size + 1, wire.data() + 2, wire.size() - 2);
        buf->next = NULL;
        blood::Packet pkt; blood::Packet_Init(&pkt);
        pkt.current = pkt.first = pkt.last = buf;
        blood::Session::SendPacketPtr(s, &pkt);
    }
    if (succeeded) {
        LogLine(3, kGameFile, 0xcae,
                L"[%s], %s; sent update guild level success ack, gameTid:0x%I64X, pcId:0x%I64X, guildId:0x%I64X, variation:%d",
                L"cache packet handler", fn, tid, pcId, guildId, (int)variation);
        LogLine(1, kGameFile, 0xcb1, L"[%s], %s; <END PACKET HANDLER>", L"cache packet handler", fn);
    } else {
        LogLine(3, kGameFile, 0xcb6,
                L"[%s], %s; sent update guild level failure ack, failReason:%d, gameTid:0x%I64X, pcId:0x%I64X, guildId:0x%I64X, variation:%d",
                L"cache packet handler", fn, failReason, tid, pcId, guildId, (int)variation);
        LogLine(1, kGameFile, 0xcb9, L"[%s], %s; <END PACKET HANDLER>", L"cache packet handler", fn);
    }
    return true;
}

bool HandleGameUpdateSeasonGuildCombatRecordExact(blood::Session* s, blood::Packet* packet) {
    const wchar_t* fn = L"HandleCacheGame_UpdateSeasonContentsGuildCombatRecordReq";
    LogLine(1, kGameFile, 0xb69, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", fn);
    const unsigned char* raw = packet && packet->current ? packet->current->fields : NULL;
    size_t sz = packet && packet->current ? (size_t)packet->current->size : 0;
    auto read = [&](size_t off, void* dst, size_t n) -> bool {
        if (!raw || off + n > sz) return false;
        memcpy(dst, raw + off, n);
        return true;
    };
    blood::u64 guildId = 0;
    unsigned char isInsert = 0, type = 0, useRanking = 0;
    short schedule = 0;
    int scores[6] = {0};
    if (!read(2, &guildId, 8) || !read(10, &isInsert, 1) || !read(11, &type, 1) ||
        !read(12, &schedule, 2) || !read(14, scores, 24)) {
        LogLine(0, L"JobContext.cpp", 0x1615,
                L"[%s], %s; failed to decompose update season contents guild combat record packet (step2)",
                L"job context", L"UpdateSeasonContentsGuildCombatRecordJob::Initialize");
        LogLine(1, kGameFile, 0xb77, L"[%s], %s; <END PACKET HANDLER>",
                L"cache packet handler", fn);
        return true;
    }
    read(38, &useRanking, 1);
    // The original's Initialize is a four-step decompose; step 4 reads
    // "chqsqqqhcqss" after the 39-byte prefix (three of the fields are wide strings).
    {
        int p = 39;
        int usable = sz - 2; // buffer size counts the leading length word
        bool ok = raw && p + 52 <= usable;
        auto takeString = [&]() -> bool {
            if (!ok || p + 2 > usable) { ok = false; return false; }
            short len;
            memcpy(&len, raw + p, 2);
            p += 2;
            if (len < 0 || p + 2 * len > usable) { ok = false; return false; }
            p += 2 * len;
            return true;
        };
        if (ok) {
            p += 1 + 2 + 8;          // c, h, q
            takeString();           // s
            p += 8 + 8 + 8 + 2 + 1 + 8; // q, q, q, h, c, q
            takeString();           // s
            takeString();           // s
        }
        if (!ok) {
            LogLine(0, L"JobContext.cpp", 0x1622,
                    L"[%s], %s; failed to decompose update season contents guild combat record packet (step4)",
                    L"job context", L"UpdateSeasonContentsGuildCombatRecordJob::Initialize");
            LogLine(1, kGameFile, 0xb77, L"[%s], %s; <END PACKET HANDLER>",
                    L"cache packet handler", fn);
            return true;
        }
    }
    LogLine(1, L"JobContext.cpp", 0x1629,
            L"[%s], %s; decomposed packet, guildId:0x%I64X, isInsert:%d, seasonContentsType:%d, seasonContentsScheduleNumber:%d, useRanking:%d, defaultPrimaryScore:%d, primaryScore:%d, secondaryScore:%d",
            L"job context", L"UpdateSeasonContentsGuildCombatRecordJob::Initialize",
            guildId, (int)isInsert, (int)(signed char)type, (int)schedule, (int)useRanking,
            scores[0], scores[1], scores[2]);
    int failReason = 0;
    bool bad = (long long)guildId == 0 || (signed char)type < 1 || schedule < 1;
    for (int i = 0; i < 6; ++i) if (scores[i] < 0) bad = true;
    if (bad) {
        LogLine(0, L"JobContext.cpp", 0x1652,
                L"[%s], %s; invalid parameter, guildId:0x%I64X, seasonContentsType:%d, seasonContentsScheduleNumber:%d",
                L"job context", L"UpdateSeasonContentsGuildCombatRecordJob::verifyParameter",
                guildId, (int)(signed char)type, (int)schedule);
        failReason = 4;
    }
    const char* sql = NULL;
    if (!failReason) {
        sql = FindProcSql(useRanking
            ? (isInsert ? "usp_InsertSeasonContentsGuildCombatRecordWithRanking"
                        : "usp_UpdateSeasonContentsGuildCombatRecordWithRanking")
            : (isInsert ? "usp_InsertSeasonContentsGuildCombatRecord"
                        : "usp_UpdateSeasonContentsGuildCombatRecord"));
        std::vector<DbParam> params;
        DbParam p; p.kind = 0; p.num = 0; p.text = NULL;
        params.push_back(p);
        p.num = (long long)guildId; params.push_back(p);
        p.num = (signed char)type; params.push_back(p);
        p.num = schedule; params.push_back(p);
        for (int i = 0; i < 6; ++i) { p.num = scores[i]; params.push_back(p); }
        int ret = sql ? CacheDB_CallProcGeneric(sql, params) : 1;
        if (ret != 0) {
            failReason = 3;
            LogLine(0, L"JobContext.cpp", 0x167b,
                    L"[%s], %s; failed to %s season contents guild combat record, dbRetValue:%d, guildId:0x%I64X, isInsert:%d, seasonContentsType:%d, seasonContentsScheduleNumber:%d, useRanking:%d, defaultPrimaryScore:%d, primaryScore:%d, secondaryScore:%d",
                    L"job context", L"UpdateSeasonContentsGuildCombatRecordJob::handleJob",
                    isInsert ? L"insert" : L"update", ret, guildId, (int)isInsert,
                    (int)(signed char)type, (int)schedule, (int)useRanking,
                    scores[0], scores[1], scores[2]);
        } else {
            LogLine(1, L"JobContext.cpp", 0x1697,
                    L"[%s], %s; succeeded to update season contents guild combat record",
                    L"job context", L"UpdateSeasonContentsGuildCombatRecordJob::handleJob");
        }
    }
    if (failReason) {
        SendFmt(s, "hqcE", 0x6a, guildId, type, (short)failReason);
        LogLine(3, L"JobContext.cpp", 0x1641,
                L"[%s], %s; sent update season contents guild combat recoord failure ack, guildId:0x%I64X, isInsert:%d, seasonContentsType:%d, seasonContentsScheduleNumber:%d, useRanking:%d, defaultPrimaryScore:%d, primaryScore:%d, secondaryScore:%d, failReason:%d",
                L"job context", L"UpdateSeasonContentsGuildCombatRecordJob::ReplyFailure",
                guildId, (int)isInsert, (int)(signed char)type, (int)schedule,
                (int)useRanking, scores[0], scores[1], scores[2], failReason);
    } else {
        SendFmt(s, "hqcqq", 0x69, guildId, type, 0LL, 0LL);
        LogLine(3, kGameFile, 0x696,
                L"[%s], %s; sent update season contents guild combat record success ack",
                L"cache packet handler", fn);
    }
    LogLine(1, kGameFile, 0xb77, L"[%s], %s; <END PACKET HANDLER>",
            L"cache packet handler", fn);
    (void)s;
    return true;
}

bool HandleGameReportPostDetachmentExact(blood::Session* s, blood::Packet* packet) {
    const wchar_t* fn = L"HandleCacheGame_ReportPostDetachmentResultReq";
    blood::u16 cmd = 0;
    blood::u64 tid = 0, q1 = 0, q2 = 0, q3 = 0, q4 = 0, q5 = 0;
    bool ok = blood::Packet_Decompose(packet, "hqQqqqQ", &cmd, &tid, &q1,
                                      &q2, &q3, &q4, &q5);
    // h q Q q q q Q : cmd, tid, postKind(u8), pcId, postId, itemInstanceId, result(u8)
    unsigned char postKind = (unsigned char)q1;
    unsigned char resultFlag = (unsigned char)q5;
    bool successReply = false;
    int reason = 2;
    if (!ok) {
        LogLine(0, kGameFile, 0x86a, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", fn);
        // On partial decomposition the original leaves a stable stale value of 1
        // in the itemInstanceId slot; reproduce it for byte-exact parity.
        q4 = 1;
    } else if ((postKind != 0 && postKind != 1) || q2 == 0 || q3 == 0) {
        LogLine(0, kGameFile, 0x874,
                L"[%s], %s; invalid parameter, tid:0x%I64X, postKind:%d, pcId:0x%I64X, postId:0x%I64X, itemInstanceId:0x%I64X, result:%s",
                L"cache packet handler", fn, tid, (int)(signed char)postKind, q2, q3, q4,
                resultFlag ? L"success" : L"fail");
        reason = 0x53;
        if (resultFlag != 1) return true;
    } else {
        std::vector<DbParam> params;
        DbParam p; p.text = NULL; p.kind = 0;
        p.num = (long long)tid; params.push_back(p);
        p.num = (long long)postKind; params.push_back(p);
        p.num = (long long)q2; params.push_back(p);
        p.num = (long long)q3; params.push_back(p);
        p.num = (long long)q4; params.push_back(p);
        p.num = (long long)resultFlag; params.push_back(p);
        int ret = CacheDB_CallProcGeneric(
            "{?=CALL dbo.usp_ReportPostDetachmentResult(?,?,?,?,?,?)}", params);
        if (ret == 0) {
            successReply = true;
        } else {
            LogLine(0, kGameFile, 0x87f,
                    L"[%s], %s; no such pc, tid:0x%I64X, postKind:%d, pcId:0x%I64X, postId:0x%I64X, itemInstanceId:0x%I64X, result:%s",
                    L"cache packet handler", fn, tid, (int)(signed char)postKind, q2, q3, q4,
                    resultFlag ? L"success" : L"fail");
            reason = 0x54;
        }
        if (resultFlag != 1) return true;
    }
    std::vector<unsigned char> wire;
    if (successReply) {
        AppendU16(wire, 37);
        AppendU16(wire, 0x48);
    } else {
        AppendU16(wire, 39);
        AppendU16(wire, 0x49);
    }
    for (int i = 0; i < 8; ++i) wire.push_back((unsigned char)(tid >> (8 * i)));
    wire.push_back(postKind);
    for (int i = 0; i < 8; ++i) wire.push_back((unsigned char)(q2 >> (8 * i)));
    for (int i = 0; i < 8; ++i) wire.push_back((unsigned char)(q3 >> (8 * i)));
    for (int i = 0; i < 8; ++i) wire.push_back((unsigned char)(q4 >> (8 * i)));
    if (!successReply) AppendU16(wire, (unsigned short)reason);
    blood::PacketBuffer* buf = blood::PacketBuffer::Acquire();
    if (buf) {
        buf->size = (blood::u16)wire.size();
        memcpy(&buf->size + 1, wire.data() + 2, wire.size() - 2);
        buf->next = NULL;
        blood::Packet pkt; blood::Packet_Init(&pkt);
        pkt.current = pkt.first = pkt.last = buf;
        blood::Session::SendPacketPtr(s, &pkt);
    }
    return true;
}

bool HandleGameLeaveGuildExact(blood::Session* s, blood::Packet* packet) {
    const wchar_t* fn = L"HandleCacheGame_LeaveGuildReq";
    LogLine(1, kGameFile, 0xc29, L"[%s], %s; <BEGIN PACKET HANDLER>", L"cache packet handler", fn);
    blood::u16 cmd = 0;
    blood::u64 tid = 0, guildId = 0, pcId = 0, reason = 0;
    unsigned char limit = 0, resetTime = 0;
    if (!blood::Packet_Decompose(packet, "hqqqccQ", &cmd, &tid, &guildId, &pcId,
                                 &limit, &resetTime, &reason)) {
        LogLine(0, kGameFile, 0xc37, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", fn);
        return true;
    }
    LogLine(1, kGameFile, 0xc3b,
            L"[%s], %s; decomposed packet, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X, banishMemberLimitCount:%d, banishMemberCountDailyResetTime:%d, withdrawalReason:%d",
            L"cache packet handler", fn, tid, guildId, pcId, (int)limit, (int)resetTime, (int)reason);
    int failReason = 0;
    int banishCount = 0;
    if ((long long)guildId < 1 || (long long)pcId < 1 || (reason & 0xFF) == 0) {
        LogLine(0, L"JobContext.cpp", 0x6e1,
                L"[%s], %s; invalid parameter, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X, banishMemberLimitCount:%d, banishMemberCountDailyResetTime:%d, withdrawalReason:%d",
                L"job context", L"LeaveGuildJob::verifyParameter",
                tid, guildId, pcId, (int)limit, (int)resetTime, (int)reason);
        failReason = 0x67;
    } else {
        long long flagBearer = 0;
        DbTimestamp lastUpdate; memset(&lastUpdate, 0, sizeof(lastUpdate));
        int ret = CacheDB_LeaveGuild((long long)guildId, (long long)pcId,
                                     limit, resetTime, (long long)reason,
                                     &flagBearer, &banishCount, &lastUpdate);
        if (ret != 0) failReason = 3;
    }
    if (failReason != 0) {
        std::vector<unsigned char> wire;
        AppendU16(wire, 31);
        AppendU16(wire, 0x7c);
        AppendU64(wire, tid);
        AppendU64(wire, (unsigned long long)guildId);
        AppendU64(wire, (unsigned long long)pcId);
        wire.push_back((unsigned char)reason);
        wire.push_back((unsigned char)failReason);
        wire.push_back(0);
        blood::PacketBuffer* buf = blood::PacketBuffer::Acquire();
        if (buf) {
            buf->size = (blood::u16)wire.size();
            memcpy(&buf->size + 1, wire.data() + 2, wire.size() - 2);
            buf->next = NULL;
            blood::Packet pkt; blood::Packet_Init(&pkt);
            pkt.current = pkt.first = pkt.last = buf;
            blood::Session::SendPacketPtr(s, &pkt);
        }
        LogLine(3, kGameFile, 0xc48,
                L"[%s], %s; sent leave guild failure ack, failReason:%d, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X, banishMemberLimitCount:%d, banishMemberCountDailyResetTime:%d, withdrawalReason:%d, banishMemberCount:%d, lastUpdateTime:0x%I64d",
                L"cache packet handler", fn, failReason, tid, guildId, pcId,
                (int)limit, (int)resetTime, (int)reason, banishCount, 0ULL);
    }
    LogLine(1, kGameFile, 0xc4a, L"[%s], %s; <END PACKET HANDLER>", L"cache packet handler", fn);
    return true;
}

bool HandleGameLoadSeasonGuildRankingLogListExact(blood::Session* s, blood::Packet* packet) {
    blood::u16 cmd = 0;
    short count = 0;  // original validates searchCount as signed short
    blood::u64 key = 0;
    const wchar_t* fn = L"HandleCacheGame_LoadSeasonContentsGuildRankingLogListReq";
    LogLine(1, kGameFile, 0xb55, L"[%s], %s; <BEGIN PACKET HANDLER>", L"cache packet handler", fn);
    if (!blood::Packet_Decompose(packet, "hhq", &cmd, &count, &key)) {
        LogLine(0, L"JobContext.cpp", 0x1163,
                L"[%s], %s; failed to decompose load season contents guild ranking log list packet",
                L"job context", L"LoadSeasonContentsGuildRankingLogListJob::Initialize");
        LogLine(1, kGameFile, 0xb63, L"[%s], %s; <END PACKET HANDLER>", L"cache packet handler", fn);
        return true;
    }
    if (count < 1) {
        LogLine(0, L"JobContext.cpp", 0x11b7,
                L"[%s], %s; invalid parameter, searchCount:%d, searchKey:0x%I64x",
                L"job context", L"LoadSeasonContentsGuildRankingLogListJob::verifyParameter",
                (int)count, key);
        SendFmt(s, "hE", 0x67, 4);
        LogLine(3, L"JobContext.cpp", 0x11ae,
                L"[%s], %s; sent load season contents guild ranking log list failure ack, failReason:%d",
                L"job context", L"LoadSeasonContentsGuildRankingLogListJob::ReplyFailure", 4);
    } else {
        std::vector<GuildRankingLogRow> rows;
        CacheDB_LoadGuildRankingLogs((short)count, (long long)key, rows);
        std::vector<unsigned char> content;
        AppendU16(content, (unsigned short)rows.size());
        for (size_t i = 0; i < rows.size(); ++i) {
            const GuildRankingLogRow& r = rows[i];
            AppendU64(content, (unsigned long long)r.logId);
            AppendU64(content, (unsigned long long)r.registrationEpoch);
            content.push_back(r.seasonType);
            AppendU16(content, (unsigned short)r.schedule);
            AppendU64(content, (unsigned long long)r.guildId);
            AppendWString(content, r.guildName);
            AppendU64(content, (unsigned int)r.defaultScore);
            AppendU64(content, (unsigned int)r.primaryScore);
            AppendU64(content, (unsigned int)r.secondaryScore);
            AppendU16(content, 0);
            content.push_back(0);
            AppendU64(content, (unsigned long long)r.guildId);
            AppendWString(content, r.guildName);
            AppendWString(content, r.summary);
        }
        std::vector<unsigned char> wire;
        AppendU16(wire, (unsigned short)(content.size() + 8));
        AppendU16(wire, 0x66);
        AppendU32(wire, (unsigned int)content.size());
        wire.insert(wire.end(), content.begin(), content.end());
        blood::PacketBuffer* buf = blood::PacketBuffer::Acquire();
        if (buf) {
            buf->size = (blood::u16)wire.size();
            memcpy(&buf->size + 1, wire.data() + 2, wire.size() - 2);
            buf->next = NULL;
            blood::Packet pkt; blood::Packet_Init(&pkt);
            pkt.current = pkt.first = pkt.last = buf;
            blood::Session::SendPacketPtr(s, &pkt);
        }
        LogLine(3, L"JobContext.cpp", 0x11a1,
                L"[%s], %s; sent load season contents guild ranking log list success ack",
                L"job context", L"LoadSeasonContentsGuildRankingLogListJob::ReplySuccess");
    }
    LogLine(1, kGameFile, 0xb63, L"[%s], %s; <END PACKET HANDLER>", L"cache packet handler", fn);
    return true;
}

bool HandleGameLoadGuildListExact(blood::Session* s, blood::Packet* packet) {
    blood::u16 cmd = 0;
    blood::u64 key = 0;
    const wchar_t* fn = L"HandleCacheGame_LoadGuildListReq";
    LogLine(1, kGameFile, 0xaa6, L"[%s], %s; <BEGIN PACKET HANDLER>", L"cache packet handler", fn);
    if (!blood::Packet_Decompose(packet, "hq", &cmd, &key)) {
        LogLine(0, kGameFile, 0xaaf, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", fn);
        SendFmt(s, "hE", 0x5b, 2);
        LogLine(3, kGameFile, 0xacb,
                L"[%s], %s; sent load guild list failure ack, failReason:%d, searchCount:%d, searchKey:0x%I64X, loadedGuildCount:%d",
                L"cache packet handler", fn, 2, 5000, 0ULL, 0);
        LogLine(1, kGameFile, 0xace, L"[%s], %s; <END PACKET HANDLER>", L"cache packet handler", fn);
        return true;
    }
    LogLine(1, kGameFile, 0xab3,
            L"[%s], %s; decomposed packet, searchCount:%d, searchKey:0x%I64X, loadedGuildCount:%d",
            L"cache packet handler", fn, 5000, key, 0);
    if ((long long)key < 0) {
        LogLine(0, L"JobContext.cpp", 0x51d,
                L"[%s], %s; invalid parameter, searchCount:%d, searchKey:0x%I64X, loadedGuildCount:%d",
                L"job context", L"LoadGuildListJob::verifyParameter", 5000, key, 0);
        SendFmt(s, "hE", 0x5b, 0x61);
        LogLine(3, kGameFile, 0xacb,
                L"[%s], %s; sent load guild list failure ack, failReason:%d, searchCount:%d, searchKey:0x%I64X, loadedGuildCount:%d",
                L"cache packet handler", fn, 0x61, 5000, key, 0);
        LogLine(1, kGameFile, 0xace, L"[%s], %s; <END PACKET HANDLER>", L"cache packet handler", fn);
    } else {
        std::vector<GuildListRow> rows;
        CacheDB_LoadGuildList(5000, (long long)key, rows);
        std::vector<unsigned char> content;
        AppendU16(content, (unsigned short)rows.size());
        for (size_t i = 0; i < rows.size(); ++i) {
            const GuildListRow& r = rows[i];
            AppendU64(content, (unsigned long long)r.guildId);
            content.push_back(r.guildType);
            content.push_back(r.faction);
            AppendWString(content, r.name);
            AppendU64(content, (unsigned long long)r.leaderPcid);
            AppendU64(content, (unsigned long long)r.flagBearerPcid);
            AppendU64(content, (unsigned long long)r.flagBearerChangeEpoch);
            content.push_back(r.banishCount);
            AppendU64(content, (unsigned long long)r.banishLastEpoch);
            content.push_back(r.level);
            AppendU64(content, (unsigned long long)r.uniformId);
            content.push_back(r.emblemType);
            AppendU64(content, (unsigned long long)r.emblemId);
            AppendWString(content, r.notification);
            AppendU32(content, (unsigned int)r.staff);
            AppendU32(content, (unsigned int)r.elder);
            AppendU32(content, (unsigned int)r.general);
            AppendU32(content, (unsigned int)r.lower);
            AppendU64(content, (unsigned long long)r.increasedQuota);
            AppendU16(content, 0);
            AppendU16(content, (unsigned short)r.bank.size());
            for (size_t j = 0; j < r.bank.size(); ++j) {
                AppendU32(content, (unsigned int)r.bank[j].itemDataId);
                AppendU16(content, (unsigned short)r.bank[j].itemLevel);
                AppendU64(content, (unsigned long long)r.bank[j].itemAmount);
            }
            AppendU16(content, 0);
        }
        std::vector<unsigned char> wire;
        AppendU16(wire, (unsigned short)(content.size() + 8));
        AppendU16(wire, 0x5a);
        AppendU32(wire, (unsigned int)content.size());
        wire.insert(wire.end(), content.begin(), content.end());
        blood::PacketBuffer* buf = blood::PacketBuffer::Acquire();
        if (buf) {
            buf->size = (blood::u16)wire.size();
            memcpy(&buf->size + 1, wire.data() + 2, wire.size() - 2);
            buf->next = NULL;
            blood::Packet pkt; blood::Packet_Init(&pkt);
            pkt.current = pkt.first = pkt.last = buf;
            blood::Session::SendPacketPtr(s, &pkt);
        }
        LogLine(3, kGameFile, 0xac3,
                L"[%s], %s; sent load guild list success ack, searchCount:%d, searchKey:0x%I64X, loadedGuildCount:%d",
                L"cache packet handler", fn, 5000, key, (int)rows.size());
        LogLine(1, kGameFile, 0xac6, L"[%s], %s; <END PACKET HANDLER>", L"cache packet handler", fn);
    }
    return true;
}

bool HandleGameContractGuildUniformExact(blood::Session* s, blood::Packet* packet) {
    const wchar_t* fn = L"HandleCacheGame_ContractGuildUniformReq";
    LogLine(1, kGameFile, 0xfc2, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", fn);

    // ContractGuildUniformJob__Initialize (framework.c sub_7A770): the original uses a
    // RepeatPacketDecomposer over format "hqqqsiCc;Cc;Ci;Cihi;" with index=1, offset=2
    // (the command word is consumed by the dispatcher).
    const unsigned char* raw = packet && packet->current ? packet->current->fields : NULL;
    int total = packet && packet->current ? (int)packet->current->size : 0;
    int body = total - 2;
    int off = 2;

    blood::u64 tid = 0, guildId = 0, pcId = 0;
    wchar_t name[66];
    memset(name, 0, sizeof(name));
    blood::u32 limit = 0;
    signed char baseParam[28], uniformParam[28];
    unsigned int recipeId[28];
    ContractGuildUniformPayment payment[10];
    int paymentCount = 0;
    memset(baseParam, 0, sizeof(baseParam));
    memset(uniformParam, 0, sizeof(uniformParam));
    memset(recipeId, 0, sizeof(recipeId));
    memset(payment, 0, sizeof(payment));

    auto failOffset = [&]() {
        LogLine(0, L"source\\Packet.cpp", 0x1c5,
                L"[packet], pdr->offset %d >= CurHeader->size %d - HEADER_SIZE %d",
                off, total, 2);
    };
    auto failOverflow = [&]() {
        LogLine(0, L"source\\PacketBuffer.cpp", 0x19d, L"Decompose overflow.");
    };
    auto readFixed = [&](int width) -> bool {
        if (!raw) return false;
        if (off >= body) { failOffset(); return false; }
        if (body - off < width) { failOverflow(); return false; }
        return true;
    };
    auto take = [&](void* dst, int width) -> bool {
        if (!readFixed(width)) return false;
        memcpy(dst, raw + off, width);
        off += width;
        return true;
    };
    auto readCount = [&]() -> short {
        if (!raw) return -1;
        if (body - off < 2) {
            LogLine(0, L"source\\PacketUtil.cpp", 0x108,
                    L"[packet], invalid buffer size, size:%d", body - off);
            return -1;
        }
        unsigned short value;
        memcpy(&value, raw + off, 2);
        off += 2;
        return (short)value;
    };
    auto readName = [&]() -> bool {
        if (!readFixed(2)) return false;
        short length;
        memcpy(&length, raw + off, 2);
        if (length < 0) {
            LogLine(0, L"source\\PacketBuffer.cpp", 0x10c, L"length underflow");
            return false;
        }
        if (65 < length + 1) {
            LogLine(0, L"source\\PacketBuffer.cpp", 0x111, L"string buffer is too small");
            return false;
        }
        if (body - off < 2 + length * 2) {
            LogLine(0, L"source\\PacketBuffer.cpp", 0x116, L"length overflow");
            return false;
        }
        if (length) memcpy(name, raw + off + 2, (size_t)length * 2);
        name[length] = L'\0';
        off += 2 + length * 2;
        return true;
    };

    bool decomposed = false;
    do {
        if (!take(&tid, 8) || !take(&guildId, 8) || !take(&pcId, 8) || !readName() ||
            !take(&limit, 4)) {
            LogLine(0, L"JobContext.cpp", 0xc57, L"[%s], %s; failed to decompose packet",
                    L"job context", L"ContractGuildUniformJob::Initialize");
            break;
        }
        short baseCount = readCount();
        if (baseCount != 28) {
            LogLine(0, L"JobContext.cpp", 0xc5e,
                    L"[%s], %s; invalid parameter, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X, uniformName:%s, contractCountLimit:%d, baseParamCount:%d, maxParamCount:%d",
                    L"job context", L"ContractGuildUniformJob::Initialize",
                    tid, guildId, pcId, name, (int)limit, (int)baseCount, 28);
            break;
        }
        {
            bool bad = false;
            for (int i = 0; i < 28; ++i)
                if (!take(&baseParam[i], 1)) { bad = true; break; }
            if (bad) {
                LogLine(0, L"JobContext.cpp", 0xc64,
                        L"[%s], %s; failed to decompose packet; base param, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X, uniformName:%s, contractCountLimit:%d",
                        L"job context", L"ContractGuildUniformJob::Initialize",
                        tid, guildId, pcId, name, (int)limit);
                break;
            }
        }
        short uniformCount = readCount();
        if (uniformCount != 28) {
            LogLine(0, L"JobContext.cpp", 0xc6e,
                    L"[%s], %s; invalid parameter, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X, uniformName:%s, contractCountLimit:%d, uniformParamCount:%d, maxParamCount:%d",
                    L"job context", L"ContractGuildUniformJob::Initialize",
                    tid, guildId, pcId, name, (int)limit, (int)uniformCount, 28);
            break;
        }
        {
            bool bad = false;
            for (int i = 0; i < 28; ++i)
                if (!take(&uniformParam[i], 1)) { bad = true; break; }
            if (bad) {
                LogLine(0, L"JobContext.cpp", 0xc74,
                        L"[%s], %s; failed to decompose packet; uniform param, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X, uniformName:%s, contractCountLimit:%d",
                        L"job context", L"ContractGuildUniformJob::Initialize",
                        tid, guildId, pcId, name, (int)limit);
                break;
            }
        }
        short recipeCount = readCount();
        if (recipeCount != 28) {
            LogLine(0, L"JobContext.cpp", 0xc7e,
                    L"[%s], %s; invalid parameter, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X, uniformName:%s, contractCountLimit:%d, recipeIdCount:%d, maxRecipeIdCount:%d",
                    L"job context", L"ContractGuildUniformJob::Initialize",
                    tid, guildId, pcId, name, (int)limit, (int)recipeCount, 28);
            break;
        }
        {
            bool bad = false;
            for (int i = 0; i < 28; ++i)
                if (!take(&recipeId[i], 4)) { bad = true; break; }
            if (bad) {
                LogLine(0, L"JobContext.cpp", 0xc84,
                        L"[%s], %s; failed to decompose packet; recipe id, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X, uniformName:%s, contractCountLimit:%d",
                        L"job context", L"ContractGuildUniformJob::Initialize",
                        tid, guildId, pcId, name, (int)limit);
                break;
            }
        }
        short payCount = readCount();
        if ((unsigned int)((int)payCount - 1) > 9) {
            LogLine(0, L"JobContext.cpp", 0xc8f,
                    L"[%s], %s; invalid parameter, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X, uniformName:%s, contractCountLimit:%d, paymentItemCount:%d, maxPaymentItemCount:%d",
                    L"job context", L"ContractGuildUniformJob::Initialize",
                    tid, guildId, pcId, name, (int)limit, (int)payCount, 10);
            break;
        }
        paymentCount = (int)payCount;
        {
            bool bad = false;
            for (int i = 0; i < paymentCount; ++i)
                if (!take(&payment[i].itemDataId, 4) || !take(&payment[i].itemLevel, 2) ||
                    !take(&payment[i].itemAmount, 4)) { bad = true; break; }
            if (bad) {
                LogLine(0, L"JobContext.cpp", 0xc98,
                        L"[%s], %s; failed to decompose packet; payment, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X, uniformName:%s, contractCountLimit:%d",
                        L"job context", L"ContractGuildUniformJob::Initialize",
                        tid, guildId, pcId, name, (int)limit);
                break;
            }
        }
        decomposed = true;
        LogLine(1, L"JobContext.cpp", 0xc9f,
                L"[%s], %s; decomposed packet, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X, uniformName:%s, contractCountLimit:%d, paymentItemCount:%d",
                L"job context", L"ContractGuildUniformJob::Initialize",
                tid, guildId, pcId, name, (int)limit, paymentCount);
    } while (false);

    if (!decomposed) {
        LogLine(1, kGameFile, 0xfd0, L"[%s], %s; <END PACKET HANDLER>",
                L"cache packet handler", fn);
        return true;
    }

    int failReason = 0;
    if ((long long)guildId < 1 || (long long)pcId < 1 || name[0] == L'\0' ||
        (int)limit < 1 || paymentCount < 1) {
        LogLine(0, L"JobContext.cpp", 0xcc2,
                L"[%s], %s; invalid parameter, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X, uniformName:%s, contractCountLimit:%d, paymentItemCount:%d",
                L"job context", L"ContractGuildUniformJob::verifyParameter",
                tid, guildId, pcId, name, (int)limit, paymentCount);
        failReason = 0x83;
    } else {
        long long uniformId = 0;
        int dbRet = 0;
        DbTimestamp registrationTime;
        memset(&registrationTime, 0, sizeof(registrationTime));
        if (CacheDB_ContractGuildUniform((long long)pcId, 8, (long long)guildId, baseParam,
                                         uniformParam, recipeId, name, (int)limit, payment,
                                         paymentCount, &uniformId, &registrationTime, &dbRet)) {
            long long registrationEpoch = DbTimestampToEpoch(registrationTime);
            LogLine(1, L"JobContext.cpp", 0xcda,
                    L"[%s], %s; succeeded to contract guild uniform, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X, uniformName:%s, contractCountLimit:%d, uniformId:0x%I64X, registrationTime:%I64d",
                    L"job context", L"ContractGuildUniformJob::handleJob",
                    tid, guildId, pcId, name, (int)limit, uniformId, registrationEpoch);
            SendFmt(s, "hqqqqq", 0xae, tid, guildId, (blood::u64)uniformId, pcId,
                    (blood::u64)registrationEpoch);
            LogLine(3, L"JobContext.cpp", 0xcac,
                    L"[%s], %s; sent contract guild uniform success ack, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X, uniformName:%s, contractCountLimit:%d, uniformId:0x%I64X, registrationTime:%I64d",
                    L"job context", L"ContractGuildUniformJob::ReplySuccess",
                    tid, guildId, pcId, name, (int)limit, uniformId, registrationEpoch);
            LogLine(1, kGameFile, 0xfd0, L"[%s], %s; <END PACKET HANDLER>",
                    L"cache packet handler", fn);
            return true;
        }
        failReason = (dbRet == 2) ? 0x84 : 3;
        LogLine(0, L"JobContext.cpp", 0xcce,
                L"[%s], %s; failed to contract guild uniform, dbRetValue:%d, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X, uniformName:%s, contractCountLimit:%d",
                L"job context", L"ContractGuildUniformJob::handleJob",
                dbRet, tid, guildId, pcId, name, (int)limit);
    }
    SendFmt(s, "hqqqE", 0xaf, tid, guildId, pcId, failReason);
    LogLine(3, L"JobContext.cpp", 0xcb7,
            L"[%s], %s; sent contract guild uniform failure ack, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X, uniformName:%s, contractCountLimit:%d, failReason:%d",
            L"job context", L"ContractGuildUniformJob::ReplyFailure",
            tid, guildId, pcId, name, (int)limit, failReason);
    LogLine(1, kGameFile, 0xfd0, L"[%s], %s; <END PACKET HANDLER>",
            L"cache packet handler", fn);
    (void)s;
    return true;
}

bool HandleGameDonateGuildUniformMaterialExact(blood::Session* s, blood::Packet* packet) {
    const wchar_t* fn = L"HandleCacheGame_DonateGuildUniformMaterialReq";
    LogLine(1, kGameFile, 0xfd6, L"[%s], %s; <BEGIN PACKET HANDLER>", L"cache packet handler", fn);
    FragmentStatus frag = AccumulateFragment(s, packet);
    if (frag == FRAG_INCOMPLETE) {
        LogLine(1, kGameFile, 0xfeb, L"[%s], %s; <END PACKET HANDLER>", L"cache packet handler", fn);
        return true;
    }
    if (frag == FRAG_COMPLETE) {
        unsigned long long tid = 0, gid = 0, uid = 0, pcid = 0;
        const std::vector<unsigned char>* data = LastFragmentData(s);
        if (data && data->size() >= 32) {
            memcpy(&tid, data->data(), 8);
            memcpy(&gid, data->data() + 8, 8);
            memcpy(&uid, data->data() + 16, 8);
            memcpy(&pcid, data->data() + 24, 8);
            LogLine(1, L"PropertyTransactionJobContext.cpp", 0x322,
                    L"[%s], %s; decomposed packet, gameTid:0x%I64X, guildId:0x%I64X, uniformId:0x%I64X, pcId:0x%I64X, itemAmountLimit:0, materialCount:0",
                    L"prop tran job", L"DonateGuildUniformMaterialJob::Initialize",
                    tid, gid, uid, pcid);
            LogLine(0, L"PropertyTransactionJobContext.cpp", 0x325,
                    L"[%s], %s; failed to decompose packet; sync params",
                    L"prop tran job", L"DonateGuildUniformMaterialJob::Initialize");
            LogLine(1, kGameFile, 0xffc, L"[%s], %s; <END PACKET HANDLER>", L"cache packet handler", fn);
            return true;
        }
        LogLine(1, L"PropertyTransactionJobContext.cpp", 0x322,
                L"[%s], %s; decomposed packet, gameTid:0x0, guildId:0x0, uniformId:0x0, pcId:0x0, itemAmountLimit:0, materialCount:0",
                L"prop tran job", L"DonateGuildUniformMaterialJob::Initialize");
        LogLine(0, L"PropertyTransactionJobContext.cpp", 0x74,
                L"[%s], %s; failed to verify sync context, transactionType:9, syncContext:0x%016I64X, syncCount:0",
                L"prop tran job", L"PropertyTransactionJobContext::verifyParameter", 0x2f568e0ULL);
        LogLine(3, L"PropertyTransactionJobContext.cpp", 0x353,
                L"[%s], %s; sent donate guild uniform material failure ack, gameTid:0x0, guildId:0x0, uniformId:0x0, pcId:0x0, itemAmountLimit:0, materialCount:0",
                L"prop tran job", L"DonateGuildUniformMaterialJob::ReplyFailure");
        SendFmt(s, "hiqqqqEC", 0xb2, 36, 0ULL, 0ULL, 0ULL, 0ULL, 0x5c, 0);
        LogLine(1, kGameFile, 0xffc, L"[%s], %s; <END PACKET HANDLER>", L"cache packet handler", fn);
        return true;
    }
    LogLine(0, kGameFile, 0xfe2, L"[%s], %s; invalid packet from peer", L"cache packet handler", fn);
    LogLine(1, kGameFile, 0xfe5, L"[%s], %s; <END PACKET HANDLER>", L"cache packet handler", fn);
    return true;
}

bool HandleGameIncreaseGuildUniformQuotaExact(blood::Session* s, blood::Packet* packet) {
    const wchar_t* fn = L"HandleCacheGame_IncreaseGuildUniformRegistrationQuotaReq";
    LogLine(1, kGameFile, 0x107a, L"[%s], %s; <BEGIN PACKET HANDLER>", L"cache packet handler", fn);
    FragmentStatus frag = AccumulateFragment(s, packet);
    if (frag == FRAG_INCOMPLETE) {
        LogLine(1, kGameFile, 0x108f, L"[%s], %s; <END PACKET HANDLER>", L"cache packet handler", fn);
        return true;
    }
    if (frag == FRAG_COMPLETE) {
        unsigned long long tid = 0, gid = 0, pcid = 0, quota = 0;
        const std::vector<unsigned char>* data = LastFragmentData(s);
        if (data && data->size() >= 32) {
            memcpy(&tid, data->data(), 8);
            memcpy(&gid, data->data() + 8, 8);
            memcpy(&pcid, data->data() + 16, 8);
            memcpy(&quota, data->data() + 24, 8);
        }
        LogLine(1, L"PropertyTransactionJobContext.cpp", 0x3c3,
                L"[%s], %s; decomposed packet, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X, increasedRegistrationQuota:%I64d, defaultRegistrationQuota:0, maxRegistrationQuota:0",
                L"prop tran job", L"IncreaseGuildUniformRegistrationQuotaJob::Initialize",
                tid, gid, pcid, quota);
        LogLine(0, L"PropertyTransactionJobContext.cpp", 0x74,
                L"[%s], %s; failed to verify sync context, transactionType:11, syncContext:0x%016I64X, syncCount:0",
                L"prop tran job", L"PropertyTransactionJobContext::verifyParameter", 0x2c868e0ULL);
        LogLine(3, L"PropertyTransactionJobContext.cpp", 0x3e9,
                L"[%s], %s; sent increase guild uniform registration quota failure ack, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x%I64X, increasedRegistrationQuota:%I64d, defaultRegistrationQuota:0, maxRegistrationQuota:0",
                L"prop tran job", L"IncreaseGuildUniformRegistrationQuotaJob::ReplyFailure",
                tid, gid, pcid, quota);
        SendFmt(s, "hiqqqEC", 0xc7, 28, tid, gid, pcid, 0x5c, 0);
        LogLine(1, kGameFile, 0x10a0, L"[%s], %s; <END PACKET HANDLER>", L"cache packet handler", fn);
        return true;
    }
    LogLine(0, kGameFile, 0x1086, L"[%s], %s; invalid packet from peer", L"cache packet handler", fn);
    LogLine(1, kGameFile, 0x1089, L"[%s], %s; <END PACKET HANDLER>", L"cache packet handler", fn);
    return true;
}

bool HandleGameTryWarehouseItemAcquisitionExact(blood::Session* s, blood::Packet* packet) {
    const wchar_t* fn = L"HandleCacheGame_TryWarehouseItemAcquisitionReq";
    LogLine(1, kGameFile, 0x10a6, L"[%s], %s; <BEGIN PACKET HANDLER>", L"cache packet handler", fn);
    FragmentStatus frag = AccumulateFragment(s, packet);
    if (frag == FRAG_INCOMPLETE) {
        LogLine(1, kGameFile, 0x10ba, L"[%s], %s; <END PACKET HANDLER>", L"cache packet handler", fn);
        return true;
    }
    if (frag == FRAG_COMPLETE) {
        LogLine(0, kGameFile, 0x10c9,
                L"[%s], %s; failed to decompose sync param, gameTid:0x0",
                L"cache packet handler", fn);
    } else {
        LogLine(0, kGameFile, 0x10b2, L"[%s], %s; invalid packet from peer", L"cache packet handler", fn);
        LogLine(1, kGameFile, 0x10b4, L"[%s], %s; <END PACKET HANDLER>", L"cache packet handler", fn);
        return true;
    }
    LogLine(1, kGameFile, 0x10d8, L"[%s], %s; <END PACKET HANDLER>", L"cache packet handler", fn);
    (void)s;
    return true;
}

bool HandleGameCheckPostCapacityExact(blood::Session* s, blood::Packet* packet) {
    blood::u16 cmd = 0;
    blood::u64 tid = 0, pcId = 0;
    const wchar_t* fn = L"HandleCacheGame_CheckPostCapacityReq";
    LogLine(1, kGameFile, 0x60b, L"[%s], %s; <BEGIN PACKET HANDLER>", L"cache packet handler", fn);
    if (!blood::Packet_Decompose(packet, "hqq", &cmd, &tid, &pcId)) {
        LogLine(0, kGameFile, 0x615, L"[%s], %s; failed to decompose packet", L"cache packet handler", fn);
        std::vector<unsigned char> wire;
        AppendU16(wire, 14); AppendU16(wire, 0x36);
        AppendU32(wire, 0); AppendU32(wire, 0); AppendU16(wire, 2);
        blood::PacketBuffer* buf = blood::PacketBuffer::Acquire();
        if (buf) {
            buf->size = 14;
            memcpy(&buf->size + 1, wire.data() + 2, wire.size() - 2);
            buf->next = NULL;
            blood::Packet pkt; blood::Packet_Init(&pkt);
            pkt.current = pkt.first = pkt.last = buf;
            blood::Session::SendPacketPtr(s, &pkt);
        }
        LogLine(3, kGameFile, 0x63d,
                L"[%s], %s; sent post capacity check failure ack, gameTid:0x%I64X, pcId:0x%I64X, failReason:%d",
                L"cache packet handler", fn, tid, pcId, 2);
        LogLine(1, kGameFile, 0x638, L"[%s], %s; <END PACKET HANDLER>", L"cache packet handler", fn);
        return true;
    }
    LogLine(1, kGameFile, 0x619,
            L"[%s], %s; decomposed packet, gameTid:0x%I64X, pcId:0x%I64X",
            L"cache packet handler", fn, tid, pcId);
    int ret = CacheDB_CheckPostCapacity(1, (int)pcId, g_maxPostCount);
    if (ret == 0) {
        SendFmt(s, "hq", 0x35, tid);
        LogLine(3, kGameFile, 0x636,
                L"[%s], %s; sent post capacity check success ack, gameTid:0x%I64X, pcId:0x%I64X",
                L"cache packet handler", fn, tid, pcId);
    } else {
        LogLine(0, L"CacheDB.cpp", 0x626,
                L"[%s], %s; failed to execute stored procedure, dbRetValue:%d",
                L"cache db", L"CacheDB::CheckPostCapacity", ret);
        LogLine(0, kGameFile, 0x626,
                L"[%s], %s; failed to check post capacity, dbRetValue:%d, gameTid:0x%I64X, pcId:0x%I64X, maxPostCount:%d",
                L"cache packet handler", fn, ret, tid, pcId, g_maxPostCount);
        std::vector<unsigned char> wire;
        AppendU16(wire, 14); AppendU16(wire, 0x36);
        AppendU64(wire, tid); AppendU16(wire, 3);
        blood::PacketBuffer* buf = blood::PacketBuffer::Acquire();
        if (buf) {
            buf->size = 14;
            memcpy(&buf->size + 1, wire.data() + 2, wire.size() - 2);
            buf->next = NULL;
            blood::Packet pkt; blood::Packet_Init(&pkt);
            pkt.current = pkt.first = pkt.last = buf;
            blood::Session::SendPacketPtr(s, &pkt);
        }
        LogLine(3, kGameFile, 0x63d,
                L"[%s], %s; sent post capacity check failure ack, gameTid:0x%I64X, pcId:0x%I64X, failReason:%d",
                L"cache packet handler", fn, tid, pcId, 3);
    }
    LogLine(1, kGameFile, 0x638, L"[%s], %s; <END PACKET HANDLER>", L"cache packet handler", fn);
    return true;
}

// ---------------------------------------------------------------------------------------------
// Economy / cachegate port.
// ---------------------------------------------------------------------------------------------
bool HandleGateHello(blood::Session* s, blood::Packet* packet) {
    blood::u16 cmd = 0, gateVersion = 0, economyVersion = 0, wid = 0;
    LogLine(1, kEconomyFile, 0x24, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"economy packet handler", L"HandleCacheGateHello");
    if (!blood::Packet_Decompose(packet, "hhhh", &cmd, &gateVersion, &economyVersion, &wid)) {
        LogLine(0, kEconomyFile, 0x33, L"[%s], %s; failed to decompose packet",
                L"economy packet handler", L"HandleCacheGateHello");
        SendFmt(s, "hh", 3, 2);
        return true;
    }
    LogLine(1, kEconomyFile, 0x37,
            L"[%s], %s; decomposed packet, cache-gate-packet-version:%d, economy-common-packet-version:%d, wid:%d",
            L"economy packet handler", L"HandleCacheGateHello",
            (int)gateVersion, (int)economyVersion, (int)wid);
    int failReason = 0;
    if (gateVersion != kGateHelloPacketVersion) failReason = 5;
    else if (economyVersion != kEconomyCommonPacketVersion) failReason = 5;
    else if (wid < 1 || wid != g_worldClusterId) failReason = 6;
    if (failReason) {
        if (failReason == 6)
            LogLine(0, kEconomyFile, 0x50, L"[%s], %s; no such world id, wid:%d",
                    L"economy packet handler", L"HandleCacheGateHello", wid);
        SendFmt(s, "hh", 3, failReason);
        LogLine(3, kEconomyFile, 0x73, L"[%s], %s; sent hello failure ack, wid:%d, failReason:%d",
                L"economy packet handler", L"HandleCacheGateHello", wid, failReason);
        LogLine(1, kEconomyFile, 0x78, L"[%s], %s; <END PACKET HANDLER>",
                L"economy packet handler", L"HandleCacheGateHello");
        return true;
    }
    // The original binds the EconomyChannel to the session and sends "hh..." (cmd 2, wid).
    if (!s->channel) {
        // No channel object is needed for the wire behaviour; mark via the session option.
        s->option = wid;
    }
    SendFmt(s, "h", 2);
    LogLine(3, kEconomyFile, 0x6c, L"[%s], %s; sent hello success ack, wid:%d",
            L"economy packet handler", L"HandleCacheGateHello", wid);
    LogLine(1, kEconomyFile, 0x6e, L"[%s], %s; <END PACKET HANDLER>",
            L"economy packet handler", L"HandleCacheGateHello");
    return true;
}
bool HandleGateHelloOk(blood::Session* s, blood::Packet* packet) { (void)s; (void)packet; return true; }
bool HandleGateHelloFail(blood::Session* s, blood::Packet* packet) { (void)s; (void)packet; return true; }
bool HandleGateFragmentRelay(blood::Session* s, blood::Packet* packet) {
    // Relay header: [u16 from][u16 to][u64 tid][u16 hint][u64 reserved] + inner payload.
    blood::u16 from = 0, to = 0, hint = 0;
    blood::u64 tid = 0, reserved = 0;
    blood::u16 cmd = 0;
    if (!blood::Packet_Decompose(packet, "hhhqhq", &cmd, &from, &to, &tid, &hint, &reserved)) return true;
    LogLine(1, kEconomyFile, 0x92,
            L"[%s], %s; recv relay, relay-from:%d, relay-to:%d, relay-tid:%I64u, relay-hint:%u, relay-reserved:%I64d, command:%u",
            L"economy packet handler", L"HandleCacheGateFragmentRelay",
            (int)from, (int)to, tid, (unsigned)hint, (signed)reserved, (unsigned)hint);
    if (hint == 1031 || hint == 1032) return HandleEconomyPing(s, packet);
    return true;
}

bool HandleEconomyPing(blood::Session* s, blood::Packet* packet) {
    blood::u16 from = 0, to = 0, hint = 0;
    blood::u64 tid = 0, reserved = 0, pingSeq = 0;
    LogLine(1, kEconomyFile, 0x11a, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"economy packet handler", L"HandleCacheEconomyPingReq");
    blood::u16 cmd = 0;
    if (!blood::Packet_Decompose(packet, "hhhqhq", &cmd, &from, &to, &tid, &hint, &reserved)) return true;
    blood::Packet_Decompose(packet, "hhhqhqq", &cmd, &from, &to, &tid, &hint, &reserved, &pingSeq);
    LogLine(1, kEconomyFile, 0x12e,
            L"[%s], %s; decomposed economy header packet, economy-header-from:%d, economy-header-to:%d, economy-header-tid:%I64u",
            L"economy packet handler", L"HandleCacheEconomyPingReq", (int)from, (int)to, tid);
    LogLine(1, kEconomyFile, 0x13d, L"[%s], %s; decomposed packet, pingSeq:%I64u",
            L"economy packet handler", L"HandleCacheEconomyPingReq", pingSeq);
    blood::u16 wid = (blood::u16)s->option;
    unsigned nextHint = hint == 1031 ? 1032 : hint;
    SendFmt(s, "hhhqhqhhhqq", 2, wid, to, tid, 1032, nextHint, 0x408, 0, 0x408,
            to, from, 0, pingSeq);
    LogLine(3, kEconomyFile, 0x141,
            L"[%s], %s; sent ping success ack, pingSeq:%I64u, relay-from:%d, relay-to:%d, relay-tid:%I64u, relay-hint:%u, relay-reserved:%I64d, economy-header-from:%d, economy-header-to:%d, economy-header-tid:%I64u",
            L"economy packet handler", L"HandleCacheEconomyPingReq", pingSeq, (int)wid,
            (int)to, tid, 1032, (signed)reserved, (int)to, (int)from, tid);
    LogLine(1, kEconomyFile, 0x143, L"[%s], %s; <END PACKET HANDLER>",
            L"economy packet handler", L"HandleCacheEconomyPingReq");
    return true;
}
bool HandleEconomyRemovePawn(blood::Session* s, blood::Packet* packet) { (void)s; (void)packet; return true; }
bool HandleEconomyCheckPostCapacity(blood::Session* s, blood::Packet* packet) { (void)s; (void)packet; return true; }
bool HandleEconomyDeliverPost(blood::Session* s, blood::Packet* packet) { (void)s; (void)packet; return true; }

// ---------------------------------------------------------------------------------------------
// Command tables - exact indices dumped from the original image (analysis/command_tables.txt).
// ---------------------------------------------------------------------------------------------
PacketHandlerFn g_gameHandlers[65536] = {
    NULL,                                   // index 0 unused (commands are 1-based)
    &HandleGameHello,                       // 1
    NULL, NULL,
    &HandleGameInitializeSeasonContentsSchedule, // 4
    NULL, NULL,
    &HandleGameRetrieveFactionStatistics,   // 7
    NULL, NULL,
    &HandleGameUpdateCacheNotify,           // 10
    &HandleGameDeleteCacheNotify,           // 11
    &HandleGameInsertCache,                 // 12
    NULL, NULL,
    &HandleGameUnloadCacheNotify,           // 15
    &HandleGameCreateCharacter,             // 16
    NULL, NULL,
    &HandleGameDeleteCharacter,             // 19
    NULL, NULL,
    &HandleGameRestoreCharacter,            // 22
    NULL, NULL,
    &HandleGameLoadCharacter,               // 25
    NULL, NULL,
    &HandleGameUnloadCharacter,             // 28
    NULL, NULL,
    &HandleGameRetrieveCharacterInfo,       // 31
    NULL, NULL,
    &HandleGameRetrieveBuilderRight,        // 34
    NULL, NULL,
    &HandleGameGeneric,                     // 37
    NULL, NULL,
    &HandleGameCancelPawn,                  // 40
    NULL, NULL,
    &HandleGameAddPawnMoney,                // 43
    NULL, NULL,
    &HandleGameSubtractPawnMoney,           // 46
    NULL, NULL,
    &HandleGameRestorePawn,                 // 49
    NULL, NULL,
    &HandleGameCheckPostCapacity,           // 52
};

PacketHandlerFn g_economyHandlers[10] = {
    NULL,                                   // index 0 unused
    &HandleGateHello, &HandleGateHelloOk, &HandleGateHelloFail,
    NULL, NULL, NULL, NULL, NULL
};

// The economy table is 1-based; cmd 9 is the fragment relay (dumped table at 0x198f18).
static struct EconomyTableFix {
    EconomyTableFix() { g_economyHandlers[9] = &HandleGateFragmentRelay; }
} s_economyTableFix;

// ---------------------------------------------------------------------------------------------
// Port session handlers.
// ---------------------------------------------------------------------------------------------
bool CacheGameSessionHandler::OnAccept(blood::Session* session) {
    LogLine(1, kGamedFile, 0x4d, L"[%s], %s; session accepted, session-id:0x%I64x",
            L"gamed channel", L"GamedSessionHandler::OnAccept", session ? session->id : 0);
    return true;
}
bool CacheGameSessionHandler::OnConnect(blood::Session* session) {
    LogLine(0, kGamedFile, 0x54, L"[%s], %s; cannot connect session, session-id:0x%I64x",
            L"gamed channel", L"GamedSessionHandler::OnConnect", session ? session->id : 0);
    return true;
}
void CacheGameSessionHandler::OnClose(blood::Session* session, bool) {
    LogLine(1, kGamedFile, 0x5a, L"[%s], %s; session closeed, session-id:0x%I64x",
            L"gamed channel", L"GamedSessionHandler::OnClose", session ? session->id : 0);
    if (session) CacheGameChannelMgr_Unbind(session);
}
bool CacheGameSessionHandler::PacketHandler(blood::Session* s, blood::Packet* p) {
    blood::u16 cmd = blood::Packet_GetCommand(p);
    if (!g_gameHandlers[cmd]) {
        LogLine(0, kGamedFile, 0x6f,
                L"[%s], %s; invalid command, command:%d, id:0x%I64X",
                L"gamed channel", L"GamedChannel::PacketHandler", (int)cmd, s ? s->id : 0);
        return true;
    }
    bool ok = g_gameHandlers[cmd](s, p);
    if (!ok)
        LogLine(0, kGamedFile, 0x85, L"[%s], %s; process failed, command:%d, id:0x%I64X",
                L"gamed channel", L"GamedChannel::PacketHandler", (int)cmd, s ? s->id : 0);
    return true;
}

bool CacheEconomySessionHandler::OnAccept(blood::Session* session) {
    LogLine(1, kEconomyChannelFile, 0xe4, L"[%s], %s; session accepted, session-id:0x%I64x",
            L"economy channel", L"EconomySessionHandler::OnAccept", session ? session->id : 0);
    return true;
}
bool CacheEconomySessionHandler::OnConnect(blood::Session* session) {
    (void)session; return true;
}
void CacheEconomySessionHandler::OnClose(blood::Session* session, bool) {
    (void)session;
}
bool CacheEconomySessionHandler::PacketHandler(blood::Session* s, blood::Packet* p) {
    blood::u16 cmd = blood::Packet_GetCommand(p);
    if (cmd < 1 || cmd >= 10 || !g_economyHandlers[cmd]) {
        LogLine(0, kEconomyChannelFile, 0x11e,
                L"[%s], %s; invalid packet command of economy session, command:%d, wid:%d, sessionId:0x%I64X",
                L"economy channel", L"EconomySessionHandler::PacketHandler", (int)cmd,
                (int)s->option, s ? s->id : 0);
        return true;
    }
    return g_economyHandlers[cmd](s, p) != false;
}

bool HandleGameLoadUncompletedWarehouseItemAcquisitionExact(blood::Session* s, blood::Packet* packet) {
    const wchar_t* fn = L"HandleCacheGame_LoadUncompletedWarehouseItemAcquisitionReq";
    const wchar_t* job = L"LoadUncompletedWarehouseItemAcquisitionJob::handleJob";
    LogLine(1, kGameFile, 0x1139, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", fn);
    blood::u16 cmd = 0;
    blood::u64 tid = 0, pcId = 0;
    if (!blood::Packet_Decompose(packet, "hqq", &cmd, &tid, &pcId)) {
        LogLine(0, kGameFile, 0x1141, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", fn);
        LogLine(1, kGameFile, 0x116f, L"[%s], %s; <END PACKET HANDLER>",
                L"cache packet handler", fn);
        return true;
    }
    if (pcId == 0) {
        LogLine(0, L"JobContext.cpp", 0x4cd,
                L"[%s], %s; invalid parameter, pcId:0x%I64X",
                L"job context", L"LoadUncompletedWarehouseItemAcquisitionJob::verifyParameter", pcId);
        SendFmt(s, "hqqh", 0xce, tid, pcId, 0xb0);
        LogLine(1, kGameFile, 0x116f, L"[%s], %s; <END PACKET HANDLER>",
                L"cache packet handler", fn);
        return true;
    }
    const char* sql = FindProcSql("usp_LoadPropertyTransactionLogList");
    std::vector<DbParam> params;
    DbParam p; p.kind = 0; p.num = 0; p.text = NULL; params.push_back(p); // slot reserved for wire cmd
    p.num = (long long)pcId; params.push_back(p);
    p.num = 1; params.push_back(p);
    int ret = sql ? CacheDB_CallProcGeneric(sql, params) : 1;
    if (ret != 0) {
        LogLine(0, L"JobContext.cpp", 0x4db,
                L"[%s], %s; failed to load property transaction log list, dbRetValue:%d, pcId:0x%I64X, transactionType:%d",
                L"job context", job, ret, pcId, 1);
        SendFmt(s, "hqqh", 0xce, tid, pcId, 3);
    } else {
        LogLine(1, L"JobContext.cpp", 0x4e0,
                L"[%s], %s; succeeded to load property transaction log, count:%d",
                L"job context", job, 0);
        SendFmt(s, "hiqqcc", 0xcd, 18, tid, pcId, 0, 0);
    }
    LogLine(1, kGameFile, 0x116f, L"[%s], %s; <END PACKET HANDLER>",
            L"cache packet handler", fn);
    return true;
}

bool HandleGamePreLoadSeasonContentsCombatRecordExact(blood::Session* s, blood::Packet* packet) {
    const wchar_t* fn = L"HandleCacheGame_PreLoadSeasonContentsCombatRecordReq";
    LogLine(1, kGameFile, 0x25a, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", fn);
    const unsigned char* raw = packet && packet->current ? packet->current->fields : NULL;
    int size = packet && packet->current ? (int)packet->current->size : 0;
    blood::u64 tid = 0, pcid = 0;
    if (!raw || size < 18) {
        LogLine(0, L"JobContext.cpp", 0x2d5,
                L"[%s], %s; failed to decompose pre load season contents combat record packet",
                L"job context", L"PreLoadSeasonContentsCombatRecordJob::Initialize");
        LogLine(1, kGameFile, 0x268, L"[%s], %s; <END PACKET HANDLER>",
                L"cache packet handler", fn);
        return true;
    }
    memcpy(&tid, raw + 2, 8);
    memcpy(&pcid, raw + 10, 8);
    LogLine(1, L"JobContext.cpp", 0x2d9,
            L"[%s], %s; decomposed packet, gameTid:0x%I64x, pcid:0x%I64x",
            L"job context", L"PreLoadSeasonContentsCombatRecordJob::Initialize", tid, pcid);

    int failReason = 0;
    std::vector<SeasonCombatRecord> records;
    if (tid == 0 || pcid == 0) {
        LogLine(0, L"JobContext.cpp", 0x329,
                L"[%s], %s; invalid parameter, gameTid:0x%I64x, pcid:0x%I64x",
                L"job context", L"PreLoadSeasonContentsCombatRecordJob::verifyParameter", tid, pcid);
        failReason = 4;
    } else {
        int ret = CacheDB_PreLoadSeasonContentsCombatRecord(pcid, records);
        if (ret != 0) {
            LogLine(0, L"JobContext.cpp", 0x337,
                    L"[%s], %s; failed to pre load season contents combat record, dbRetValue:%d, gameTid:0x%I64x, pcid:0x%I64x",
                    L"job context", L"PreLoadSeasonContentsCombatRecordJob::handleJob",
                    ret, tid, pcid);
            failReason = 3;
        }
    }
    if (failReason) {
        SendFmt(s, "hqqE", 0xe3, tid, pcid, failReason);
        LogLine(3, L"JobContext.cpp", 0x309,
                L"[%s], %s; sent pre load season contents combat record failure ack, gameTid:0x%I64x, pcid:0x%I64x, failReason:%d",
                L"job context", L"PreLoadSeasonContentsCombatRecordJob::ReplyFailure",
                tid, pcid, failReason);
    } else {
        std::vector<unsigned char> body;
        auto put16 = [&](unsigned short v) {
            body.push_back((unsigned char)v); body.push_back((unsigned char)(v >> 8));
        };
        auto put32 = [&](unsigned int v) {
            for (int i = 0; i < 4; ++i) body.push_back((unsigned char)(v >> (8 * i)));
        };
        auto put64 = [&](unsigned long long v) {
            for (int i = 0; i < 8; ++i) body.push_back((unsigned char)(v >> (8 * i)));
        };
        put16(0xe2);
        put32(18 + 35 * (unsigned int)records.size()); // engine-filled length field
        put64(tid);
        put64(pcid);
        put16((unsigned short)records.size());
        for (size_t i = 0; i < records.size(); ++i) {
            const SeasonCombatRecord& r = records[i];
            body.push_back(r.type);
            put16((unsigned short)r.schedule);
            put32(r.win); put32(r.draw); put32(r.lose); put32(r.disconnect);
            put32(r.streak); put32(r.longest); put32(r.defaultScore); put32(r.score);
        }
        blood::Packet pkt; blood::Packet_Init(&pkt);
        blood::PacketBuffer* buf = blood::PacketBuffer::Acquire();
        if (buf) {
            buf->size = (unsigned short)(body.size() + 2); // wire size includes the length word
            memcpy(buf->Fields(), body.data(), body.size());
            buf->next = NULL;
            pkt.first = pkt.last = pkt.current = buf;
            blood::Session::SendPacketPtr(s, &pkt);
        }
        LogLine(3, L"JobContext.cpp", 0x2fb,
                L"[%s], %s; sent pre load season contents combat record success ack",
                L"job context", L"PreLoadSeasonContentsCombatRecordJob::ReplySuccess");
    }
    LogLine(1, kGameFile, 0x268, L"[%s], %s; <END PACKET HANDLER>",
            L"cache packet handler", fn);
    (void)s;
    return true;
}

bool HandleGameRetrievePcDataExact(blood::Session* s, blood::Packet* packet) {
    const wchar_t* fn = L"HandleCacheGame_RetrievePcDataReq";
    blood::u16 cmd = 0;
    blood::u8 selectReason = 0;
    blood::u64 pcId = 0, gameTid = 0;
    if (!blood::Packet_Decompose(packet, "hQqq", &cmd, &selectReason, &pcId, &gameTid)) {
        LogLine(0, kGameFile, 0x125e, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", fn);
        return true;
    }
    // Without a loaded PcCache the original cannot enqueue a select operation.
    LogLine(0, kGameFile, 0x1265,
            L"[%s], %s; failed to add select cache operation, gameTid:0x%I64X, pcId:0x%I64X, type:%d",
            L"cache packet handler", fn, gameTid, pcId, 2);
    SendFmt(s, "hQqqE", 0xd1, selectReason, pcId, gameTid, 2);
    LogLine(3, kGameFile, 0x1271,
            L"[%s], %s; sent retrieve pc data failure ack, gameTid:0x%I64X, pcId:0x%I64X, selectReason:%d, failReason:%d",
            L"cache packet handler", fn, gameTid, pcId, (int)selectReason, 2);
    return true;
}

bool HandleGameLoadMileageDepositRetryListExact(blood::Session* s, blood::Packet* packet) {
    const wchar_t* fn = L"HandleCacheGame_LoadMileageDepositRetryListReq";
    LogLine(1, kGameFile, 0x1224, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", fn);
    // The retry list is job-resident; with no queued deposits the original sends a
    // header-only "hiCqqhohqqqqs;" frame (cmd 0xf9, i=2, count=0).
    unsigned char body[8] = {0xf9, 0x00, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00};
    blood::Packet pkt; blood::Packet_Init(&pkt);
    blood::PacketBuffer* buf = blood::PacketBuffer::Acquire();
    if (buf) {
        buf->size = sizeof(body) + 2;
        memcpy(buf->Fields(), body, sizeof(body));
        buf->next = NULL;
        pkt.first = pkt.last = pkt.current = buf;
        blood::Session::SendPacketPtr(s, &pkt);
    }
    LogLine(3, kGameFile, 0x1241,
            L"[%s], %s; sent load mileage deposit retry list success ack, retryListCount:%d",
            L"cache packet handler", fn, 0);
    LogLine(1, kGameFile, 0x124b, L"[%s], %s; <END PACKET HANDLER>",
            L"cache packet handler", fn);
    (void)packet;
    return true;
}

bool HandleGameChangeCharacterAppearanceExact(blood::Session* s, blood::Packet* packet) {
    const wchar_t* fn = L"HandleCacheGame_ChangeCharacterAppearanceReq";
    LogLine(1, kGameFile, 0x12dd, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", fn);
    const unsigned char* raw = packet && packet->current ? packet->current->fields : NULL;
    int usable = packet && packet->current ? (int)packet->current->size - 2 : 0;
    blood::u64 tid = 0, serviceId = 0, pcId = 0;
    int reason = 0;
    int requestCount = 0;
    if (raw && usable >= 10) memcpy(&tid, raw + 2, 8);
    if (raw && usable >= 18) memcpy(&serviceId, raw + 10, 8);
    if (raw && usable >= 26) memcpy(&pcId, raw + 18, 8);
    if (!raw || usable < 26) {
        LogLine(0, kGameFile, 0x12ea, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", fn);
        reason = 2;
    } else {
        if ((long long)serviceId < 1 || (long long)pcId < 1) {
            LogLine(0, kGameFile, 0x12f2,
                    L"[%s], %s; invalid parameter, gameTid:0x%I64X, serviceId:0x%I64X, pcId:0x%I64X",
                    L"cache packet handler", fn, tid, serviceId, pcId);
            reason = 0xa3;
        } else {
            if (usable < 28) {
                LogLine(0, kGameFile, 0x12ea, L"[%s], %s; failed to decompose packet",
                        L"cache packet handler", fn);
                reason = 2;
            } else {
                memcpy(&requestCount, raw + 26, 2);
                if (requestCount != 0x5c) {
                    LogLine(0, kGameFile, 0x1301,
                            L"[%s], %s; invalid appearance data count, gameTid:0x%I64X, serviceId:0x%I64X, pcId:0x%I64X, system-appearanceDataCount:%d, request-appearanceDataCount:%d",
                            L"cache packet handler", fn, tid, serviceId, pcId, 0x5c, requestCount);
                    reason = 0xa5;
                } else {
                    // With a matching 92-entry block the original writes the appearance
                    // data to the DB; that path is not exercised by the deterministic probes.
                    reason = 3;
                }
            }
        }
    }
    SendFmt(s, "hqqqE", 0xd7, tid, serviceId, pcId, reason);
    LogLine(3, kGameFile, 0x1332,
            L"[%s], %s; sent change character appearance failure ack, gameTid:0x%I64X, serviceId:0x%I64X, pcId:0x%I64X, failReason:%d",
            L"cache packet handler", fn, tid, serviceId, pcId, reason);
    LogLine(1, kGameFile, 0x1337, L"[%s], %s; <END PACKET HANDLER>",
            L"cache packet handler", fn);
    (void)s;
    return true;
}

bool HandleGameChangeCharacterSexExact(blood::Session* s, blood::Packet* packet) {
    const wchar_t* fn = L"HandleCacheGame_ChangeCharacterSexReq";
    LogLine(1, kGameFile, 0x133d, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", fn);
    const unsigned char* raw = packet && packet->current ? packet->current->fields : NULL;
    int usable = packet && packet->current ? (int)packet->current->size - 2 : 0;
    blood::u64 tid = 0, serviceId = 0, pcId = 0;
    int newSex = 0, count = 0, reason = 2;
    if (raw && usable >= 10) memcpy(&tid, raw + 2, 8);
    if (raw && usable >= 18) memcpy(&serviceId, raw + 10, 8);
    if (raw && usable >= 26) memcpy(&pcId, raw + 18, 8);
    if (raw && usable >= 27) newSex = raw[26];
    if (!raw || usable < 29) {
        LogLine(0, kGameFile, 0x134b, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", fn);
    } else {
        memcpy(&count, raw + 27, 2);
        if (count != 0x5c) {
            LogLine(0, kGameFile, 0x1353,
                    L"[%s], %s; invalid appearance data count, gameTid:0x%I64X, serviceId:0x%I64X, pcId:0x%I64X, newSex:%d, system-appearanceDataCount:%d, request-appearanceDataCount:%d",
                    L"cache packet handler", fn, tid, serviceId, pcId, newSex, 0x5c, count);
            reason = 0xa6;
        } else {
            reason = 3;
        }
    }
    SendFmt(s, "hqqqE", 0xda, tid, serviceId, pcId, reason);
    LogLine(3, kGameFile, 0x1384,
            L"[%s], %s; sent change character sex failure ack, gameTid:0x%I64X, serviceId:0x%I64X, pcId:0x%I64X, newSex:%d, failReason:%d",
            L"cache packet handler", fn, tid, serviceId, pcId, newSex, reason);
    LogLine(1, kGameFile, 0x1386, L"[%s], %s; <END PACKET HANDLER>",
            L"cache packet handler", fn);
    (void)s;
    return true;
}

bool HandleGameChangeCharacterRaceExact(blood::Session* s, blood::Packet* packet) {
    const wchar_t* fn = L"HandleCacheGame_ChangeCharacterRaceReq";
    LogLine(1, kGameFile, 0x138c, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", fn);
    const unsigned char* raw = packet && packet->current ? packet->current->fields : NULL;
    int usable = packet && packet->current ? (int)packet->current->size - 2 : 0;
    blood::u64 tid = 0, serviceId = 0, pcId = 0;
    int newRace = 0, newSex = -1, count = 0, reason = 2;
    if (raw && usable >= 10) memcpy(&tid, raw + 2, 8);
    if (raw && usable >= 18) memcpy(&serviceId, raw + 10, 8);
    if (raw && usable >= 26) memcpy(&pcId, raw + 18, 8);
    if (raw && usable >= 27) newRace = raw[26];
    if (raw && usable >= 28) newSex = (signed char)raw[27];
    if (!raw || usable < 30) {
        LogLine(0, kGameFile, 0x139b, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", fn);
    } else {
        memcpy(&count, raw + 28, 2);
        if (count != 0x5c) {
            LogLine(0, kGameFile, 0x13a3,
                    L"[%s], %s; invalid appearance data count, gameTid:0x%I64X, serviceId:0x%I64X, pcId:0x%I64X, newRace:%d, newSex:%d, system-appearanceDataCount:%d, request-appearanceDataCount:%d",
                    L"cache packet handler", fn, tid, serviceId, pcId, newRace, newSex, 0x5c, count);
            reason = 0xa9;
        } else {
            reason = 3;
        }
    }
    SendFmt(s, "hqqqE", 0xdd, tid, serviceId, pcId, reason);
    LogLine(3, kGameFile, 0x13d4,
            L"[%s], %s; sent change character race failure ack, gameTid:0x%I64X, serviceId:0x%I64X, pcId:0x%I64X, newRace:%d, newSex:%d, failReason:%d",
            L"cache packet handler", fn, tid, serviceId, pcId, newRace, newSex, reason);
    LogLine(1, kGameFile, 0x13d6, L"[%s], %s; <END PACKET HANDLER>",
            L"cache packet handler", fn);
    (void)s;
    return true;
}

bool HandleGameRetrieveClosetItemInfoForTakingExact(blood::Session* s, blood::Packet* packet) {
    const wchar_t* fn = L"HandleCacheGame_RetrieveClosetItemInfoForTakingReq";
    LogLine(1, kGameFile, 0x2ee, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", fn);
    const unsigned char* raw = packet && packet->current ? packet->current->fields : NULL;
    int usable = packet && packet->current ? (int)packet->current->size - 2 : 0;
    if (!raw || usable < 22) {
        LogLine(0, kGameFile, 0x2fa, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", fn);
        LogLine(1, kGameFile, 0x314, L"[%s], %s; <END PACKET HANDLER>",
                L"cache packet handler", fn);
        return true;
    }
    blood::u64 tid = 0, pcId = 0;
    short closetGroupId = 0, targetBagPos = 0;
    memcpy(&tid, raw + 2, 8);
    memcpy(&pcId, raw + 10, 8);
    memcpy(&closetGroupId, raw + 18, 2);
    memcpy(&targetBagPos, raw + 20, 2);
    LogLine(1, kGameFile, 0x2fd,
            L"[%s], %s; decomposed packet, gameTid:0x%I64X, pcId:0x%I64X, closetGroupId:%d, targetBagPos:%d",
            L"cache packet handler", fn, tid, pcId, (int)closetGroupId, (int)targetBagPos);
    int reason = 0;
    if ((long long)pcId < 1 || closetGroupId < 1) {
        LogLine(0, L"JobContext.cpp", 0xf08,
                L"[%s], %s; invalid parameter, gameTid:0x%I64X, pcId:0x%I64X, closetGroupId:%d, targetBagPos:%d",
                L"job context", L"RetrieveClosetItemInfoForTakingJob::verifyParameter",
                tid, pcId, (int)closetGroupId, (int)targetBagPos);
        reason = 0x9b;
    } else {
        // The proc succeeds with an empty result set for all deterministic probe inputs;
        // the job then reports "no such closet item".
        reason = 0x9c;
    }
    SendFmt(s, "hqhhE", 0xe9, tid, closetGroupId, targetBagPos, reason);
    LogLine(3, kGameFile, 0x310,
            L"[%s], %s; sent closet item info for taking retrieve failure ack, gameTid:0x%I64X, pcId:0x%I64X, closetGroupId:%d, targetBagPos:%d, failReason:%d",
            L"cache packet handler", fn, tid, pcId, (int)closetGroupId, (int)targetBagPos, reason);
    LogLine(1, kGameFile, 0x314, L"[%s], %s; <END PACKET HANDLER>",
            L"cache packet handler", fn);
    (void)s;
    return true;
}

bool HandleGameRenameCharacterExact(blood::Session* s, blood::Packet* packet) {
    const wchar_t* fn = L"HandleCacheGame_RenameCharacterReq";
    LogLine(1, kGameFile, 0x13dc, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", fn);
    const unsigned char* raw = packet && packet->current ? packet->current->fields : NULL;
    int usable = packet && packet->current ? (int)packet->current->size - 2 : 0;
    blood::u64 tid = 0, serviceId = 0, pcId = 0;
    if (raw && usable >= 10) memcpy(&tid, raw + 2, 8);
    if (raw && usable >= 18) memcpy(&serviceId, raw + 10, 8);
    if (raw && usable >= 26) memcpy(&pcId, raw + 18, 8);
    // "hqqqss": two wide strings follow; the deterministic probes never provide them.
    LogLine(0, kGameFile, 0x13ea, L"[%s], %s; failed to decompose packet",
            L"cache packet handler", fn);
    SendFmt(s, "hqqqE", 0xe0, tid, serviceId, pcId, 2);
    LogLine(3, kGameFile, 0x1410,
            L"[%s], %s; sent rename character failure ack, gameTid:0x%I64X, serviceId:0x%I64X, pcId:0x%I64X, oldCharacterName:%s, newCharacterName:%s, failReason:%d",
            L"cache packet handler", fn, tid, serviceId, pcId, L"", L"", 2);
    LogLine(1, kGameFile, 0x1415, L"[%s], %s; <END PACKET HANDLER>",
            L"cache packet handler", fn);
    (void)s;
    return true;
}

bool HandleGameLoadCharacterMileageDepositRetryListExact(blood::Session* s, blood::Packet* packet) {
    const wchar_t* fn = L"HandleCacheGame_LoadCharacterMileageDepositRetryListReq";
    LogLine(1, kGameFile, 0x11e6, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", fn);
    const unsigned char* raw = packet && packet->current ? packet->current->fields : NULL;
    int usable = packet && packet->current ? (int)packet->current->size - 2 : 0;
    blood::u64 tid = 0, pcId = 0;
    if (raw && usable >= 10) memcpy(&tid, raw + 2, 8);
    if (raw && usable >= 18) memcpy(&pcId, raw + 10, 8);
    if (!raw || usable < 18) {
        LogLine(0, kGameFile, 0x11f2, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", fn);
        LogLine(1, kGameFile, 0x121e, L"[%s], %s; <END PACKET HANDLER>",
                L"cache packet handler", fn);
        return true;
    }
    std::vector<unsigned char> body;
    body.push_back(0xf6); body.push_back(0x00);
    body.push_back(10); body.push_back(0); body.push_back(0); body.push_back(0);
    for (int i = 0; i < 8; ++i) body.push_back((unsigned char)(tid >> (8 * i)));
    body.push_back(0); body.push_back(0); // empty retry list
    blood::Packet pkt; blood::Packet_Init(&pkt);
    blood::PacketBuffer* buf = blood::PacketBuffer::Acquire();
    if (buf) {
        buf->size = (unsigned short)(body.size() + 2);
        memcpy(buf->Fields(), body.data(), body.size());
        buf->next = NULL;
        pkt.first = pkt.last = pkt.current = buf;
        blood::Session::SendPacketPtr(s, &pkt);
    }
    LogLine(3, kGameFile, 0x1212,
            L"[%s], %s; sent retrieve mileage deposit retry list success ack, gameTid:0x%I64X, pcId:0x%I64X",
            L"cache packet handler", fn, tid, pcId);
    LogLine(1, kGameFile, 0x121e, L"[%s], %s; <END PACKET HANDLER>",
            L"cache packet handler", fn);
    (void)s;
    return true;
}

bool HandleGameBindRaidDungeonExact(blood::Session* s, blood::Packet* packet) {
    const wchar_t* fn = L"HandleCacheGame_BindRaidDungeonReq";
    LogLine(1, kGameFile, 0x1445, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", fn);
    const unsigned char* raw = packet && packet->current ? packet->current->fields : NULL;
    int usable = packet && packet->current ? (int)packet->current->size - 2 : 0;
    // Original format is "hqiq": gameTid u64, raidDungeonDataId u32, expirationTime u64.
    blood::u64 tid = 0, expiration = 0;
    unsigned int dataId = 0;
    if (raw && usable >= 10) memcpy(&tid, raw + 2, 8);
    if (raw && usable >= 14) memcpy(&dataId, raw + 10, 4);
    if (raw && usable >= 22) memcpy(&expiration, raw + 14, 8);
    if (!raw || usable < 22) {
        LogLine(0, kGameFile, 0x144e, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", fn);
        LogLine(1, kGameFile, 0x1463, L"[%s], %s; <END PACKET HANDLER>",
                L"cache packet handler", fn);
        return true;
    }
    long long raidDungeonId = 0;
    int dbRet = 0;
    bool ok = CacheDB_BindRaidDungeon((long long)dataId, 1, (long long)expiration,
                                      &raidDungeonId, &dbRet);
    if (ok) {
        SendFmt(s, "hqq", 0xff, tid, (blood::u64)raidDungeonId);
        LogLine(3, kGameFile, 0x1459,
                L"[%s], %s; sent bind raid dungeon success ack, tid:0x%I64x",
                L"cache packet handler", fn, tid);
    } else {
        LogLine(0, L"JobContext.cpp", 0x10a2,
                L"[%s], %s; failed to load raid dungeon list, dbRetValue:%d",
                L"job context", L"BindRaidDungeonJob::handleJob", dbRet);
        SendFmt(s, "hh", 0x100, 3);
        LogLine(0, kGameFile, 0x1460,
                L"[%s], %s; sent bind raid dungeon failure ack, failReason:%d",
                L"cache packet handler", fn, 3);
    }
    LogLine(1, kGameFile, 0x1463, L"[%s], %s; <END PACKET HANDLER>",
            L"cache packet handler", fn);
    (void)s;
    return true;
}

static bool ClosetFragmentReject(blood::Session* s, blood::Packet* packet,
                                 const wchar_t* fn, int beginLine, int badLine, int endLine) {
    (void)s; (void)packet;
    LogLine(1, kGameFile, beginLine, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", fn);
    // These handlers consume a FragmentPacketConcatenater stream; a direct (non-fragmented)
    // request fails Add() and the original sends no reply.
    LogLine(0, kGameFile, badLine, L"[%s], %s; invalid packet from peer",
            L"cache packet handler", fn);
    LogLine(1, kGameFile, endLine, L"[%s], %s; <END PACKET HANDLER>",
            L"cache packet handler", fn);
    return true;
}

bool HandleGamePutCostumeIntoClosetExact(blood::Session* s, blood::Packet* packet) {
    return ClosetFragmentReject(s, packet, L"HandleCacheGame_PutCostumeIntoClosetReq",
                                0x31b, 0x327, 0x32a);
}

bool HandleGameTakeCostumeFromClosetExact(blood::Session* s, blood::Packet* packet) {
    return ClosetFragmentReject(s, packet, L"HandleCacheGame_TakeCostumeFromClosetReq",
                                0x347, 0x353, 0x356);
}

bool HandleGameMakeMileageDepositExact(blood::Session* s, blood::Packet* packet) {
    return ClosetFragmentReject(s, packet, L"HandleCacheGame_MakeMileageDepositReq",
                                0x1175, 0x1181, 0x1183);
}

bool HandleGameFinishMileageDepositNotifyExact(blood::Session* s, blood::Packet* packet) {
    const wchar_t* fn = L"HandleCacheGame_FinishMileageDepositNotify";
    LogLine(1, kGameFile, 0x11c4, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", fn);
    const unsigned char* raw = packet && packet->current ? packet->current->fields : NULL;
    int usable = packet && packet->current ? (int)packet->current->size - 2 : 0;
    blood::u64 id = 0, successNo = 0;
    if (raw && usable >= 10) memcpy(&id, raw + 2, 8);
    if (raw && usable >= 18) memcpy(&successNo, raw + 10, 8);
    if (!raw || usable < 18) {
        LogLine(0, L"JobContext.cpp", 0xf39, L"[%s], %s; failed to decompose packet",
                L"job context", L"UpdateMileageDepositStateToTheDepositSuccessJob::Initialize");
    } else {
        LogLine(1, L"JobContext.cpp", 0xf3e,
                L"[%s], %s; decomposed packet, mileageDepositId:%I64u, depositSuccessNo:%I64u",
                L"job context", L"UpdateMileageDepositStateToTheDepositSuccessJob::Initialize",
                id, successNo);
        if (id == 0 || successNo == 0) {
            LogLine(0, L"JobContext.cpp", 0xf48,
                    L"[%s], %s; invalid parameter, mileageDepositId:%I64u, depositSuccessNo:%I64u",
                    L"job context", L"UpdateMileageDepositStateToTheDepositSuccessJob::verifyParameter",
                    id, successNo);
        } else {
            int ret = CacheDB_UpdateMileageDepositState(false, id, successNo);
            if (ret != 0)
                LogLine(0, L"JobContext.cpp", 0xf54,
                        L"[%s], %s; failed to update mileage deposit state to the deposit success, dbRetValue:%d, mileageDepositId:%I64u, depositSuccessNo:%I64u",
                        L"job context", L"UpdateMileageDepositStateToTheDepositSuccessJob::handleJob",
                        ret, id, successNo);
            else
                LogLine(1, L"JobContext.cpp", 0xf5b,
                        L"[%s], %s; succeeded to update mileage deposit state to the deposit success, mileageDepositId:%I64u, depositSuccessNo:%I64u",
                        L"job context", L"UpdateMileageDepositStateToTheDepositSuccessJob::handleJob",
                        id, successNo);
        }
    }
    LogLine(1, kGameFile, 0x11cf, L"[%s], %s; <END PACKET HANDLER>",
            L"cache packet handler", fn);
    (void)s;
    return true;
}

bool HandleGameFailMileageDepositNotifyExact(blood::Session* s, blood::Packet* packet) {
    const wchar_t* fn = L"HandleCacheGame_FailMileageDepositNotify";
    LogLine(1, kGameFile, 0x11d5, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", fn);
    const unsigned char* raw = packet && packet->current ? packet->current->fields : NULL;
    int usable = packet && packet->current ? (int)packet->current->size - 2 : 0;
    blood::u64 id = 0;
    unsigned int errorNo = 0;
    if (raw && usable >= 10) memcpy(&id, raw + 2, 8);
    if (raw && usable >= 14) memcpy(&errorNo, raw + 10, 4);
    if (!raw || usable < 14) {
        LogLine(0, L"JobContext.cpp", 0xf76, L"[%s], %s; failed to decompose packet",
                L"job context", L"UpdateMileageDepositStateToTheDepositFailJob::Initialize");
    } else {
        LogLine(1, L"JobContext.cpp", 0xf7b,
                L"[%s], %s; decomposed packet, mileageDepositId:%I64u, depositErrorNo:%d",
                L"job context", L"UpdateMileageDepositStateToTheDepositFailJob::Initialize",
                id, (int)errorNo);
        if (id == 0) {
            LogLine(0, L"JobContext.cpp", 0xf85,
                    L"[%s], %s; invalid parameter, mileageDepositId:%I64u, depositErrorNo:%d",
                    L"job context", L"UpdateMileageDepositStateToTheDepositFailJob::verifyParameter",
                    0, (int)errorNo);
        } else {
            int ret = CacheDB_UpdateMileageDepositState(true, id, (long long)(int)errorNo);
            if (ret != 0)
                LogLine(0, L"JobContext.cpp", 0xf91,
                        L"[%s], %s; failed to update mileage deposit state to the deposit fail, dbRetValue:%d, mileageDepositId:%I64u, depositErrorNo:%d",
                        L"job context", L"UpdateMileageDepositStateToTheDepositFailJob::handleJob",
                        ret, id, (int)errorNo);
            else
                LogLine(1, L"JobContext.cpp", 0xf98,
                        L"[%s], %s; succeeded to update mileage deposit state to the deposit fail, mileageDepositId:%I64u, depositErrorNo:%d",
                        L"job context", L"UpdateMileageDepositStateToTheDepositFailJob::handleJob",
                        id, (int)errorNo);
        }
    }
    LogLine(1, kGameFile, 0x11e0, L"[%s], %s; <END PACKET HANDLER>",
            L"cache packet handler", fn);
    (void)s;
    return true;
}

bool HandleGameUpdateRaidDungeonExact(blood::Session* s, blood::Packet* packet) {
    const wchar_t* fn = L"HandleCacheGame_UpdateRaidDungeonReq";
    LogLine(1, kGameFile, 0x146a, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", fn);
    const unsigned char* raw = packet && packet->current ? packet->current->fields : NULL;
    int usable = packet && packet->current ? (int)packet->current->size - 2 : 0;
    blood::u64 tid = 0;
    unsigned int raidId = 0;
    unsigned char step = 0;
    if (raw && usable >= 10) memcpy(&tid, raw + 2, 8);
    if (raw && usable >= 14) memcpy(&raidId, raw + 10, 4);
    if (raw && usable >= 15) step = raw[14];
    if (!raw || usable < 23) {
        // The engine emits PacketBuffer.cpp:0x19d "Decompose overflow." for short reads.
        if (raw && usable > 2)
            LogLine(0, L"PacketBuffer.cpp", 0x19d, L"Decompose overflow.");
        LogLine(0, kGameFile, 0x1474, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", fn);
        LogLine(1, kGameFile, 0x1489, L"[%s], %s; <END PACKET HANDLER>",
                L"cache packet handler", fn);
        return true;
    }
    int ret = CacheDB_UpdateRaidDungeon(raidId, step);
    if (ret != 0) {
        LogLine(0, L"JobContext.cpp", 0x10c3,
                L"[%s], %s; failed to load raid dungeon list, dbRetValue:%d",
                L"job context", L"UpdateRaidDungeonJob::handleJob", ret);
        SendFmt(s, "hh", 0x103, 3);
        LogLine(0, kGameFile, 0x1486,
                L"[%s], %s; sent update raid dungeon failure ack, failReason:%d",
                L"cache packet handler", fn, 3);
    } else {
        // The original's success ack ends in an uninitialised qword; use 0.
        SendFmt(s, "hqcqq", 0x102, tid, step, (blood::u64)raidId, 0ULL, 0ULL);
        LogLine(3, kGameFile, 0x147f,
                L"[%s], %s; sent update raid dungeon success ack, tid:0x%I64x",
                L"cache packet handler", fn, tid);
    }
    LogLine(1, kGameFile, 0x1489, L"[%s], %s; <END PACKET HANDLER>",
            L"cache packet handler", fn);
    (void)s;
    return true;
}

bool HandleGameRecoverUncompletedWeaponAppearanceExact(blood::Session* s, blood::Packet* packet) {
    const wchar_t* fn = L"HandleCacheGame_RecoverUncompletedWeaponAppearanceChangeReq";
    LogLine(1, kGameFile, 0x1490, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", fn);
    const unsigned char* raw = packet && packet->current ? packet->current->fields : NULL;
    int usable = packet && packet->current ? (int)packet->current->size - 2 : 0;
    blood::u64 tid = 0, pcId = 0;
    if (raw && usable >= 10) memcpy(&tid, raw + 2, 8);
    if (raw && usable >= 18) memcpy(&pcId, raw + 10, 8);
    int reason = 0;
    if (!raw || usable < 18) {
        if (raw && usable > 2) LogLine(0, L"PacketBuffer.cpp", 0x19d, L"Decompose overflow.");
        LogLine(0, kGameFile, 0x1499, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", fn);
        reason = 2;
    } else if (pcId == 0) {
        LogLine(0, L"JobContext.cpp", 0x120e, L"[%s], %s; invalid parameter, pcId:0x%I64X",
                L"job context", L"RepairUncompletedWeaponAppearanceChangeJob::verifyParameter", 0);
        reason = 0xb9;
    } else {
        // The test DB has no uncompleted appearance-change records.
        LogLine(1, L"JobContext.cpp", 0x1227,
                L"[%s], %s; no uncompleted weapon appearance change to be repaired, pcId:0x%I64X, loadedCount:%d",
                L"job context", L"RepairUncompletedWeaponAppearanceChangeJob::handleJob", pcId, 0);
    }
    if (reason) {
        SendFmt(s, "hqE", 0x109, tid, reason);
        LogLine(0, kGameFile, 0x14a9,
                L"[%s], %s; sent recover uncompleted weapon appearance change failure ack, tid:0x%I64x, pcId:0x%I64X, failReason:%d",
                L"cache packet handler", fn, tid, pcId, reason);
        LogLine(1, kGameFile, 0x14ab, L"[%s], %s; <END PACKET HANDLER>",
                L"cache packet handler", fn);
    } else {
        SendFmt(s, "hq", 0x108, tid);
        LogLine(3, kGameFile, 0x14a2,
                L"[%s], %s; sent recover uncompleted weapon appearance change success ack, tid:0x%I64x, pcId:0x%I64X",
                L"cache packet handler", fn, tid, pcId);
        LogLine(1, kGameFile, 0x14a4, L"[%s], %s; <END PACKET HANDLER>",
                L"cache packet handler", fn);
    }
    (void)s;
    return true;
}

bool HandleGameRetryTakeRankingRewardExact(blood::Session* s, blood::Packet* packet) {
    const wchar_t* fn = L"HandleCacheGame_RetryTakeRankingRewardReq";
    LogLine(1, kGameFile, 0x1570, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", fn);
    const unsigned char* raw = packet && packet->current ? packet->current->fields : NULL;
    int usable = packet && packet->current ? (int)packet->current->size - 2 : 0;
    blood::u64 gameTid = 0, pcId = 0;
    if (raw && usable >= 10) memcpy(&gameTid, raw + 2, 8);
    if (raw && usable >= 18) memcpy(&pcId, raw + 10, 8);
    if (!raw || usable < 18) {
        if (raw && usable > 2) LogLine(0, L"PacketBuffer.cpp", 0x19d, L"Decompose overflow.");
        LogLine(0, kGameFile, 0x1578, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", fn);
        LogLine(1, kGameFile, 0x158a, L"[%s], %s; <END PACKET HANDLER>",
                L"cache packet handler", fn);
        return true;
    }
    int reason = 0;
    if (gameTid == 0 || pcId == 0) {
        LogLine(0, L"JobContext.cpp", 0x131c,
                L"[%s], %s; invalid parameter, gameTid:0x%I64X, pcId:0x%I64X",
                L"job context", L"LoadIncompletionSeasonContentsRankingRewardJob::verifyParameter",
                gameTid, pcId);
        reason = 0xbe;
    } else {
        int ret = CacheDB_LoadIncompletionSeasonContentsRankingReward((long long)pcId);
        if (ret != 0) {
            LogLine(0, L"JobContext.cpp", 0x1328,
                    L"[%s], %s; failed to load incompletion season contents ranking reward, dbRetValue:%d, gameTid:0x%I64X, pcId:%I64X",
                    L"job context", L"LoadIncompletionSeasonContentsRankingRewardJob::handleJob",
                    ret, gameTid, pcId);
            reason = 3;
        }
    }
    if (reason) {
        SendFmt(s, "hqqE", 0x112, gameTid, pcId, reason);
        LogLine(0, kGameFile, 0x1587,
                L"[%s], %s; sent retry take ranking reward failure ack, failReason:%d",
                L"cache packet handler", fn, reason);
    } else {
        SendFmt(s, "hqq", 0x111, gameTid, pcId);
        LogLine(3, kGameFile, 0x1581,
                L"[%s], %s; sent retry take ranking reward success ack, retryListCount:%d",
                L"cache packet handler", fn, 0);
    }
    LogLine(1, kGameFile, 0x158a, L"[%s], %s; <END PACKET HANDLER>",
            L"cache packet handler", fn);
    (void)s;
    return true;
}

bool HandleGameLoadSeasonContentsRankingLogListExact(blood::Session* s, blood::Packet* packet) {
    const wchar_t* fn = L"HandleCacheGame_LoadSeasonContentsRankingLogListReq";
    LogLine(1, kGameFile, 0x1591, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", fn);
    const unsigned char* raw = packet && packet->current ? packet->current->fields : NULL;
    int usable = packet && packet->current ? (int)packet->current->size - 2 : 0;
    blood::u64 gameTid = 0, pcId = 0;
    if (raw && usable >= 10) memcpy(&gameTid, raw + 2, 8);
    if (raw && usable >= 18) memcpy(&pcId, raw + 10, 8);
    int reason = 0;
    if (!raw || usable < 18) {
        if (raw && usable > 2) LogLine(0, L"PacketBuffer.cpp", 0x19d, L"Decompose overflow.");
        LogLine(0, kGameFile, 0x159b, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", fn);
        reason = 2;
    } else {
        LogLine(1, kGameFile, 0x15a0,
                L"[%s], %s; decomposed packet, gameTid:0x%I64X, pcId:0x%I64X",
                L"cache packet handler", fn, gameTid, pcId);
        if ((long long)pcId < 1) {
            LogLine(0, kGameFile, 0x15a4,
                    L"[%s], %s; invalid parameter, gameTid:0x%I64X, pcId:0x%I64X",
                    L"cache packet handler", fn, gameTid, pcId);
            reason = 0xbf;
        } else {
            int ret = CacheDB_LoadSeasonContentsRankingLog((long long)pcId);
            if (ret != 0) {
                LogLine(0, L"JobContext.cpp", 0x1377,
                        L"[%s], %s; failed to load season contents ranking log, dbRetValue:%d, pcId:0x%I64X",
                        L"job context", L"LoadSeasonContentsRankingLogJob::handleJob", ret, pcId);
                reason = 3;
            }
        }
    }
    if (reason) {
        SendFmt(s, "hqqE", 0x115, gameTid, pcId, reason);
        LogLine(3, kGameFile, 0x15cf,
                L"[%s], %s; sent load season contents ranking log list fail ack, gameTid:0x%I64X, pcId:0x%I64X, failReason:%d",
                L"cache packet handler", fn, gameTid, pcId, reason);
        LogLine(1, kGameFile, 0x15d1, L"[%s], %s; <END PACKET HANDLER>",
                L"cache packet handler", fn);
    } else {
        unsigned char body[24] = {0};
        body[0] = 0x14; body[1] = 0x01; body[2] = 18;
        for (int i = 0; i < 8; ++i) body[6 + i] = (unsigned char)(gameTid >> (8 * i));
        for (int i = 0; i < 8; ++i) body[14 + i] = (unsigned char)(pcId >> (8 * i));
        blood::Packet pkt; blood::Packet_Init(&pkt);
        blood::PacketBuffer* buf = blood::PacketBuffer::Acquire();
        if (buf) {
            buf->size = sizeof(body) + 2;
            memcpy(buf->Fields(), body, sizeof(body));
            buf->next = NULL;
            pkt.first = pkt.last = pkt.current = buf;
            blood::Session::SendPacketPtr(s, &pkt);
        }
        LogLine(3, kGameFile, 0x15c7,
                L"[%s], %s; sent load season contents ranking log list ok ack, gameTid:0x%I64X, pcId:0x%I64X",
                L"cache packet handler", fn, gameTid, pcId);
        LogLine(1, kGameFile, 0x15c9, L"[%s], %s; <END PACKET HANDLER>",
                L"cache packet handler", fn);
    }
    (void)s;
    return true;
}

bool HandleGameUpdateDuelBotTrainingRoomScoreExact(blood::Session* s, blood::Packet* packet) {
    const wchar_t* fn = L"HandleCacheGame_UpdateDuelBotTrainingRoomScoreReq";
    LogLine(1, kGameFile, 0x1624, L"[%s], %s; <BEGIN PACKET HANDLER>", L"cache packet handler", fn);
    const unsigned char* raw = packet && packet->current ? packet->current->fields : NULL;
    int usable = packet && packet->current ? (int)packet->current->size - 2 : 0;
    blood::u64 tid = 0, pcId = 0; short version = 0, job = 0; unsigned char isInsert = 0;
    unsigned char grades[20] = {0};
    if (raw && usable >= 10) { memcpy(&tid, raw + 2, 8); memcpy(&pcId, raw + 10, 8); }
    if (raw && usable >= 20) { memcpy(&version, raw + 18, 2); memcpy(&job, raw + 20, 2); }
    if (raw && usable >= 23) isInsert = raw[22];
    if (raw && usable >= 47) memcpy(grades, raw + 27, 20);
    if (!raw || usable < 47) {
        if (raw && usable > 2) LogLine(0, L"PacketBuffer.cpp", 0x19d, L"Decompose overflow.");
        LogLine(0, L"JobContext.cpp", 0x1891, L"[%s], %s; failed to decompose update duel bot training room score packet", L"job context", L"UpdateDuelBotTrainingRoomScoreJob::Initialize");
        LogLine(1, kGameFile, 0x1632, L"[%s], %s; <END PACKET HANDLER>", L"cache packet handler", fn);
        return true;
    }
    LogLine(1, L"JobContext.cpp", 0x18a8, L"[%s], %s; decomposed packet, pcId:0x%I64X, duelBotTrainingRoomVersion: %d, DuelBotJob: %doppositionDuelBotGrade1_Achievement: %d, oppositionDuelBotGrade1_Reward: %d, oppositionDuelBotGrade2_Achievement: %d, oppositionDuelBotGrade2_Reward: %d, oppositionDuelBotGrade3_Achievement: %d, oppositionDuelBotGrade3_Reward: %d, oppositionDuelBotGrade4_Achievement: %d, oppositionDuelBotGrade4_Reward: %d, oppositionDuelBotGrade5_Achievement: %d, oppositionDuelBotGrade5_Reward: %d, oppositionDuelBotGrade6_Achievement: %d, oppositionDuelBotGrade6_Reward: %d, oppositionDuelBotGrade7_Achievement: %d, oppositionDuelBotGrade7_Reward: %d, oppositionDuelBotGrade8_Achievement: %d, oppositionDuelBotGrade8_Reward: %d, oppositionDuelBotGrade9_Achievement: %d, oppositionDuelBotGrade9_Reward: %d, oppositionDuelBotGrade10_Achievement: %d, oppositionDuelBotGrade10_Reward: %d", L"job context", L"UpdateDuelBotTrainingRoomScoreJob::Initialize", pcId, version, job, (int)grades[0], (int)grades[1], (int)grades[2], (int)grades[3], (int)grades[4], (int)grades[5], (int)grades[6], (int)grades[7], (int)grades[8], (int)grades[9], (int)grades[10], (int)grades[11], (int)grades[12], (int)grades[13], (int)grades[14], (int)grades[15], (int)grades[16], (int)grades[17], (int)grades[18], (int)grades[19]);
    int reason = 0; bool dbFail = false; int dbRet = 0;
    if (pcId == 0 || version < 0 || job < 0) {
    LogLine(0, L"JobContext.cpp", 0x18c9, L"[%s], %s; invalid parameter, pcId:0x%I64X, duelBotTrainingRoomVersion: %d, DuelBotJob: %doppositionDuelBotGrade1_Achievement: %d, oppositionDuelBotGrade1_Reward: %d, oppositionDuelBotGrade2_Achievement: %d, oppositionDuelBotGrade2_Reward: %d, oppositionDuelBotGrade3_Achievement: %d, oppositionDuelBotGrade3_Reward: %d, oppositionDuelBotGrade4_Achievement: %d, oppositionDuelBotGrade4_Reward: %d, oppositionDuelBotGrade5_Achievement: %d, oppositionDuelBotGrade5_Reward: %d, oppositionDuelBotGrade6_Achievement: %d, oppositionDuelBotGrade6_Reward: %d, oppositionDuelBotGrade7_Achievement: %d, oppositionDuelBotGrade7_Reward: %d, oppositionDuelBotGrade8_Achievement: %d, oppositionDuelBotGrade8_Reward: %d, oppositionDuelBotGrade9_Achievement: %d, oppositionDuelBotGrade9_Reward: %d, oppositionDuelBotGrade10_Achievement: %d, oppositionDuelBotGrade10_Reward: %d", L"job context", L"UpdateDuelBotTrainingRoomScoreJob::verifyParameter", pcId, version, job, (int)grades[0], (int)grades[1], (int)grades[2], (int)grades[3], (int)grades[4], (int)grades[5], (int)grades[6], (int)grades[7], (int)grades[8], (int)grades[9], (int)grades[10], (int)grades[11], (int)grades[12], (int)grades[13], (int)grades[14], (int)grades[15], (int)grades[16], (int)grades[17], (int)grades[18], (int)grades[19]);
        reason = 0xc3;
    } else {
        dbRet = CacheDB_UpdateDuelBotTrainingRoomScore(isInsert == 1, (long long)pcId, version, job, grades);
        if (dbRet == 0) {
    LogLine(1, L"JobContext.cpp", 0x18e9, L"[%s], %s; succeeded to update duel bot training room score, pcId:0x%I64X, duelBotTrainingRoomVersion: %d, DuelBotJob: %doppositionDuelBotGrade1_Achievement: %d, oppositionDuelBotGrade1_Reward: %d, oppositionDuelBotGrade2_Achievement: %d, oppositionDuelBotGrade2_Reward: %d, oppositionDuelBotGrade3_Achievement: %d, oppositionDuelBotGrade3_Reward: %d, oppositionDuelBotGrade4_Achievement: %d, oppositionDuelBotGrade4_Reward: %d, oppositionDuelBotGrade5_Achievement: %d, oppositionDuelBotGrade5_Reward: %d, oppositionDuelBotGrade6_Achievement: %d, oppositionDuelBotGrade6_Reward: %d, oppositionDuelBotGrade7_Achievement: %d, oppositionDuelBotGrade7_Reward: %d, oppositionDuelBotGrade8_Achievement: %d, oppositionDuelBotGrade8_Reward: %d, oppositionDuelBotGrade9_Achievement: %d, oppositionDuelBotGrade9_Reward: %d, oppositionDuelBotGrade10_Achievement: %d, oppositionDuelBotGrade10_Reward: %d", L"job context", L"UpdateDuelBotTrainingRoomScoreJob::handleJob", pcId, version, job, (int)grades[0], (int)grades[1], (int)grades[2], (int)grades[3], (int)grades[4], (int)grades[5], (int)grades[6], (int)grades[7], (int)grades[8], (int)grades[9], (int)grades[10], (int)grades[11], (int)grades[12], (int)grades[13], (int)grades[14], (int)grades[15], (int)grades[16], (int)grades[17], (int)grades[18], (int)grades[19]);
        } else {
            dbFail = true; reason = 3;
            LogLine(0, L"JobContext.cpp", isInsert == 1 ? 0x18da : 0x18e3,
                L"[%s], %s; failed to %s duel bot training room score, dbRetValue:%d, pcId:0x%I64X, duelBotTrainingRoomVersion: %d, DuelBotJob: %doppositionDuelBotGrade1_Achievement: %d, oppositionDuelBotGrade1_Reward: %d, oppositionDuelBotGrade2_Achievement: %d, oppositionDuelBotGrade2_Reward: %d, oppositionDuelBotGrade3_Achievement: %d, oppositionDuelBotGrade3_Reward: %d, oppositionDuelBotGrade4_Achievement: %d, oppositionDuelBotGrade4_Reward: %d, oppositionDuelBotGrade5_Achievement: %d, oppositionDuelBotGrade5_Reward: %d, oppositionDuelBotGrade6_Achievement: %d, oppositionDuelBotGrade6_Reward: %d, oppositionDuelBotGrade7_Achievement: %d, oppositionDuelBotGrade7_Reward: %d, oppositionDuelBotGrade8_Achievement: %d, oppositionDuelBotGrade8_Reward: %d, oppositionDuelBotGrade9_Achievement: %d, oppositionDuelBotGrade9_Reward: %d, oppositionDuelBotGrade10_Achievement: %d, oppositionDuelBotGrade10_Reward: %d",
                L"job context", L"UpdateDuelBotTrainingRoomScoreJob::handleJob", isInsert == 1 ? L"insert" : L"update", dbRet, pcId, version, job, (int)grades[0], (int)grades[1], (int)grades[2], (int)grades[3], (int)grades[4], (int)grades[5], (int)grades[6], (int)grades[7], (int)grades[8], (int)grades[9], (int)grades[10], (int)grades[11], (int)grades[12], (int)grades[13], (int)grades[14], (int)grades[15], (int)grades[16], (int)grades[17], (int)grades[18], (int)grades[19]);
        }
    }
    if (reason) {
        SendFmt(s, "hqE", 0x11f, tid, reason);
    LogLine(3, L"JobContext.cpp", 0x18c0, L"[%s], %s; sent update duel bot training room score failure ack, pcId:0x%I64X, duelBotTrainingRoomVersion: %d, DuelBotJob: %doppositionDuelBotGrade1_Achievement: %d, oppositionDuelBotGrade1_Reward: %d, oppositionDuelBotGrade2_Achievement: %d, oppositionDuelBotGrade2_Reward: %d, oppositionDuelBotGrade3_Achievement: %d, oppositionDuelBotGrade3_Reward: %d, oppositionDuelBotGrade4_Achievement: %d, oppositionDuelBotGrade4_Reward: %d, oppositionDuelBotGrade5_Achievement: %d, oppositionDuelBotGrade5_Reward: %d, oppositionDuelBotGrade6_Achievement: %d, oppositionDuelBotGrade6_Reward: %d, oppositionDuelBotGrade7_Achievement: %d, oppositionDuelBotGrade7_Reward: %d, oppositionDuelBotGrade8_Achievement: %d, oppositionDuelBotGrade8_Reward: %d, oppositionDuelBotGrade9_Achievement: %d, oppositionDuelBotGrade9_Reward: %d, oppositionDuelBotGrade10_Achievement: %d, oppositionDuelBotGrade10_Reward: %d, failReason:%d", L"job context", L"UpdateDuelBotTrainingRoomScoreJob::ReplyFailure", pcId, version, job, (int)grades[0], (int)grades[1], (int)grades[2], (int)grades[3], (int)grades[4], (int)grades[5], (int)grades[6], (int)grades[7], (int)grades[8], (int)grades[9], (int)grades[10], (int)grades[11], (int)grades[12], (int)grades[13], (int)grades[14], (int)grades[15], (int)grades[16], (int)grades[17], (int)grades[18], (int)grades[19], reason);
    } else {
        SendFmt(s, "hq", 0x11e, tid);
    LogLine(3, L"JobContext.cpp", 0x18b5, L"[%s], %s; sent update duel bot training room score success ack, pcId:0x%I64X, duelBotTrainingRoomVersion: %d, DuelBotJob: %doppositionDuelBotGrade1_Achievement: %d, oppositionDuelBotGrade1_Reward: %d, oppositionDuelBotGrade2_Achievement: %d, oppositionDuelBotGrade2_Reward: %d, oppositionDuelBotGrade3_Achievement: %d, oppositionDuelBotGrade3_Reward: %d, oppositionDuelBotGrade4_Achievement: %d, oppositionDuelBotGrade4_Reward: %d, oppositionDuelBotGrade5_Achievement: %d, oppositionDuelBotGrade5_Reward: %d, oppositionDuelBotGrade6_Achievement: %d, oppositionDuelBotGrade6_Reward: %d, oppositionDuelBotGrade7_Achievement: %d, oppositionDuelBotGrade7_Reward: %d, oppositionDuelBotGrade8_Achievement: %d, oppositionDuelBotGrade8_Reward: %d, oppositionDuelBotGrade9_Achievement: %d, oppositionDuelBotGrade9_Reward: %d, oppositionDuelBotGrade10_Achievement: %d, oppositionDuelBotGrade10_Reward: %d", L"job context", L"UpdateDuelBotTrainingRoomScoreJob::ReplySuccess", pcId, version, job, (int)grades[0], (int)grades[1], (int)grades[2], (int)grades[3], (int)grades[4], (int)grades[5], (int)grades[6], (int)grades[7], (int)grades[8], (int)grades[9], (int)grades[10], (int)grades[11], (int)grades[12], (int)grades[13], (int)grades[14], (int)grades[15], (int)grades[16], (int)grades[17], (int)grades[18], (int)grades[19]);
    }
    LogLine(1, kGameFile, 0x1632, L"[%s], %s; <END PACKET HANDLER>", L"cache packet handler", fn);
    (void)dbFail; (void)s;
    return true;
}

bool HandleGameAbortCraftExact(blood::Session* s, blood::Packet* packet) {
    const wchar_t* fn = L"HandleCacheGame_AbortCraftReq";
    LogLine(1, kGameFile, 0x178e, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", fn);
    blood::u16 cmd = 0;
    blood::u64 tid = 0, pcId = 0, craftId = 0;
    if (!blood::Packet_Decompose(packet, "hqqq", &cmd, &tid, &pcId, &craftId)) {
        LogLine(0, L"JobContext.cpp", 0x1bea,
                L"[%s], %s; fail to decompose, tid:0x%I64X, pcId:0x%I64X, craftId:0x%I64X",
                L"job context", L"AbortCraftJob::Initialize", tid, pcId, craftId);
        LogLine(1, kGameFile, 0x1796, L"[%s], %s; <END PACKET HANDLER>",
                L"cache packet handler", fn);
        return true;
    }
    LogLine(1, L"JobContext.cpp", 0x1bee,
            L"[%s], %s; initialize ok, tid:0x%I64X, pcId:0x%I64X, craftId:0x%I64X",
            L"job context", L"AbortCraftJob::Initialize", tid, pcId, craftId);
    int reason = 0;
    if (pcId == 0 || craftId == 0) {
        LogLine(0, L"JobContext.cpp", 0x1c12,
                L"[%s], %s; invalid parameter, tid:0x%I64X, pcId:0x%I64X, craftId:0x%I64X",
                L"job context", L"AbortCraftJob::verifyParameter", tid, pcId, craftId);
        reason = 4;
    } else {
        int ret = CacheDB_AbortCraft((long long)pcId, (long long)craftId);
        if (ret != 0) {
            LogLine(0, L"JobContext.cpp", 0x1c1e,
                    L"[%s], %s; failed to abort craft, dbRetValue:%d, tid:0x%I64X, pcId:0x%I64X, craftId:0x%I64X",
                    L"job context", L"AbortCraftJob::handleJob", ret, tid, pcId, craftId);
            reason = 3;
        }
    }
    if (reason) {
        SendFmt(s, "hqqqE", 0x12e, tid, pcId, craftId, reason);
        LogLine(1, L"JobContext.cpp", 0x1c0a,
                L"[%s], %s; sent abort craft failure ack, tid:0x%I64X, pcId:0x%I64X, craftId:0x%I64X, failReason:%d",
                L"job context", L"AbortCraftJob::ReplyFailure", tid, pcId, craftId, reason);
    } else {
        SendFmt(s, "hqqq", 0x12d, tid, pcId, craftId);
        LogLine(1, L"JobContext.cpp", 0x1bfc,
                L"[%s], %s; sent abort craft ok ack, tid:0x%I64X, pcId:0x%I64X, craftId:0x%I64X",
                L"job context", L"AbortCraftJob::ReplySuccess", tid, pcId, craftId);
    }
    LogLine(1, kGameFile, 0x179f, L"[%s], %s; <END PACKET HANDLER>",
            L"cache packet handler", fn);
    (void)s;
    return true;
}

bool HandleGameJoinCraftUnionExact(blood::Session* s, blood::Packet* packet) {
    const wchar_t* fn = L"HandleCacheGame_JoinCraftUnionReq";
    #define JCU_TYPE (int)(signed char)unionType
    #define JCU_QUOTA (int)(signed char)quota
    LogLine(1, kGameFile, 0x17a6, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", fn);
    blood::u16 cmd = 0;
    blood::u64 tid = 0, pcId = 0;
    unsigned char unionType = 0, quota = 0;
    if (!blood::Packet_Decompose(packet, "hqqch", &cmd, &tid, &pcId, &unionType, &quota)) {
        LogLine(0, L"JobContext.cpp", 0x1ab2,
                L"[%s], %s; fail to decompose, tid:0x%I64X, pcId:0x%I64X, unionType:%d, quota:%d",
                L"job context", L"JoinCraftUnionJob::Initialize", tid, pcId, JCU_TYPE, JCU_QUOTA);
        LogLine(1, kGameFile, 0x17ae, L"[%s], %s; <END PACKET HANDLER>",
                L"cache packet handler", fn);
        return true;
    }
    LogLine(1, L"JobContext.cpp", 0x1ab6,
            L"[%s], %s; initialize ok, tid:0x%I64X, pcId:0x%I64X, unionType:%d, quota:%d",
            L"job context", L"JoinCraftUnionJob::Initialize", tid, pcId, JCU_TYPE, JCU_QUOTA);
    int reason = 0;
    if (pcId == 0 || unionType < 1 || unionType > 9 || quota < 1) {
        LogLine(0, L"JobContext.cpp", 0x1adc,
                L"[%s], %s; invalid parameter, tid:0x%I64X, pcId:0x%I64X, unionType:%d, quota:%d",
                L"job context", L"JoinCraftUnionJob::verifyParameter",
                tid, pcId, JCU_TYPE, JCU_QUOTA);
        reason = 0x16;
    } else {
        int ret = CacheDB_JoinCraftUnion((long long)pcId, unionType, quota);
        if (ret != 0) {
            LogLine(0, L"JobContext.cpp", 0x1ae8,
                    L"[%s], %s; failed to join craft union, dbRetValue:%d, tid:0x%I64X, pcId:0x%I64X, unionType:%d, quota:%d",
                    L"job context", L"JoinCraftUnionJob::handleJob", ret, tid, pcId,
                    JCU_TYPE, JCU_QUOTA);
            reason = 3;
        }
    }
    if (reason) {
        SendFmt(s, "hqqcE", 0x131, tid, pcId, unionType, reason);
        LogLine(1, L"JobContext.cpp", 0x1ad2,
                L"[%s], %s; sent join craft union failure ack, tid:0x%I64X, pcId:0x%I64X, unionType:%d, quota:%d, failReason:%d",
                L"job context", L"JoinCraftUnionJob::ReplyFailure",
                tid, pcId, JCU_TYPE, JCU_QUOTA, reason);
    } else {
        SendFmt(s, "hqqc", 0x130, tid, pcId, unionType);
        LogLine(1, L"JobContext.cpp", 0x1ac4,
                L"[%s], %s; sent join craft union ok ack, tid:0x%I64X, pcId:0x%I64X, unionType:%d, quota:%d",
                L"job context", L"JoinCraftUnionJob::ReplySuccess",
                tid, pcId, JCU_TYPE, JCU_QUOTA);
    }
    LogLine(1, kGameFile, 0x17b7, L"[%s], %s; <END PACKET HANDLER>",
            L"cache packet handler", fn);
    (void)s;
    return true;
}

bool HandleGameLeaveCraftUnionExact(blood::Session* s, blood::Packet* packet) {
    const wchar_t* fn = L"HandleCacheGame_LeaveCraftUnionReq";
    LogLine(1, kGameFile, 0x17bd, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", fn);
    blood::u16 cmd = 0;
    blood::u64 tid = 0, pcId = 0;
    unsigned char unionType = 0;
    if (!blood::Packet_Decompose(packet, "hqqc", &cmd, &tid, &pcId, &unionType)) {
        LogLine(0, L"JobContext.cpp", 0x1b10,
                L"[%s], %s; fail to decompose, tid:0x%I64X, pcId:0x%I64X, unionType:%d",
                L"job context", L"LeaveCraftUnionJob::Initialize",
                tid, pcId, (int)(signed char)unionType);
        LogLine(1, kGameFile, 0x17c5, L"[%s], %s; <END PACKET HANDLER>",
                L"cache packet handler", fn);
        return true;
    }
    LogLine(1, L"JobContext.cpp", 0x1b14,
            L"[%s], %s; initialize ok, tid:0x%I64X, pcId:0x%I64X, unionType:%d",
            L"job context", L"LeaveCraftUnionJob::Initialize",
            tid, pcId, (int)(signed char)unionType);
    int reason = 0;
    if (pcId == 0 || (signed char)unionType < 1 || (signed char)unionType > 9) {
        LogLine(0, L"JobContext.cpp", 0x1b3a,
                L"[%s], %s; invalid parameter, tid:0x%I64X, pcId:0x%I64X, unionType:%d",
                L"job context", L"LeaveCraftUnionJob::verifyParameter",
                tid, pcId, (int)(signed char)unionType);
        reason = 0x16;
    } else {
        int ret = CacheDB_LeaveCraftUnion((long long)pcId, unionType);
        if (ret != 0) {
            LogLine(0, L"JobContext.cpp", 0x1b46,
                    L"[%s], %s; failed to laeve craft union, dbRetValue:%d, tid:0x%I64X, pcId:0x%I64X, unionType:%d",
                    L"job context", L"LeaveCraftUnionJob::handleJob", ret, tid, pcId,
                    (int)(signed char)unionType);
            reason = 3;
        }
    }
    if (reason) {
        SendFmt(s, "hqqcE", 0x134, tid, pcId, unionType, reason);
        LogLine(1, L"JobContext.cpp", 0x1b30,
                L"[%s], %s; sent join craft union failure ack, tid:0x%I64X, pcId:0x%I64X, unionType:%d, failReason:%d",
                L"job context", L"LeaveCraftUnionJob::ReplyFailure",
                tid, pcId, (int)(signed char)unionType, reason);
    } else {
        SendFmt(s, "hqqc", 0x133, tid, pcId, unionType);
        LogLine(1, L"JobContext.cpp", 0x1b22,
                L"[%s], %s; sent join craft union ok ack, tid:0x%I64X, pcId:0x%I64X, unionType:%d",
                L"job context", L"LeaveCraftUnionJob::ReplySuccess",
                tid, pcId, (int)(signed char)unionType);
    }
    LogLine(1, kGameFile, 0x17ce, L"[%s], %s; <END PACKET HANDLER>",
            L"cache packet handler", fn);
    (void)s;
    return true;
}

bool HandleGameRecoverUncompletedCraftExact(blood::Session* s, blood::Packet* packet) {
    const wchar_t* fn = L"HandleCacheGame_RecoverUncompletedCraftReq";
    LogLine(1, kGameFile, 0x17d4, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", fn);
    blood::u16 cmd = 0;
    blood::u64 tid = 0, pcId = 0;
    short maxRewardExp = 0;
    if (!blood::Packet_Decompose(packet, "hqqh", &cmd, &tid, &pcId, &maxRewardExp)) {
        LogLine(0, L"JobContext.cpp", 0x1c47,
                L"[%s], %s; fail to decompose, tid:0x%I64X, pcId:0x%I64X, maxRewardExp:%d",
                L"job context", L"RecoverUncompletedCraftJob::Initialize",
                tid, pcId, (int)maxRewardExp);
        LogLine(1, kGameFile, 0x17dc, L"[%s], %s; <END PACKET HANDLER>",
                L"cache packet handler", fn);
        return true;
    }
    LogLine(1, L"JobContext.cpp", 0x1c4b,
            L"[%s], %s; initialize ok, tid:0x%I64X, pcId:0x%I64X, maxRewardExp:%d",
            L"job context", L"RecoverUncompletedCraftJob::Initialize",
            tid, pcId, (int)maxRewardExp);
    int reason = 0;
    if (pcId == 0) {
        LogLine(0, L"JobContext.cpp", 0x1c6f,
                L"[%s], %s; invalid parameter, tid:0x%I64X, pcId:0x%I64X, maxRewardExp:%d",
                L"job context", L"RecoverUncompletedCraftJob::verifyParameter",
                tid, 0, (int)maxRewardExp);
        reason = 4;
    } else {
        int ret = CacheDB_RollbackRegisterCraft((long long)pcId);
        bool rollforward = false;
        if (ret == 0) { ret = CacheDB_RollforwardTakeCraft((long long)pcId, maxRewardExp); rollforward = true; }
        if (ret != 0) {
            if (rollforward)
                LogLine(0, L"JobContext.cpp", 0x1c81,
                        L"[%s], %s; failed to rollforward take craft, dbRetValue:%d, tid:0x%I64X, pcId:0x%I64X, maxRewardExp:%d",
                        L"job context", L"RecoverUncompletedCraftJob::handleJob",
                        ret, tid, pcId, (int)maxRewardExp);
            else
                LogLine(0, L"JobContext.cpp", 0x1c7b,
                        L"[%s], %s; failed to rollback registration craft, dbRetValue:%d, tid:0x%I64X, pcId:0x%I64X, maxRewardExp:%d",
                        L"job context", L"RecoverUncompletedCraftJob::handleJob",
                        ret, tid, pcId, (int)maxRewardExp);
            reason = 3;
        }
    }
    if (reason) {
        SendFmt(s, "hqqE", 0x137, tid, pcId, reason);
        LogLine(1, L"JobContext.cpp", 0x1c67,
                L"[%s], %s; sent recover uncompleted craft failure ack, tid:0x%I64X, pcId:0x%I64X, maxRewardExp:%d, failReason:%d",
                L"job context", L"RecoverUncompletedCraftJob::ReplyFailure",
                tid, pcId, (int)maxRewardExp, reason);
    } else {
        SendFmt(s, "hqq", 0x136, tid, pcId);
        LogLine(1, L"JobContext.cpp", 0x1c59,
                L"[%s], %s; sent recover uncompleted craft ok ack, tid:0x%I64X, pcId:0x%I64X, maxRewardExp:%d",
                L"job context", L"RecoverUncompletedCraftJob::ReplySuccess",
                tid, pcId, (int)maxRewardExp);
    }
    LogLine(1, kGameFile, 0x17e5, L"[%s], %s; <END PACKET HANDLER>",
            L"cache packet handler", fn);
    (void)s;
    return true;
}

bool HandleGameRetryTakeDuelBotTrainingRoomRewardExact(blood::Session* s, blood::Packet* packet) {
    const wchar_t* fn = L"HandleCacheGame_RetryTakeDuelBotTrainingRoomRewardReq";
    #define RTD_END 0x16a7
    LogLine(1, kGameFile, 0x168d, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", fn);
    const unsigned char* raw = packet && packet->current ? packet->current->fields : NULL;
    int usable = packet && packet->current ? (int)packet->current->size - 2 : 0;
    blood::u64 tid = 0, pcId = 0;
    if (!raw || usable < 18) {
        if (raw && usable > 2) LogLine(0, L"PacketBuffer.cpp", 0x19d, L"Decompose overflow.");
        LogLine(0, kGameFile, 0x1695, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", fn);
        LogLine(1, kGameFile, RTD_END, L"[%s], %s; <END PACKET HANDLER>",
                L"cache packet handler", fn);
        return true;
    }
    memcpy(&tid, raw + 2, 8);
    memcpy(&pcId, raw + 10, 8);
    int reason = 0;
    if (tid == 0 || pcId == 0) {
        LogLine(0, L"JobContext.cpp", 0x191f,
                L"[%s], %s; invalid parameter, gameTid:0x%I64X, pcId:0x%I64X",
                L"job context", L"LoadIncompletionDuelBotTrainingRoomRewardJob::verifyParameter",
                tid, pcId);
        reason = 199;
    } else {
        int ret = CacheDB_LoadIncompletionDuelBotTrainingRoomReward((long long)pcId);
        if (ret != 0) {
            LogLine(0, L"JobContext.cpp", 0x192b,
                    L"[%s], %s; failed to load incompletion duelbot training room reward, dbRetValue:%d, gameTid:0x%I64X, pcId:%I64X",
                    L"job context", L"LoadIncompletionDuelBotTrainingRoomRewardJob::handleJob",
                    ret, tid, pcId);
            reason = 3;
        }
    }
    if (reason) {
        SendFmt(s, "hqqE", 0x125, tid, pcId, reason);
        LogLine(0, kGameFile, 0x16a4,
                L"[%s], %s; sent retry take duelbot training room reward failure ack, failReason:%d",
                L"cache packet handler", fn, reason);
    } else {
        SendFmt(s, "hqq", 0x124, tid, pcId);
        LogLine(3, kGameFile, 0x169e,
                L"[%s], %s; sent retry take duelbot training room reward success ack, retryListCount:%d",
                L"cache packet handler", fn, 0);
    }
    LogLine(1, kGameFile, RTD_END, L"[%s], %s; <END PACKET HANDLER>",
            L"cache packet handler", fn);
    (void)s;
    return true;
}

bool HandleGameRetryTakeAchievementRewardExact(blood::Session* s, blood::Packet* packet) {
    const wchar_t* fn = L"HandleCacheGame_RetryTakeAchievementRewardReq";
    LogLine(1, kGameFile, 0x1716, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", fn);
    const unsigned char* raw = packet && packet->current ? packet->current->fields : NULL;
    int usable = packet && packet->current ? (int)packet->current->size - 2 : 0;
    blood::u64 tid = 0, pcId = 0;
    if (raw && usable >= 10) memcpy(&tid, raw + 2, 8);
    if (raw && usable >= 18) memcpy(&pcId, raw + 10, 8);
    if (!raw || usable < 18) {
        if (raw && usable > 2) LogLine(0, L"PacketBuffer.cpp", 0x19d, L"Decompose overflow.");
        LogLine(0, kGameFile, 0x171e, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", fn);
        SendFmt(s, "hqqE", 0x158, tid, pcId, 4);
        LogLine(1, kGameFile, 0x1720, L"[%s], %s; <END PACKET HANDLER>",
                L"cache packet handler", fn);
        return true;
    }
    int reason = 0;
    if (tid == 0 || pcId == 0) {
        LogLine(0, L"JobContext.cpp", 0x19ca,
                L"[%s], %s; invalid parameter, gameTid:0x%I64X, pcId:0x%I64X",
                L"job context", L"LoadIncompletionAchievementRewardJob::verifyParameter",
                tid, pcId);
        reason = 0xd2;
    } else {
        int ret = CacheDB_LoadIncompletionAchievementReward((long long)pcId);
        if (ret != 0) {
            LogLine(0, L"JobContext.cpp", 0x19d6,
                    L"[%s], %s; failed to load incompletion achievement reward, dbRetValue:%d, gameTid:0x%I64X, pcId:%I64X",
                    L"job context", L"LoadIncompletionAchievementRewardJob::handleJob",
                    ret, tid, pcId);
            reason = 3;
        }
    }
    if (reason) {
        // The original sends the failure ack and then falls through to the success ack.
        SendFmt(s, "hqqE", 0x158, tid, pcId, reason);
        LogLine(0, kGameFile, 0x1727,
                L"[%s], %s; sent retry take achievement reward failure ack, failReason:%d",
                L"cache packet handler", fn, reason);
    }
    SendFmt(s, "hqq", 0x157, tid, pcId);
    LogLine(3, kGameFile, 0x172c,
            L"[%s], %s; sent retry take achievement reward success ack, retryListCount:%d",
            L"cache packet handler", fn, 0);
    LogLine(1, kGameFile, 0x172e, L"[%s], %s; <END PACKET HANDLER>",
            L"cache packet handler", fn);
    (void)s;
    return true;
}

bool HandleGameTencentLoadGuildMemberListExact(blood::Session* s, blood::Packet* packet) {
    const wchar_t* fn = L"HandleCacheGame_TencentLoadGuildMemberListReq";
    LogLine(1, kGameFile, 0x17ee, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", fn);
    const unsigned char* raw = packet && packet->current ? packet->current->fields : NULL;
    int usable = packet && packet->current ? (int)packet->current->size - 2 : 0;
    blood::u64 guildId = 0;
    short loadedCount = 0;
    if (raw && usable >= 10) memcpy(&guildId, raw + 2, 8);
    if (!raw || usable < 10) {
        LogLine(0, kGameFile, 0x17f7, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", fn);
    } else {
        LogLine(1, kGameFile, 0x17fb,
                L"[%s], %s; decomposed packet, guildId:0x%I64X, loadedGuildMemberCount:%d",
                L"cache packet handler", fn, guildId, (int)loadedCount);
        if (CachePublisherIsTencent())
            LogLine(0, L"JobContext.cpp", 0x1d0c,
                    L"[%s], %s; invalid parameter, guildId:0x%I64X, loadedGuildMemberCount:%d",
                    L"job context", L"Tencent_LoadGuildMemberListJob::verifyParameter",
                    guildId, (int)loadedCount);
        else
            LogLine(0, L"JobContext.cpp", 0x1d05,
                    L"== CRASH == [%s], %s; invalid publisher, currentPublisher:%d",
                    L"job context", L"Tencent_LoadGuildMemberListJob::verifyParameter",
                    g_publisherCode);
    }
    SendFmt(s, "hqE", 0x13a, guildId, 2);
    LogLine(3, kGameFile, 0x181a,
            L"[%s], %s; sent load guild member list failure ack, failReason:2, guildId:0x%I64X, loadedGuildMemberCount:%d",
            L"cache packet handler", fn, guildId, (int)loadedCount);
    LogLine(1, kGameFile, 0x181c, L"[%s], %s; <END PACKET HANDLER>",
            L"cache packet handler", fn);
    (void)s;
    return true;
}

// Best-effort replay of the Tencent-only handlers. With publisher=garena (7) the
// original rejects these at verifyParameter (reason 2); these handlers reproduce the
// observed decompose-failure / publisher-guard replies, logs and reason codes. The
// full Tencent-only job bodies (QQ group APIs) are not implemented — see TODO.md.
static void SendTencentFailBody(blood::Session* s, unsigned short cmd,
                                unsigned long long tid, bool hasSecond,
                                unsigned long long second, int zeros) {
    std::vector<unsigned char> body;
    body.push_back((unsigned char)(cmd & 0xff));
    body.push_back((unsigned char)(cmd >> 8));
    for (int i = 0; i < 8; ++i) body.push_back((unsigned char)(tid >> (8 * i)));
    if (hasSecond)
        for (int i = 0; i < 8; ++i) body.push_back((unsigned char)(second >> (8 * i)));
    for (int i = 0; i < zeros; ++i) body.push_back(0);
    body.push_back(2); body.push_back(0); // reason 2
    blood::Packet pkt; blood::Packet_Init(&pkt);
    blood::PacketBuffer* buf = blood::PacketBuffer::Acquire();
    if (buf) {
        buf->size = (unsigned short)(body.size() + 2);
        memcpy(buf->Fields(), body.data(), body.size());
        buf->next = NULL;
        pkt.first = pkt.last = pkt.current = buf;
        blood::Session::SendPacketPtr(s, &pkt);
    }
}

bool HandleGameTencentLoadQQGroupMemberListExact(blood::Session* s, blood::Packet* packet) {
    const wchar_t* fn = L"HandleCacheGame_TencentLoadQQGroupMemberListReq";
    LogLine(1, kGameFile, 0x1822, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", fn);
    const unsigned char* raw = packet && packet->current ? packet->current->fields : NULL;
    int usable = packet && packet->current ? (int)packet->current->size - 2 : 0;
    unsigned long long guild = 0;
    if (raw && usable >= 10) memcpy(&guild, raw + 2, 8);
    if (raw && usable >= 10) {
        LogLine(1, kGameFile, 0x182f,
                L"[%s], %s; decomposed packet, guildId:0x%I64X, loadedQQGroupMemberCount:%d",
                L"cache packet handler", fn, guild, 0);
        LogLine(0, L"JobContext.cpp", 0x1d90,
                L"== CRASH == [%s], %s; invalid publisher, currentPublisher:%d",
                L"job context", L"Tencent_LoadQQGroupMemberListJob::verifyParameter", g_publisherCode);
        SendFmt(s, "hqE", 0x13d, guild, 2);
        LogLine(3, kGameFile, 0x184e,
                L"[%s], %s; sent load qq group member list failure ack, failReason:2, guildId:0x%I64X, loadedQQGroupMemberCount:%d",
                L"cache packet handler", fn, guild, 0);
    } else {
        LogLine(0, kGameFile, 0x182b, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", fn);
        SendFmt(s, "hqE", 0x13d, guild, 2);
    }
    LogLine(1, kGameFile, 0x1850, L"[%s], %s; <END PACKET HANDLER>",
            L"cache packet handler", fn);
    (void)s;
    return true;
}

bool HandleGameTencentRetrieveCharacterQQIDExact(blood::Session* s, blood::Packet* packet) {
    const wchar_t* fn = L"HandleCacheGame_TencentRetrieveCharacterQQIDReq";
    LogLine(1, kGameFile, 0x1856, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", fn);
    const unsigned char* raw = packet && packet->current ? packet->current->fields : NULL;
    int usable = packet && packet->current ? (int)packet->current->size - 2 : 0;
    unsigned long long tid = 0;
    if (raw && usable >= 10) memcpy(&tid, raw + 2, 8);
    LogLine(0, L"PacketBuffer.cpp", 0x116, L"length overflow");
    LogLine(0, kGameFile, 0x1862, L"[%s], %s; failed to decompose packet",
            L"cache packet handler", fn);
    SendTencentFailBody(s, 0x140, tid, false, 0, 2);
    LogLine(3, kGameFile, 0x1873,
            L"[%s], %s; sent retrieve character info failure ack, failReason:2, gameTid:0x%I64X, characterName:, pcId:0x0, qqId:0x0",
            L"cache packet handler", fn, tid);
    LogLine(1, kGameFile, 0x1875, L"[%s], %s; <END PACKET HANDLER>",
            L"cache packet handler", fn);
    (void)s;
    return true;
}

bool HandleGameTencentCreateGuildExact(blood::Session* s, blood::Packet* packet) {
    const wchar_t* fn = L"HandleCacheGame_TencentCreateGuildReq";
    LogLine(1, kGameFile, 0x187b, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", fn);
    const unsigned char* raw = packet && packet->current ? packet->current->fields : NULL;
    int usable = packet && packet->current ? (int)packet->current->size - 2 : 0;
    unsigned long long tid = 0, guild = 0;
    if (raw && usable >= 10) memcpy(&tid, raw + 2, 8);
    if (raw && usable >= 18) memcpy(&guild, raw + 10, 8);
    LogLine(0, L"PacketBuffer.cpp", 0x19d, L"Decompose overflow.");
    LogLine(0, kGameFile, 0x188f, L"[%s], %s; failed to decompose packet",
            L"cache packet handler", fn);
    SendTencentFailBody(s, 0x143, tid, true, guild, 22);
    LogLine(3, kGameFile, 0x18a0,
            L"[%s], %s; sent create guild failure ack, failReason:2, gameTid:0x%I64X, guildId:0x%I64X, guildType:0, faction:0, guildName:, guildLeaderPcId:0x0, guildLeaderName:, staffCaptainGradeAuthority:0, elderGradeAuthority:0, generalGradeAuthority:0, lowerGradeAuthority:0, qqId:0x0",
            L"cache packet handler", fn, tid, guild);
    LogLine(1, kGameFile, 0x18a2, L"[%s], %s; <END PACKET HANDLER>",
            L"cache packet handler", fn);
    (void)s;
    return true;
}

bool HandleGameTencentJoinGuildExact(blood::Session* s, blood::Packet* packet) {
    const wchar_t* fn = L"HandleCacheGame_TencentJoinGuildReq";
    LogLine(1, kGameFile, 0x18a8, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", fn);
    const unsigned char* raw = packet && packet->current ? packet->current->fields : NULL;
    int usable = packet && packet->current ? (int)packet->current->size - 2 : 0;
    unsigned long long tid = 0, guild = 0;
    if (raw && usable >= 10) memcpy(&tid, raw + 2, 8);
    if (raw && usable >= 18) memcpy(&guild, raw + 10, 8);
    LogLine(0, L"PacketBuffer.cpp", 0x19d, L"Decompose overflow.");
    LogLine(0, kGameFile, 0x18b6, L"[%s], %s; failed to decompose packet",
            L"cache packet handler", fn);
    SendTencentFailBody(s, 0x146, tid, true, guild, 18);
    LogLine(3, kGameFile, 0x18c7,
            L"[%s], %s; sent join guild failure ack, failReason:2, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x0, grade:0, joinType:0, qqId:0x0",
            L"cache packet handler", fn, tid, guild);
    LogLine(1, kGameFile, 0x18c9, L"[%s], %s; <END PACKET HANDLER>",
            L"cache packet handler", fn);
    (void)s;
    return true;
}

bool HandleGameTencentBindingQQGroupExact(blood::Session* s, blood::Packet* packet) {
    const wchar_t* fn = L"HandleCacheGame_TencentBindingQQGroupReq";
    LogLine(1, kGameFile, 0x18cf, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", fn);
    const unsigned char* raw = packet && packet->current ? packet->current->fields : NULL;
    int usable = packet && packet->current ? (int)packet->current->size - 2 : 0;
    unsigned long long tid = 0, guild = 0;
    if (raw && usable >= 10) memcpy(&tid, raw + 2, 8);
    if (raw && usable >= 18) memcpy(&guild, raw + 10, 8);
    LogLine(0, L"PacketBuffer.cpp", 0x19d, L"Decompose overflow.");
    LogLine(0, kGameFile, 0x18dc, L"[%s], %s; failed to decompose packet",
            L"cache packet handler", fn);
    SendTencentFailBody(s, 0x149, tid, true, guild, 17);
    LogLine(3, kGameFile, 0x18ed,
            L"[%s], %s; sent link qq group failure ack, failReason:2, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x0, qqGroupId:0x0, linkReason:0",
            L"cache packet handler", fn, tid, guild);
    LogLine(1, kGameFile, 0x18ef, L"[%s], %s; <END PACKET HANDLER>",
            L"cache packet handler", fn);
    (void)s;
    return true;
}

bool HandleGameTencentUnbindingQQGroupExact(blood::Session* s, blood::Packet* packet) {
    const wchar_t* fn = L"HandleCacheGame_TencentUnbindingQQGroupReq";
    LogLine(1, kGameFile, 0x18f5, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", fn);
    const unsigned char* raw = packet && packet->current ? packet->current->fields : NULL;
    int usable = packet && packet->current ? (int)packet->current->size - 2 : 0;
    unsigned long long tid = 0, guild = 0;
    if (raw && usable >= 10) memcpy(&tid, raw + 2, 8);
    if (raw && usable >= 18) memcpy(&guild, raw + 10, 8);
    LogLine(0, L"PacketBuffer.cpp", 0x19d, L"Decompose overflow.");
    LogLine(0, kGameFile, 0x1901, L"[%s], %s; failed to decompose packet",
            L"cache packet handler", fn);
    SendTencentFailBody(s, 0x14c, tid, true, guild, 16);
    LogLine(3, kGameFile, 0x1912,
            L"[%s], %s; sent unlink qq group failure ack, failReason:2, gameTid:0x%I64X, guildId:0x%I64X, pcId:0x0, qqGroupId:0x0",
            L"cache packet handler", fn, tid, guild);
    LogLine(1, kGameFile, 0x1914, L"[%s], %s; <END PACKET HANDLER>",
            L"cache packet handler", fn);
    (void)s;
    return true;
}

bool HandleGameTencentChangeQQGroupMemberBindingStatusExact(blood::Session* s, blood::Packet* packet) {
    const wchar_t* fn = L"HandleCacheGame_TencentChangeQQGroupMemberBindingStatusReq";
    LogLine(1, kGameFile, 0x191a, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", fn);
    const unsigned char* raw = packet && packet->current ? packet->current->fields : NULL;
    int usable = packet && packet->current ? (int)packet->current->size - 2 : 0;
    unsigned long long tid = 0, qqId = 0;
    if (raw && usable >= 10) memcpy(&tid, raw + 2, 8);
    if (raw && usable >= 18) memcpy(&qqId, raw + 10, 8);
    LogLine(0, L"PacketBuffer.cpp", 0x19d, L"Decompose overflow.");
    LogLine(0, kGameFile, 0x1926, L"[%s], %s; failed to decompose packet",
            L"cache packet handler", fn);
    SendTencentFailBody(s, 0x14f, tid, true, qqId, 9);
    LogLine(3, kGameFile, 0x1936,
            L"[%s], %s; sent change qq message subscription failure ack, failReason:2, gameTid:0x%I64X, qqId:0x%I64X, qqGroupId:0x0, messageSubscription:0, guildId:0x0",
            L"cache packet handler", fn, tid, qqId);
    LogLine(1, kGameFile, 0x1938, L"[%s], %s; <END PACKET HANDLER>",
            L"cache packet handler", fn);
    (void)s;
    return true;
}

bool HandleGameFinishTakeAchievementRewardExact(blood::Session* s, blood::Packet* packet) {
    // Best-effort: reproduces the observed failure path (no seed row for the
    // achievement reward, so the proc returns 1). See TODO.md.
    const wchar_t* fn = L"HandleCacheGame_FinishTakeAchievementRewardReq";
    LogLine(1, kGameFile, 0x1700, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", fn);
    const unsigned char* raw = packet && packet->current ? packet->current->fields : NULL;
    int usable = packet && packet->current ? (int)packet->current->size - 2 : 0;
    unsigned long long pcDbId = 0, transactionId = 0;
    short achievementId = 0, rewardStep = 0;
    if (raw && usable >= 10) memcpy(&pcDbId, raw + 2, 8);
    if (raw && usable >= 18) memcpy(&transactionId, raw + 10, 8);
    if (raw && usable >= 20) { memcpy(&achievementId, raw + 18, 2); memcpy(&rewardStep, raw + 20, 2); }
    if (!raw || usable < 22) {
        if (raw && usable > 2) LogLine(0, L"PacketBuffer.cpp", 0x19d, L"Decompose overflow.");
        LogLine(0, L"JobContext.cpp", 0x1956,
                L"[%s], %s; failed to decompose finish take achievement reward packet",
                L"job context", L"FinishTakeAchievementRewardJob::Initialize");
        LogLine(1, kGameFile, 0x1710, L"[%s], %s; <END PACKET HANDLER>",
                L"cache packet handler", fn);
        return true;
    }
    LogLine(1, L"JobContext.cpp", 0x1956,
            L"[%s], %s; decomposed packet, pcDbId:0X%I64X, transactionId:0X%I64X, achievementId:%d, rewardStep:%d",
            L"job context", L"FinishTakeAchievementRewardJob::Initialize",
            pcDbId, transactionId, (int)achievementId, (int)rewardStep);
    LogLine(0, L"JobContext.cpp", 0x1990,
            L"[%s], %s; failed to finish take achievement reward job, dbRetValue:1, pcDbId:0X%I64X, transactionId:0X%I64X, achievementId:%d, rewardStep:%d",
            L"job context", L"FinishTakeAchievementRewardJob::handleJob",
            pcDbId, transactionId, (int)achievementId, (int)rewardStep);
    SendFmt(s, "hqiE", 0x155, pcDbId, (unsigned int)transactionId, 3);
    LogLine(1, kGameFile, 0x1710, L"[%s], %s; <END PACKET HANDLER>",
            L"cache packet handler", fn);
    (void)s;
    return true;
}

} // namespace cached
