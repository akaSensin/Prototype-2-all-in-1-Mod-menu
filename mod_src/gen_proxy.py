import os
import re
import subprocess

out_dir = os.path.dirname(os.path.abspath(__file__))
dumpbin = r"C:\Program Files\Microsoft Visual Studio\18\Community\VC\Tools\MSVC\14.52.37025\bin\Hostx64\x86\dumpbin.exe"
raw = subprocess.check_output(
    [dumpbin, "/NOLOGO", "/EXPORTS", r"C:\Windows\SysWOW64\winmm.dll"],
    text=True,
    errors="ignore",
)

exports = []
for line in raw.splitlines():
    m = re.match(r"\s*(\d+)\s+[0-9A-Fa-f]+\s+(?:[0-9A-Fa-f]+\s+)?(\S+)", line)
    if m and m.group(1).isdigit() and not m.group(2).startswith("("):
        ord_n, name = int(m.group(1)), m.group(2)
        if name == "[NONAME]":
            continue
        exports.append((ord_n, name))

with open(os.path.join(out_dir, "winmm.def"), "w", encoding="ascii") as f:
    f.write("LIBRARY winmm\nEXPORTS\n")
    for ord_n, name in exports:
        f.write(f"    {name}=_p2proxy_{name} @{ord_n}\n")

with open(os.path.join(out_dir, "winmm_proxy.cpp"), "w", encoding="ascii") as f:
    f.write("#define WIN32_LEAN_AND_MEAN\n")
    f.write("#include <windows.h>\n\n")
    f.write("static HMODULE g_realWinmm = nullptr;\n\n")
    for _, name in exports:
        f.write(f'extern "C" FARPROC g_fp_{name} = nullptr;\n')
    f.write("\nvoid InitWinmmProxy() {\n")
    f.write("    if (g_realWinmm) return;\n")
    f.write("    wchar_t sysDir[MAX_PATH] = {};\n")
    f.write("    GetSystemDirectoryW(sysDir, MAX_PATH);\n")
    f.write("    wchar_t path[MAX_PATH] = {};\n")
    f.write('    wsprintfW(path, L"%s\\\\winmm.dll", sysDir);\n')
    f.write("    g_realWinmm = LoadLibraryW(path);\n")
    f.write("    if (!g_realWinmm) return;\n")
    for _, name in exports:
        f.write(f'    g_fp_{name} = GetProcAddress(g_realWinmm, "{name}");\n')
    f.write("}\n\n")
    f.write("void FreeWinmmProxy() {\n")
    f.write("    if (g_realWinmm) { FreeLibrary(g_realWinmm); g_realWinmm = nullptr; }\n")
    f.write("}\n\n")
    for _, name in exports:
        f.write(
            f'extern "C" __declspec(naked) void _p2proxy_{name}() '
            f"{{ __asm {{ jmp dword ptr [g_fp_{name}] }} }}\n"
        )

print(f"Generated winmm.def and winmm_proxy.cpp ({len(exports)} exports)")
