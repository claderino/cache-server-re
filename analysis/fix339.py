import re
p='src/Cache/CacheSessionHandler.cpp'
s=open(p,encoding='utf-8').read()
i=s.index('bool HandleGameFinishTakeAchievementRewardExact(')
seg=s[i:]
m=re.search(r'LogLine\(1, L"JobContext\.cpp", (0x[0-9a-f]+),\n            L"\[%s\], %s; decomposed packet, pcDbId',seg)
print('current',m.group(1) if m else None)
if m:
    seg=seg[:m.start(1)]+'0x1956'+seg[m.end(1):]
    s=s[:i]+seg
    open(p,'w',encoding='utf-8').write(s)
    print('fixed')
