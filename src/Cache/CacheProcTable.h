// Generated from analysis/decomp/db.c - all stored procedures used by the original.
#pragma once
#include <cstddef>

namespace cached {
struct ProcEntry { const char* name; const char* sql; };
extern const ProcEntry kProcTable[];
extern const size_t kProcTableCount;
const char* FindProcSql(const char* name);
}
