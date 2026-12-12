#ifndef TINYHTTPD_SERVER_H
#define TINYHTTPD_SERVER_H

#include "options.h"
#include "serverassert.h"
#include "sds.h"

#include <pthread.h>
#include <stdatomic.h>
#include <string.h>
#include <sys/types.h>
#include <syslog.h>
#include <sys/time.h>


/* Log levels */
#define LL_DEBUG 0
#define LL_VERBOSE 1
#define LL_NOTICE 2
#define LL_WARNING 3
#define LL_NOTHING 4
#define LL_RAW (1 << 10) /* Modifier to log without timestamp. */

/* Sets log format. */
typedef enum { LOG_FORMAT_LEGACY = 0,
               LOG_FORMAT_LOGFMT,
               LOG_FORMAT_JSON } log_format_type;

/* Sets log timestamp format.*/
typedef enum { LOG_TIMESTAMP_LEGACY = 0,
               LOG_TIMESTAMP_ISO8601,
               LOG_TIMESTAMP_MILLISECONDS } log_timestamp_type;

/* Static server configuration */
#define LOG_MAX_LEN 1024


struct tinyHttpdServer {
    /* General */
    pid_t pid;                          /* Main process pid. */
    pthread_t main_thread_id;           /* Main thread id. */
    char *configfile;                   /* Absolute config file path, or NULL. */
    char *executable;                   /* Absolute executable file path. */
    char **exec_argv;                   /* Executable argv vector (copy). */
    
    /* Configuration */
    int verbosity;                      /* Loglevel verbosity. */
    
    /* Logging */
    char *logfile;                      /* Path of log file. */
    int syslog_enabled;                 /* Is sylog enabled? */
    int log_format;                     /* Print log in specific format. */
    int log_timestamp_format;           /* Timestamp format in log. */
    
    /* time cache */
    time_t timezone;                    /* Cached timezone. As set by tzset(). */
    _Atomic int daylight_active;        /* Currently in daylight saving time. */
    
};

/*--------------------------------------------------------------------------------------
 * Extern  declarations
 *--------------------------------------------------------------------------------------*/
extern struct tinyHttpdServer server;

#ifdef __GNUC__
void _serverLog(int level, const char *fmt, ...) __attribute__((format(printf, 2, 3)));
#else
void _serverLog(int level, const char *fmt, ...);
#endif

void serverLogRaw(int level, const char *msg);

/* Use macro for checking log level to avoid evaluating arguments in cases log
 * should be ignored due to low level. */
#define serverLog(level, ...)                               \
    do {                                                    \
        if (((level) & 0xff) < server.verbosity) break;     \
        _serverLog(level, __VA_ARGS__);                     \
    } while (0)                                             


#endif