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

    m_apps.set(0 /* "cat"      */, &CAT::main);
    m_apps.set(0 /* "chgrp"    */, &CHGRP::main);
    m_apps.set(0 /* "chmod"    */, &CHMOD::main);
    m_apps.set(0 /* "chown"    */, &CHOWN::main);
    m_apps.set(0 /* "cp"       */, &CP::main);
    m_apps.set(0 /* "date"     */, &DATE::main);
    m_apps.set(0 /* "dd"       */, &DD::main);
    m_apps.set(0 /* "df"       */, &DF::main);
    m_apps.set(0 /* "dmesg"    */, &DMESG::main);
    m_apps.set(0 /* "echo"     */, &ECHO::main);
    m_apps.set(0 /* "false"    */, &FALSE::main);
    m_apps.set(0 /* "hostname" */, &HOSTNAME::main);
    m_apps.set(0 /* "kill"     */, &KILL::main);
    m_apps.set(0 /* "ln"       */, &LN::main);
    m_apps.set(0 /* "login"    */, &LOGIN::main);
    m_apps.set(0 /* "ls"       */, &LS::main);
    m_apps.set(0 /* "mkdir"    */, &MKDIR::main);
    m_apps.set(0 /* "mknod"    */, &MKNOD::main);
    m_apps.set(0 /* "more"     */, &MORE::main);
    m_apps.set(0 /* "mount"    */, &MOUNT::main);
    m_apps.set(0 /* "mv"       */, &MV::main);
    m_apps.set(0 /* "ps"       */, &PS::main);
    m_apps.set(0 /* "pwd"      */, &PWD::main);
    m_apps.set(0 /* "rm"       */, &RM::main);
    m_apps.set(0 /* "rmdir"    */, &RMDIR::main);
    m_apps.set(0 /* "sed"      */, &SED::main);
    m_apps.set(0 /* "sh"       */, &SH::main);
    m_apps.set(0 /* "stty"     */, &STTY::main);
    m_apps.set(0 /* "su"       */, &SU::main);
    m_apps.set(0 /* "sync"     */, &SYNC::main);
    m_apps.set(0 /* "true"     */, &TRUE::main);
    m_apps.set(0 /* "umount"   */, &UMOUNT::main);
    m_apps.set(0 /* "uname"    */, &UNAME::main);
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
APP_MAIN_FN Apps::get_app(const int app) {
    return m_apps[app];
}
