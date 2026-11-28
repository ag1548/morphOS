#pragma once

void *__dso_handle __attribute__((visibility("hidden")));

extern "C" int __cxa_atexit(void (*)(void *), void *, void *);
