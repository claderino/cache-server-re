// Cache session handlers. Original: GamedChannel.cpp, EconomyChannel.cpp,
// CachePacketHandler.cpp, EconomySessionHandler.cpp.
// Command tables were dumped from the live image: game table 0x197858 (cmd 1..205),
// economy/gate table 0x198f18 (cmd 1..9), economy sub-table 0x199098.
#pragma once
#include "../BloodLib/BloodLib.h"
#include "../BloodLib/Channel.h"
#include "../BloodLib/Packet.h"
#include "../BloodLib/Session.h"

namespace cached {

typedef bool (*PacketHandlerFn)(blood::Session*, blood::Packet*);

// Game hello (cmd 1) and the implemented cache-game requests.
bool HandleGameHello(blood::Session*, blood::Packet*);
bool HandleGameInitializeSeasonContentsSchedule(blood::Session*, blood::Packet*);
bool HandleGameRetrieveFactionStatistics(blood::Session*, blood::Packet*);
bool HandleGameUpdateCacheNotify(blood::Session*, blood::Packet*);
bool HandleGameDeleteCacheNotify(blood::Session*, blood::Packet*);
bool HandleGameInsertCache(blood::Session*, blood::Packet*);
bool HandleGameUnloadCacheNotify(blood::Session*, blood::Packet*);
bool HandleGameCreateCharacter(blood::Session*, blood::Packet*);
bool HandleGameDeleteCharacter(blood::Session*, blood::Packet*);
bool HandleGameRestoreCharacter(blood::Session*, blood::Packet*);
bool HandleGameLoadCharacter(blood::Session*, blood::Packet*);
bool HandleGameUnloadCharacter(blood::Session*, blood::Packet*);
bool HandleGameRetrieveCharacterInfo(blood::Session*, blood::Packet*);
bool HandleGameRetrieveBuilderRight(blood::Session*, blood::Packet*);
bool HandleGameRetrievePostCountExact(blood::Session*, blood::Packet*);
bool HandleGameCheckPostCapacityExact(blood::Session*, blood::Packet*);
bool HandleGameAddPawnMoneyExact(blood::Session*, blood::Packet*);
bool HandleGameSubtractPawnMoneyExact(blood::Session*, blood::Packet*);
bool HandleGameCancelPawnExact(blood::Session*, blood::Packet*);
bool HandleGameRestorePawnExact(blood::Session*, blood::Packet*);
bool HandleGameReadPostExact(blood::Session*, blood::Packet*);
bool HandleGameDepositGuildBankExact(blood::Session*, blood::Packet*);
bool HandleGameAssentGuildCraftExact(blood::Session*, blood::Packet*);
bool HandleGameAbandonGuildCraftExact(blood::Session*, blood::Packet*);
bool HandleGameFinishGuildCraftExact(blood::Session*, blood::Packet*);
bool HandleGameAbandonGuildUniformExact(blood::Session*, blood::Packet*);
bool HandleGameFinishGuildUniformExact(blood::Session*, blood::Packet*);
bool HandleGameMakeGuildUniformExact(blood::Session*, blood::Packet*);
bool HandleGameDelegateGuildLeaderExact(blood::Session*, blood::Packet*);
bool HandleGameUpdateGuildGradeAuthorityExact(blood::Session*, blood::Packet*);
bool HandleGameUpdateGuildMemberGradeExact(blood::Session*, blood::Packet*);
bool HandleGameDeleteGuildExact(blood::Session*, blood::Packet*);
bool HandleGameJoinGuildExact(blood::Session*, blood::Packet*);
bool HandleGameUpdateGuildNotificationExact(blood::Session*, blood::Packet*);
bool HandleGameUpdateGuildFlagBearerExact(blood::Session*, blood::Packet*);
bool HandleGameLoadGuildMemberListExact(blood::Session*, blood::Packet*);
bool HandleGameWithdrawGuildBankExact(blood::Session*, blood::Packet*);
bool HandleGameLoadGuildContentsListExact(blood::Session*, blood::Packet*);
bool HandleGameLoadSeasonGuildRankingRewardListExact(blood::Session*, blood::Packet*);
bool HandleGameTakeRankingRewardForGuildExact(blood::Session*, blood::Packet*);
bool HandleGameMakeGuildCraftExact(blood::Session*, blood::Packet*);
bool HandleGameRegisterGuildUniformExact(blood::Session*, blood::Packet*);
bool HandleGamePutOnGuildUniformExact(blood::Session*, blood::Packet*);
bool HandleGameRegisterGuildUniformWithDeletionExact(blood::Session*, blood::Packet*);
bool HandleGameDeliverPostExact(blood::Session*, blood::Packet*);
bool HandleGameDepositInGuildBankExact(blood::Session*, blood::Packet*);
bool HandleGameLoadSeasonGuildRankingLogListExact(blood::Session*, blood::Packet*);
bool HandleGameLoadGuildListExact(blood::Session*, blood::Packet*);
bool HandleGameContractGuildUniformExact(blood::Session*, blood::Packet*);
bool HandleGameDonateGuildUniformMaterialExact(blood::Session*, blood::Packet*);
bool HandleGameTryWarehouseItemAcquisitionExact(blood::Session*, blood::Packet*);
bool HandleGameIncreaseGuildUniformQuotaExact(blood::Session*, blood::Packet*);
bool HandleGameLeaveGuildExact(blood::Session*, blood::Packet*);
bool HandleGameReportPostDetachmentExact(blood::Session*, blood::Packet*);
bool HandleGameUpdateSeasonGuildCombatRecordExact(blood::Session*, blood::Packet*);
bool HandleGameUpdateGuildLevelExact(blood::Session*, blood::Packet*);
bool HandleGameContractGuildCraftExact(blood::Session*, blood::Packet*);
bool HandleGameRegisterPawnExact(blood::Session*, blood::Packet*);
bool HandleGameInsertCacheExact(blood::Session*, blood::Packet*);
bool HandleGameFinishWarehouseItemAcquisitionNotifyExact(blood::Session*, blood::Packet*);
bool HandleGameLoadUncompletedWarehouseItemAcquisitionExact(blood::Session*, blood::Packet*);
bool HandleGamePreLoadSeasonContentsCombatRecordExact(blood::Session*, blood::Packet*);
bool HandleGameLoadRaidDungeonListExact(blood::Session*, blood::Packet*);
bool HandleGameRetrievePcDataExact(blood::Session*, blood::Packet*);
bool HandleGameLoadMileageDepositRetryListExact(blood::Session*, blood::Packet*);
bool HandleGameChangeCharacterAppearanceExact(blood::Session*, blood::Packet*);
bool HandleGameChangeCharacterSexExact(blood::Session*, blood::Packet*);
bool HandleGameChangeCharacterRaceExact(blood::Session*, blood::Packet*);
bool HandleGameRetrieveClosetItemInfoForTakingExact(blood::Session*, blood::Packet*);
bool HandleGameRenameCharacterExact(blood::Session*, blood::Packet*);
bool HandleGameLoadCharacterMileageDepositRetryListExact(blood::Session*, blood::Packet*);
bool HandleGameBindRaidDungeonExact(blood::Session*, blood::Packet*);
bool HandleGamePutCostumeIntoClosetExact(blood::Session*, blood::Packet*);
bool HandleGameTakeCostumeFromClosetExact(blood::Session*, blood::Packet*);
bool HandleGameMakeMileageDepositExact(blood::Session*, blood::Packet*);
bool HandleGameFinishMileageDepositNotifyExact(blood::Session*, blood::Packet*);
bool HandleGameFailMileageDepositNotifyExact(blood::Session*, blood::Packet*);
bool HandleGameUpdateRaidDungeonExact(blood::Session*, blood::Packet*);
bool HandleGameRecoverUncompletedWeaponAppearanceExact(blood::Session*, blood::Packet*);
bool HandleGameRetryTakeRankingRewardExact(blood::Session*, blood::Packet*);
bool HandleGameLoadSeasonContentsRankingLogListExact(blood::Session*, blood::Packet*);
bool HandleGameUpdateDuelBotTrainingRoomScoreExact(blood::Session*, blood::Packet*);
bool HandleGameAbortCraftExact(blood::Session*, blood::Packet*);
bool HandleGameJoinCraftUnionExact(blood::Session*, blood::Packet*);
bool HandleGameLeaveCraftUnionExact(blood::Session*, blood::Packet*);
bool HandleGameRecoverUncompletedCraftExact(blood::Session*, blood::Packet*);
bool HandleGameRetryTakeDuelBotTrainingRoomRewardExact(blood::Session*, blood::Packet*);
bool HandleGameRetryTakeAchievementRewardExact(blood::Session*, blood::Packet*);
bool HandleGameTencentLoadGuildMemberListExact(blood::Session*, blood::Packet*);
bool HandleGameTencentLoadQQGroupMemberListExact(blood::Session*, blood::Packet*);
bool HandleGameTencentRetrieveCharacterQQIDExact(blood::Session*, blood::Packet*);
bool HandleGameTencentCreateGuildExact(blood::Session*, blood::Packet*);
bool HandleGameTencentJoinGuildExact(blood::Session*, blood::Packet*);
bool HandleGameTencentBindingQQGroupExact(blood::Session*, blood::Packet*);
bool HandleGameTencentUnbindingQQGroupExact(blood::Session*, blood::Packet*);
bool HandleGameTencentChangeQQGroupMemberBindingStatusExact(blood::Session*, blood::Packet*);
bool HandleGameFinishTakeAchievementRewardExact(blood::Session*, blood::Packet*);
bool HandleGameCreateCharacterExact(blood::Session*, blood::Packet*);
bool HandleGameDepositGuildBankByManagerExact(blood::Session*, blood::Packet*);
bool HandleGameDonateCraftNormalExact(blood::Session*, blood::Packet*);
bool HandleGameDonateCraftBrandExact(blood::Session*, blood::Packet*);
bool HandleGameTakeGuildCraftExact(blood::Session*, blood::Packet*);
bool HandleGameArchivePostExact(blood::Session*, blood::Packet*);
bool HandleGameChangePostTypeExact(blood::Session*, blood::Packet*);
bool HandleGameDetachPostAttachmentExact(blood::Session*, blood::Packet*);
bool HandleGameDeleteCharacterExact(blood::Session*, blood::Packet*);
bool HandleGameRestoreCharacterExact(blood::Session*, blood::Packet*);
bool HandleGameRetrievePostExact(blood::Session*, blood::Packet*);
bool HandleGameRetrieveFactionStatisticsExact(blood::Session*, blood::Packet*);
bool HandleGameRetrievePostBriefListExact(blood::Session*, blood::Packet*);
bool HandleGameUnloadCharacterExact(blood::Session*, blood::Packet*);
bool HandleGameLoadCharacterExact(blood::Session*, blood::Packet*);
bool HandleGameRetrieveCharacterInfoExact(blood::Session*, blood::Packet*);
bool HandleGameInitializeSeasonScheduleExact(blood::Session*, blood::Packet*);
bool HandleGameCreateGuildExact(blood::Session*, blood::Packet*);
bool HandleGameDetachPostItemForInsertExact(blood::Session*, blood::Packet*);
bool HandleGameDetachPostItemForUpdateExact(blood::Session*, blood::Packet*);
bool HandleGameCancelPawn(blood::Session*, blood::Packet*);
bool HandleGameAddPawnMoney(blood::Session*, blood::Packet*);
bool HandleGameSubtractPawnMoney(blood::Session*, blood::Packet*);
bool HandleGameRestorePawn(blood::Session*, blood::Packet*);
bool HandleGameCheckPostCapacity(blood::Session*, blood::Packet*);
bool HandleGameGeneric(blood::Session*, blood::Packet*);

// Economy/gate port handlers.
bool HandleGateHello(blood::Session*, blood::Packet*);
bool HandleGateHelloOk(blood::Session*, blood::Packet*);
bool HandleGateHelloFail(blood::Session*, blood::Packet*);
bool HandleGateFragmentRelay(blood::Session*, blood::Packet*);
bool HandleEconomyPing(blood::Session*, blood::Packet*);
bool HandleEconomyRemovePawn(blood::Session*, blood::Packet*);
bool HandleEconomyCheckPostCapacity(blood::Session*, blood::Packet*);
bool HandleEconomyDeliverPost(blood::Session*, blood::Packet*);

// Command dispatch tables (1-based indices; NULL = unknown/unhandled command).
// The original indexes its handler table by the raw u16 command with no upper bound;
// slots past the populated region are NULL and produce the "invalid command" log.
extern PacketHandlerFn g_gameHandlers[65536];
extern PacketHandlerFn g_economyHandlers[10];

class CacheGameSessionHandler : public blood::SessionHandler {
public:
    bool OnAccept(blood::Session*) override;
    bool OnConnect(blood::Session*) override;
    void OnClose(blood::Session*, bool closeAll = false) override;
    bool PacketHandler(blood::Session*, blood::Packet*) override;
};
class CacheEconomySessionHandler : public blood::SessionHandler {
public:
    bool OnAccept(blood::Session*) override;
    bool OnConnect(blood::Session*) override;
    void OnClose(blood::Session*, bool closeAll = false) override;
    bool PacketHandler(blood::Session*, blood::Packet*) override;
};

// Game channel manager (one channel per connected GameDaemon).
void CacheGameChannelMgr_Init();
void CacheGameChannelMgr_Shutdown();
bool CacheGameChannelMgr_IsBound(blood::Session*);
void CacheGameChannelMgr_Bind(blood::Session*, const wchar_t* publisher, blood::u32 ip,
                              blood::u16 port, blood::u32 gameVersion, blood::u32 economyVersion);
void CacheGameChannelMgr_Unbind(blood::Session*);

} // namespace cached
