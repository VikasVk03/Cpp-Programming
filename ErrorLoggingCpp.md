# how i can make error log more informative when cpp program is executed and it got error .. like adding color or something that make error more easy to identify and debug

You can make C++ error logs much more informative and easier to debug by creating a colorful logging system with different log levels, timestamps, file names, line numbers, and error descriptions.

I recommend building a small custom logger rather than using `std::cout` and `std::cerr` everywhere.

## 1. What a good error log should look like

Imagine your program encounters an error. Instead of this:

text

```text
Error: Failed to open file
```

You could get something like this:

APPLICATION LOG

ERROR

\[2026-11-14 13:11:24\]

## ✖ ERROR: File operation failed

Message: Unable to open config.json

File: src/config.cpp

Line: 42

Function: loadConfig()

POSSIBLE CAUSE

Configuration file does not exist or permission was denied.

## 2. Create a simple colorful C++ logger

Here is a reusable implementation.

cpp

```cpp

#include <iostream>
#include <string>
#include <chrono>
#include <iomanip>
#include <sstream>

#ifdef _WIN32
#include <windows.h>
#endif

namespace Logger {

    enum class Level {
        INFO,
        WARNING,
        ERROR,
        DEBUG,
        SUCCESS
    };

    inline const char* color(Level level) {
        switch (level) {
            case Level::INFO:    return "\033[36m"; // Cyan
            case Level::WARNING: return "\033[33m"; // Yellow
            case Level::ERROR:   return "\033[31m"; // Red
            case Level::DEBUG:   return "\033[35m"; // Magenta
            case Level::SUCCESS: return "\033[32m"; // Green
        }
        return "\033[0m";
    }

    inline const char* label(Level level) {
        switch (level) {
            case Level::INFO:    return "INFO";
            case Level::WARNING: return "WARNING";
            case Level::ERROR:   return "ERROR";
            case Level::DEBUG:   return "DEBUG";
            case Level::SUCCESS: return "SUCCESS";
        }
        return "UNKNOWN";
    }

    inline void log(
        Level level,
        const std::string& message,
        const char* file,
        int line,
        const char* function
    ) {
        using namespace std::chrono;

        auto now = system_clock::now();
        auto time = system_clock::to_time_t(now);

        std::tm tm{};

    #ifdef _WIN32
        localtime_s(&tm, &time);
    #else
        localtime_r(&time, &tm);
    #endif

        std::cout << color(level)
                  << "[" << std::put_time(&tm, "%H:%M:%S") << "] "
                  << "[" << label(level) << "] "
                  << "\033[0m"
                  << message << '\n';

        if (level == Level::ERROR) {
            std::cout << "  File: " << file << '\n'
                      << "  Line: " << line << '\n'
                      << "  Function: " << function << '\n';
        }
    }
}

// Convenient macros
#define LOG_INFO(msg) \
    Logger::log(Logger::Level::INFO, msg, __FILE__, __LINE__, __func__)

#define LOG_WARNING(msg) \
    Logger::log(Logger::Level::WARNING, msg, __FILE__, __LINE__, __func__)

#define LOG_ERROR(msg) \
    Logger::log(Logger::Level::ERROR, msg, __FILE__, __LINE__, __func__)

#define LOG_DEBUG(msg) \
    Logger::log(Logger::Level::DEBUG, msg, __FILE__, __LINE__, __func__)

#define LOG_SUCCESS(msg) \
    Logger::log(Logger::Level::SUCCESS, msg, __FILE__, __LINE__, __func__)
```

## 3. How to use it

cpp

```cpp
int main() {

    LOG_INFO("Application started");

    LOG_DEBUG("Loading configuration");

    LOG_WARNING("Configuration file missing, using defaults");

    LOG_ERROR("Database connection failed");

    LOG_SUCCESS("Application initialized successfully");

    return 0;
}
```

## 4. Different log levels and their colors

INFO

Normal application activity

SUCCESS

Operation completed successfully

WARNING

Something unusual happened

ERROR

Operation failed

DEBUG

Detailed debugging information

## 5. Other improvements worth adding

Once you have the basic logger, consider these features:

| Feature | Why it's useful |
| --- | --- |
| Timestamps | Know exactly when errors occurred |
| File and line | Jump directly to the problematic code |
| Function name | Identify where the error originated |
| Stack traces | Understand the execution path |
| Log files | Keep logs after the program exits |
| Exception details | Capture `std::exception::what()` |
| Log levels | Filter debug messages from production logs |
| Terminal colors | Identify errors instantly |

## 6. Libraries worth checking out

If you want something more professional, these are excellent C++ logging libraries:

- spdlog – Fast, supports colored console output, file logging, timestamps, and log levels. [GitHub](<https://github.com/gabime/spdlog?utm_source=chatgpt.com>).
- quill – High-performance asynchronous logging. [GitHub](<https://github.com/odygrd/quill?utm_source=chatgpt.com>).
- fmt – Excellent formatting support. [GitHub](<https://github.com/fmtlib/fmt?utm_source=chatgpt.com>).

## My recommendation

For a serious C++ application, I'd combine:

1. `spdlog` for logging.
2. ANSI colors for terminal readability.
3. `std::source_location` (C++20) for automatic file, line, and function information.
4. File logging so errors aren't lost when the terminal closes.
5. Stack traces for difficult runtime errors.

One particularly useful feature: Use `std::source_location` so you don't need to manually pass `__FILE__`, `__LINE__`, and `__func__` every time.

I can also show you how to build a more advanced C++ error-handling system with colored error boxes, automatic stack traces, exception catching, and separate console/file logs.

# is there any built in  or external library that does this

Yes\! There are several excellent C++ libraries that already do this. You don't need to build your own logging system.

C++ itself has some built-in debugging and diagnostic facilities, but for colorful logs, timestamps, file logging, and formatted error messages, external libraries are much better.

## Best C++ logging libraries

external-tools / spdlog · GitLab

1. spdlog

My recommendation- Colorful terminal logs
- Automatic timestamps and formatting
- Save logs to files
- Rotating log files
- Debug, info, warning, error, critical levels

C++11+ · Easy to integrate

[Documentation and examples](<https://spdlog.readthedocs.io/en/latest/?utm_source=chatgpt.com>) · [GitHub](<https://github.com/gabime/spdlog?utm_source=chatgpt.com>)

GitHub - odygrd/quill: Asynchronous Low Latency C++ Logging Library

2. Quill

- High-performance asynchronous logging
- Colored console output
- File and JSON logging
- Crash log preservation
- Backtrace logging

C++17 · Great for performance-critical applications

[Documentation](<https://quillcpp.readthedocs.io/en/latest/?utm_source=chatgpt.com>) · [GitHub](<https://github.com/odygrd/quill?utm_source=chatgpt.com>)

Generate awsome C++ logs using GLog

3. Google glog

- Severity-based logging
- Fatal error handling
- Source file and line information
- Useful debugging checks

[GitHub](<https://github.com/google/glog?utm_source=chatgpt.com>)

## 2. Is anything built into C++?

Yes, but not a complete logging framework.

| Built-in feature | Purpose |
| --- | --- |
| `std::cerr` | Error output |
| `std::source_location` (C++20) | Automatic source file, line and function |
| `std::stacktrace` (C++23) | Stack trace information |
| `std::exception` | Exception descriptions |

These are useful building blocks, but they don't provide a complete colored logging system.

## 3. Example using spdlog

This is how simple it is:

cpp

```cpp
#include <spdlog/spdlog.h>

int main() {

    spdlog::info("Application started");

    spdlog::debug("Loading configuration...");

    spdlog::warn("Configuration file missing");

    spdlog::error("Failed to connect to database");

    spdlog::critical("Application cannot continue!");

    return 0;
}
```

You automatically get colored severity labels in supported terminals.

You can also customize the output:

cpp

```cpp
spdlog::set_pattern(
    "[%Y-%m-%d %H:%M:%S] [%^%l%$] %v"
);
```

Example output:

text

```text
[2026-11-14 13:11:24] [info] Application started
[2026-11-14 13:11:25] [warning] Missing config
[2026-11-14 13:11:26] [error] Database failed
```

spdlog.readthedocs.io

+1

## My suggestion

I'd choose spdlog for most C++ projects. It's simple, mature, lightweight, and has almost everything you described.

One important distinction: logging libraries help you record errors, but they don't automatically identify the root cause of every crash. For that, combine logging with a debugger such as GDB or Visual Studio Debugger.

What kind of C++ application are you developing? A command-line application, game, desktop application, or something else? I can suggest the best combination of logging and debugging tools.
