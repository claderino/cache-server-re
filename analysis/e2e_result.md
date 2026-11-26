# E2E result (reconstructed CacheDaemon, 2026-11-26)

Command: `python C:\serverside_re\cache\tests\e2e\e2e_client.py 20301 20302`

```
PASS game hello reply (2, b'\x00\x00\x00\x00')
PASS game hello success fields b'\x00\x00\x00\x00'
PASS game hello version mismatch ack (3, b'\x03\x00')
PASS game invalid command handled (no crash)
PASS gate hello reply (2, b'y\x1e')
PASS economy ping relay reply (2, ...)
E2E RESULT: 6/6 PASS
```

Daemon PID 31220, config `C:\serverside_re\cache\run\config\cached.config.xml`,
database `BlGame01_RE` on `localhost\SQLEXPRESS`. Listen ports: 20301/20302.

Startup log excerpt (reconstructed):

```
2026/11/26-13:22:XX.XXX,Daemon.cpp,483,(debug),[cached], Starting, daemon: Blade&Soul Cache Daemon, version: 0.0.210.828, desc: Blade&Soul Cache Daemon
2026/11/26-13:22:XX.XXX,CacheDaemon.cpp,344,(debug),[cached], CacheDaemon::checkPublisher; succeeded to check publisher, publisher:garena, publisherCode:7
2026/11/26-13:22:XX.XXX,CacheDaemon.cpp,389,(debug),[cached], CacheDaemon::loadWorldConfig; succeeded to load world cluster, worldClusterId:7801
2026/11/26-13:22:XX.XXX,CacheDaemon.cpp,396,(debug),[cached], CacheDaemon::loadWorldConfig; succeeded to load world list, worldCount:1
2026/11/26-13:22:XX.XXX,CacheDaemon.cpp,332,(notice),[cached], CacheDaemon::initialize; daemon initialization success
2026/11/26-13:22:XX.XXX,CacheDaemon.cpp,432,(notice),[cached], CacheDaemon::initNetwork; opened gamed port successfully, portId:1, portNumber:20301
2026/11/26-13:22:XX.XXX,CacheDaemon.cpp,482,(notice),[cached], CacheDaemon::initNetwork; opened economy port successfully, portId:2, portNumber:20302
2026/11/26-13:22:XX.XXX,CacheDaemon.cpp,445,(notice),[cached], CacheDaemon::initNetwork; network initialization success
2026/11/26-13:22:XX.XXX,CacheDaemon.cpp,472,(notice),[cached], CacheDaemon::onStart; service ready
2026/11/26-13:22:XX.XXX,Daemon.cpp,530,(debug),[cached], start, daemon: Blade&Soul Cache Daemon, version: 0.0.210.828, loading time: 1156
```
