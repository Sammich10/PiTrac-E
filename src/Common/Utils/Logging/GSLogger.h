#ifndef LOGGER_H
#define LOGGER_H

// Boost.Log includes
#include <boost/log/core.hpp>
#include <boost/log/trivial.hpp>
#include <boost/log/expressions.hpp>
#include <boost/log/sinks/text_file_backend.hpp>
#include <boost/log/sinks/text_ostream_backend.hpp>
#include <boost/log/utility/setup/file.hpp>
#include <boost/log/utility/setup/console.hpp>
#include <boost/log/utility/setup/common_attributes.hpp>
#include <boost/log/attributes/named_scope.hpp>
#include <boost/log/attributes/current_process_id.hpp>
#include <boost/log/attributes/current_process_name.hpp>
#include <boost/log/sources/severity_logger.hpp>
#include <boost/log/sources/record_ostream.hpp>
#include <boost/log/support/date_time.hpp>
#include <boost/date_time/posix_time/posix_time.hpp>
#include <iostream>
#include <vector>
#include <memory>
#include <string>
#include <cstdarg>

#define LOG_LVL_TRACE 0
#define LOG_LVL_DEBUG 1
#define LOG_LVL_INFO 2
#define LOG_LVL_WARNING 3
#define LOG_LVL_ERROR 4
#define LOG_LVL_FATAL 5

#ifndef LOG_LVL
#define LOG_LVL 2 // 0: trace, 1: debug, 2: info, 3: warning, 4: error, 5: fatal
#endif

namespace PiTrac
{
enum class logger_level
{
    trace   = boost::log::trivial::trace,
    debug   = boost::log::trivial::debug,
    info    = boost::log::trivial::info,
    warning = boost::log::trivial::warning,
    error   = boost::log::trivial::error,
    fatal   = boost::log::trivial::fatal
};

class GSLogger
{
  public:

    static std::shared_ptr<GSLogger> getInstance();

    GSLogger
    (
        const GSLogger &
    ) = delete;

    GSLogger &operator=
    (
        const GSLogger &
    ) = delete;

    ~GSLogger
    (
        void
    );

    // Printf-style logging methods for each severity level
    void trace
    (
        const char *format,
        ...
    ) __attribute__((format(printf, 2, 3)));

    void trace_
    (
        const char* preamble,
        const char* format,
        ...
    ) __attribute__((format(printf, 3, 4)));

    void debug
    (
        const char *format,
        ...
    ) __attribute__((format(printf, 2, 3)));

    void debug_
    (
        const char* preamble,
        const char* format,
        ...
    ) __attribute__((format(printf, 3, 4)));

    void info
    (
        const char *format,
        ...
    ) __attribute__((format(printf, 2, 3)));

    void info_
    (
        const char* preamble,
        const char* format,
        ...
    ) __attribute__((format(printf, 3, 4)));

    void warning
    (
        const char *format,
        ...
    ) __attribute__((format(printf, 2, 3)));

    void warning_
    (
        const char* preamble,
        const char* format,
        ...
    ) __attribute__((format(printf, 3, 4)));

    void error
    (
        const char *format,
        ...
    ) __attribute__((format(printf, 2, 3)));

    void error_
    (
        const char* preamble,
        const char* format,
        ...
    ) __attribute__((format(printf, 3, 4)));

    void fatal
    (
        const char *format,
        ...
    ) __attribute__((format(printf, 2, 3)));

    void fatal_
    (
        const char* preamble,
        const char* format,
        ...
    ) __attribute__((format(printf, 3, 4)));

    // String-based logging methods (for compatibility)
    void trace
    (
        const std::string &message
    );

    void debug
    (
        const std::string &message
    );

    void info
    (
        const std::string &message
    );

    void warning
    (
        const std::string &message
    );

    void error
    (
        const std::string &message
    );

    void fatal
    (
        const std::string &message
    );


    // Set log level at runtime
    void setLogLevel
    (
        logger_level level
    );

  private:
    explicit GSLogger
    (
        const logger_level logLevel = logger_level::info
    );
    void Init();
    std::string formatMessage
    (
        const char *format,
        va_list args
    );
    void logMessage
    (
        boost::log::trivial::severity_level severity,
        const std::string &message
    );
    std::string getProcessName();

    logger_level logLevel_;
    std::string logFileName_;
    boost::shared_ptr<boost::log::sinks::text_file_backend> fileBackend_;
    boost::shared_ptr<boost::log::sinks::synchronous_sink<boost::log::sinks::text_file_backend> > fileSink_;
    boost::shared_ptr<boost::log::sinks::synchronous_sink<boost::log::sinks::text_ostream_backend> > consoleSink_;
    boost::log::sources::severity_logger<boost::log::trivial::severity_level> logger_;

    static std::shared_ptr<GSLogger> instance_;
    static std::mutex instance_mutex_;
};


#if LOG_LVL <= LOG_LVL_TRACE
#define LMLOG_TRACE(logger, format, ...) \
    do { \
        if (logger) { \
            logger->trace_(__func__, format, ##__VA_ARGS__); \
        } \
    } while (0)
#else 
#define LMLOG_TRACE(logger, format, ...) \
    do { \
    } while (0)
#endif

#if LOG_LVL <= LOG_LVL_DEBUG
#define LMLOG_DEBUG(logger, format, ...) \
    do { \
        if (logger) { \
            logger->debug_(__func__, format, ##__VA_ARGS__); \
        } \
    } while (0)
#else 
#define LMLOG_DEBUG(logger, format, ...) \
    do { \
    } while (0)
#endif

#if LOG_LVL <= LOG_LVL_INFO
#define LMLOG_INFO(logger, format, ...) \
    do { \
        if (logger) { \
            logger->info_(__func__, format, ##__VA_ARGS__); \
        } \
    } while (0)
#else
#define LMLOG_INFO(logger, format, ...) \
    do { \
    } while (0)
#endif

#if LOG_LVL <= LOG_LVL_WARNING
#define LMLOG_WARNING(logger, format, ...) \
    do { \
        if (logger) { \
            logger->warning_(__func__, format, ##__VA_ARGS__); \
        } \
    } while (0)
#else
#define LMLOG_WARNING(logger, format, ...) \
    do { \
    } while (0)
#endif

#if LOG_LVL <= LOG_LVL_ERROR
#define LMLOG_ERROR(logger, format, ...) \
    do { \
        if (logger) { \
            logger->error_(__func__, format, ##__VA_ARGS__); \
        } \
    } while (0)
#else
#define LMLOG_ERROR(logger, format, ...) \
    do { \
    } while (0)
#endif

#if LOG_LVL <= LOG_LVL_FATAL
#define LMLOG_FATAL(logger, format, ...) \
    do { \
        if (logger) { \
            logger->fatal_(__func__, format, ##__VA_ARGS__); \
        } \
    } while (0)
#else
#define LMLOG_FATAL(logger, format, ...) \
    do { \
    } while (0)
#endif


}

#endif // LOGGER_H
