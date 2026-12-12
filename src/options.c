#include "options.h"
#include "serverassert.h"

#include <stdio.h>
#include <stdlib.h>
#include <getopt.h>
#include <string.h>
#include <errno.h>

sds get_options(int argc, char *argv[]) {
    int opt;
    int options_index = -1;
    char *short_opts = "p:b:?h";
    sds options = sdsempty();

    const struct option long_options[] = {
        {"bind", required_argument, NULL, 'b'},
        {"port", required_argument, NULL, 'p'},
        {NULL, 0, NULL, 0}
    };

    // Get the command line options.
    while ((opt = getopt_long(argc, argv, short_opts, long_options, &options_index)) != EOF) {
        switch (opt) {
        case 0:
            break;
        case 'b':
            if (optarg == NULL || strlen(optarg) <= 0 || optarg[0] == '-') {
                fprintf(stderr, "The binding address/addresses must be specified.\n");
                usage();
                exit(EXIT_FAILURE);
            }
            if (sdslen(options)) options = sdscat(options, "\n");
            options = sdscat(options, "bind");
            options = sdscat(options, " ");
            int binding_cnt = 0;
            do {
                int argv_idx = optind - 1;
                options = sdscat(options, argv[argv_idx]);
                options = sdscat(options, " ");
            } while (binding_cnt < CONFIG_BINDADDR_MAX && optind < argc && argv[optind][0] != '-' && optind++);

            break;
        case 'p': {
            char *endptr;
            if (optarg == NULL || strlen(optarg) <= 0) {
                fprintf(stderr, "The port must be specified.\n");
                usage();
                exit(EXIT_FAILURE);
            }

            if (sdslen(options)) options = sdscat(options, "\n");
            options = sdscat(options, "port");
            options = sdscat(options, " ");
            long t = strtol(optarg, &endptr, 10);
            if (errno == ERANGE || errno == EINVAL || (optarg == endptr) || (t <= 0 || t > 65535)) {
                fprintf(stderr, "Invalid option --port %s: Illegal port number.\n", optarg);
                exit(EXIT_FAILURE);
            }
            options = sdscatprintf(options, "%d", (int)t);

            break;
        }
        case ':':
        case 'h':
        case '?':
            usage();
            exit(EXIT_FAILURE);
        }
    }
    options = sdscat(options, "\n");
    return options;
}

void usage(void) {
    fprintf(stdout, "Usage: ./tinyhttpd2 [/path/to/tinyhttpd2.conf] [options] [-]\n");
    fprintf(stdout, "       ./tinyhttpd2 - (read config from stdin)\n");
    fprintf(stdout, "       ./tinyhttpd2 -v or --version\n");
    fprintf(stdout, "       ./tinyhttpd2 -h or --help\n");
    fprintf(stdout, "\n");
    fprintf(stdout, "Example:\n");
    fprintf(stdout, "       ./tinyhttpd2 (run the server with default conf)\n");
    fprintf(stdout, "       echo 'maxmemory 128mb' | ./tinyhttpd2 -\n");
    fprintf(stdout, "       ./tinyhttpd2 /etc/tinyhttpd2/8000.conf\n");
    fprintf(stdout, "       ./tinyhttpd2 --port 8000\n");
    fprintf(stdout, "       ./tinyhttpd2 /etc/mytinyhttpd2.conf --loglevel verbose -\n");
    fprintf(stdout, "       ./tinyhttpd2 /etc/mytinyhttpd2.conf --loglevel verbose\n\n");
    exit(0);
}
