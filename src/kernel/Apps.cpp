#include <Apps.h>

#include <AG/HashMap.h>
#include <common.h>

static Apps *s_the;

Apps::Apps() {
    if (s_the) {
        CRASH("Should only be one Apps...\n");
    } else {
        s_the = this;
    }

    // TODO: populate m_apps
}

Apps::~Apps() {
}

Apps &Apps::the() {

    if (!s_the) {
        CRASH("Apps not instantiated!\n");
    }

    return *s_the;
}

APP_MAIN_FN Apps::get_app(const char *app) {
    return m_apps[app];
}
