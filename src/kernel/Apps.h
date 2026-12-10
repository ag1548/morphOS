#pragma once

#include <AG/HashMap.h>

// FIXME: Figure out how to pass args to programs?
using APP_MAIN_FN = int (*)(void);

class Apps {

public:
    static Apps &the();

    Apps();
    ~Apps();

    // APP_MAIN_FN get_app(const char *);
    APP_MAIN_FN get_app(int);

private:
    // FIXME: Replace with `AG/String.h`
    // HashMap<const char *, APP_MAIN_FN> m_apps;
    HashMap<int, APP_MAIN_FN> m_apps;
};
