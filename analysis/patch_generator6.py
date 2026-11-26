p = r'C:\serverside_re\cache\analysis\generate_full.py'
s = open(p, encoding='utf-8').read()
needle = "'    return true;',\n           '}',\n           '} // anonymous namespace',"
if needle in s:
    s = s.replace(needle, "'    return true;',\n           '}',\n           'void SendFmt(blood::Session* s, const char* fmt, ...) {',\n           '    va_list ap; va_start(ap, fmt);',\n           '    blood::Session_SendPacket(s, fmt, &ap); va_end(ap);',\n           '}',\n           '} // anonymous namespace',")
else:
    # fallback: append after the line containing 'return true;' in the literal list
    idx = s.find("'    return true;',")
    print('needle missing, idx', idx)
open(p, 'w', encoding='utf-8').write(s)
