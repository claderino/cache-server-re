import re
p = 'src/Cache/CacheSessionHandler.cpp'
s = open(p, encoding='utf-8').read()
ids = ['guildId', 'uniformId', 'pcId', 'oldLeader', 'newLeader', 'ownerPcId',
       'deletionId', 'registrationId', 'postId', 'itemId', 'pawnId', 'serviceId',
       'attachmentId', 'rewardId', 'craftId']
count = 0
for name in ids:
    # only within `if (` conditions, avoid already-cast occurrences
    pat = re.compile(r'(?<!\(long long\))' + name + r' < 1')
    def repl(m):
        global count
        count += 1
        return '(long long)' + name + ' < 1'
    s = pat.sub(repl, s)
open(p, 'w', encoding='utf-8').write(s)
print('casts added', count)
