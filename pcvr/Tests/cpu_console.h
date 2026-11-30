#pragma once
#include <cstdlib>
struct CpuConsole29{CpuConsole29(){_set_error_mode(_OUT_TO_STDERR);_set_abort_behavior(0,_WRITE_ABORT_MSG|_CALL_REPORTFAULT);}};
inline CpuConsole29 cpuConsole29;
