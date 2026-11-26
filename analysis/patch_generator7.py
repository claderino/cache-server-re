p = r'C:\serverside_re\cache\analysis\generate_full.py'
s = open(p, encoding='utf-8').read()
s = s.replace("sqls = sorted(set(re.findall(r'\\{\\?=CALL dbo\\.(usp_[A-Za-z0-9_]+)', db_c)))",
              "sql_full = sorted(set(re.findall(r'\\{\\?=CALL dbo\\.usp_[A-Za-z0-9_]+\\([^)]*\\)\\}', db_c)))\nsqls = [(re.search(r'usp_[A-Za-z0-9_]+', q).group(0), q) for q in sql_full]\nprint('SQL procedures found:', len(sqls))")
s = s.replace("print('SQL procedures found:', len(sqls))\n\n# CacheDB", "# CacheDB")
s = s.replace("for p in sqls:\n    proc_cpp.append(f'    {{\"{p}\", \"{{?=CALL dbo.{p}}}\"}},")",
              "for name, sql in sqls:\n    proc_cpp.append('    {\"%s\", \"%s\"},' % (name, sql))")
open(p, 'w', encoding='utf-8').write(s)
print('patched')
