// CacheDaemon process entry. --version is checked before any console handling; with no
// console the original takes service mode and skips the remaining CLI parse.
#include "CacheDaemon.h"
#include "CacheDB.h"
#include "CacheCharFieldMaps.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>

namespace cached {

namespace {
CacheDaemon* g_serviceDaemon = NULL;
SERVICE_STATUS_HANDLE g_serviceStatus = NULL;
SERVICE_STATUS g_status;
const wchar_t* g_pendingConfigPath = NULL;

void ReportServiceStatus(DWORD state, DWORD exitCode, DWORD waitHint) {
    if (!g_serviceStatus) return;
    g_status.dwCurrentState = state;
    if (exitCode != NO_ERROR) g_status.dwWin32ExitCode = exitCode;
    g_status.dwWaitHint = waitHint;
    SetServiceStatus(g_serviceStatus, &g_status);
}
void WINAPI ServiceHandler(DWORD control) {
    if (control == SERVICE_CONTROL_STOP || control == SERVICE_CONTROL_SHUTDOWN) {
        ReportServiceStatus(SERVICE_STOP_PENDING, NO_ERROR, 3000);
        if (g_serviceDaemon) g_serviceDaemon->RequestStop();
    }
}
void WINAPI ServiceMain(DWORD argc, wchar_t** argv) {
    (void)argc; (void)argv;
    wchar_t* commandLine = GetCommandLineW();
    wchar_t* conf = wcsstr(commandLine, L"--conf=");
    if (conf && g_serviceDaemon) g_serviceDaemon->SetConfigPath(conf + 7);
    g_serviceStatus = RegisterServiceCtrlHandlerW(g_serviceDaemon->GetServiceName(), ServiceHandler);
    memset(&g_status, 0, sizeof(g_status));
    g_status.dwServiceType = SERVICE_WIN32_OWN_PROCESS;
    ReportServiceStatus(SERVICE_START_PENDING, NO_ERROR, 3000);
    ReportServiceStatus(SERVICE_RUNNING, NO_ERROR, 0);
    g_serviceDaemon->Run(0);
    ReportServiceStatus(SERVICE_STOPPED, NO_ERROR, 0);
}
bool RunAsService(CacheDaemon* daemon) {
    g_serviceDaemon = daemon;
    SERVICE_TABLE_ENTRYW table[2];
    table[0].lpServiceName = (wchar_t*)daemon->GetServiceName();
    table[0].lpServiceProc = ServiceMain;
    table[1].lpServiceName = NULL;
    table[1].lpServiceProc = NULL;
    if (!StartServiceCtrlDispatcherW(table)) return false;
    return true;
}
} // anonymous namespace

int DaemonMain(int argc, wchar_t** argv, wchar_t** envp) {
    (void)envp;
    for (int i = 1; i < argc; ++i) {
        if (_wcsicmp(argv[i], L"--version") == 0) {
            CacheDaemon probe;
            probe.PrintVersion();
            return 0;
        }
        if (_wcsicmp(argv[i], L"--selftest-composer") == 0 && i + 1 < argc) {
            // Developer-only: validate the C++ cmd 25 base composer against the Python oracle.
            const wchar_t* conn = L"DRIVER={ODBC Driver 17 for SQL Server};"
                                  L"SERVER=localhost\\SQLEXPRESS;"
                                  L"DATABASE=BlGame01_RE;Trusted_Connection=yes;";
            if (!CacheDB_Init(conn)) { fwprintf(stderr, L"selftest: db init failed\n"); return 2; }
            std::vector<unsigned char> bytes;
            if (!CacheDB_ComposeCharacterBase(171, 2, 6, bytes)) {
                fwprintf(stderr, L"selftest: compose failed\n"); return 3;
            }
            FILE* f = _wfopen(argv[i + 1], L"wb");
            if (!f) { fwprintf(stderr, L"selftest: cannot open output\n"); return 4; }
            fwrite(bytes.data(), 1, bytes.size(), f);
            fclose(f);
            wprintf(L"selftest: wrote %zu base bytes\n", bytes.size());
            struct Section { const CharFieldMap* map; const wchar_t* name; };
            static const Section sections[] = {
                {&kMap_Weapon, L"weapon"}, {&kMap_CostumeA, L"costumeA"},
                {&kMap_CostumeB, L"costumeB"}, {&kMap_Grocery, L"grocery"},
                {&kMap_Grocery2, L"grocery2"}, {&kMap_Gem, L"gem"},
                {&kMap_Quest, L"quest"}, {&kMap_AccessoryA, L"accessoryA"},
                {&kMap_AccessoryB, L"accessoryB"}, {&kMap_Skill1, L"skill1"},
                {&kMap_Skill2, L"skill2"},
            };
            for (size_t s = 0; s < sizeof(sections) / sizeof(sections[0]); ++s) {
                std::vector<unsigned char> child;
                if (!CacheDB_ComposeChildSection(171, *sections[s].map, child)) {
                    wprintf(L"selftest: section %s FAILED\n", sections[s].name);
                    continue;
                }
                wchar_t path[256];
                swprintf_s(path, L"analysis/cpp_%s.bin", sections[s].name);
                FILE* g = _wfopen(path, L"wb");
                if (g) { fwrite(child.data(), 1, child.size(), g); fclose(g); }
                wprintf(L"selftest: wrote %zu %s bytes\n", child.size(), sections[s].name);
            }
            return 0;
        }
    }
    int runMode = GetConsoleWindow() ? 2 : 0;
    if (runMode != 0) {
        for (int i = 1; i < argc; ++i) {
            const wchar_t* arg = argv[i];
            if (_wcsicmp(arg, L"--help") == 0) { PrintUsage(argv[0]); return 1; }
            if (_wcsicmp(arg, L"--text") == 0) { runMode = 1; continue; }
            if (_wcsicmp(arg, L"--window") == 0) { runMode = 2; continue; }
            const wchar_t* postfix = NULL;
            const wchar_t* confDir = NULL;
            if (_wcsicmp(arg, L"--install") == 0) {
                postfix = (i + 1 < argc) ? argv[i + 1] : NULL;
                confDir = (i + 2 < argc) ? argv[i + 2] : NULL;
                InstallService(L"BnS cached", postfix, confDir);
                return 0;
            }
            if (_wcsicmp(arg, L"--uninstall") == 0) {
                postfix = (i + 1 < argc) ? argv[i + 1] : NULL;
                UninstallService(L"BnS cached", postfix);
                return 0;
            }
            if (_wcsnicmp(arg, L"--conf", 6) == 0 && wcslen(arg) > 7) {
                g_pendingConfigPath = arg + 7;
                continue;
            }
            PrintUsage(argv[0]);
            return 1;
        }
    }
    CacheDaemon daemon;
    if (g_pendingConfigPath) daemon.SetConfigPath(g_pendingConfigPath);
    if (runMode == 0) { RunAsService(&daemon); return 0; }
    daemon.Run(runMode);
    return 0;
}

void PrintUsage(const wchar_t* exe) {
    wprintf(L"Usage: %s [<option>]\n", exe);
    wprintf(L"      --help\n        : this screen.\n");
    wprintf(L"      --version\n        : version.\n");
    wprintf(L"      --window\n        : window console mode. DEFAULT\n");
    wprintf(L"      --window-exitcmd\n        : window console mode and exit cmd\n");
    wprintf(L"      --text\n        : text console mode.\n");
    wprintf(L"      --install [<postfix>] [<confdir>]\n");
    wprintf(L"        : install service [with service name <postfix>] [with config dir <confdir>].\n");
    wprintf(L"      --uninstall [<postfix>]\n        : uninstall service [with service name <postfix>].\n");
}

bool InstallService(const wchar_t* serviceName, const wchar_t* postfix, const wchar_t* confDir) {
    wchar_t name[256], display[256], command[MAX_PATH * 2];
    _snwprintf_s(name, _countof(name), _TRUNCATE, L"%s%s", serviceName, postfix ? postfix : L"");
    _snwprintf_s(display, _countof(display), _TRUNCATE, L"Blade&Soul Cache Daemon%s", postfix ? postfix : L"");
    GetModuleFileNameW(NULL, command, (DWORD)_countof(command));
    if (confDir && *confDir) {
        wchar_t extra[MAX_PATH];
        _snwprintf_s(extra, _countof(extra), _TRUNCATE, L" --conf=%s", confDir);
        wcscat_s(command, _countof(command), extra);
    }
    SC_HANDLE mgr = OpenSCManagerW(NULL, NULL, SC_MANAGER_ALL_ACCESS);
    if (!mgr) { wprintf(L"OpenSCManager failed - %s\n", L"access denied"); return false; }
    SC_HANDLE svc = CreateServiceW(mgr, name, display, SERVICE_ALL_ACCESS, SERVICE_WIN32_OWN_PROCESS,
                                   SERVICE_AUTO_START, SERVICE_ERROR_NORMAL, command, NULL, NULL, NULL, NULL, NULL);
    if (!svc) { wprintf(L"CreateService failed - %s\n", L"error"); CloseServiceHandle(mgr); return false; }
    CloseServiceHandle(svc); CloseServiceHandle(mgr);
    wprintf(L"[%s] was registered.\n", name);
    return true;
}
bool UninstallService(const wchar_t* serviceName, const wchar_t* postfix) {
    wchar_t name[256];
    _snwprintf_s(name, _countof(name), _TRUNCATE, L"%s%s", serviceName, postfix ? postfix : L"");
    SC_HANDLE mgr = OpenSCManagerW(NULL, NULL, SC_MANAGER_ALL_ACCESS);
    if (!mgr) return false;
    SC_HANDLE svc = OpenServiceW(mgr, name, SERVICE_ALL_ACCESS);
    if (!svc) { CloseServiceHandle(mgr); return false; }
    SERVICE_STATUS status;
    if (ControlService(svc, SERVICE_CONTROL_STOP, &status)) {
        wprintf(L"Stopping [%s]...", name);
        while (status.dwCurrentState == SERVICE_START_PENDING) {
            Sleep(1000); wprintf(L"."); QueryServiceStatus(svc, &status);
        }
    }
    if (DeleteService(svc)) wprintf(L"[%s] was unregistered.\n", name);
    CloseServiceHandle(svc); CloseServiceHandle(mgr);
    return true;
}

} // namespace cached

int wmain(int argc, wchar_t** argv, wchar_t** envp) {
    return cached::DaemonMain(argc, argv, envp);
}
