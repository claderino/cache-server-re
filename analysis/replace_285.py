p = 'src/Cache/CacheSessionHandler.cpp'
s = open(p, encoding='utf-8').read()
start = s.index('bool HandleGameUpdateDuelBotTrainingRoomScoreExact(')
end = s.index('} // namespace cached', start)
new = open('analysis/new_285.txt', encoding='utf-8').read().rstrip() + '\n\n'
s = s[:start] + new + s[end:]
open(p, 'w', encoding='utf-8').write(s)
print('replaced')
