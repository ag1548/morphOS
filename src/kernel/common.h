#pragma once

#include <arch/i386/CPU.h>

#define RED    "\033[31m"
#define GREEN  "\033[32m"
#define YELLOW "\033[33m"
#define RESET  "\033[0m"

#define kprintf(...)            \
    do {                        \
        printf(__VA_ARGS__);    \
        debug_out(__VA_ARGS__); \
    } while (0)

#define CRASH(...)                             \
    do {                                       \
        printf("[[ CRASH ]] " __VA_ARGS__);    \
        debug_out(RED);                        \
        debug_out("[[ CRASH ]] " __VA_ARGS__); \
        debug_out(RESET);                      \
        CPU::hang();                           \
    } while (0)

#define INFO(...)                             \
    do {                                      \
        printf("[[ INFO ]] " __VA_ARGS__);    \
        debug_out("[[ INFO ]] " __VA_ARGS__); \
    } while (0)
#undef INFO
#define INFO(...)

#define INFO_NO_HEADER(...)     \
    do {                        \
        printf(__VA_ARGS__);    \
        debug_out(__VA_ARGS__); \
    } while (0)
#undef INFO_NO_HEADER
#define INFO_NO_HEADER(...)

#define WARN(...)                             \
    do {                                      \
        printf("[[ WARN ]] " __VA_ARGS__);    \
        debug_out(YELLOW);                    \
        debug_out("[[ WARN ]] " __VA_ARGS__); \
        debug_out(RESET);                     \
    } while (0)

extern "C" void printf(const char *format, ...);
void            debug_out(const char *format, ...);

#define KB                     1024u
#define MB                     (KB * KB)
#define GB                     (KB * KB * KB)

#define BITS_PER_UNSIGNED_CHAR 8u
