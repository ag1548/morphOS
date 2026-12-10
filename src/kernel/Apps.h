#pragma once

#include <AG/HashMap.h>

using APP_MAIN_FN = int (*)(void);

class Apps {

public:
    static Apps &the();

    Apps();
    ~Apps();

    APP_MAIN_FN get_app(const char *);

private:
    // FIXME: Replace with `AG/String.h`
    HashMap<const char *, APP_MAIN_FN> m_apps;
};
