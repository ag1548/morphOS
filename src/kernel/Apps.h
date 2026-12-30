#pragma once

#include <AG/HashMap.h>
#include <AG/String.h>

// FIXME: Figure out how to pass args to programs?
using APP_MAIN_FN = int (*)(void);

class Apps {

public:
    static Apps &the();

    Apps();
    ~Apps();

    // APP_MAIN_FN get_app(const char *);
    APP_MAIN_FN get_app(String);

private:
    // FIXME: Replace with `AG/String.h`
    // HashMap<const char *, APP_MAIN_FN> m_apps;
    HashMap<APP_MAIN_FN> m_apps;
};
