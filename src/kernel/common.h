#pragma once

#include <arch/i386/CPU.h>
#include <Console.h>

#define RED_TEXT    "\033[31m"
#define GREEN_TEXT  "\033[32m"
#define YELLOW_TEXT "\033[33m"
#define RESET_TEXT  "\033[0m"

#define kprintf(...)            \
    do {                        \
        printf(__VA_ARGS__);    \
        debug_out(__VA_ARGS__); \
    } while (0)

#define CRASH(...)                             \
    do {                                       \
        printf("[[ CRASH ]] " __VA_ARGS__);    \
        debug_out(RED_TEXT);                   \
        debug_out("[[ CRASH ]] " __VA_ARGS__); \
        debug_out(RESET_TEXT);                 \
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
        debug_out(YELLOW_TEXT);               \
        debug_out("[[ WARN ]] " __VA_ARGS__); \
        debug_out(RESET_TEXT);                \
    } while (0)

extern "C" void printf(const char *format, ...);

#define KB                     1024u
#define MB                     (KB * KB)
#define GB                     (KB * KB * KB)

#define BITS_PER_UNSIGNED_CHAR 8u
