p = 'src/Cache/CacheSessionHandler.cpp'
s = open(p, encoding='utf-8').read()
start = s.index('bool HandleGameLoadRaidDungeonListExact(')
end = s.index('bool HandleGameUnloadCharacterExact(', start)
new = '''bool HandleGameLoadRaidDungeonListExact(blood::Session* s, blood::Packet* packet) {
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

'''
s = s[:start] + new + s[end:]
# remove the duplicate appended at the end
dup = s.find('bool HandleGameLoadRaidDungeonListExact(', start + len(new))
if dup != -1:
    dupend = s.find('} // namespace cached', dup)
    s = s[:dup] + s[dupend:]
open(p, 'w', encoding='utf-8').write(s)
print('done; remaining defs', s.count('bool HandleGameLoadRaidDungeonListExact('))
