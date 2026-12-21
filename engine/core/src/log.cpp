#include "ember/core/log.h"

#include <cstdio>

namespace ember::log {

void write(Level level, std::string_view message) {
    const char* tag = "INFO ";
    std::FILE* out = stdout;
    switch (level) {
        case Level::Info:
            break;
        case Level::Warn:
            tag = "WARN ";
            break;
        case Level::Error:
            tag = "ERROR";
            out = stderr;
            break;
    }
    std::fprintf(out, "[%s] %.*s\n", tag, static_cast<int>(message.size()), message.data());
}

}  // namespace ember::log
