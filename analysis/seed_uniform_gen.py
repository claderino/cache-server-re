import subprocess

q = ("SELECT COLUMN_NAME,DATA_TYPE FROM INFORMATION_SCHEMA.COLUMNS "
     "WHERE TABLE_NAME='GuildUniform' "
     "AND COLUMNPROPERTY(OBJECT_ID('dbo.GuildUniform'),COLUMN_NAME,'IsIdentity')=0 "
     "ORDER BY ORDINAL_POSITION")
out = subprocess.run(
    ['sqlcmd', '-S', 'localhost\\SQLEXPRESS', '-E', '-d', 'BlGame01_RE',
     '-Q', q, '-W', '-s', '|', '-h', '-1'],
    capture_output=True, text=True).stdout
cols = []
for line in out.splitlines():
    parts = line.strip().split('|')
    if len(parts) == 2 and parts[0]:
        cols.append((parts[0], parts[1]))
vals = []
for n, t in cols:
    if n == 'GuildID':
        vals.append('990133')
    elif t == 'datetime':
        vals.append('GETDATE()')
    elif t.startswith('n') or t == 'nvarchar':
        vals.append("N'seed'")
    else:
        vals.append('0')
sql = ('INSERT INTO dbo.GuildUniform(' + ','.join(n for n, _ in cols) +
       ') VALUES (' + ','.join(vals) + ')')
with open(r'C:\serverside_re\cache\analysis\seed_uniform.sql', 'w') as f:
    f.write(sql + '\n')
print('columns:', len(cols), 'sql bytes:', len(sql))
