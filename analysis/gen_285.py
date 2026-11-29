fields = []
for i in range(1, 11):
    fields += [f'oppositionDuelBotGrade{i}_Achievement: %d', f'oppositionDuelBotGrade{i}_Reward: %d']
base = 'pcId:0x%I64X, duelBotTrainingRoomVersion: %d, DuelBotJob: %d' + fields[0]
# decomp has no separator between DuelBotJob and first achievement
detail = 'pcId:0x%I64X, duelBotTrainingRoomVersion: %d, DuelBotJob: %d' + ', '.join([]) + fields[0]
# rebuild exactly: first field glued, others comma-space
detail = 'pcId:0x%I64X, duelBotTrainingRoomVersion: %d, DuelBotJob: %d' + fields[0] + ', ' + ', '.join(fields[1:])
args = ('pcId, version, job, ' + ', '.join('(int)grades[%d]' % i for i in range(20)))

def logline(level, file, line, prefix, extra='', extraargs=''):
    fmt = '[%s], %s; ' + prefix + detail + extra
    a = 'L"job context", L"UpdateDuelBotTrainingRoomScoreJob::' + file + '", ' + args
    if extraargs:
        a += ', ' + extraargs
    return f'    LogLine({level}, L"JobContext.cpp", {line}, L"{fmt}", {a});'

lines = []
lines.append('bool HandleGameUpdateDuelBotTrainingRoomScoreExact(blood::Session* s, blood::Packet* packet) {')
lines.append('    const wchar_t* fn = L"HandleCacheGame_UpdateDuelBotTrainingRoomScoreReq";')
lines.append('    LogLine(1, kGameFile, 0x1624, L"[%s], %s; <BEGIN PACKET HANDLER>", L"cache packet handler", fn);')
lines.append('    const unsigned char* raw = packet && packet->current ? packet->current->fields : NULL;')
lines.append('    int usable = packet && packet->current ? (int)packet->current->size - 2 : 0;')
lines.append('    blood::u64 tid = 0, pcId = 0; short version = 0, job = 0; unsigned char isInsert = 0;')
lines.append('    unsigned char grades[20] = {0};')
lines.append('    if (raw && usable >= 10) { memcpy(&tid, raw + 2, 8); memcpy(&pcId, raw + 10, 8); }')
lines.append('    if (raw && usable >= 20) { memcpy(&version, raw + 18, 2); memcpy(&job, raw + 20, 2); }')
lines.append('    if (raw && usable >= 23) isInsert = raw[22];')
lines.append('    if (raw && usable >= 47) memcpy(grades, raw + 27, 20);')
lines.append('    if (!raw || usable < 47) {')
lines.append('        if (raw && usable > 2) LogLine(0, L"PacketBuffer.cpp", 0x19d, L"Decompose overflow.");')
lines.append('        LogLine(0, L"JobContext.cpp", 0x1891, L"[%s], %s; failed to decompose update duel bot training room score packet", L"job context", L"UpdateDuelBotTrainingRoomScoreJob::Initialize");')
lines.append('        LogLine(1, kGameFile, 0x1632, L"[%s], %s; <END PACKET HANDLER>", L"cache packet handler", fn);')
lines.append('        return true;')
lines.append('    }')
lines.append(logline(1, 'Initialize', '0x18a8', 'decomposed packet, '))
lines.append('    int reason = 0; bool dbFail = false; int dbRet = 0;')
lines.append('    if (pcId == 0 || version < 0 || job < 0) {')
lines.append(logline(0, 'verifyParameter', '0x18c9', 'invalid parameter, '))
lines.append('        reason = 0xc3;')
lines.append('    } else {')
lines.append('        dbRet = CacheDB_UpdateDuelBotTrainingRoomScore(isInsert == 1, (long long)pcId, version, job, grades);')
lines.append('        if (dbRet == 0) {')
lines.append(logline(1, 'handleJob', '0x18e9', 'succeeded to update duel bot training room score, '))
lines.append('        } else {')
lines.append('            dbFail = true; reason = 3;')
lines.append('            LogLine(0, L"JobContext.cpp", isInsert == 1 ? 0x18da : 0x18e3,')
lines.append('                L"[%s], %s; failed to %s duel bot training room score, dbRetValue:%d, ' + detail + '",')
lines.append('                L"job context", L"UpdateDuelBotTrainingRoomScoreJob::handleJob", isInsert == 1 ? L"insert" : L"update", dbRet, ' + args + ');')
lines.append('        }')
lines.append('    }')
lines.append('    if (reason) {')
lines.append('        SendFmt(s, "hqE", 0x11f, tid, reason);')
lines.append(logline(3, 'ReplyFailure', '0x18c0', 'sent update duel bot training room score failure ack, ', ', failReason:%d', 'reason'))
lines.append('    } else {')
lines.append('        SendFmt(s, "hq", 0x11e, tid);')
lines.append(logline(3, 'ReplySuccess', '0x18b5', 'sent update duel bot training room score success ack, '))
lines.append('    }')
lines.append('    LogLine(1, kGameFile, 0x1632, L"[%s], %s; <END PACKET HANDLER>", L"cache packet handler", fn);')
lines.append('    (void)dbFail; (void)s;')
lines.append('    return true;')
lines.append('}')
open('analysis/new_285.txt', 'w', encoding='utf-8').write('\n'.join(lines) + '\n')
print('written', len(lines), 'lines')
