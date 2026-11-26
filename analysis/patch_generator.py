p = r'C:\serverside_re\cache\analysis\generate_full.py'
s = open(p, encoding='utf-8').read()
s = s.replace("           '#include <vector>','#include <string>','',", "           '#include <vector>','#include <cstring>','',")
s = s.replace("'namespace {','struct Value { int type; long long num; std::wstring text; };',", "'namespace {',")
s = s.replace("std::vector<Value>& out", "std::vector<DbParam>& out")
s = s.replace("Value v = {0,0,L\"\"};", "DbParam v = {0,0,NULL};")
s = s.replace("v.type=1; v.text.assign((const wchar_t*)(raw+off), n); off+=(size_t)n*2; break;", "v.kind=1; v.text=(const wchar_t*)(raw+off); v.num=n; off+=(size_t)n*2; break;")
s = s.replace("'    out.push_back(v);',", "'    out.push_back(v);',")
s = s.replace("std::vector<Value> values;", "std::vector<DbParam> values;")
s = s.replace("values[2].num", "values[2].num")
# remove broken SendSuccess helper
s = s.replace("'void SendSuccess(blood::Session* s, int cmd, unsigned long long tid) {',\n           '    va_list ap; va_start(ap, \"\");',\n           '    blood::Session_SendPacket(s, \"hqh\", &ap); va_end(ap);',\n           '}',\n", "")
open(p, 'w', encoding='utf-8').write(s)
print('patched')
