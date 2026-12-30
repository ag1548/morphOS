#include <Apps.h>

#include <cat.h>
#include <chgrp.h>
#include <chmod.h>
#include <chown.h>
#include <cp.h>
#include <date.h>
#include <dd.h>
#include <df.h>
#include <dmesg.h>
#include <echo.h>
#include <false.h>
#include <hostname.h>
#include <kill.h>
#include <ln.h>
#include <login.h>
#include <ls.h>
#include <mkdir.h>
#include <mknod.h>
#include <more.h>
#include <mount.h>
#include <mv.h>
#include <ps.h>
#include <pwd.h>
#include <rm.h>
#include <rmdir.h>
#include <sed.h>
#include <sh.h>
#include <stty.h>
#include <su.h>
#include <sync.h>
#include <true.h>
#include <umount.h>
#include <uname.h>

#include <AG/HashMap.h>
#include <common.h>

static Apps *s_the;

Apps::Apps() {
    if (s_the) {
        CRASH("Should only be one Apps...\n");
    } else {
        s_the = this;
    }

    // clang-format off
    m_apps.set(CAT::name(),      &CAT::main);
    m_apps.set(CHGRP::name(),    &CHGRP::main);
    m_apps.set(CHMOD::name(),    &CHMOD::main);
    m_apps.set(CHOWN::name(),    &CHOWN::main);
    m_apps.set(CP::name(),       &CP::main);
    m_apps.set(DATE::name(),     &DATE::main);
    m_apps.set(DD::name(),       &DD::main);
    m_apps.set(DF::name(),       &DF::main);
    m_apps.set(DMESG::name(),    &DMESG::main);
    m_apps.set(ECHO::name(),     &ECHO::main);
    m_apps.set(FALSE::name(),    &FALSE::main);
    m_apps.set(HOSTNAME::name(), &HOSTNAME::main);
    m_apps.set(KILL::name(),     &KILL::main);
    m_apps.set(LN::name(),       &LN::main);
    m_apps.set(LOGIN::name(),    &LOGIN::main);
    m_apps.set(LS::name(),       &LS::main);
    m_apps.set(MKDIR::name(),    &MKDIR::main);
    m_apps.set(MKNOD::name(),    &MKNOD::main);
    m_apps.set(MORE::name(),     &MORE::main);
    m_apps.set(MOUNT::name(),    &MOUNT::main);
    m_apps.set(MV::name(),       &MV::main);
    m_apps.set(PS::name(),       &PS::main);
    m_apps.set(PWD::name(),      &PWD::main);
    m_apps.set(RM::name(),       &RM::main);
    m_apps.set(RMDIR::name(),    &RMDIR::main);
    m_apps.set(SED::name(),      &SED::main);
    m_apps.set(SH::name(),       &SH::main);
    m_apps.set(STTY::name(),     &STTY::main);
    m_apps.set(SU::name(),       &SU::main);
    m_apps.set(SYNC::name(),     &SYNC::main);
    m_apps.set(TRUE::name(),     &TRUE::main);
    m_apps.set(UMOUNT::name(),   &UMOUNT::main);
    m_apps.set(UNAME::name(),    &UNAME::main);
    // clang-format on
}

Apps::~Apps() {
}

Apps &Apps::the() {

    if (!s_the) {
        CRASH("Apps not instantiated!\n");
    }

    return *s_the;
}

/*

Just returns a "default app" for now.

*/
// APP_MAIN_FN Apps::get_app(const char *app) {
APP_MAIN_FN Apps::get_app(const String app) {
    return m_apps.get(app);
    // return m_apps[app];
}
