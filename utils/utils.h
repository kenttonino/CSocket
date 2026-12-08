#ifndef UTILS_H
#define UTILS_H
#include <netinet/in.h>
#include "./ansi_color.h"

/* ----------------------- */
/* Custom Macro Definition */
/* ----------------------- */
#define PORT 8080
#define MAX_BUFFER 100

/* ----------------- */
/* Custom Structures */
/* ----------------- */
// A structure for Socket address IPv4.
typedef struct sockaddr_in SocketAddressV4;
typedef struct sockaddr SocketAddress;

/* ---------------- */
/* Helper Functions */
/* ---------------- */
extern void add_new_line(int num_lines);
extern void log_info(char* message);
extern void log_error(char* message);

#endif
