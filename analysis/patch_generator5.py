p = r'C:\serverside_re\cache\analysis\generate_full.py'
s = open(p, encoding='utf-8').read()
s = s.replace("'    return true;',\n           '}',\n           '} // anonymous namespace'",
              "'    return true;',\n           '}',\n           'void SendFmt(blood::Session* s, const char* fmt, ...) {',\n           '    va_list ap; va_start(ap, fmt);',\n           '    blood::Session_SendPacket(s, fmt, &ap); va_end(ap);',\n           '}',\n           '} // anonymous namespace'")
s = s.replace("blood::Session_SendFmt(s, \"hqh\",", "SendFmt(s, \"hqh\",")
s = s.replace("blood::Session_SendFmt(s, \"hh\",", "SendFmt(s, \"hh\",")
open(p, 'w', encoding='utf-8').write(s)
print('patched')
