#ifndef __OPTIONS_H
#define __OPTIONS_H

#include "zmalloc.h"
#include "sds.h"

#include <stdbool.h>


#define CONFIG_BINDADDR_MAX 16
#define CONFIG_DEFAULT_PORT 8086


/* Get arguments from command-line and set them to options. */
sds get_options(int argc, char **argv);

/* Show usage info. */
void usage(void);


#endif