#pragma once

#include <memory>
#include <string>

namespace glance {

class Logger {
public:
    static void initialize();
    static void shutdown();

private:
    Logger() = default;
    static bool initialized_;
};

} // namespace glance
