// Generated data-driven handlers. Wire formats, log file/line and stored-procedure
#include "CacheGeneratedHandlers.h"
#include "CacheDaemon.h"
#include "CacheDB.h"
#include "CacheProcTable.h"
#include "CacheSessionHandler.h"
#include <vector>
#include <string>

namespace cached {
namespace {
bool DecomposeGeneric(blood::Packet* p, const char* fmt, std::vector<DbParam>& out) {
    if (!p || !p->current) return false;
    const unsigned char* raw = reinterpret_cast<const unsigned char*>(p->current->fields);
    size_t len = p->current->size > 2 ? p->current->size - 2 : 0;
    size_t off = 0;
    for (const char* f = fmt; *f; ++f) {
        DbParam v = {0,0,NULL};
        auto need = [&](size_t n){ return off + n <= len; };
        switch (*f) {
        case 'c': case 'Q': if (!need(1)) return false; v.kind=0; v.num=raw[off]; off+=1; break;
        case 'h': case 'E': case 'U': case 'C': case 'u':
            if (!need(2)) return false; v.kind=0; v.num=*(const unsigned short*)(raw+off); off+=2; break;
        case 'i': case 'd': case 'f':
            if (!need(4)) return false; v.kind=0; v.num=*(const unsigned int*)(raw+off); off+=4; break;
        case 'q': case 'o':
            if (!need(8)) return false; v.kind=0; v.num=*(const unsigned long long*)(raw+off); off+=8; break;
        case 's': {
            if (!need(2)) return false; int n=*(const short*)(raw+off); off+=2;
            if (n<0 || !need((size_t)n*2)) return false;
            v.kind=1; v.text=(const wchar_t*)(raw+off); v.num=n; off+=(size_t)n*2; break; }
        default: break;
        }
        out.push_back(v);
    }
    return true;
}
void SendFmt(blood::Session* s, const char* fmt, ...) {
    va_list ap; va_start(ap, fmt);
    blood::Session_SendPacket(s, fmt, &ap); va_end(ap);
}
} // anonymous namespace

void InstallGeneratedHandlers() {
    extern PacketHandlerFn g_gameHandlers[206];
    extern PacketHandlerFn g_economyHandlers[10];

    if (!g_gameHandlers[1]) g_gameHandlers[1] = &HandleGenerated_game_1;
    if (!g_gameHandlers[4]) g_gameHandlers[4] = &HandleGenerated_game_4;
    if (!g_gameHandlers[7]) g_gameHandlers[7] = &HandleGenerated_game_7;
    if (!g_gameHandlers[10]) g_gameHandlers[10] = &HandleGenerated_game_10;
    if (!g_gameHandlers[11]) g_gameHandlers[11] = &HandleGenerated_game_11;
    if (!g_gameHandlers[12]) g_gameHandlers[12] = &HandleGenerated_game_12;
    if (!g_gameHandlers[15]) g_gameHandlers[15] = &HandleGenerated_game_15;
    if (!g_gameHandlers[16]) g_gameHandlers[16] = &HandleGenerated_game_16;
    if (!g_gameHandlers[19]) g_gameHandlers[19] = &HandleGenerated_game_19;
    if (!g_gameHandlers[22]) g_gameHandlers[22] = &HandleGenerated_game_22;
    if (!g_gameHandlers[25]) g_gameHandlers[25] = &HandleGenerated_game_25;
    if (!g_gameHandlers[28]) g_gameHandlers[28] = &HandleGenerated_game_28;
    if (!g_gameHandlers[31]) g_gameHandlers[31] = &HandleGenerated_game_31;
    if (!g_gameHandlers[34]) g_gameHandlers[34] = &HandleGenerated_game_34;
    if (!g_gameHandlers[37]) g_gameHandlers[37] = &HandleGenerated_game_37;
    if (!g_gameHandlers[40]) g_gameHandlers[40] = &HandleGenerated_game_40;
    if (!g_gameHandlers[43]) g_gameHandlers[43] = &HandleGenerated_game_43;
    if (!g_gameHandlers[46]) g_gameHandlers[46] = &HandleGenerated_game_46;
    if (!g_gameHandlers[49]) g_gameHandlers[49] = &HandleGenerated_game_49;
    if (!g_gameHandlers[52]) g_gameHandlers[52] = &HandleGenerated_game_52;
    if (!g_gameHandlers[55]) g_gameHandlers[55] = &HandleGenerated_game_55;
    if (!g_gameHandlers[59]) g_gameHandlers[59] = &HandleGenerated_game_59;
    if (!g_gameHandlers[62]) g_gameHandlers[62] = &HandleGenerated_game_62;
    if (!g_gameHandlers[65]) g_gameHandlers[65] = &HandleGenerated_game_65;
    if (!g_gameHandlers[68]) g_gameHandlers[68] = &HandleGenerated_game_68;
    if (!g_gameHandlers[71]) g_gameHandlers[71] = &HandleGenerated_game_71;
    if (!g_gameHandlers[74]) g_gameHandlers[74] = &HandleGenerated_game_74;
    if (!g_gameHandlers[77]) g_gameHandlers[77] = &HandleGenerated_game_77;
    if (!g_gameHandlers[80]) g_gameHandlers[80] = &HandleGenerated_game_80;
    if (!g_gameHandlers[83]) g_gameHandlers[83] = &HandleGenerated_game_83;
    if (!g_gameHandlers[86]) g_gameHandlers[86] = &HandleGenerated_game_86;
    if (!g_gameHandlers[89]) g_gameHandlers[89] = &HandleGenerated_game_89;
    if (!g_gameHandlers[92]) g_gameHandlers[92] = &HandleGenerated_game_92;
    if (!g_gameHandlers[95]) g_gameHandlers[95] = &HandleGenerated_game_95;
    if (!g_gameHandlers[98]) g_gameHandlers[98] = &HandleGenerated_game_98;
    if (!g_gameHandlers[101]) g_gameHandlers[101] = &HandleGenerated_game_101;
    if (!g_gameHandlers[104]) g_gameHandlers[104] = &HandleGenerated_game_104;
    if (!g_gameHandlers[107]) g_gameHandlers[107] = &HandleGenerated_game_107;
    if (!g_gameHandlers[110]) g_gameHandlers[110] = &HandleGenerated_game_110;
    if (!g_gameHandlers[113]) g_gameHandlers[113] = &HandleGenerated_game_113;
    if (!g_gameHandlers[116]) g_gameHandlers[116] = &HandleGenerated_game_116;
    if (!g_gameHandlers[119]) g_gameHandlers[119] = &HandleGenerated_game_119;
    if (!g_gameHandlers[122]) g_gameHandlers[122] = &HandleGenerated_game_122;
    if (!g_gameHandlers[125]) g_gameHandlers[125] = &HandleGenerated_game_125;
    if (!g_gameHandlers[128]) g_gameHandlers[128] = &HandleGenerated_game_128;
    if (!g_gameHandlers[131]) g_gameHandlers[131] = &HandleGenerated_game_131;
    if (!g_gameHandlers[134]) g_gameHandlers[134] = &HandleGenerated_game_134;
    if (!g_gameHandlers[137]) g_gameHandlers[137] = &HandleGenerated_game_137;
    if (!g_gameHandlers[140]) g_gameHandlers[140] = &HandleGenerated_game_140;
    if (!g_gameHandlers[143]) g_gameHandlers[143] = &HandleGenerated_game_143;
    if (!g_gameHandlers[146]) g_gameHandlers[146] = &HandleGenerated_game_146;
    if (!g_gameHandlers[149]) g_gameHandlers[149] = &HandleGenerated_game_149;
    if (!g_gameHandlers[152]) g_gameHandlers[152] = &HandleGenerated_game_152;
    if (!g_gameHandlers[155]) g_gameHandlers[155] = &HandleGenerated_game_155;
    if (!g_gameHandlers[158]) g_gameHandlers[158] = &HandleGenerated_game_158;
    if (!g_gameHandlers[161]) g_gameHandlers[161] = &HandleGenerated_game_161;
    if (!g_gameHandlers[164]) g_gameHandlers[164] = &HandleGenerated_game_164;
    if (!g_gameHandlers[167]) g_gameHandlers[167] = &HandleGenerated_game_167;
    if (!g_gameHandlers[170]) g_gameHandlers[170] = &HandleGenerated_game_170;
    if (!g_gameHandlers[173]) g_gameHandlers[173] = &HandleGenerated_game_173;
    if (!g_gameHandlers[176]) g_gameHandlers[176] = &HandleGenerated_game_176;
    if (!g_gameHandlers[179]) g_gameHandlers[179] = &HandleGenerated_game_179;
    if (!g_gameHandlers[182]) g_gameHandlers[182] = &HandleGenerated_game_182;
    if (!g_gameHandlers[185]) g_gameHandlers[185] = &HandleGenerated_game_185;
    if (!g_gameHandlers[188]) g_gameHandlers[188] = &HandleGenerated_game_188;
    if (!g_gameHandlers[191]) g_gameHandlers[191] = &HandleGenerated_game_191;
    if (!g_gameHandlers[194]) g_gameHandlers[194] = &HandleGenerated_game_194;
    if (!g_gameHandlers[197]) g_gameHandlers[197] = &HandleGenerated_game_197;
    if (!g_gameHandlers[200]) g_gameHandlers[200] = &HandleGenerated_game_200;
}

bool HandleGenerated_game_1(blood::Session* s, blood::Packet* p) {
    LogLine(1, L"CachePacketHandler.cpp", 0x33, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_HelloReq");
    std::vector<DbParam> values;
    if (!DecomposeGeneric(p, "h", values)) {
        LogLine(0, L"CachePacketHandler.cpp", 0x33, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", L"HandleCacheGame_HelloReq");
        blood::u16 cmd = blood::Packet_GetCommand(p);
        SendFmt(s, "hh", 3, 2);
        return true;
    }
    const char* sql = FindProcSql("");
    int ret = sql ? CacheDB_CallProcGeneric(sql, values) : 0;
    unsigned long long tid = values.size() > 2 ? values[2].num : 0;
    SendFmt(s, "hqh", (blood::u16)(blood::Packet_GetCommand(p) + 1), tid, (blood::u16)ret);
    LogLine(3, L"CachePacketHandler.cpp", 0x83, L"[%s], %s; <END PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_HelloReq");
    return ret == 0;
}

bool HandleGenerated_game_4(blood::Session* s, blood::Packet* p) {
    LogLine(1, L"CachePacketHandler.cpp", 0x90, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_InitializeSeasonContentsScheduleReq");
    std::vector<DbParam> values;
    if (!DecomposeGeneric(p, "h", values)) {
        LogLine(0, L"CachePacketHandler.cpp", 0x90, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", L"HandleCacheGame_InitializeSeasonContentsScheduleReq");
        blood::u16 cmd = blood::Packet_GetCommand(p);
        SendFmt(s, "hh", 3, 2);
        return true;
    }
    const char* sql = FindProcSql("usp_RetrieveBuilderRight");
    int ret = sql ? CacheDB_CallProcGeneric(sql, values) : 0;
    unsigned long long tid = values.size() > 2 ? values[2].num : 0;
    SendFmt(s, "hqh", (blood::u16)(blood::Packet_GetCommand(p) + 1), tid, (blood::u16)ret);
    LogLine(3, L"CachePacketHandler.cpp", 0x9e, L"[%s], %s; <END PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_InitializeSeasonContentsScheduleReq");
    return ret == 0;
}

bool HandleGenerated_game_7(blood::Session* s, blood::Packet* p) {
    LogLine(1, L"CachePacketHandler.cpp", 0x33, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_RetrieveFactionStatisticsReq");
    std::vector<DbParam> values;
    if (!DecomposeGeneric(p, "h", values)) {
        LogLine(0, L"CachePacketHandler.cpp", 0x33, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", L"HandleCacheGame_RetrieveFactionStatisticsReq");
        blood::u16 cmd = blood::Packet_GetCommand(p);
        SendFmt(s, "hh", 3, 2);
        return true;
    }
    const char* sql = FindProcSql("usp_RetrieveBuilderRight");
    int ret = sql ? CacheDB_CallProcGeneric(sql, values) : 0;
    unsigned long long tid = values.size() > 2 ? values[2].num : 0;
    SendFmt(s, "hqh", (blood::u16)(blood::Packet_GetCommand(p) + 1), tid, (blood::u16)ret);
    LogLine(3, L"CachePacketHandler.cpp", 0x33, L"[%s], %s; <END PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_RetrieveFactionStatisticsReq");
    return ret == 0;
}

bool HandleGenerated_game_10(blood::Session* s, blood::Packet* p) {
    LogLine(1, L"CachePacketHandler.cpp", 0x33, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_UpdateCacheNotify");
    std::vector<DbParam> values;
    if (!DecomposeGeneric(p, "h", values)) {
        LogLine(0, L"CachePacketHandler.cpp", 0x33, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", L"HandleCacheGame_UpdateCacheNotify");
        blood::u16 cmd = blood::Packet_GetCommand(p);
        SendFmt(s, "hh", 3, 2);
        return true;
    }
    const char* sql = FindProcSql("");
    int ret = sql ? CacheDB_CallProcGeneric(sql, values) : 0;
    unsigned long long tid = values.size() > 2 ? values[2].num : 0;
    SendFmt(s, "hqh", (blood::u16)(blood::Packet_GetCommand(p) + 1), tid, (blood::u16)ret);
    LogLine(3, L"CachePacketHandler.cpp", 0x33, L"[%s], %s; <END PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_UpdateCacheNotify");
    return ret == 0;
}

bool HandleGenerated_game_11(blood::Session* s, blood::Packet* p) {
    LogLine(1, L"CachePacketHandler.cpp", 0x33, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_DeleteCacheNotify");
    std::vector<DbParam> values;
    if (!DecomposeGeneric(p, "h", values)) {
        LogLine(0, L"CachePacketHandler.cpp", 0x33, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", L"HandleCacheGame_DeleteCacheNotify");
        blood::u16 cmd = blood::Packet_GetCommand(p);
        SendFmt(s, "hh", 3, 2);
        return true;
    }
    const char* sql = FindProcSql("");
    int ret = sql ? CacheDB_CallProcGeneric(sql, values) : 0;
    unsigned long long tid = values.size() > 2 ? values[2].num : 0;
    SendFmt(s, "hqh", (blood::u16)(blood::Packet_GetCommand(p) + 1), tid, (blood::u16)ret);
    LogLine(3, L"CachePacketHandler.cpp", 0x33, L"[%s], %s; <END PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_DeleteCacheNotify");
    return ret == 0;
}

bool HandleGenerated_game_12(blood::Session* s, blood::Packet* p) {
    LogLine(1, L"CachePacketHandler.cpp", 0x33, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_InsertCacheReq");
    std::vector<DbParam> values;
    if (!DecomposeGeneric(p, "h", values)) {
        LogLine(0, L"CachePacketHandler.cpp", 0x33, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", L"HandleCacheGame_InsertCacheReq");
        blood::u16 cmd = blood::Packet_GetCommand(p);
        SendFmt(s, "hh", 3, 2);
        return true;
    }
    const char* sql = FindProcSql("");
    int ret = sql ? CacheDB_CallProcGeneric(sql, values) : 0;
    unsigned long long tid = values.size() > 2 ? values[2].num : 0;
    SendFmt(s, "hqh", (blood::u16)(blood::Packet_GetCommand(p) + 1), tid, (blood::u16)ret);
    LogLine(3, L"CachePacketHandler.cpp", 0x33, L"[%s], %s; <END PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_InsertCacheReq");
    return ret == 0;
}

bool HandleGenerated_game_15(blood::Session* s, blood::Packet* p) {
    LogLine(1, L"CachePacketHandler.cpp", 0x33, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_UnloadCacheNotify");
    std::vector<DbParam> values;
    if (!DecomposeGeneric(p, "h", values)) {
        LogLine(0, L"CachePacketHandler.cpp", 0x33, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", L"HandleCacheGame_UnloadCacheNotify");
        blood::u16 cmd = blood::Packet_GetCommand(p);
        SendFmt(s, "hh", 3, 2);
        return true;
    }
    const char* sql = FindProcSql("");
    int ret = sql ? CacheDB_CallProcGeneric(sql, values) : 0;
    unsigned long long tid = values.size() > 2 ? values[2].num : 0;
    SendFmt(s, "hqh", (blood::u16)(blood::Packet_GetCommand(p) + 1), tid, (blood::u16)ret);
    LogLine(3, L"CachePacketHandler.cpp", 0x33, L"[%s], %s; <END PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_UnloadCacheNotify");
    return ret == 0;
}

bool HandleGenerated_game_16(blood::Session* s, blood::Packet* p) {
    LogLine(1, L"CachePacketHandler.cpp", 0x1a8, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_CreateCharacterReq");
    std::vector<DbParam> values;
    if (!DecomposeGeneric(p, "h", values)) {
        LogLine(0, L"CachePacketHandler.cpp", 0x1a8, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", L"HandleCacheGame_CreateCharacterReq");
        blood::u16 cmd = blood::Packet_GetCommand(p);
        SendFmt(s, "hh", 3, 2);
        return true;
    }
    const char* sql = FindProcSql("usp_CreateCharacter");
    int ret = sql ? CacheDB_CallProcGeneric(sql, values) : 0;
    unsigned long long tid = values.size() > 2 ? values[2].num : 0;
    SendFmt(s, "hqh", (blood::u16)(blood::Packet_GetCommand(p) + 1), tid, (blood::u16)ret);
    LogLine(3, L"CachePacketHandler.cpp", 0x33, L"[%s], %s; <END PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_CreateCharacterReq");
    return ret == 0;
}

bool HandleGenerated_game_19(blood::Session* s, blood::Packet* p) {
    LogLine(1, L"CachePacketHandler.cpp", 0x213, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_DeleteCharacterReq");
    std::vector<DbParam> values;
    if (!DecomposeGeneric(p, "h", values)) {
        LogLine(0, L"CachePacketHandler.cpp", 0x213, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", L"HandleCacheGame_DeleteCharacterReq");
        blood::u16 cmd = blood::Packet_GetCommand(p);
        SendFmt(s, "hh", 3, 2);
        return true;
    }
    const char* sql = FindProcSql("usp_DeleteCharacter");
    int ret = sql ? CacheDB_CallProcGeneric(sql, values) : 0;
    unsigned long long tid = values.size() > 2 ? values[2].num : 0;
    SendFmt(s, "hqh", (blood::u16)(blood::Packet_GetCommand(p) + 1), tid, (blood::u16)ret);
    LogLine(3, L"CachePacketHandler.cpp", 0x22a, L"[%s], %s; <END PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_DeleteCharacterReq");
    return ret == 0;
}

bool HandleGenerated_game_22(blood::Session* s, blood::Packet* p) {
    LogLine(1, L"CachePacketHandler.cpp", 0x237, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_RestoreCharacterReq");
    std::vector<DbParam> values;
    if (!DecomposeGeneric(p, "h", values)) {
        LogLine(0, L"CachePacketHandler.cpp", 0x237, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", L"HandleCacheGame_RestoreCharacterReq");
        blood::u16 cmd = blood::Packet_GetCommand(p);
        SendFmt(s, "hh", 3, 2);
        return true;
    }
    const char* sql = FindProcSql("usp_RestoreCharacter");
    int ret = sql ? CacheDB_CallProcGeneric(sql, values) : 0;
    unsigned long long tid = values.size() > 2 ? values[2].num : 0;
    SendFmt(s, "hqh", (blood::u16)(blood::Packet_GetCommand(p) + 1), tid, (blood::u16)ret);
    LogLine(3, L"CachePacketHandler.cpp", 0x24d, L"[%s], %s; <END PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_RestoreCharacterReq");
    return ret == 0;
}

bool HandleGenerated_game_25(blood::Session* s, blood::Packet* p) {
    LogLine(1, L"CachePacketHandler.cpp", 0x373, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_LoadCharacterReq");
    std::vector<DbParam> values;
    if (!DecomposeGeneric(p, "h", values)) {
        LogLine(0, L"CachePacketHandler.cpp", 0x373, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", L"HandleCacheGame_LoadCharacterReq");
        blood::u16 cmd = blood::Packet_GetCommand(p);
        SendFmt(s, "hh", 3, 2);
        return true;
    }
    const char* sql = FindProcSql("usp_LoadCompletedTakeAchievementReward");
    int ret = sql ? CacheDB_CallProcGeneric(sql, values) : 0;
    unsigned long long tid = values.size() > 2 ? values[2].num : 0;
    SendFmt(s, "hqh", (blood::u16)(blood::Packet_GetCommand(p) + 1), tid, (blood::u16)ret);
    LogLine(3, L"CachePacketHandler.cpp", 0x33, L"[%s], %s; <END PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_LoadCharacterReq");
    return ret == 0;
}

bool HandleGenerated_game_28(blood::Session* s, blood::Packet* p) {
    LogLine(1, L"CachePacketHandler.cpp", 0x437, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_UnloadCharacterReq");
    std::vector<DbParam> values;
    if (!DecomposeGeneric(p, "h", values)) {
        LogLine(0, L"CachePacketHandler.cpp", 0x437, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", L"HandleCacheGame_UnloadCharacterReq");
        blood::u16 cmd = blood::Packet_GetCommand(p);
        SendFmt(s, "hh", 3, 2);
        return true;
    }
    const char* sql = FindProcSql("");
    int ret = sql ? CacheDB_CallProcGeneric(sql, values) : 0;
    unsigned long long tid = values.size() > 2 ? values[2].num : 0;
    SendFmt(s, "hqh", (blood::u16)(blood::Packet_GetCommand(p) + 1), tid, (blood::u16)ret);
    LogLine(3, L"CachePacketHandler.cpp", 0x44d, L"[%s], %s; <END PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_UnloadCharacterReq");
    return ret == 0;
}

bool HandleGenerated_game_31(blood::Session* s, blood::Packet* p) {
    LogLine(1, L"CachePacketHandler.cpp", 0x45a, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_RetrieveCharacterInfoReq");
    std::vector<DbParam> values;
    if (!DecomposeGeneric(p, "h", values)) {
        LogLine(0, L"CachePacketHandler.cpp", 0x45a, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", L"HandleCacheGame_RetrieveCharacterInfoReq");
        blood::u16 cmd = blood::Packet_GetCommand(p);
        SendFmt(s, "hh", 3, 2);
        return true;
    }
    const char* sql = FindProcSql("usp_RetrieveCharacterInfo");
    int ret = sql ? CacheDB_CallProcGeneric(sql, values) : 0;
    unsigned long long tid = values.size() > 2 ? values[2].num : 0;
    SendFmt(s, "hqh", (blood::u16)(blood::Packet_GetCommand(p) + 1), tid, (blood::u16)ret);
    LogLine(3, L"CachePacketHandler.cpp", 0x474, L"[%s], %s; <END PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_RetrieveCharacterInfoReq");
    return ret == 0;
}

bool HandleGenerated_game_34(blood::Session* s, blood::Packet* p) {
    LogLine(1, L"CachePacketHandler.cpp", 0x47a, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_RetrieveBuilderRightReq");
    std::vector<DbParam> values;
    if (!DecomposeGeneric(p, "h", values)) {
        LogLine(0, L"CachePacketHandler.cpp", 0x47a, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", L"HandleCacheGame_RetrieveBuilderRightReq");
        blood::u16 cmd = blood::Packet_GetCommand(p);
        SendFmt(s, "hh", 3, 2);
        return true;
    }
    const char* sql = FindProcSql("usp_RetrieveBuilderRight");
    int ret = sql ? CacheDB_CallProcGeneric(sql, values) : 0;
    unsigned long long tid = values.size() > 2 ? values[2].num : 0;
    SendFmt(s, "hqh", (blood::u16)(blood::Packet_GetCommand(p) + 1), tid, (blood::u16)ret);
    LogLine(3, L"CachePacketHandler.cpp", 0x490, L"[%s], %s; <END PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_RetrieveBuilderRightReq");
    return ret == 0;
}

bool HandleGenerated_game_37(blood::Session* s, blood::Packet* p) {
    LogLine(1, L"CachePacketHandler.cpp", 0x33, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_RegisterPawnReq");
    std::vector<DbParam> values;
    if (!DecomposeGeneric(p, "h", values)) {
        LogLine(0, L"CachePacketHandler.cpp", 0x33, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", L"HandleCacheGame_RegisterPawnReq");
        blood::u16 cmd = blood::Packet_GetCommand(p);
        SendFmt(s, "hh", 3, 2);
        return true;
    }
    const char* sql = FindProcSql("usp_RegisterPawn");
    int ret = sql ? CacheDB_CallProcGeneric(sql, values) : 0;
    unsigned long long tid = values.size() > 2 ? values[2].num : 0;
    SendFmt(s, "hqh", (blood::u16)(blood::Packet_GetCommand(p) + 1), tid, (blood::u16)ret);
    LogLine(3, L"CachePacketHandler.cpp", 0x33, L"[%s], %s; <END PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_RegisterPawnReq");
    return ret == 0;
}

bool HandleGenerated_game_40(blood::Session* s, blood::Packet* p) {
    LogLine(1, L"CachePacketHandler.cpp", 0x514, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_CancelPawnReq");
    std::vector<DbParam> values;
    if (!DecomposeGeneric(p, "h", values)) {
        LogLine(0, L"CachePacketHandler.cpp", 0x514, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", L"HandleCacheGame_CancelPawnReq");
        blood::u16 cmd = blood::Packet_GetCommand(p);
        SendFmt(s, "hh", 3, 2);
        return true;
    }
    const char* sql = FindProcSql("usp_CancelPawn");
    int ret = sql ? CacheDB_CallProcGeneric(sql, values) : 0;
    unsigned long long tid = values.size() > 2 ? values[2].num : 0;
    SendFmt(s, "hqh", (blood::u16)(blood::Packet_GetCommand(p) + 1), tid, (blood::u16)ret);
    LogLine(3, L"CachePacketHandler.cpp", 0x33, L"[%s], %s; <END PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_CancelPawnReq");
    return ret == 0;
}

bool HandleGenerated_game_43(blood::Session* s, blood::Packet* p) {
    LogLine(1, L"CachePacketHandler.cpp", 0x54e, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_AddPawnMoneyReq");
    std::vector<DbParam> values;
    if (!DecomposeGeneric(p, "h", values)) {
        LogLine(0, L"CachePacketHandler.cpp", 0x54e, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", L"HandleCacheGame_AddPawnMoneyReq");
        blood::u16 cmd = blood::Packet_GetCommand(p);
        SendFmt(s, "hh", 3, 2);
        return true;
    }
    const char* sql = FindProcSql("usp_AddPawnMoney");
    int ret = sql ? CacheDB_CallProcGeneric(sql, values) : 0;
    unsigned long long tid = values.size() > 2 ? values[2].num : 0;
    SendFmt(s, "hqh", (blood::u16)(blood::Packet_GetCommand(p) + 1), tid, (blood::u16)ret);
    LogLine(3, L"CachePacketHandler.cpp", 0x33, L"[%s], %s; <END PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_AddPawnMoneyReq");
    return ret == 0;
}

bool HandleGenerated_game_46(blood::Session* s, blood::Packet* p) {
    LogLine(1, L"CachePacketHandler.cpp", 0x586, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_SubtractPawnMoneyReq");
    std::vector<DbParam> values;
    if (!DecomposeGeneric(p, "h", values)) {
        LogLine(0, L"CachePacketHandler.cpp", 0x586, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", L"HandleCacheGame_SubtractPawnMoneyReq");
        blood::u16 cmd = blood::Packet_GetCommand(p);
        SendFmt(s, "hh", 3, 2);
        return true;
    }
    const char* sql = FindProcSql("usp_SubtractPawnMoney");
    int ret = sql ? CacheDB_CallProcGeneric(sql, values) : 0;
    unsigned long long tid = values.size() > 2 ? values[2].num : 0;
    SendFmt(s, "hqh", (blood::u16)(blood::Packet_GetCommand(p) + 1), tid, (blood::u16)ret);
    LogLine(3, L"CachePacketHandler.cpp", 0x33, L"[%s], %s; <END PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_SubtractPawnMoneyReq");
    return ret == 0;
}

bool HandleGenerated_game_49(blood::Session* s, blood::Packet* p) {
    LogLine(1, L"CachePacketHandler.cpp", 0x5be, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_RestorePawnReq");
    std::vector<DbParam> values;
    if (!DecomposeGeneric(p, "h", values)) {
        LogLine(0, L"CachePacketHandler.cpp", 0x5be, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", L"HandleCacheGame_RestorePawnReq");
        blood::u16 cmd = blood::Packet_GetCommand(p);
        SendFmt(s, "hh", 3, 2);
        return true;
    }
    const char* sql = FindProcSql("usp_RestorePawn");
    int ret = sql ? CacheDB_CallProcGeneric(sql, values) : 0;
    unsigned long long tid = values.size() > 2 ? values[2].num : 0;
    SendFmt(s, "hqh", (blood::u16)(blood::Packet_GetCommand(p) + 1), tid, (blood::u16)ret);
    LogLine(3, L"CachePacketHandler.cpp", 0x33, L"[%s], %s; <END PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_RestorePawnReq");
    return ret == 0;
}

bool HandleGenerated_game_52(blood::Session* s, blood::Packet* p) {
    LogLine(1, L"CachePacketHandler.cpp", 0x60b, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_CheckPostCapacityReq");
    std::vector<DbParam> values;
    if (!DecomposeGeneric(p, "h", values)) {
        LogLine(0, L"CachePacketHandler.cpp", 0x60b, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", L"HandleCacheGame_CheckPostCapacityReq");
        blood::u16 cmd = blood::Packet_GetCommand(p);
        SendFmt(s, "hh", 3, 2);
        return true;
    }
    const char* sql = FindProcSql("usp_CheckPostCapacity");
    int ret = sql ? CacheDB_CallProcGeneric(sql, values) : 0;
    unsigned long long tid = values.size() > 2 ? values[2].num : 0;
    SendFmt(s, "hqh", (blood::u16)(blood::Packet_GetCommand(p) + 1), tid, (blood::u16)ret);
    LogLine(3, L"CachePacketHandler.cpp", 0x33, L"[%s], %s; <END PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_CheckPostCapacityReq");
    return ret == 0;
}

bool HandleGenerated_game_55(blood::Session* s, blood::Packet* p) {
    LogLine(1, L"CachePacketHandler.cpp", 0x645, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_DeliverPostReq");
    std::vector<DbParam> values;
    if (!DecomposeGeneric(p, "h", values)) {
        LogLine(0, L"CachePacketHandler.cpp", 0x645, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", L"HandleCacheGame_DeliverPostReq");
        blood::u16 cmd = blood::Packet_GetCommand(p);
        SendFmt(s, "hh", 3, 2);
        return true;
    }
    const char* sql = FindProcSql("usp_RegisterPost");
    int ret = sql ? CacheDB_CallProcGeneric(sql, values) : 0;
    unsigned long long tid = values.size() > 2 ? values[2].num : 0;
    SendFmt(s, "hqh", (blood::u16)(blood::Packet_GetCommand(p) + 1), tid, (blood::u16)ret);
    LogLine(3, L"CachePacketHandler.cpp", 0x33, L"[%s], %s; <END PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_DeliverPostReq");
    return ret == 0;
}

bool HandleGenerated_game_59(blood::Session* s, blood::Packet* p) {
    LogLine(1, L"CachePacketHandler.cpp", 0x33, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_RetrievePostCountReq");
    std::vector<DbParam> values;
    if (!DecomposeGeneric(p, "h", values)) {
        LogLine(0, L"CachePacketHandler.cpp", 0x33, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", L"HandleCacheGame_RetrievePostCountReq");
        blood::u16 cmd = blood::Packet_GetCommand(p);
        SendFmt(s, "hh", 3, 2);
        return true;
    }
    const char* sql = FindProcSql("");
    int ret = sql ? CacheDB_CallProcGeneric(sql, values) : 0;
    unsigned long long tid = values.size() > 2 ? values[2].num : 0;
    SendFmt(s, "hqh", (blood::u16)(blood::Packet_GetCommand(p) + 1), tid, (blood::u16)ret);
    LogLine(3, L"CachePacketHandler.cpp", 0x33, L"[%s], %s; <END PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_RetrievePostCountReq");
    return ret == 0;
}

bool HandleGenerated_game_62(blood::Session* s, blood::Packet* p) {
    LogLine(1, L"CachePacketHandler.cpp", 0x33, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_RetrievePostBriefListReq");
    std::vector<DbParam> values;
    if (!DecomposeGeneric(p, "h", values)) {
        LogLine(0, L"CachePacketHandler.cpp", 0x33, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", L"HandleCacheGame_RetrievePostBriefListReq");
        blood::u16 cmd = blood::Packet_GetCommand(p);
        SendFmt(s, "hh", 3, 2);
        return true;
    }
    const char* sql = FindProcSql("usp_LoadPostList");
    int ret = sql ? CacheDB_CallProcGeneric(sql, values) : 0;
    unsigned long long tid = values.size() > 2 ? values[2].num : 0;
    SendFmt(s, "hqh", (blood::u16)(blood::Packet_GetCommand(p) + 1), tid, (blood::u16)ret);
    LogLine(3, L"CachePacketHandler.cpp", 0x33, L"[%s], %s; <END PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_RetrievePostBriefListReq");
    return ret == 0;
}

bool HandleGenerated_game_65(blood::Session* s, blood::Packet* p) {
    LogLine(1, L"CachePacketHandler.cpp", 0x33, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_RetrievePostReq");
    std::vector<DbParam> values;
    if (!DecomposeGeneric(p, "h", values)) {
        LogLine(0, L"CachePacketHandler.cpp", 0x33, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", L"HandleCacheGame_RetrievePostReq");
        blood::u16 cmd = blood::Packet_GetCommand(p);
        SendFmt(s, "hh", 3, 2);
        return true;
    }
    const char* sql = FindProcSql("usp_ReadPost");
    int ret = sql ? CacheDB_CallProcGeneric(sql, values) : 0;
    unsigned long long tid = values.size() > 2 ? values[2].num : 0;
    SendFmt(s, "hqh", (blood::u16)(blood::Packet_GetCommand(p) + 1), tid, (blood::u16)ret);
    LogLine(3, L"CachePacketHandler.cpp", 0x33, L"[%s], %s; <END PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_RetrievePostReq");
    return ret == 0;
}

bool HandleGenerated_game_68(blood::Session* s, blood::Packet* p) {
    LogLine(1, L"CachePacketHandler.cpp", 0x33, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_DetachPostAttachmentReq");
    std::vector<DbParam> values;
    if (!DecomposeGeneric(p, "h", values)) {
        LogLine(0, L"CachePacketHandler.cpp", 0x33, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", L"HandleCacheGame_DetachPostAttachmentReq");
        blood::u16 cmd = blood::Packet_GetCommand(p);
        SendFmt(s, "hh", 3, 2);
        return true;
    }
    const char* sql = FindProcSql("usp_TryPostItemDetachment");
    int ret = sql ? CacheDB_CallProcGeneric(sql, values) : 0;
    unsigned long long tid = values.size() > 2 ? values[2].num : 0;
    SendFmt(s, "hqh", (blood::u16)(blood::Packet_GetCommand(p) + 1), tid, (blood::u16)ret);
    LogLine(3, L"CachePacketHandler.cpp", 0x33, L"[%s], %s; <END PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_DetachPostAttachmentReq");
    return ret == 0;
}

bool HandleGenerated_game_71(blood::Session* s, blood::Packet* p) {
    LogLine(1, L"CachePacketHandler.cpp", 0x33, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_ReportPostDetachmentResultReq");
    std::vector<DbParam> values;
    if (!DecomposeGeneric(p, "h", values)) {
        LogLine(0, L"CachePacketHandler.cpp", 0x33, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", L"HandleCacheGame_ReportPostDetachmentResultReq");
        blood::u16 cmd = blood::Packet_GetCommand(p);
        SendFmt(s, "hh", 3, 2);
        return true;
    }
    const char* sql = FindProcSql("");
    int ret = sql ? CacheDB_CallProcGeneric(sql, values) : 0;
    unsigned long long tid = values.size() > 2 ? values[2].num : 0;
    SendFmt(s, "hqh", (blood::u16)(blood::Packet_GetCommand(p) + 1), tid, (blood::u16)ret);
    LogLine(3, L"CachePacketHandler.cpp", 0x33, L"[%s], %s; <END PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_ReportPostDetachmentResultReq");
    return ret == 0;
}

bool HandleGenerated_game_74(blood::Session* s, blood::Packet* p) {
    LogLine(1, L"CachePacketHandler.cpp", 0x33, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_DetachPostItemForInsertReq");
    std::vector<DbParam> values;
    if (!DecomposeGeneric(p, "h", values)) {
        LogLine(0, L"CachePacketHandler.cpp", 0x33, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", L"HandleCacheGame_DetachPostItemForInsertReq");
        blood::u16 cmd = blood::Packet_GetCommand(p);
        SendFmt(s, "hh", 3, 2);
        return true;
    }
    const char* sql = FindProcSql("usp_TryPostItemDetachment");
    int ret = sql ? CacheDB_CallProcGeneric(sql, values) : 0;
    unsigned long long tid = values.size() > 2 ? values[2].num : 0;
    SendFmt(s, "hqh", (blood::u16)(blood::Packet_GetCommand(p) + 1), tid, (blood::u16)ret);
    LogLine(3, L"CachePacketHandler.cpp", 0x33, L"[%s], %s; <END PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_DetachPostItemForInsertReq");
    return ret == 0;
}

bool HandleGenerated_game_77(blood::Session* s, blood::Packet* p) {
    LogLine(1, L"CachePacketHandler.cpp", 0x33, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_DetachPostItemForUpdateReq");
    std::vector<DbParam> values;
    if (!DecomposeGeneric(p, "h", values)) {
        LogLine(0, L"CachePacketHandler.cpp", 0x33, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", L"HandleCacheGame_DetachPostItemForUpdateReq");
        blood::u16 cmd = blood::Packet_GetCommand(p);
        SendFmt(s, "hh", 3, 2);
        return true;
    }
    const char* sql = FindProcSql("usp_TryPostItemDetachment");
    int ret = sql ? CacheDB_CallProcGeneric(sql, values) : 0;
    unsigned long long tid = values.size() > 2 ? values[2].num : 0;
    SendFmt(s, "hqh", (blood::u16)(blood::Packet_GetCommand(p) + 1), tid, (blood::u16)ret);
    LogLine(3, L"CachePacketHandler.cpp", 0x33, L"[%s], %s; <END PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_DetachPostItemForUpdateReq");
    return ret == 0;
}

bool HandleGenerated_game_80(blood::Session* s, blood::Packet* p) {
    LogLine(1, L"CachePacketHandler.cpp", 0x33, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_ReadPostReq");
    std::vector<DbParam> values;
    if (!DecomposeGeneric(p, "h", values)) {
        LogLine(0, L"CachePacketHandler.cpp", 0x33, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", L"HandleCacheGame_ReadPostReq");
        blood::u16 cmd = blood::Packet_GetCommand(p);
        SendFmt(s, "hh", 3, 2);
        return true;
    }
    const char* sql = FindProcSql("usp_ReadPost");
    int ret = sql ? CacheDB_CallProcGeneric(sql, values) : 0;
    unsigned long long tid = values.size() > 2 ? values[2].num : 0;
    SendFmt(s, "hqh", (blood::u16)(blood::Packet_GetCommand(p) + 1), tid, (blood::u16)ret);
    LogLine(3, L"CachePacketHandler.cpp", 0x33, L"[%s], %s; <END PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_ReadPostReq");
    return ret == 0;
}

bool HandleGenerated_game_83(blood::Session* s, blood::Packet* p) {
    LogLine(1, L"CachePacketHandler.cpp", 0x33, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_ArchivePostReq");
    std::vector<DbParam> values;
    if (!DecomposeGeneric(p, "h", values)) {
        LogLine(0, L"CachePacketHandler.cpp", 0x33, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", L"HandleCacheGame_ArchivePostReq");
        blood::u16 cmd = blood::Packet_GetCommand(p);
        SendFmt(s, "hh", 3, 2);
        return true;
    }
    const char* sql = FindProcSql("usp_ArchivePost");
    int ret = sql ? CacheDB_CallProcGeneric(sql, values) : 0;
    unsigned long long tid = values.size() > 2 ? values[2].num : 0;
    SendFmt(s, "hqh", (blood::u16)(blood::Packet_GetCommand(p) + 1), tid, (blood::u16)ret);
    LogLine(3, L"CachePacketHandler.cpp", 0x33, L"[%s], %s; <END PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_ArchivePostReq");
    return ret == 0;
}

bool HandleGenerated_game_86(blood::Session* s, blood::Packet* p) {
    LogLine(1, L"CachePacketHandler.cpp", 0x33, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_MarkPostTypeToExpressReq");
    std::vector<DbParam> values;
    if (!DecomposeGeneric(p, "h", values)) {
        LogLine(0, L"CachePacketHandler.cpp", 0x33, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", L"HandleCacheGame_MarkPostTypeToExpressReq");
        blood::u16 cmd = blood::Packet_GetCommand(p);
        SendFmt(s, "hh", 3, 2);
        return true;
    }
    const char* sql = FindProcSql("usp_ChangePostType");
    int ret = sql ? CacheDB_CallProcGeneric(sql, values) : 0;
    unsigned long long tid = values.size() > 2 ? values[2].num : 0;
    SendFmt(s, "hqh", (blood::u16)(blood::Packet_GetCommand(p) + 1), tid, (blood::u16)ret);
    LogLine(3, L"CachePacketHandler.cpp", 0x33, L"[%s], %s; <END PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_MarkPostTypeToExpressReq");
    return ret == 0;
}

bool HandleGenerated_game_89(blood::Session* s, blood::Packet* p) {
    LogLine(1, L"CachePacketHandler.cpp", 0xaa6, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_LoadGuildListReq");
    std::vector<DbParam> values;
    if (!DecomposeGeneric(p, "h", values)) {
        LogLine(0, L"CachePacketHandler.cpp", 0xaa6, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", L"HandleCacheGame_LoadGuildListReq");
        blood::u16 cmd = blood::Packet_GetCommand(p);
        SendFmt(s, "hh", 3, 2);
        return true;
    }
    const char* sql = FindProcSql("usp_LoadGuildList");
    int ret = sql ? CacheDB_CallProcGeneric(sql, values) : 0;
    unsigned long long tid = values.size() > 2 ? values[2].num : 0;
    SendFmt(s, "hqh", (blood::u16)(blood::Packet_GetCommand(p) + 1), tid, (blood::u16)ret);
    LogLine(3, L"CachePacketHandler.cpp", 0xac6, L"[%s], %s; <END PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_LoadGuildListReq");
    return ret == 0;
}

bool HandleGenerated_game_92(blood::Session* s, blood::Packet* p) {
    LogLine(1, L"CachePacketHandler.cpp", 0xad4, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_LoadGuildMemberListReq");
    std::vector<DbParam> values;
    if (!DecomposeGeneric(p, "h", values)) {
        LogLine(0, L"CachePacketHandler.cpp", 0xad4, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", L"HandleCacheGame_LoadGuildMemberListReq");
        blood::u16 cmd = blood::Packet_GetCommand(p);
        SendFmt(s, "hh", 3, 2);
        return true;
    }
    const char* sql = FindProcSql("usp_Tencent_LoadGuildMemberList");
    int ret = sql ? CacheDB_CallProcGeneric(sql, values) : 0;
    unsigned long long tid = values.size() > 2 ? values[2].num : 0;
    SendFmt(s, "hqh", (blood::u16)(blood::Packet_GetCommand(p) + 1), tid, (blood::u16)ret);
    LogLine(3, L"CachePacketHandler.cpp", 0xb02, L"[%s], %s; <END PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_LoadGuildMemberListReq");
    return ret == 0;
}

bool HandleGenerated_game_95(blood::Session* s, blood::Packet* p) {
    LogLine(1, L"CachePacketHandler.cpp", 0xb0f, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_LoadGuildContentsListReq");
    std::vector<DbParam> values;
    if (!DecomposeGeneric(p, "h", values)) {
        LogLine(0, L"CachePacketHandler.cpp", 0xb0f, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", L"HandleCacheGame_LoadGuildContentsListReq");
        blood::u16 cmd = blood::Packet_GetCommand(p);
        SendFmt(s, "hh", 3, 2);
        return true;
    }
    const char* sql = FindProcSql("usp_LoadGuildMemberList");
    int ret = sql ? CacheDB_CallProcGeneric(sql, values) : 0;
    unsigned long long tid = values.size() > 2 ? values[2].num : 0;
    SendFmt(s, "hqh", (blood::u16)(blood::Packet_GetCommand(p) + 1), tid, (blood::u16)ret);
    LogLine(3, L"CachePacketHandler.cpp", 0xb3b, L"[%s], %s; <END PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_LoadGuildContentsListReq");
    return ret == 0;
}

bool HandleGenerated_game_98(blood::Session* s, blood::Packet* p) {
    LogLine(1, L"CachePacketHandler.cpp", 0xb41, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_LoadSeasonContentsGuildRankingRewardListReq");
    std::vector<DbParam> values;
    if (!DecomposeGeneric(p, "h", values)) {
        LogLine(0, L"CachePacketHandler.cpp", 0xb41, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", L"HandleCacheGame_LoadSeasonContentsGuildRankingRewardListReq");
        blood::u16 cmd = blood::Packet_GetCommand(p);
        SendFmt(s, "hh", 3, 2);
        return true;
    }
    const char* sql = FindProcSql("usp_RetrieveSeasonContentsGuildRankingReward");
    int ret = sql ? CacheDB_CallProcGeneric(sql, values) : 0;
    unsigned long long tid = values.size() > 2 ? values[2].num : 0;
    SendFmt(s, "hqh", (blood::u16)(blood::Packet_GetCommand(p) + 1), tid, (blood::u16)ret);
    LogLine(3, L"CachePacketHandler.cpp", 0xb4f, L"[%s], %s; <END PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_LoadSeasonContentsGuildRankingRewardListReq");
    return ret == 0;
}

bool HandleGenerated_game_101(blood::Session* s, blood::Packet* p) {
    LogLine(1, L"CachePacketHandler.cpp", 0xb55, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_LoadSeasonContentsGuildRankingLogListReq");
    std::vector<DbParam> values;
    if (!DecomposeGeneric(p, "h", values)) {
        LogLine(0, L"CachePacketHandler.cpp", 0xb55, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", L"HandleCacheGame_LoadSeasonContentsGuildRankingLogListReq");
        blood::u16 cmd = blood::Packet_GetCommand(p);
        SendFmt(s, "hh", 3, 2);
        return true;
    }
    const char* sql = FindProcSql("usp_LoadSeasonContentsGuildRankingLog");
    int ret = sql ? CacheDB_CallProcGeneric(sql, values) : 0;
    unsigned long long tid = values.size() > 2 ? values[2].num : 0;
    SendFmt(s, "hqh", (blood::u16)(blood::Packet_GetCommand(p) + 1), tid, (blood::u16)ret);
    LogLine(3, L"CachePacketHandler.cpp", 0xb63, L"[%s], %s; <END PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_LoadSeasonContentsGuildRankingLogListReq");
    return ret == 0;
}

bool HandleGenerated_game_104(blood::Session* s, blood::Packet* p) {
    LogLine(1, L"CachePacketHandler.cpp", 0xb69, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_UpdateSeasonContentsGuildCombatRecordReq");
    std::vector<DbParam> values;
    if (!DecomposeGeneric(p, "h", values)) {
        LogLine(0, L"CachePacketHandler.cpp", 0xb69, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", L"HandleCacheGame_UpdateSeasonContentsGuildCombatRecordReq");
        blood::u16 cmd = blood::Packet_GetCommand(p);
        SendFmt(s, "hh", 3, 2);
        return true;
    }
    const char* sql = FindProcSql("usp_InsertSeasonContentsGuildCombatRecord");
    int ret = sql ? CacheDB_CallProcGeneric(sql, values) : 0;
    unsigned long long tid = values.size() > 2 ? values[2].num : 0;
    SendFmt(s, "hqh", (blood::u16)(blood::Packet_GetCommand(p) + 1), tid, (blood::u16)ret);
    LogLine(3, L"CachePacketHandler.cpp", 0xb77, L"[%s], %s; <END PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_UpdateSeasonContentsGuildCombatRecordReq");
    return ret == 0;
}

bool HandleGenerated_game_107(blood::Session* s, blood::Packet* p) {
    LogLine(1, L"CachePacketHandler.cpp", 0xb7d, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_TakeRankingRewardForGuildReq");
    std::vector<DbParam> values;
    if (!DecomposeGeneric(p, "h", values)) {
        LogLine(0, L"CachePacketHandler.cpp", 0xb7d, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", L"HandleCacheGame_TakeRankingRewardForGuildReq");
        blood::u16 cmd = blood::Packet_GetCommand(p);
        SendFmt(s, "hh", 3, 2);
        return true;
    }
    const char* sql = FindProcSql("usp_TakeSeasonContentsGuildRankingReward");
    int ret = sql ? CacheDB_CallProcGeneric(sql, values) : 0;
    unsigned long long tid = values.size() > 2 ? values[2].num : 0;
    SendFmt(s, "hqh", (blood::u16)(blood::Packet_GetCommand(p) + 1), tid, (blood::u16)ret);
    LogLine(3, L"CachePacketHandler.cpp", 0xb8b, L"[%s], %s; <END PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_TakeRankingRewardForGuildReq");
    return ret == 0;
}

bool HandleGenerated_game_110(blood::Session* s, blood::Packet* p) {
    LogLine(1, L"CachePacketHandler.cpp", 0xb91, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_UpdateGuildFlagBearerReq");
    std::vector<DbParam> values;
    if (!DecomposeGeneric(p, "h", values)) {
        LogLine(0, L"CachePacketHandler.cpp", 0xb91, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", L"HandleCacheGame_UpdateGuildFlagBearerReq");
        blood::u16 cmd = blood::Packet_GetCommand(p);
        SendFmt(s, "hh", 3, 2);
        return true;
    }
    const char* sql = FindProcSql("usp_UpdateGuildPartyBattleFlagBearer");
    int ret = sql ? CacheDB_CallProcGeneric(sql, values) : 0;
    unsigned long long tid = values.size() > 2 ? values[2].num : 0;
    SendFmt(s, "hqh", (blood::u16)(blood::Packet_GetCommand(p) + 1), tid, (blood::u16)ret);
    LogLine(3, L"CachePacketHandler.cpp", 0xb9f, L"[%s], %s; <END PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_UpdateGuildFlagBearerReq");
    return ret == 0;
}

bool HandleGenerated_game_113(blood::Session* s, blood::Packet* p) {
    LogLine(1, L"CachePacketHandler.cpp", 0xba5, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_CreateGuildReq");
    std::vector<DbParam> values;
    if (!DecomposeGeneric(p, "h", values)) {
        LogLine(0, L"CachePacketHandler.cpp", 0xba5, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", L"HandleCacheGame_CreateGuildReq");
        blood::u16 cmd = blood::Packet_GetCommand(p);
        SendFmt(s, "hh", 3, 2);
        return true;
    }
    const char* sql = FindProcSql("usp_CreateGuild");
    int ret = sql ? CacheDB_CallProcGeneric(sql, values) : 0;
    unsigned long long tid = values.size() > 2 ? values[2].num : 0;
    SendFmt(s, "hqh", (blood::u16)(blood::Packet_GetCommand(p) + 1), tid, (blood::u16)ret);
    LogLine(3, L"CachePacketHandler.cpp", 0xbcb, L"[%s], %s; <END PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_CreateGuildReq");
    return ret == 0;
}

bool HandleGenerated_game_116(blood::Session* s, blood::Packet* p) {
    LogLine(1, L"CachePacketHandler.cpp", 0xbd8, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_DeleteGuildReq");
    std::vector<DbParam> values;
    if (!DecomposeGeneric(p, "h", values)) {
        LogLine(0, L"CachePacketHandler.cpp", 0xbd8, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", L"HandleCacheGame_DeleteGuildReq");
        blood::u16 cmd = blood::Packet_GetCommand(p);
        SendFmt(s, "hh", 3, 2);
        return true;
    }
    const char* sql = FindProcSql("usp_DeleteGuild");
    int ret = sql ? CacheDB_CallProcGeneric(sql, values) : 0;
    unsigned long long tid = values.size() > 2 ? values[2].num : 0;
    SendFmt(s, "hqh", (blood::u16)(blood::Packet_GetCommand(p) + 1), tid, (blood::u16)ret);
    LogLine(3, L"CachePacketHandler.cpp", 0xbef, L"[%s], %s; <END PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_DeleteGuildReq");
    return ret == 0;
}

bool HandleGenerated_game_119(blood::Session* s, blood::Packet* p) {
    LogLine(1, L"CachePacketHandler.cpp", 0xbfc, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_JoinGuildReq");
    std::vector<DbParam> values;
    if (!DecomposeGeneric(p, "h", values)) {
        LogLine(0, L"CachePacketHandler.cpp", 0xbfc, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", L"HandleCacheGame_JoinGuildReq");
        blood::u16 cmd = blood::Packet_GetCommand(p);
        SendFmt(s, "hh", 3, 2);
        return true;
    }
    const char* sql = FindProcSql("usp_JoinGuild");
    int ret = sql ? CacheDB_CallProcGeneric(sql, values) : 0;
    unsigned long long tid = values.size() > 2 ? values[2].num : 0;
    SendFmt(s, "hqh", (blood::u16)(blood::Packet_GetCommand(p) + 1), tid, (blood::u16)ret);
    LogLine(3, L"CachePacketHandler.cpp", 0xc1c, L"[%s], %s; <END PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_JoinGuildReq");
    return ret == 0;
}

bool HandleGenerated_game_122(blood::Session* s, blood::Packet* p) {
    LogLine(1, L"CachePacketHandler.cpp", 0x33, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_LeaveGuildReq");
    std::vector<DbParam> values;
    if (!DecomposeGeneric(p, "h", values)) {
        LogLine(0, L"CachePacketHandler.cpp", 0x33, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", L"HandleCacheGame_LeaveGuildReq");
        blood::u16 cmd = blood::Packet_GetCommand(p);
        SendFmt(s, "hh", 3, 2);
        return true;
    }
    const char* sql = FindProcSql("usp_LeaveGuild");
    int ret = sql ? CacheDB_CallProcGeneric(sql, values) : 0;
    unsigned long long tid = values.size() > 2 ? values[2].num : 0;
    SendFmt(s, "hqh", (blood::u16)(blood::Packet_GetCommand(p) + 1), tid, (blood::u16)ret);
    LogLine(3, L"CachePacketHandler.cpp", 0x33, L"[%s], %s; <END PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_LeaveGuildReq");
    return ret == 0;
}

bool HandleGenerated_game_125(blood::Session* s, blood::Packet* p) {
    LogLine(1, L"CachePacketHandler.cpp", 0xc50, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_DelegateGuildLeaderReq");
    std::vector<DbParam> values;
    if (!DecomposeGeneric(p, "h", values)) {
        LogLine(0, L"CachePacketHandler.cpp", 0xc50, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", L"HandleCacheGame_DelegateGuildLeaderReq");
        blood::u16 cmd = blood::Packet_GetCommand(p);
        SendFmt(s, "hh", 3, 2);
        return true;
    }
    const char* sql = FindProcSql("usp_DelegateGuildLeader");
    int ret = sql ? CacheDB_CallProcGeneric(sql, values) : 0;
    unsigned long long tid = values.size() > 2 ? values[2].num : 0;
    SendFmt(s, "hqh", (blood::u16)(blood::Packet_GetCommand(p) + 1), tid, (blood::u16)ret);
    LogLine(3, L"CachePacketHandler.cpp", 0xc68, L"[%s], %s; <END PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_DelegateGuildLeaderReq");
    return ret == 0;
}

bool HandleGenerated_game_128(blood::Session* s, blood::Packet* p) {
    LogLine(1, L"CachePacketHandler.cpp", 0xcbf, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_UpdateGuildNotificationMessageReq");
    std::vector<DbParam> values;
    if (!DecomposeGeneric(p, "h", values)) {
        LogLine(0, L"CachePacketHandler.cpp", 0xcbf, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", L"HandleCacheGame_UpdateGuildNotificationMessageReq");
        blood::u16 cmd = blood::Packet_GetCommand(p);
        SendFmt(s, "hh", 3, 2);
        return true;
    }
    const char* sql = FindProcSql("usp_UpdateGuildNotificationMessage");
    int ret = sql ? CacheDB_CallProcGeneric(sql, values) : 0;
    unsigned long long tid = values.size() > 2 ? values[2].num : 0;
    SendFmt(s, "hqh", (blood::u16)(blood::Packet_GetCommand(p) + 1), tid, (blood::u16)ret);
    LogLine(3, L"CachePacketHandler.cpp", 0xcd6, L"[%s], %s; <END PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_UpdateGuildNotificationMessageReq");
    return ret == 0;
}

bool HandleGenerated_game_131(blood::Session* s, blood::Packet* p) {
    LogLine(1, L"CachePacketHandler.cpp", 0xcbf, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_UpdateGuildNotificationMessageReq");
    std::vector<DbParam> values;
    if (!DecomposeGeneric(p, "h", values)) {
        LogLine(0, L"CachePacketHandler.cpp", 0xcbf, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", L"HandleCacheGame_UpdateGuildNotificationMessageReq");
        blood::u16 cmd = blood::Packet_GetCommand(p);
        SendFmt(s, "hh", 3, 2);
        return true;
    }
    const char* sql = FindProcSql("usp_UpdateGuildNotificationMessage");
    int ret = sql ? CacheDB_CallProcGeneric(sql, values) : 0;
    unsigned long long tid = values.size() > 2 ? values[2].num : 0;
    SendFmt(s, "hqh", (blood::u16)(blood::Packet_GetCommand(p) + 1), tid, (blood::u16)ret);
    LogLine(3, L"CachePacketHandler.cpp", 0xcd6, L"[%s], %s; <END PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_UpdateGuildNotificationMessageReq");
    return ret == 0;
}

bool HandleGenerated_game_134(blood::Session* s, blood::Packet* p) {
    LogLine(1, L"CachePacketHandler.cpp", 0xce3, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_UpdateGuildGradeAuthorityReq");
    std::vector<DbParam> values;
    if (!DecomposeGeneric(p, "h", values)) {
        LogLine(0, L"CachePacketHandler.cpp", 0xce3, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", L"HandleCacheGame_UpdateGuildGradeAuthorityReq");
        blood::u16 cmd = blood::Packet_GetCommand(p);
        SendFmt(s, "hh", 3, 2);
        return true;
    }
    const char* sql = FindProcSql("usp_UpdateGuildGradeAuthority");
    int ret = sql ? CacheDB_CallProcGeneric(sql, values) : 0;
    unsigned long long tid = values.size() > 2 ? values[2].num : 0;
    SendFmt(s, "hqh", (blood::u16)(blood::Packet_GetCommand(p) + 1), tid, (blood::u16)ret);
    LogLine(3, L"CachePacketHandler.cpp", 0xcfd, L"[%s], %s; <END PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_UpdateGuildGradeAuthorityReq");
    return ret == 0;
}

bool HandleGenerated_game_137(blood::Session* s, blood::Packet* p) {
    LogLine(1, L"CachePacketHandler.cpp", 0xd0a, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_UpdateGuildMemberGradeReq");
    std::vector<DbParam> values;
    if (!DecomposeGeneric(p, "h", values)) {
        LogLine(0, L"CachePacketHandler.cpp", 0xd0a, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", L"HandleCacheGame_UpdateGuildMemberGradeReq");
        blood::u16 cmd = blood::Packet_GetCommand(p);
        SendFmt(s, "hh", 3, 2);
        return true;
    }
    const char* sql = FindProcSql("usp_UpdateGuildMemberGrade");
    int ret = sql ? CacheDB_CallProcGeneric(sql, values) : 0;
    unsigned long long tid = values.size() > 2 ? values[2].num : 0;
    SendFmt(s, "hqh", (blood::u16)(blood::Packet_GetCommand(p) + 1), tid, (blood::u16)ret);
    LogLine(3, L"CachePacketHandler.cpp", 0xd22, L"[%s], %s; <END PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_UpdateGuildMemberGradeReq");
    return ret == 0;
}

bool HandleGenerated_game_140(blood::Session* s, blood::Packet* p) {
    LogLine(1, L"CachePacketHandler.cpp", 0xd2f, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_DepositInGuildBankReq");
    std::vector<DbParam> values;
    if (!DecomposeGeneric(p, "h", values)) {
        LogLine(0, L"CachePacketHandler.cpp", 0xd2f, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", L"HandleCacheGame_DepositInGuildBankReq");
        blood::u16 cmd = blood::Packet_GetCommand(p);
        SendFmt(s, "hh", 3, 2);
        return true;
    }
    const char* sql = FindProcSql("usp_TryToDepositInGuildBank");
    int ret = sql ? CacheDB_CallProcGeneric(sql, values) : 0;
    unsigned long long tid = values.size() > 2 ? values[2].num : 0;
    SendFmt(s, "hqh", (blood::u16)(blood::Packet_GetCommand(p) + 1), tid, (blood::u16)ret);
    LogLine(3, L"CachePacketHandler.cpp", 0xd3d, L"[%s], %s; <END PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_DepositInGuildBankReq");
    return ret == 0;
}

bool HandleGenerated_game_143(blood::Session* s, blood::Packet* p) {
    LogLine(1, L"CachePacketHandler.cpp", 0x33, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_DepositInGuildBankByManagerReq");
    std::vector<DbParam> values;
    if (!DecomposeGeneric(p, "h", values)) {
        LogLine(0, L"CachePacketHandler.cpp", 0x33, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", L"HandleCacheGame_DepositInGuildBankByManagerReq");
        blood::u16 cmd = blood::Packet_GetCommand(p);
        SendFmt(s, "hh", 3, 2);
        return true;
    }
    const char* sql = FindProcSql("usp_DepositInGuildBankByManager");
    int ret = sql ? CacheDB_CallProcGeneric(sql, values) : 0;
    unsigned long long tid = values.size() > 2 ? values[2].num : 0;
    SendFmt(s, "hqh", (blood::u16)(blood::Packet_GetCommand(p) + 1), tid, (blood::u16)ret);
    LogLine(3, L"CachePacketHandler.cpp", 0x33, L"[%s], %s; <END PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_DepositInGuildBankByManagerReq");
    return ret == 0;
}

bool HandleGenerated_game_146(blood::Session* s, blood::Packet* p) {
    LogLine(1, L"CachePacketHandler.cpp", 0xda4, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_WithdrawFromGuildBankByManagerReq");
    std::vector<DbParam> values;
    if (!DecomposeGeneric(p, "h", values)) {
        LogLine(0, L"CachePacketHandler.cpp", 0xda4, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", L"HandleCacheGame_WithdrawFromGuildBankByManagerReq");
        blood::u16 cmd = blood::Packet_GetCommand(p);
        SendFmt(s, "hh", 3, 2);
        return true;
    }
    const char* sql = FindProcSql("usp_WithdrawFromGuildBankByManager");
    int ret = sql ? CacheDB_CallProcGeneric(sql, values) : 0;
    unsigned long long tid = values.size() > 2 ? values[2].num : 0;
    SendFmt(s, "hqh", (blood::u16)(blood::Packet_GetCommand(p) + 1), tid, (blood::u16)ret);
    LogLine(3, L"CachePacketHandler.cpp", 0xdc0, L"[%s], %s; <END PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_WithdrawFromGuildBankByManagerReq");
    return ret == 0;
}

bool HandleGenerated_game_149(blood::Session* s, blood::Packet* p) {
    LogLine(1, L"CachePacketHandler.cpp", 0xda4, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_WithdrawFromGuildBankByManagerReq");
    std::vector<DbParam> values;
    if (!DecomposeGeneric(p, "h", values)) {
        LogLine(0, L"CachePacketHandler.cpp", 0xda4, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", L"HandleCacheGame_WithdrawFromGuildBankByManagerReq");
        blood::u16 cmd = blood::Packet_GetCommand(p);
        SendFmt(s, "hh", 3, 2);
        return true;
    }
    const char* sql = FindProcSql("usp_WithdrawFromGuildBankByManager");
    int ret = sql ? CacheDB_CallProcGeneric(sql, values) : 0;
    unsigned long long tid = values.size() > 2 ? values[2].num : 0;
    SendFmt(s, "hqh", (blood::u16)(blood::Packet_GetCommand(p) + 1), tid, (blood::u16)ret);
    LogLine(3, L"CachePacketHandler.cpp", 0xdc0, L"[%s], %s; <END PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_WithdrawFromGuildBankByManagerReq");
    return ret == 0;
}

bool HandleGenerated_game_152(blood::Session* s, blood::Packet* p) {
    LogLine(1, L"CachePacketHandler.cpp", 0xe2e, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_AssentGuildCraftReq");
    std::vector<DbParam> values;
    if (!DecomposeGeneric(p, "h", values)) {
        LogLine(0, L"CachePacketHandler.cpp", 0xe2e, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", L"HandleCacheGame_AssentGuildCraftReq");
        blood::u16 cmd = blood::Packet_GetCommand(p);
        SendFmt(s, "hh", 3, 2);
        return true;
    }
    const char* sql = FindProcSql("usp_AssentGuildCraft");
    int ret = sql ? CacheDB_CallProcGeneric(sql, values) : 0;
    unsigned long long tid = values.size() > 2 ? values[2].num : 0;
    SendFmt(s, "hqh", (blood::u16)(blood::Packet_GetCommand(p) + 1), tid, (blood::u16)ret);
    LogLine(3, L"CachePacketHandler.cpp", 0xe50, L"[%s], %s; <END PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_AssentGuildCraftReq");
    return ret == 0;
}

bool HandleGenerated_game_155(blood::Session* s, blood::Packet* p) {
    LogLine(1, L"CachePacketHandler.cpp", 0x33, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_DonateGuildCraftNormalMaterialReq");
    std::vector<DbParam> values;
    if (!DecomposeGeneric(p, "h", values)) {
        LogLine(0, L"CachePacketHandler.cpp", 0x33, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", L"HandleCacheGame_DonateGuildCraftNormalMaterialReq");
        blood::u16 cmd = blood::Packet_GetCommand(p);
        SendFmt(s, "hh", 3, 2);
        return true;
    }
    const char* sql = FindProcSql("usp_TryToDonateGuildCraftNormalMaterial");
    int ret = sql ? CacheDB_CallProcGeneric(sql, values) : 0;
    unsigned long long tid = values.size() > 2 ? values[2].num : 0;
    SendFmt(s, "hqh", (blood::u16)(blood::Packet_GetCommand(p) + 1), tid, (blood::u16)ret);
    LogLine(3, L"CachePacketHandler.cpp", 0x33, L"[%s], %s; <END PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_DonateGuildCraftNormalMaterialReq");
    return ret == 0;
}

bool HandleGenerated_game_158(blood::Session* s, blood::Packet* p) {
    LogLine(1, L"CachePacketHandler.cpp", 0x33, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_DonateGuildCraftBrandMaterialReq");
    std::vector<DbParam> values;
    if (!DecomposeGeneric(p, "h", values)) {
        LogLine(0, L"CachePacketHandler.cpp", 0x33, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", L"HandleCacheGame_DonateGuildCraftBrandMaterialReq");
        blood::u16 cmd = blood::Packet_GetCommand(p);
        SendFmt(s, "hh", 3, 2);
        return true;
    }
    const char* sql = FindProcSql("usp_TryToDonateGuildCraftBrandMaterial");
    int ret = sql ? CacheDB_CallProcGeneric(sql, values) : 0;
    unsigned long long tid = values.size() > 2 ? values[2].num : 0;
    SendFmt(s, "hqh", (blood::u16)(blood::Packet_GetCommand(p) + 1), tid, (blood::u16)ret);
    LogLine(3, L"CachePacketHandler.cpp", 0x33, L"[%s], %s; <END PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_DonateGuildCraftBrandMaterialReq");
    return ret == 0;
}

bool HandleGenerated_game_161(blood::Session* s, blood::Packet* p) {
    LogLine(1, L"CachePacketHandler.cpp", 0xf02, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_MakeGuildCraftReq");
    std::vector<DbParam> values;
    if (!DecomposeGeneric(p, "h", values)) {
        LogLine(0, L"CachePacketHandler.cpp", 0xf02, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", L"HandleCacheGame_MakeGuildCraftReq");
        blood::u16 cmd = blood::Packet_GetCommand(p);
        SendFmt(s, "hh", 3, 2);
        return true;
    }
    const char* sql = FindProcSql("usp_MakeGuildCraft");
    int ret = sql ? CacheDB_CallProcGeneric(sql, values) : 0;
    unsigned long long tid = values.size() > 2 ? values[2].num : 0;
    SendFmt(s, "hqh", (blood::u16)(blood::Packet_GetCommand(p) + 1), tid, (blood::u16)ret);
    LogLine(3, L"CachePacketHandler.cpp", 0xf28, L"[%s], %s; <END PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_MakeGuildCraftReq");
    return ret == 0;
}

bool HandleGenerated_game_164(blood::Session* s, blood::Packet* p) {
    LogLine(1, L"CachePacketHandler.cpp", 0xf2e, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_FinishGuildCraftReq");
    std::vector<DbParam> values;
    if (!DecomposeGeneric(p, "h", values)) {
        LogLine(0, L"CachePacketHandler.cpp", 0xf2e, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", L"HandleCacheGame_FinishGuildCraftReq");
        blood::u16 cmd = blood::Packet_GetCommand(p);
        SendFmt(s, "hh", 3, 2);
        return true;
    }
    const char* sql = FindProcSql("usp_FinishGuildCraft");
    int ret = sql ? CacheDB_CallProcGeneric(sql, values) : 0;
    unsigned long long tid = values.size() > 2 ? values[2].num : 0;
    SendFmt(s, "hqh", (blood::u16)(blood::Packet_GetCommand(p) + 1), tid, (blood::u16)ret);
    LogLine(3, L"CachePacketHandler.cpp", 0xf48, L"[%s], %s; <END PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_FinishGuildCraftReq");
    return ret == 0;
}

bool HandleGenerated_game_167(blood::Session* s, blood::Packet* p) {
    LogLine(1, L"CachePacketHandler.cpp", 0xfd6, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_DonateGuildUniformMaterialReq");
    std::vector<DbParam> values;
    if (!DecomposeGeneric(p, "h", values)) {
        LogLine(0, L"CachePacketHandler.cpp", 0xfd6, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", L"HandleCacheGame_DonateGuildUniformMaterialReq");
        blood::u16 cmd = blood::Packet_GetCommand(p);
        SendFmt(s, "hh", 3, 2);
        return true;
    }
    const char* sql = FindProcSql("usp_TryToDonateGuildUniformMaterial");
    int ret = sql ? CacheDB_CallProcGeneric(sql, values) : 0;
    unsigned long long tid = values.size() > 2 ? values[2].num : 0;
    SendFmt(s, "hqh", (blood::u16)(blood::Packet_GetCommand(p) + 1), tid, (blood::u16)ret);
    LogLine(3, L"CachePacketHandler.cpp", 0xfe5, L"[%s], %s; <END PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_DonateGuildUniformMaterialReq");
    return ret == 0;
}

bool HandleGenerated_game_170(blood::Session* s, blood::Packet* p) {
    LogLine(1, L"CachePacketHandler.cpp", 0x33, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_AbandonGuildCraftReq");
    std::vector<DbParam> values;
    if (!DecomposeGeneric(p, "h", values)) {
        LogLine(0, L"CachePacketHandler.cpp", 0x33, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", L"HandleCacheGame_AbandonGuildCraftReq");
        blood::u16 cmd = blood::Packet_GetCommand(p);
        SendFmt(s, "hh", 3, 2);
        return true;
    }
    const char* sql = FindProcSql("usp_AbandonGuildCraft");
    int ret = sql ? CacheDB_CallProcGeneric(sql, values) : 0;
    unsigned long long tid = values.size() > 2 ? values[2].num : 0;
    SendFmt(s, "hqh", (blood::u16)(blood::Packet_GetCommand(p) + 1), tid, (blood::u16)ret);
    LogLine(3, L"CachePacketHandler.cpp", 0xfbc, L"[%s], %s; <END PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_AbandonGuildCraftReq");
    return ret == 0;
}

bool HandleGenerated_game_173(blood::Session* s, blood::Packet* p) {
    LogLine(1, L"CachePacketHandler.cpp", 0xfc2, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_ContractGuildUniformReq");
    std::vector<DbParam> values;
    if (!DecomposeGeneric(p, "h", values)) {
        LogLine(0, L"CachePacketHandler.cpp", 0xfc2, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", L"HandleCacheGame_ContractGuildUniformReq");
        blood::u16 cmd = blood::Packet_GetCommand(p);
        SendFmt(s, "hh", 3, 2);
        return true;
    }
    const char* sql = FindProcSql("usp_ContractGuildUniform");
    int ret = sql ? CacheDB_CallProcGeneric(sql, values) : 0;
    unsigned long long tid = values.size() > 2 ? values[2].num : 0;
    SendFmt(s, "hqh", (blood::u16)(blood::Packet_GetCommand(p) + 1), tid, (blood::u16)ret);
    LogLine(3, L"CachePacketHandler.cpp", 0xfd0, L"[%s], %s; <END PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_ContractGuildUniformReq");
    return ret == 0;
}

bool HandleGenerated_game_176(blood::Session* s, blood::Packet* p) {
    LogLine(1, L"CachePacketHandler.cpp", 0xfd6, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_DonateGuildUniformMaterialReq");
    std::vector<DbParam> values;
    if (!DecomposeGeneric(p, "h", values)) {
        LogLine(0, L"CachePacketHandler.cpp", 0xfd6, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", L"HandleCacheGame_DonateGuildUniformMaterialReq");
        blood::u16 cmd = blood::Packet_GetCommand(p);
        SendFmt(s, "hh", 3, 2);
        return true;
    }
    const char* sql = FindProcSql("usp_TryToDonateGuildUniformMaterial");
    int ret = sql ? CacheDB_CallProcGeneric(sql, values) : 0;
    unsigned long long tid = values.size() > 2 ? values[2].num : 0;
    SendFmt(s, "hqh", (blood::u16)(blood::Packet_GetCommand(p) + 1), tid, (blood::u16)ret);
    LogLine(3, L"CachePacketHandler.cpp", 0xfe5, L"[%s], %s; <END PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_DonateGuildUniformMaterialReq");
    return ret == 0;
}

bool HandleGenerated_game_179(blood::Session* s, blood::Packet* p) {
    LogLine(1, L"CachePacketHandler.cpp", 0x1002, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_AbandonGuildUniformReq");
    std::vector<DbParam> values;
    if (!DecomposeGeneric(p, "h", values)) {
        LogLine(0, L"CachePacketHandler.cpp", 0x1002, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", L"HandleCacheGame_AbandonGuildUniformReq");
        blood::u16 cmd = blood::Packet_GetCommand(p);
        SendFmt(s, "hh", 3, 2);
        return true;
    }
    const char* sql = FindProcSql("usp_AbandonGuildUniform");
    int ret = sql ? CacheDB_CallProcGeneric(sql, values) : 0;
    unsigned long long tid = values.size() > 2 ? values[2].num : 0;
    SendFmt(s, "hqh", (blood::u16)(blood::Packet_GetCommand(p) + 1), tid, (blood::u16)ret);
    LogLine(3, L"CachePacketHandler.cpp", 0x1010, L"[%s], %s; <END PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_AbandonGuildUniformReq");
    return ret == 0;
}

bool HandleGenerated_game_182(blood::Session* s, blood::Packet* p) {
    LogLine(1, L"CachePacketHandler.cpp", 0x1016, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_MakeGuildUniformReq");
    std::vector<DbParam> values;
    if (!DecomposeGeneric(p, "h", values)) {
        LogLine(0, L"CachePacketHandler.cpp", 0x1016, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", L"HandleCacheGame_MakeGuildUniformReq");
        blood::u16 cmd = blood::Packet_GetCommand(p);
        SendFmt(s, "hh", 3, 2);
        return true;
    }
    const char* sql = FindProcSql("usp_MakeGuildUniform");
    int ret = sql ? CacheDB_CallProcGeneric(sql, values) : 0;
    unsigned long long tid = values.size() > 2 ? values[2].num : 0;
    SendFmt(s, "hqh", (blood::u16)(blood::Packet_GetCommand(p) + 1), tid, (blood::u16)ret);
    LogLine(3, L"CachePacketHandler.cpp", 0x1024, L"[%s], %s; <END PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_MakeGuildUniformReq");
    return ret == 0;
}

bool HandleGenerated_game_185(blood::Session* s, blood::Packet* p) {
    LogLine(1, L"CachePacketHandler.cpp", 0x102a, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_FinishGuildUniformReq");
    std::vector<DbParam> values;
    if (!DecomposeGeneric(p, "h", values)) {
        LogLine(0, L"CachePacketHandler.cpp", 0x102a, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", L"HandleCacheGame_FinishGuildUniformReq");
        blood::u16 cmd = blood::Packet_GetCommand(p);
        SendFmt(s, "hh", 3, 2);
        return true;
    }
    const char* sql = FindProcSql("usp_FinishGuildUniform");
    int ret = sql ? CacheDB_CallProcGeneric(sql, values) : 0;
    unsigned long long tid = values.size() > 2 ? values[2].num : 0;
    SendFmt(s, "hqh", (blood::u16)(blood::Packet_GetCommand(p) + 1), tid, (blood::u16)ret);
    LogLine(3, L"CachePacketHandler.cpp", 0x1038, L"[%s], %s; <END PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_FinishGuildUniformReq");
    return ret == 0;
}

bool HandleGenerated_game_188(blood::Session* s, blood::Packet* p) {
    LogLine(1, L"CachePacketHandler.cpp", 0x103e, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_RegisterGuildUniformReq");
    std::vector<DbParam> values;
    if (!DecomposeGeneric(p, "h", values)) {
        LogLine(0, L"CachePacketHandler.cpp", 0x103e, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", L"HandleCacheGame_RegisterGuildUniformReq");
        blood::u16 cmd = blood::Packet_GetCommand(p);
        SendFmt(s, "hh", 3, 2);
        return true;
    }
    const char* sql = FindProcSql("usp_RegisterGuildUniform");
    int ret = sql ? CacheDB_CallProcGeneric(sql, values) : 0;
    unsigned long long tid = values.size() > 2 ? values[2].num : 0;
    SendFmt(s, "hqh", (blood::u16)(blood::Packet_GetCommand(p) + 1), tid, (blood::u16)ret);
    LogLine(3, L"CachePacketHandler.cpp", 0x104c, L"[%s], %s; <END PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_RegisterGuildUniformReq");
    return ret == 0;
}

bool HandleGenerated_game_191(blood::Session* s, blood::Packet* p) {
    LogLine(1, L"CachePacketHandler.cpp", 0x1052, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_PutOnGuildUniformReq");
    std::vector<DbParam> values;
    if (!DecomposeGeneric(p, "h", values)) {
        LogLine(0, L"CachePacketHandler.cpp", 0x1052, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", L"HandleCacheGame_PutOnGuildUniformReq");
        blood::u16 cmd = blood::Packet_GetCommand(p);
        SendFmt(s, "hh", 3, 2);
        return true;
    }
    const char* sql = FindProcSql("usp_PutOnGuildUniform");
    int ret = sql ? CacheDB_CallProcGeneric(sql, values) : 0;
    unsigned long long tid = values.size() > 2 ? values[2].num : 0;
    SendFmt(s, "hqh", (blood::u16)(blood::Packet_GetCommand(p) + 1), tid, (blood::u16)ret);
    LogLine(3, L"CachePacketHandler.cpp", 0x1060, L"[%s], %s; <END PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_PutOnGuildUniformReq");
    return ret == 0;
}

bool HandleGenerated_game_194(blood::Session* s, blood::Packet* p) {
    LogLine(1, L"CachePacketHandler.cpp", 0x1066, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_RegisterGuildUniformWithDeletionReq");
    std::vector<DbParam> values;
    if (!DecomposeGeneric(p, "h", values)) {
        LogLine(0, L"CachePacketHandler.cpp", 0x1066, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", L"HandleCacheGame_RegisterGuildUniformWithDeletionReq");
        blood::u16 cmd = blood::Packet_GetCommand(p);
        SendFmt(s, "hh", 3, 2);
        return true;
    }
    const char* sql = FindProcSql("usp_RegisterGuildUniformWithDeletion");
    int ret = sql ? CacheDB_CallProcGeneric(sql, values) : 0;
    unsigned long long tid = values.size() > 2 ? values[2].num : 0;
    SendFmt(s, "hqh", (blood::u16)(blood::Packet_GetCommand(p) + 1), tid, (blood::u16)ret);
    LogLine(3, L"CachePacketHandler.cpp", 0x1074, L"[%s], %s; <END PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_RegisterGuildUniformWithDeletionReq");
    return ret == 0;
}

bool HandleGenerated_game_197(blood::Session* s, blood::Packet* p) {
    LogLine(1, L"CachePacketHandler.cpp", 0x107a, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_IncreaseGuildUniformRegistrationQuotaReq");
    std::vector<DbParam> values;
    if (!DecomposeGeneric(p, "h", values)) {
        LogLine(0, L"CachePacketHandler.cpp", 0x107a, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", L"HandleCacheGame_IncreaseGuildUniformRegistrationQuotaReq");
        blood::u16 cmd = blood::Packet_GetCommand(p);
        SendFmt(s, "hh", 3, 2);
        return true;
    }
    const char* sql = FindProcSql("usp_TryToIncreaseGuildUniformRegistrationQuota");
    int ret = sql ? CacheDB_CallProcGeneric(sql, values) : 0;
    unsigned long long tid = values.size() > 2 ? values[2].num : 0;
    SendFmt(s, "hqh", (blood::u16)(blood::Packet_GetCommand(p) + 1), tid, (blood::u16)ret);
    LogLine(3, L"CachePacketHandler.cpp", 0x1089, L"[%s], %s; <END PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_IncreaseGuildUniformRegistrationQuotaReq");
    return ret == 0;
}

bool HandleGenerated_game_200(blood::Session* s, blood::Packet* p) {
    LogLine(1, L"CachePacketHandler.cpp", 0x10a6, L"[%s], %s; <BEGIN PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_TryWarehouseItemAcquisitionReq");
    std::vector<DbParam> values;
    if (!DecomposeGeneric(p, "h", values)) {
        LogLine(0, L"CachePacketHandler.cpp", 0x10a6, L"[%s], %s; failed to decompose packet",
                L"cache packet handler", L"HandleCacheGame_TryWarehouseItemAcquisitionReq");
        blood::u16 cmd = blood::Packet_GetCommand(p);
        SendFmt(s, "hh", 3, 2);
        return true;
    }
    const char* sql = FindProcSql("usp_BeginPropertyTransaction");
    int ret = sql ? CacheDB_CallProcGeneric(sql, values) : 0;
    unsigned long long tid = values.size() > 2 ? values[2].num : 0;
    SendFmt(s, "hqh", (blood::u16)(blood::Packet_GetCommand(p) + 1), tid, (blood::u16)ret);
    LogLine(3, L"CachePacketHandler.cpp", 0x10b4, L"[%s], %s; <END PACKET HANDLER>",
            L"cache packet handler", L"HandleCacheGame_TryWarehouseItemAcquisitionReq");
    return ret == 0;
}

} // namespace cached
