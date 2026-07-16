#ifndef __OPTIONS_H
#define __OPTIONS_H

#include <stdbool.h>

#define CONFIG_BINDADDR_MAX 16
#define CONFIG_DEFAULT_PORT 8086

typedef struct {
    char *bindaddr[CONFIG_BINDADDR_MAX];        /* The binding addresses. */
    int bindaddr_cnt;                           /* The number of binding addresses. */
    int port;                                   /* TCP listening port. */
} tinyhttpd_options;

/* Create options with default settings. */
void create_default_options(tinyhttpd_options *options);

/* Get arguments from command-line and set them to options. */
void set_options(int argc, char **argv, tinyhttpd_options *options);

/* Show usage info. */
void usage(void);

/* Validate the arguments parsed from command-line. */
bool validate_options(const tinyhttpd_options *const options);

void free_options(tinyhttpd_options *options);

#endif