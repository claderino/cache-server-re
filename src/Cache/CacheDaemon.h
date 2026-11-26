// CacheDaemon - process entry, CLI, service and the Daemon subclass.
// Original: CacheDaemon.cpp, Daemon.cpp, DaemonConfig.cpp, Publisher.cpp, WinServiceConsole.cpp.
// All service names, version strings and log strings are reproduced from the original binary.
#pragma once
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#include <wchar.h>
#include <stdint.h>

namespace cached {

// ---- packed configuration (the original's XML definition table) -------------------------------
#pragma pack(push, 4)
struct DaemonConfigData {
    const wchar_t* rootPath;            // root-path
    const wchar_t* logPath;             // log-path
    const char*    cert;                // cert (ANSI path to the ODBC cert file)
    uint64_t       alertSendAddress;    // alert-send-address
    int32_t        workerThread;        // worker-thread
    int32_t        dumpType;            // dump-type
    int32_t        gamedListenPort;     // gamed-listen-port
    int32_t        economyListenPort;   // economy-listen-port
    int32_t        maxPostCount;        // max-post-count
    int32_t        publisherCode;       // publisher -> numeric code
    const wchar_t* publisher;           // publisher
    int32_t        printCacheSyncDelayLog;
    int32_t        totalSyncDelayCheckTime;
    int32_t        dequeueDelayCheckTime;
    int32_t        dbSyncDelayCheckTime;
    int32_t        callbackDelayCheckTime;
    int32_t        printSyncPacketReceiptLog;
    int32_t        printPacketHandleDelayLog;
    int32_t        packetHandleDelayCheckTime;
};
#pragma pack(pop)

class DaemonConfig {
public:
    DaemonConfig();
    ~DaemonConfig();
    bool Load(const wchar_t* pathOrDir);
    void PrintAll() const;
    const DaemonConfigData* Data() const { return &data_; }
    DaemonConfigData* Data() { return &data_; }
private:
    DaemonConfig(const DaemonConfig&);
    DaemonConfig& operator=(const DaemonConfig&);
    DaemonConfigData data_;
    wchar_t* certWide_;
    wchar_t* pool_;
};

// ---- daemon base ------------------------------------------------------------------------------
class Daemon {
public:
    Daemon();
    virtual ~Daemon();
    virtual const wchar_t* GetServiceName() = 0;
    virtual const wchar_t* GetLogTag() = 0;
    virtual const wchar_t* GetName() = 0;
    virtual const wchar_t* GetDescription() = 0;
    virtual int GetTimerInterval();
    virtual int GetTimerMaxTime();
    virtual void PrintVersion() = 0;
    virtual bool InitLog() = 0;
    virtual bool SetStatus(int);
    virtual bool Initialize() = 0;
    virtual bool InitNetwork() = 0;
    virtual bool OnStart() = 0;
    virtual void Shutdown() = 0;
    virtual bool Reload(const wchar_t*, int) = 0;
    virtual bool Cooldown();

    static Daemon* Instance() { return instance_; }
    const wchar_t* Version() const { return version_; }
    DaemonConfig* Config() const { return config_; }
    void SetConfig(DaemonConfig* c) { config_ = c; }
    const wchar_t* ConfigPath() const { return configPath_; }
    void SetConfigPath(const wchar_t* p);
    const wchar_t* ExeDirectory() const { return exeDir_; }
    HANDLE StopEvent() const { return stopEvent_; }
    void RequestStop() { if (stopEvent_) SetEvent(stopEvent_); }
    void SetState(int s) { state_ = s; }

    void ReadVersion();
    bool Run(int runMode);
    void TimerLoop();
    void SelectNetworkAddresses();

protected:
    static Daemon* instance_;
    wchar_t version_[32];
    wchar_t configPath_[0x208];
    wchar_t exeDir_[MAX_PATH];
    wchar_t publicAddress_[20];
    wchar_t internalAddress_[20];
    wchar_t hostname_[256];
    DaemonConfig* config_;
    HANDLE stopEvent_;
    int state_;
};

// ---- application daemon -----------------------------------------------------------------------
class CacheDaemon : public Daemon {
public:
    CacheDaemon();
    virtual ~CacheDaemon();
    virtual const wchar_t* GetServiceName() override { return L"BnS cached"; }
    virtual const wchar_t* GetLogTag() override { return L"cached"; }
    virtual const wchar_t* GetName() override { return L"Blade&Soul Cache Daemon"; }
    virtual const wchar_t* GetDescription() override { return L"Blade&Soul Cache Daemon"; }
    virtual void PrintVersion() override;
    virtual bool InitLog() override;
    virtual bool Initialize() override;
    virtual bool InitNetwork() override;
    virtual bool OnStart() override;
    virtual void Shutdown() override;
    virtual bool Reload(const wchar_t*, int) override;

private:
    bool CheckPublisher();
    bool LoadWorldConfig();
    void InitChannelManagers();
    void* channelManager_;
};

// ---- CLI / process entry ----------------------------------------------------------------------
int DaemonMain(int argc, wchar_t** argv, wchar_t** envp);
void PrintUsage(const wchar_t* exe);
bool InstallService(const wchar_t* serviceName, const wchar_t* postfix, const wchar_t* confDir);
bool UninstallService(const wchar_t* serviceName, const wchar_t* postfix);

// ---- shared globals / helpers -----------------------------------------------------------------
extern CacheDaemon* g_daemon;
extern void* g_daemonTimerQueue;
extern int g_publisherCode;
extern bool g_printCacheSyncDelayLog;
extern bool g_printSyncPacketReceiptLog;
extern bool g_printPacketHandleDelayLog;
extern int g_totalSyncDelayCheckTime;
extern int g_dequeueDelayCheckTime;
extern int g_dbSyncDelayCheckTime;
extern int g_callbackDelayCheckTime;
extern int g_packetHandleDelayCheckTime;
extern int g_maxPostCount;

void LogLine(int level, const wchar_t* file, int line, const wchar_t* fmt, ...);

} // namespace cached
