#include "options.h"
#include "serverassert.h"

#include <stdio.h>
#include <stdlib.h>
#include <getopt.h>
#include <string.h>
#include <errno.h>

void create_default_options(tinyhttpd_options *options) {
    assert(options != NULL);

    options->bindaddr_cnt = 0;
    options->port = CONFIG_DEFAULT_PORT;   
}

void set_options(int argc, char *argv[], tinyhttpd_options *options) {
    assert(options != NULL);

    int opt;
    int options_index = 0;
    char *short_opts = "p:b:?h";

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
            if (strlen(optarg) <= 0) {
                fprintf(stderr, "The binding address must be specified.\n");
                usage();
                exit(EXIT_FAILURE);
            }
            char *optarg_copy = strdup(optarg);
            if (!optarg_copy) {
                perror("strdup binding addresses");
                exit(EXIT_FAILURE);
            }

            /* Parse the binding addresses str with seperator whitespace. */
            char *saveptr;
            char *token = strtok_r(optarg_copy, " ", &saveptr);
            int count = 0;
            while (token != NULL && count < CONFIG_BINDADDR_MAX) {
                options->bindaddr[count++] = strdup(token);
                token = strtok_r(NULL, " ", &saveptr);
            }
            options->bindaddr_cnt = count;

            /* Important! optarg_copy must be free. */
            if (optarg_copy) {
                free(optarg_copy);
            }

            break;
        case 'p': {
            char *endptr;
            if (strlen(optarg) <= 0) {
                fprintf(stderr, "The port must be specified.\n");
                usage();
                exit(EXIT_FAILURE);
            }
            long t = strtol(optarg, &endptr, 10);
            if (errno == ERANGE || errno == EINVAL || (optarg == endptr) || (t <= 0 || t > 65535)) {
                fprintf(stderr, "Invalid option --port %s: Illegal port number.\n", optarg);
                exit(EXIT_FAILURE);
            }
            options->port = (int) t;

            break;
        }
        case ':':
        case 'h':
        case '?':
            usage();
            exit(EXIT_FAILURE);
        }
    }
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

bool validate_options(const tinyhttpd_options *options) {
    return true;
}

void free_options(tinyhttpd_options *options) {
    if (options) {
        /* Free the memory of bind addresses if exists. */
        if (options->bindaddr_cnt > 0) {
            for (int i = 0; i < options->bindaddr_cnt; i++) {
                if (options->bindaddr[i]) {
                    free(options->bindaddr[i]);
                }
            }
        }
        options->bindaddr_cnt = 0;
        options->port = 0;
    }
}