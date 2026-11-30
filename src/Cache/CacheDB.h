// Cache - persistence layer. Original: CacheDB.cpp + the shared ODBC wrapper source\Db.cpp.
// Startup uses usp_LoadWorldCluster / usp_LoadWorldList / usp_RetrieveBuilderRight; the
// per-request handlers use the same {?=CALL dbo.usp_...(?,...)} escape via CacheDB_CallProc.
#pragma once
#include <cstdint>
#include <cstddef>
#include <vector>
#include <string>
#include <wchar.h>
#include <vector>

namespace cached {

bool CacheDB_Init(const wchar_t* connectionString);

// Composes the cmd 25 (LoadCharacter) base section directly from CreatureProperty.
// Output is the reassembled logical-stream prefix; caller fragments with command 0x1a.
bool CacheDB_ComposeCharacterBase(long long pcId, long long gameTid, long long guildId,
                                  std::vector<unsigned char>& out);
struct CharFieldMap;
bool CacheDB_ComposeChildSection(long long pcId, const CharFieldMap& map,
                                 std::vector<unsigned char>& out);
// Load a varbinary column for a pcId (first row). Used by the cmd 25 composer.
bool CacheDB_LoadBlob(long long pcId, const char* table, const char* column,
                      std::vector<unsigned char>& out);
bool CacheDB_LoadInt(long long pcId, const char* table, const char* column, long long& out);
bool CacheDB_LoadIntByGroup(long long pcId, const char* table, const char* valueCol,
                            int group, long long& out);
bool CacheDB_LoadIntPair(long long pcId, const char* table, const char* column,
                         long long& a, long long& b);
// Load up to count row values for a pcId in table order (first column as tiebreak).
int CacheDB_LoadIntMany(long long pcId, const char* table, const char* column,
                        long long* out, int count);
// Load up to count UTF-16 column values for a pcId in table order.
int CacheDB_LoadWStrings(long long pcId, const char* table, const char* column,
                         std::wstring* out, int count);
// Fetch 10 grade pairs x 7 rows in one query: out[field*7 + row].
int CacheDB_LoadDuelBotGrades(long long pcId, long long* out);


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

// Generic parameter used by the data-driven handlers generated from the decompiled
// packet formats. kind 0 = 32/64-bit integer, kind 1 = wide string (length in num).
struct DbParam { int kind; long long num; const wchar_t* text; };
int CacheDB_CallProcGeneric(const char* sql, const std::vector<DbParam>& params);

// Oracle-matched application queries used by the exact handlers.
int CacheDB_RetrieveBuilderRightInfo(int pcId, wchar_t* name, size_t nameCap, int* right);
int CacheDB_CheckPostCapacity(int postKind, int pcId, int maxCount);
int CacheDB_PawnMoney(bool add, long long pcId, unsigned char serviceType,
                      long long serviceId, unsigned char reason, long long amount);
int CacheDB_CancelPawn(long long pawnId, long long ownerPcId,
                       unsigned char serviceType, long long serviceId);
int CacheDB_RestorePawn(long long ownerPcId, unsigned char serviceType,
                        long long serviceId, unsigned char reason);
int CacheDB_DepositGuildBank(long long guildId, unsigned char transactionType,
                             unsigned int itemDataId, short itemLevel,
                             long long amount, long long amountLimit);
int CacheDB_AssentGuildCraft(long long pcId, long long craftId, const wchar_t* name,
                             short unionType, short countLimit);
bool CacheDB_GuildExists(long long guildId);
int CacheDB_CreateGuild(long long guildId, unsigned char type, unsigned char faction,
                        const wchar_t* name, long long pcId,
                        unsigned int a1, unsigned int a2, unsigned int a3, unsigned int a4);
int CacheDB_AbandonGuildCraft(long long pcId, long long craftId, long long guildId,
                              unsigned char craftScale, unsigned char contractType);
int CacheDB_FinishGuildCraft(long long craftId, long long guildId);
int CacheDB_AbandonGuildUniform(long long guildId, long long uniformId, long long pcId);
struct SeasonCombatRecord {
    unsigned char type;
    short schedule;
    int win, draw, lose, disconnect, streak, longest, defaultScore, score;
};
int CacheDB_PreLoadSeasonContentsCombatRecord(long long pcId, std::vector<SeasonCombatRecord>& out);
bool CacheDB_BindRaidDungeon(long long dataId, int progressStep, long long expiration,
                             long long* raidDungeonId, int* dbRetValue);
// fail=false: usp_UpdateMileageDepositStateToTheDepositSuccess(id, successNo)
// fail=true:  usp_UpdateMileageDepositStateToTheDepositFail(id, errorNo)
int CacheDB_UpdateMileageDepositState(bool fail, long long id, long long no);
int CacheDB_UpdateRaidDungeon(long long id, int progressStep);
int CacheDB_LoadIncompletionSeasonContentsRankingReward(long long pcId);
int CacheDB_LoadSeasonContentsRankingLog(long long pcId);
// isInsert=false: usp_UpdateDuelBotTrainingRoomScore; true: usp_InsertDuelBotTrainingRoomScore
int CacheDB_UpdateDuelBotTrainingRoomScore(bool isInsert, long long pcId, short version,
                                           short job, const unsigned char* grades);
int CacheDB_AbortCraft(long long pcId, long long craftId);
int CacheDB_JoinCraftUnion(long long pcId, unsigned char unionType, unsigned char quota);
int CacheDB_LeaveCraftUnion(long long pcId, unsigned char unionType);
int CacheDB_RollbackRegisterCraft(long long pcId);
int CacheDB_RollforwardTakeCraft(long long pcId, short maxRewardExp);
int CacheDB_LoadIncompletionDuelBotTrainingRoomReward(long long pcId);
int CacheDB_LoadIncompletionAchievementReward(long long pcId);
// Tencent-only handlers fail verifyParameter immediately under publisher=garena (7).
bool CachePublisherIsTencent();
struct DbTimestamp { short year; unsigned short month, day, hour, minute, second; unsigned int fraction; };
struct ContractGuildUniformPayment { int itemDataId; short itemLevel; int itemAmount; };
// sub_32660 CacheDB__ContractGuildUniform: 122 ODBC placeholders (1 return + 121 args).
bool CacheDB_ContractGuildUniform(long long pcId, int transactionType, long long guildId,
                                  const signed char* baseParams, const signed char* uniformParams,
                                  const unsigned int* recipeIds, const wchar_t* uniformName,
                                  int contractCountLimit,
                                  const ContractGuildUniformPayment* payments, int paymentCount,
                                  long long* uniformId, DbTimestamp* registrationTime,
                                  int* dbRetValue);
int CacheDB_FinishGuildUniform(long long uniformId, long long guildId);
int CacheDB_MakeGuildUniform(long long uniformId, long long guildId, unsigned int duration,
                             DbTimestamp* start, DbTimestamp* end);
int CacheDB_DelegateGuildLeader(long long guildId, long long oldLeader, long long newLeader);
int CacheDB_UpdateGuildGradeAuthority(long long guildId, unsigned int a1, unsigned int a2,
                                      unsigned int a3, unsigned int a4);
int CacheDB_UpdateGuildMemberGrade(long long guildId, long long pcId, unsigned char grade);
int CacheDB_DeleteGuild(long long guildId, long long pcId);
int CacheDB_JoinGuild(long long guildId, long long pcId, unsigned char grade);
int CacheDB_UpdateGuildNotificationMessage(long long guildId, const wchar_t* message);
int CacheDB_UpdateGuildFlagBearer(long long guildId, long long oldPcid, long long newPcid,
                                  unsigned int duration, DbTimestamp* limitTime);
struct GuildRankingLogRow {
    long long logId, guildId, registrationEpoch;
    unsigned char seasonType;
    short schedule;
    wchar_t guildName[128], summary[256];
    int defaultScore, primaryScore, secondaryScore;
};
int CacheDB_GetGuildBanishCount(long long guildId);
int CacheDB_UpdateGuildLevel(long long pcId, int transactionType, long long guildId,
                             unsigned char variation, int itemDataId, short itemLevel,
                             int itemAmount);
int CacheDB_LeaveGuild(long long guildId, long long pcId, unsigned char limit,
                       unsigned char resetTime, long long withdrawalReason,
                       long long* flagBearer, int* banishCount,
                       DbTimestamp* lastUpdate);
int CacheDB_LoadGuildRankingLogs(short searchCount, long long searchKey,
                                 std::vector<GuildRankingLogRow>& out);
struct CraftAssentRow { unsigned char unionType; long long pcid; wchar_t name[64]; };
struct CraftMaterialRow { int itemDataId; short itemLevel; int itemAmount; };
struct GuildCraftRow {
    long long craftId;
    unsigned char state, scale, contractType, designated;
    short recipeId, recipientPcid;
    long long registrationEpoch, startEpoch, endEpoch;
    int productDataId, productLevel, productAmount, productRemaining;
    std::vector<CraftAssentRow> assents;
    std::vector<CraftMaterialRow> materials;
};
int CacheDB_LoadGuildCraftContents(long long guildId, std::vector<GuildCraftRow>& out);
struct GuildListBankItem { int itemDataId; short itemLevel; long long itemAmount; };
struct GuildListRow {
    long long guildId, leaderPcid, flagBearerPcid, uniformId, emblemId;
    unsigned char guildType, faction, level, emblemType, banishCount;
    wchar_t name[64], notification[256];
    int staff, elder, general, lower, increasedQuota;
    long long flagBearerChangeEpoch, banishLastEpoch, uniformUpdateEpoch;
    std::vector<GuildListBankItem> bank;
};
int CacheDB_LoadGuildList(int searchCount, long long searchKey,
                          std::vector<GuildListRow>& out);
struct RankingRewardRow { long long guildId; int rewardDataId; };
int CacheDB_LoadGuildRankingRewards(short type, short schedule, short ranking,
                                    long long startGuild, std::vector<RankingRewardRow>& out);
struct RewardItem {
    int itemDataId;
    short itemLevel;
    int itemAmount;
    long long itemAmountLimit;
};
int CacheDB_TakeRankingRewardForGuild(long long guildId, short type, short schedule,
                                      short ranking, int rewardDataId,
                                      const RewardItem* items, int itemCount,
                                      long long* rewardId);
struct GuildMemberRow {
    long long pcId;
    unsigned char grade;
    int worldId, race, job, level;
    int faction2, masteryLevel;
    wchar_t name[64];
};
int CacheDB_LoadGuildMembers(long long guildId, std::vector<GuildMemberRow>& out);
int CacheDB_RegisterGuildUniform(long long guildId, long long uniformId, short quota);
int CacheDB_PutOnGuildUniform(long long guildId, long long uniformId, unsigned int duration,
                              DbTimestamp* limitTime);
int CacheDB_RegisterGuildUniformWithDeletion(long long guildId, long long delId, long long regId,
                                              unsigned int duration, DbTimestamp* limitTime);
int CacheDB_MakeGuildCraft(long long craftId, long long guildId, unsigned int duration,
                           int itemDataId, short itemLevel, int itemAmount,
                           DbTimestamp* start, DbTimestamp* end);
int CacheDB_WithdrawGuildBank(long long guildId, int itemDataId, short itemLevel, long long amount);
bool CacheDB_GuildHasContents(long long guildId);
int CacheDB_DeleteCharacterSimple(long long pcId);
int CacheDB_RestoreCharacterSimple(long long pcId);
int CacheDB_RetrieveFactionStatistics(std::vector<std::pair<int, long long>>& out);
bool CacheDB_CharacterExists(long long pcId);
int CacheDB_RetrieveCharacterInfo(const wchar_t* name, long long* pcId, int* worldId);

extern int g_worldClusterId;
extern int g_worldCount;

} // namespace cached
