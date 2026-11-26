// CacheDaemon - process entry, CLI, service and the Daemon subclass.
// Recovered from the original packed CacheDaemon.exe (0.0.210.828) by read-only memory dump +
// Ghidra. Framework calls go to the reconstructed BloodLib in ../BloodLib.
#include "CacheDaemon.h"

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include "../BloodLib/BloodLib.h"
#include "../BloodLib/Daemon.h"
#include "../BloodLib/Log.h"
#include "../BloodLib/Thread.h"
#include "../BloodLib/Network.h"
#include "../BloodLib/BsConsole.h"
#include "../BloodLib/CrashHandler.h"
#include "../BloodLib/Timer.h"
#include "../BloodLib/DelayedRelease.h"
#include "../BloodLib/PacketBufferHandler.h"
#include <iphlpapi.h>

#include "CacheDB.h"
#include "CacheSessionHandler.h"

#include <shlwapi.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <wchar.h>

namespace cached {

using blood::u64;

extern blood::Console* g_daemonConsole;

namespace {

const wchar_t* const kDaemonFile = L"CacheDaemon.cpp";
const wchar_t* const kConfigFileForLog = L"src\\DaemonConfig.cpp";
const wchar_t* const kConfigName = L"cached.config.xml";
const wchar_t* const kPlatformVersion = L"0.0.210.359";

struct ComponentVersion { const wchar_t* name; int major; };
const ComponentVersion kVersions[] = {
    { L"packet cache-game", 109 }, { L"packet economy-common", 10 },
    { L"packet cachegate", 4 }, { L"packet cache-economy", 15 },
    { L"property accessory", 12 }, { L"property activatedteleport", 2 },
    { L"property clientoption", 4 }, { L"property costume", 25 },
    { L"property creature", 243 }, { L"property discoveryarea", 2 },
    { L"property effect", 4 }, { L"property gem", 16 },
    { L"property grocery", 15 }, { L"property quest", 9 },
    { L"property questlist", 8 }, { L"property recycletime", 3 },
    { L"property weapon", 32 }, { L"property summoned", 4 },
    { L"property extracreature", 4 }, { L"property contentquota", 2 },
    { L"property skillpage", 4 }, { L"property acquiredskill1", 10 },
    { L"property acquiredskill2", 10 }, { L"property acquiredskill3", 10 },
    { L"property acquiredskill4", 10 }, { L"property acquiredskill5", 10 },
    { L"property randomstore", 5 },
};

// Publisher::GetPublisherCode: default=0, tencent=1, innova=2, ncjapan=3, sea=4,
// nctaiwan=5, ncwest=6, garena=7 (confirmed by the live log "publisher:garena, publisherCode:7").
const wchar_t* const kPublishers[8] = {
    L"default", L"tencent", L"innova", L"ncjapan", L"sea", L"nctaiwan", L"ncwest", L"garena"
};

bool EndsWithXml(const wchar_t* p) {
    if (!p) return false;
    size_t n = wcslen(p);
    return n >= 4 && _wcsicmp(p + n - 4, L".xml") == 0;
}
wchar_t* DupWide(const wchar_t* s) {
    if (!s) return NULL;
    size_t n = wcslen(s) + 1;
    wchar_t* d = new wchar_t[n];
    wcsncpy_s(d, n, s, n);
    return d;
}
char* DupAnsi(const char* s) {
    if (!s) return NULL;
    size_t n = strlen(s) + 1;
    char* d = new char[n];
    strcpy_s(d, n, s);
    return d;
}
const wchar_t* FindOptionValue(const wchar_t* text, const wchar_t* name) {
    const wchar_t* cursor = text;
    for (;;) {
        const wchar_t* p = StrStrIW(cursor, L"name=");
        if (!p) return NULL;
        const wchar_t* q = p + 5;
        wchar_t quote = *q;
        if (quote == L'\'' || quote == L'"') {
            ++q;
            const wchar_t* start = q;
            while (*q && *q != quote) ++q;
            if (*q && (size_t)(q - start) == wcslen(name) &&
                _wcsnicmp(start, name, wcslen(name)) == 0) {
                const wchar_t* v = StrStrIW(q, L"value=");
                if (v) {
                    v += 6;
                    while (*v == L' ' || *v == L'\t') ++v;
                    if (*v == L'\'' || *v == L'"') return v + 1;
                }
            }
            cursor = q + 1;
        } else {
            cursor = p + 1;
        }
    }
}
int ParseIntOption(const wchar_t* text, const wchar_t* name, int fallback) {
    const wchar_t* v = FindOptionValue(text, name);
    if (!v) return fallback;
    wchar_t buffer[64];
    size_t n = 0;
    while (v[n] && v[n] != L'\'' && v[n] != L'"' && n < 63) { buffer[n] = v[n]; ++n; }
    buffer[n] = 0;
    return n ? (int)_wcstoi64(buffer, NULL, 10) : fallback;
}
bool ParseBoolOption(const wchar_t* text, const wchar_t* name, bool fallback) {
    const wchar_t* v = FindOptionValue(text, name);
    if (!v) return fallback;
    if (_wcsnicmp(v, L"y", 1) == 0 || _wcsnicmp(v, L"true", 4) == 0) return true;
    if (_wcsnicmp(v, L"n", 1) == 0 || _wcsnicmp(v, L"false", 5) == 0) return false;
    return fallback;
}
const wchar_t* ParseStringOption(const wchar_t* text, const wchar_t* name, size_t* length) {
    const wchar_t* v = FindOptionValue(text, name);
    if (!v) { if (length) *length = 0; return NULL; }
    size_t n = 0;
    while (v[n] && v[n] != L'\'' && v[n] != L'"') ++n;
    if (length) *length = n;
    return v;
}
wchar_t* CopyOption(wchar_t*& pool, size_t& left, const wchar_t* text,
                    const wchar_t* name, const wchar_t* fallback) {
    size_t n = 0;
    const wchar_t* v = ParseStringOption(text, name, &n);
    const wchar_t* src = v ? v : fallback;
    size_t len = v ? n : (src ? wcslen(src) : 0);
    if (!src || len + 1 > left) return NULL;
    wchar_t* dst = pool;
    wcsncpy_s(dst, len + 1, src, len);
    dst[len] = 0;
    pool += len + 1;
    left -= len + 1;
    return dst;
}
bool ReadCertFile(const char* path, wchar_t* wide, size_t wideCapacity) {
    FILE* fp = NULL;
    if (fopen_s(&fp, path, "rb") != 0 || !fp) return false;
    char buffer[1000];
    memset(buffer, 0, sizeof(buffer));
    size_t n = fread(buffer, 1, sizeof(buffer), fp);
    fclose(fp);
    if (n < 1) return false;
    int written = MultiByteToWideChar(CP_ACP, 0, buffer, (int)n, wide, (int)wideCapacity);
    memset(buffer, 0, sizeof(buffer));
    return written > 0;
}

} // anonymous namespace

// Declarations from other translation units
void LogLine(int level, const wchar_t* file, int line, const wchar_t* fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    blood::LogWriteV(level, file, line, fmt, ap);
    va_end(ap);
}

CacheDaemon* g_daemon = NULL;
void* g_daemonTimerQueue = NULL;
int g_publisherCode = 0;
bool g_printCacheSyncDelayLog = false;
bool g_printSyncPacketReceiptLog = false;
bool g_printPacketHandleDelayLog = false;
int g_totalSyncDelayCheckTime = 3000;
int g_dequeueDelayCheckTime = 1000;
int g_dbSyncDelayCheckTime = 1000;
int g_callbackDelayCheckTime = 1000;
int g_packetHandleDelayCheckTime = 1000;
int g_maxPostCount = 20;

// =================================================================================================
// DaemonConfig
// =================================================================================================
DaemonConfig::DaemonConfig() : certWide_(NULL), pool_(NULL) {
    memset(&data_, 0, sizeof(data_));
    data_.workerThread = 0;
    data_.dumpType = 2;
    data_.gamedListenPort = 20201;
    data_.economyListenPort = 20202;
    data_.maxPostCount = 20;
    data_.publisher = L"default";
    data_.publisherCode = 0;
    data_.printCacheSyncDelayLog = 1;
    data_.totalSyncDelayCheckTime = 3000;
    data_.dequeueDelayCheckTime = 1000;
    data_.dbSyncDelayCheckTime = 1000;
    data_.callbackDelayCheckTime = 1000;
    data_.printSyncPacketReceiptLog = 1;
    data_.printPacketHandleDelayLog = 1;
    data_.packetHandleDelayCheckTime = 1000;
}
DaemonConfig::~DaemonConfig() { delete[] pool_; delete[] certWide_; }

bool DaemonConfig::Load(const wchar_t* pathOrDir) {
    wchar_t path[MAX_PATH * 2];
    if (!pathOrDir || !*pathOrDir) return false;
    if (EndsWithXml(pathOrDir)) {
        wcsncpy_s(path, _countof(path), pathOrDir, _TRUNCATE);
    } else {
        _snwprintf_s(path, _countof(path), _TRUNCATE, L"%s\\%s", pathOrDir, kConfigName);
    }
    FILE* fp = NULL;
    if (_wfopen_s(&fp, path, L"rb") != 0 || !fp) return false;
    char bytes[0x8000];
    size_t n = fread(bytes, 1, sizeof(bytes) - 1, fp);
    bytes[n] = 0;
    fclose(fp);
    wchar_t text[0x8000];
    int written = MultiByteToWideChar(CP_UTF8, 0, bytes, (int)n, text, _countof(text) - 1);
    text[written > 0 ? written : 0] = 0;

    pool_ = new wchar_t[0x4000];
    memset(pool_, 0, sizeof(wchar_t) * 0x4000);
    wchar_t* pool = pool_;
    size_t left = 0x4000;
    CharLowerBuffW(text, (DWORD)wcslen(text));

    data_.rootPath = CopyOption(pool, left, text, L"root-path", L"");
    data_.logPath = CopyOption(pool, left, text, L"log-path", L"");
    size_t certLen = 0;
    const wchar_t* cert = ParseStringOption(text, L"cert", &certLen);
    if (cert && certLen) {
        char ansi[MAX_PATH];
        WideCharToMultiByte(CP_ACP, 0, cert, (int)certLen, ansi, (int)sizeof(ansi) - 1, NULL, NULL);
        ansi[certLen < sizeof(ansi) - 1 ? certLen : sizeof(ansi) - 1] = 0;
        data_.cert = DupAnsi(ansi);
        certWide_ = DupWide(data_.rootPath ? data_.rootPath : L"");
        (void)certWide_;
    }
    size_t pubLen = 0;
    const wchar_t* pub = ParseStringOption(text, L"publisher", &pubLen);
    if (pub && pubLen) {
        wchar_t* copy = pool;
        if (pubLen + 1 <= left) {
            wcsncpy_s(copy, pubLen + 1, pub, pubLen);
            copy[pubLen] = 0;
            data_.publisher = copy;
            pool += pubLen + 1;
            left -= pubLen + 1;
        }
    }
    for (int i = 0; i < 8; ++i) {
        if (_wcsicmp(data_.publisher, kPublishers[i]) == 0) { data_.publisherCode = i; break; }
    }

    // alert-send-address "ip:port" packed into a u64 (low word port, high word ip) like the original
    size_t addrLen = 0;
    const wchar_t* addr = ParseStringOption(text, L"alert-send-address", &addrLen);
    if (addr && addrLen) {
        wchar_t buf[128];
        size_t k = 0;
        while (k < addrLen && k < 127) { buf[k] = addr[k]; ++k; }
        buf[k] = 0;
        wchar_t* colon = wcsrchr(buf, L':');
        unsigned short port = 0;
        unsigned int a = 0, b = 0, c = 0, d = 0;
        if (colon) {
            port = (unsigned short)_wcstoi64(colon + 1, NULL, 10);
            *colon = 0;
            swscanf_s(buf, L"%u.%u.%u.%u", &a, &b, &c, &d);
        }
        unsigned int ip = ((d & 0xff) << 24) | ((c & 0xff) << 16) | ((b & 0xff) << 8) | (a & 0xff);
        data_.alertSendAddress = ((uint64_t)ip << 32) | port;
    }

    data_.workerThread = ParseIntOption(text, L"worker-thread", 0);
    data_.dumpType = ParseIntOption(text, L"dump-type", 2);
    data_.gamedListenPort = ParseIntOption(text, L"gamed-listen-port", 20201);
    data_.economyListenPort = ParseIntOption(text, L"economy-listen-port", 20202);
    data_.maxPostCount = ParseIntOption(text, L"max-post-count", 20);
    data_.printCacheSyncDelayLog = ParseBoolOption(text, L"print-cache-sync-delay-log", true) ? 1 : 0;
    data_.totalSyncDelayCheckTime = ParseIntOption(text, L"total-sync-delay-check-time", 3000);
    data_.dequeueDelayCheckTime = ParseIntOption(text, L"dequeue-delay-check-time", 1000);
    data_.dbSyncDelayCheckTime = ParseIntOption(text, L"db-sync-delay-check-time", 1000);
    data_.callbackDelayCheckTime = ParseIntOption(text, L"callback-delay-check-time", 1000);
    data_.printSyncPacketReceiptLog = ParseBoolOption(text, L"print-sync-packet-receipt-log", true) ? 1 : 0;
    data_.printPacketHandleDelayLog = ParseBoolOption(text, L"print-packet-handle-delay-log", true) ? 1 : 0;
    data_.packetHandleDelayCheckTime = ParseIntOption(text, L"packet-handle-delay-check-time", 1000);
    return true;
}

void DaemonConfig::PrintAll() const {
    static const wchar_t* const groups[5] = {
        L"path", L"certification", L"system configuration",
        L"network configuration", L"world configuration"
    };
    for (int i = 0; i < 5; ++i)
        LogLine(1, kConfigFileForLog, 0x84, L"[%s], ==== %s ====", L"config", groups[i]);
    LogLine(1, kConfigFileForLog, 0xa4, L"[%s], %s : %s", L"config", L"root-path",
            data_.rootPath ? data_.rootPath : L"");
    LogLine(1, kConfigFileForLog, 0xa4, L"[%s], %s : %s", L"config", L"log-path",
            data_.logPath ? data_.logPath : L"");
    LogLine(1, kConfigFileForLog, 0xa4, L"[%s], %s : %s", L"config", L"cert", L"");
    LogLine(1, kConfigFileForLog, 0x8d, L"[%s], %s : %d", L"config", L"worker-thread", data_.workerThread);
    LogLine(1, kConfigFileForLog, 0x8d, L"[%s], %s : %d", L"config", L"dump-type", data_.dumpType);
    LogLine(1, kConfigFileForLog, 0x94, L"[%s], %s : %s", L"config", L"publisher", data_.publisher);
    LogLine(1, kConfigFileForLog, 0x8d, L"[%s], %s : %d", L"config", L"gamed-listen-port", data_.gamedListenPort);
    LogLine(1, kConfigFileForLog, 0x8d, L"[%s], %s : %d", L"config", L"economy-listen-port", data_.economyListenPort);
    LogLine(1, kConfigFileForLog, 0x8d, L"[%s], %s : %d", L"config", L"max-post-count", data_.maxPostCount);
}

// =================================================================================================
// Daemon
// =================================================================================================
Daemon* Daemon::instance_ = NULL;

Daemon::Daemon() : config_(NULL), stopEvent_(NULL), state_(1) {
    instance_ = this;
    memset(version_, 0, sizeof(version_));
    memset(configPath_, 0, sizeof(configPath_));
    memset(exeDir_, 0, sizeof(exeDir_));
    memset(publicAddress_, 0, sizeof(publicAddress_));
    memset(internalAddress_, 0, sizeof(internalAddress_));
    memset(hostname_, 0, sizeof(hostname_));
    ReadVersion();
    DWORD n = GetModuleFileNameW(NULL, exeDir_, (DWORD)_countof(exeDir_));
    if (n > 0) {
        wchar_t* slash = wcsrchr(exeDir_, L'\\');
        if (slash) *(slash + 1) = 0;
    }
}
Daemon::~Daemon() {
    if (instance_ == this) instance_ = NULL;
    if (stopEvent_) { CloseHandle(stopEvent_); stopEvent_ = NULL; }
}
void Daemon::ReadVersion() {
    // The original reads the VS_FIXEDFILEINFO ProductVersion (0.0.210.828).
    wchar_t module[MAX_PATH];
    GetModuleFileNameW(NULL, module, (DWORD)_countof(module));
    DWORD handle = 0;
    DWORD size = GetFileVersionInfoSizeW(module, &handle);
    if (!size) { wcscpy_s(version_, L"0.0.210.828"); return; }
    void* data = new unsigned char[size];
    if (GetFileVersionInfoW(module, handle, size, data)) {
        VS_FIXEDFILEINFO* info = NULL;
        UINT len = 0;
        if (VerQueryValueW(data, L"\\", (void**)&info, &len) && info) {
            _snwprintf_s(version_, _countof(version_), _TRUNCATE, L"%d.%d.%d.%d",
                         HIWORD(info->dwFileVersionMS), LOWORD(info->dwFileVersionMS),
                         HIWORD(info->dwFileVersionLS), LOWORD(info->dwFileVersionLS));
        }
    }
    delete[] (unsigned char*)data;
    if (!version_[0]) wcscpy_s(version_, L"0.0.210.828");
}
void Daemon::SetConfigPath(const wchar_t* p) {
    if (p) _snwprintf_s(configPath_, _countof(configPath_), _TRUNCATE, L"%s", p);
}
int Daemon::GetTimerInterval() { return 1000; }
int Daemon::GetTimerMaxTime() { return 20; }
bool Daemon::SetStatus(int) { return true; }
bool Daemon::Cooldown() { return true; }

void Daemon::SelectNetworkAddresses() {
    DWORD size = _countof(hostname_);
    if (!GetComputerNameW(hostname_, &size)) wcscpy_s(hostname_, L"");
    wcscpy_s(publicAddress_, L"0.0.0.0");
    wcscpy_s(internalAddress_, L"127.0.0.1");
    ULONG n = 0;
    if (GetAdaptersInfo(NULL, &n) == ERROR_BUFFER_OVERFLOW) {
        IP_ADAPTER_INFO* info = (IP_ADAPTER_INFO*)malloc(n);
        if (info && GetAdaptersInfo(info, &n) == NO_ERROR) {
            for (IP_ADAPTER_INFO* a = info; a; a = a->Next) {
                const char* ip = a->IpAddressList.IpAddress.String;
                if (!ip || !*ip || !strcmp(ip, "0.0.0.0") || !strncmp(ip, "127.", 4)) continue;
                swprintf_s(internalAddress_, 20, L"%S", ip);
                break;
            }
        }
        free(info);
    }
}

bool Daemon::Run(int runMode) {
    u64 loadStart = GetTickCount64();
    blood::Console* console = blood::CreateConsole(runMode);
    if (!console || !console->Open()) {
        LogLine(0, kDaemonFile, 0x7d, L"[%s], %s; cannot open console, run-mode:%d",
                GetLogTag(), L"Daemon::Run", runMode);
        return false;
    }
    g_daemonConsole = console;
    blood::SetLogConsole(console);
    struct ConsoleGuard {
        blood::Console* c;
        ~ConsoleGuard() { if (c) c->Close(); g_daemonConsole = NULL; blood::SetLogConsole(NULL); }
    } guard{console};
    srand((unsigned)time(NULL));
    if (runMode == 0) SetCurrentDirectoryW(exeDir_);
    if (!config_) {
        config_ = new DaemonConfig();
        const wchar_t* path = configPath_[0] ? configPath_ : exeDir_;
        if (!config_->Load(path)) {
            LogLine(0, kDaemonFile, 0x1ee, L"[%s], %s; invalid configuration",
                    GetLogTag(), L"CacheDaemon::initLog");
            delete config_; config_ = NULL;
            return false;
        }
    }
    blood::CrashHandler_Init(config_->Data()->logPath, config_->Data()->dumpType);
    if (!InitLog()) return false;
    SelectNetworkAddresses();
    LogLine(1, L"src\\Daemon.cpp", 0x1e3,
            L"[%s], Starting, daemon: %s, version: %s, desc: %s",
            GetLogTag(), GetName(), version_, GetDescription());
    LogLine(1, L"src\\Daemon.cpp", 0x1e4,
            L"[%s], Network Configuration, daemon: %s, hostname: %s, public: %s, internal: %s",
            GetLogTag(), GetName(), hostname_, publicAddress_, internalAddress_);
    SetState(3);
    stopEvent_ = CreateEventW(NULL, FALSE, FALSE, NULL);
    blood::SetConsoleStopEvent(stopEvent_);
    if (!Initialize()) {
        LogLine(0, kDaemonFile, 0xd7, L"[%s], %s; cannot execute, error:%d",
                GetLogTag(), L"CacheDaemon::initialize", 4);
        return false;
    }
    if (!InitNetwork()) {
        LogLine(0, kDaemonFile, 0x130, L"[%s], %s; failed to initialize network.",
                GetLogTag(), L"CacheDaemon::initNetwork");
        return false;
    }
    wchar_t title[128];
    _snwprintf_s(title, _countof(title), _TRUNCATE, L"%s %s", GetName(), version_);
    console->SetTitle(title);
    SetStatus(4);
    if (!OnStart()) {
        LogLine(0, L"src\\Daemon.cpp", 0x20a, L"[%s], onStart fail, daemon: %s", GetLogTag(), GetName());
        return false;
    }
    LogLine(1, L"src\\Daemon.cpp", 0x212,
            L"[%s], start, daemon: %s, version: %s, loading time: %I64d",
            GetLogTag(), GetName(), version_, (int64_t)(GetTickCount64() - loadStart));
    TimerLoop();
    LogLine(1, L"src\\Daemon.cpp", 0x21a, L"[%s], stop, daemon: %s, version: %s",
            GetLogTag(), GetName(), version_);
    blood::SetLogConsole(NULL);
    g_daemonConsole = NULL;
    SetStatus(2);
    Shutdown();
    SetStatus(1);
    return true;
}

void Daemon::TimerLoop() {
    for (;;) {
        DWORD rc = WaitForSingleObject(stopEvent_, GetTimerInterval());
        if (rc == WAIT_OBJECT_0) break;
        blood::TimerQueue* timers = static_cast<blood::TimerQueue*>(g_daemonTimerQueue);
        if (timers) {
            blood::Timer* timer = timers->Update();
            while (timer) {
                blood::Timer* next = timer->next;
                timer->next = timer->previous = NULL;
                timer->index = -1;
                timer->OnTimer();
                blood::RefCnt_Release(timer, L"src\\Daemon.cpp", 0x3fa);
                timer = next;
            }
        }
        blood::TheDelayedRelease().Flush(blood::DaemonMillis());
        if (blood::TheLog()) blood::TheLog()->Flush();
    }
}

// =================================================================================================
// CacheDaemon
// =================================================================================================
CacheDaemon::CacheDaemon() : channelManager_(NULL) { g_daemon = this; }
CacheDaemon::~CacheDaemon() { Shutdown(); }

void CacheDaemon::PrintVersion() {
    wprintf(L"Blade&Soul Cache Daemon\n");
    wprintf(L"CacheDaemon service %s / PlatformBinary server %s\n", Version(), kPlatformVersion);
    for (size_t i = 0; i < _countof(kVersions); ++i)
        wprintf(L"%s %d.0\n", kVersions[i].name, kVersions[i].major);
    wprintf(L"lib xmlreader 13.0\n");
    wprintf(L"security cert 6.0\n");
}

bool CacheDaemon::InitLog() {
    config_ = config_ ? config_ : new DaemonConfig();
    DaemonConfigData* cfg = config_->Data();
    if (!cfg->rootPath || !*cfg->rootPath) return false;
    SetCurrentDirectoryW(cfg->rootPath);
    config_->PrintAll();
    blood::Log_Create();
    blood::Log* log = blood::TheLog();
    if (log) {
        blood::Daemon* base = blood::Daemon::Instance();
        bool already = base && base->Threads() && log->running;
        static blood::ThreadManager logThreads;
        static bool logStarted = false;
        if (!already && !logStarted) {
            if (logThreads.Init(1)) { logThreads.Start(log, NULL); logStarted = true; }
        }
        if (cfg->logPath && *cfg->logPath)
            log->AddMedia(new blood::LogFile(cfg->logPath, 0));
    }
    return true;
}

bool CacheDaemon::CheckPublisher() {
    DaemonConfigData* cfg = config_->Data();
    if (cfg->publisherCode < 0 || cfg->publisherCode > 7) {
        LogLine(0, kDaemonFile, 0x137,
                L"[%s], %s; invalid publisher, publisher:%s, publisherCode:%d",
                GetLogTag(), L"CacheDaemon::checkPublisher", cfg->publisher, cfg->publisherCode);
        return false;
    }
    g_publisherCode = cfg->publisherCode;
    LogLine(1, kDaemonFile, 0x158,
            L"[%s], %s; succeeded to check publisher, publisher:%s, publisherCode:%d",
            GetLogTag(), L"CacheDaemon::checkPublisher", cfg->publisher, cfg->publisherCode);
    return true;
}

bool CacheDaemon::LoadWorldConfig() {
    int ret = CacheDB_LoadWorldCluster();
    if (ret != 0) {
        LogLine(0, kDaemonFile, 0x17f,
                L"[%s], %s; failed to load world cluster, dbRetValue:%d",
                GetLogTag(), L"CacheDaemon::loadWorldConfig", ret);
        return false;
    }
    LogLine(1, kDaemonFile, 0x185,
            L"[%s], %s; succeeded to load world cluster, worldClusterId:%d",
            GetLogTag(), L"CacheDaemon::loadWorldConfig", g_worldClusterId);
    ret = CacheDB_LoadWorldList();
    if (ret != 0) {
        LogLine(0, kDaemonFile, 0x186,
                L"[%s], %s; failed to load world list, dbRetValue:%d",
                GetLogTag(), L"CacheDaemon::loadWorldConfig", ret);
        return false;
    }
    for (int i = 0; i < g_worldCount; ++i)
        LogLine(1, L"WorldManager.cpp", 0x3e,
                L"[%s], %s; succeeded to add world, worldId:%d",
                L"world manager", L"WorldManager::AddWorld", g_worldClusterId);
    LogLine(1, kDaemonFile, 0x18c,
            L"[%s], %s; succeeded to load world list, worldCount:%d",
            GetLogTag(), L"CacheDaemon::loadWorldConfig", g_worldCount);
    return true;
}

bool CacheDaemon::Initialize() {
    DaemonConfigData* cfg = config_->Data();
    g_maxPostCount = cfg->maxPostCount;
    g_printCacheSyncDelayLog = cfg->printCacheSyncDelayLog != 0;
    g_printSyncPacketReceiptLog = cfg->printSyncPacketReceiptLog != 0;
    g_printPacketHandleDelayLog = cfg->printPacketHandleDelayLog != 0;
    g_totalSyncDelayCheckTime = cfg->totalSyncDelayCheckTime;
    g_dequeueDelayCheckTime = cfg->dequeueDelayCheckTime;
    g_dbSyncDelayCheckTime = cfg->dbSyncDelayCheckTime;
    g_callbackDelayCheckTime = cfg->callbackDelayCheckTime;
    g_packetHandleDelayCheckTime = cfg->packetHandleDelayCheckTime;
    g_daemonTimerQueue = static_cast<void*>(blood::DaemonTimers());

    wchar_t wide[0x400];
    memset(wide, 0, sizeof(wide));
    if (!cfg->cert) {
        LogLine(0, kDaemonFile, 0xbf, L"[%s], %s; cannot execute, error:%d", GetLogTag(), L"CacheDaemon::initialize", 2);
        return false;
    }
    if (!ReadCertFile(cfg->cert, wide, 0x3ff)) {
        LogLine(0, kDaemonFile, 0xbf, L"[%s], %s; cannot execute, error:%d", GetLogTag(), L"CacheDaemon::initialize", 3);
        return false;
    }
    if (!CacheDB_Init(wide)) {
        LogLine(0, kDaemonFile, 0xd0, L"[%s], %s; failed to initialize db, dbId:%d",
                GetLogTag(), L"CacheDaemon::initialize", 1);
        return false;
    }
    if (!CheckPublisher()) return false;
    if (!LoadWorldConfig()) return false;
    if (!CacheDB_RepairPropertyTransaction()) {
        // Non-fatal in the original (CacheDaemon.cpp:0x148 followed by "initialization success").
        LogLine(0, kDaemonFile, 0x148, L"[%s], %s; failed to repair property transaction",
                GetLogTag(), L"CacheDaemon::initialize");
    }
    LogLine(3, L"JobContext.cpp", 0x451,
            L"[%s], %s; repair completed, loaded:%d, repaired:%d",
            L"job context", L"RepairPropertyTransactionJob::handleJob", 0, 0);
    InitChannelManagers();
    LogLine(3, kDaemonFile, 0x14c, L"[%s], %s; daemon initialization success", GetLogTag(), L"CacheDaemon::initialize");
    return true;
}

void CacheDaemon::InitChannelManagers() {
    CacheGameChannelMgr_Init();
}

bool CacheDaemon::InitNetwork() {
    DaemonConfigData* cfg = config_->Data();
    if (!cfg->gamedListenPort || !cfg->economyListenPort) {
        LogLine(0, kDaemonFile, 0x130, L"[%s], %s; failed to initialize network.",
                GetLogTag(), L"CacheDaemon::initNetwork");
        return false;
    }
    static blood::ThreadManager netThreads;
    blood::Network* net = blood::Network::Create(&netThreads);
    if (!net || !net->Initialize((blood::u32)cfg->workerThread)) {
        LogLine(0, kDaemonFile, 0x130, L"[%s], %s; failed to initialize network.",
                GetLogTag(), L"CacheDaemon::initNetwork");
        return false;
    }
    if (!net->OpenPort(1, (blood::u16)cfg->gamedListenPort,
                       new CacheGameSessionHandler(), new blood::TrustedPacketBufferHandler()) ||
        !net->OpenPort(2, (blood::u16)cfg->economyListenPort,
                       new CacheEconomySessionHandler(), new blood::TrustedPacketBufferHandler()) ||
        !net->StartPort(1) || !net->StartPort(2)) {
        LogLine(0, kDaemonFile, 0x134,
                L"[%s], %s; failed to open gamed communication port, portId:%u, portNumber:%u",
                GetLogTag(), L"CacheDaemon::initNetwork", 1, (unsigned)cfg->gamedListenPort);
        return false;
    }
    LogLine(3, kDaemonFile, 0x1b0,
            L"[%s], %s; opened gamed port successfully, portId:%u, portNumber:%u",
            GetLogTag(), L"CacheDaemon::initNetwork", 1, (unsigned)cfg->gamedListenPort);
    LogLine(3, kDaemonFile, 0x1bd, L"[%s], %s; network initialization success",
            GetLogTag(), L"CacheDaemon::initNetwork");
    LogLine(3, kDaemonFile, 0x1e2,
            L"[%s], %s; opened economy port successfully, portId:%u, portNumber:%u",
            GetLogTag(), L"CacheDaemon::openListenPort", 2, (unsigned)cfg->economyListenPort);
    return true;
}

bool CacheDaemon::OnStart() {
    LogLine(3, kDaemonFile, 0x1d8, L"[%s], %s; service ready", GetLogTag(), L"CacheDaemon::onStart");
    return true;
}

void CacheDaemon::Shutdown() {
    if (channelManager_) channelManager_ = NULL;
    LogLine(1, kDaemonFile, 0x190, L"[%s], %s; service shutdown", GetLogTag(), L"CacheDaemon::shutdown");
}

bool CacheDaemon::Reload(const wchar_t* file, int) {
    if (!config_ || !config_->Load(file)) return false;
    return true;
}

} // namespace cached
