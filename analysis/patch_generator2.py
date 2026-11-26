p = r'C:\serverside_re\cache\analysis\generate_full.py'
s = open(p, encoding='utf-8').read()
s = s.replace("           '    extern PacketHandlerFn g_gateHandlers[10];',\n", "")
s = s.replace("    gen_cpp.append(f'    g_{section}Handlers[{cmd}] = &{fn};')",
              "    gen_cpp.append(f'    if (!g_{section}Handlers[{cmd}]) g_{section}Handlers[{cmd}] = &{fn};')")
open(p, 'w', encoding='utf-8').write(s)
print('patched')
