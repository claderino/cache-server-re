// Cross-module glue: defines the daemon-owned console pointer used by Daemon::Run.
#include "CacheDaemon.h"
#include "../BloodLib/Daemon.h"

namespace cached {
blood::Console* g_daemonConsole = NULL;
} // namespace cached
