apps = [
    ("cat", "Utility to concatenate files to standard output"),
    ("chgrp", "Utility to change file group ownership"),
    ("chmod", "Utility to change file access permissions"),
    ("chown", "Utility to change file owner and group"),
    ("cp", "Utility to copy files and directories"),
    ("date", "Utility to print or set the system data and time"),
    ("dd", "Utility to convert and copy a file"),
    ("df", "Utility to report filesystem disk space usage"),
    ("dmesg", "Utility to print or control the kernel message buffer"),
    ("echo", "Utility to display a line of text"),
    ("false", "Utility to do nothing, unsuccessfully"),
    ("hostname", "Utility to show or set the system's host name"),
    ("kill", "Utility to send signals to processes"),
    ("ln", "Utility to make links between files"),
    ("login", "Utility to begin a session on the system"),
    ("ls", "Utility to list directory contents"),
    ("mkdir", "Utility to make directories"),
    ("mknod", "Utility to make block or character special files"),
    ("more", "Utility to page through text"),
    ("mount", "Utility to mount a filesystem"),
    ("mv", "Utility to move/rename files"),
    ("ps", "Utility to report process status"),
    ("pwd", "Utility to print name of current working directory"),
    ("rm", "Utility to remove files or directories"),
    ("rmdir", "Utility to remove empty directories"),
    ("sed", "The `sed' stream editor"),
    ("sh", "POSIX compatible command shell"),
    ("stty", "Utility to change and print terminal line settings"),
    ("su", "Utility to change user ID"),
    ("sync", "Utility to flush filesystem buffers"),
    ("true", "Utility to do nothing, successfully"),
    ("umount", "Utility to unmount file systems"),
    ("uname", "Utility to print system information"),
]

header_content = """\
#pragma once

#include <AG/String.h>

namespace {} {{

String name();
int main();

}} // namespace {}
"""


impl_content = """\
#include <{}.h>

#include <AG/String.h>
#include <Console.h>

/*

{}

*/

namespace {} {{

char app_name[{}] = "{}";

String name() {{
    return String(app_name);
}}

int main() {{

    // FIXME: TODO
    Console::printf("{}: {}");
    Console::update_text_cursor();

    return 0;
}}

}} // namespace {}
"""


def make_header_file(app):
    with open(f"{app}.h", "w") as f:
        f.write(header_content.format(app.upper(), app.upper()))


def make_impl_file(app, description):
    with open(f"{app}.cpp", "w") as f:
        f.write(
            impl_content.format(
                app,
                description,
                app.upper(),
                len(app) + 1,
                app,
                app,
                description,
                app.upper(),
            )
        )


def add_to_includes(app):
    print(f"#include <{app}.h>")


max_length = max(len(app) for app, description in apps)


def add_to_hash_map(app):
    print(
        f"m_apps.set({app.upper()}::name(), {"":>{max_length - len(app)}}&{app.upper()}::main);"
    )


def main():
    for app, description in apps:
        make_header_file(app)
        make_impl_file(app, description)
    for app, description in apps:
        add_to_includes(app)
    for app, description in apps:
        add_to_hash_map(app)


if __name__ == "__main__":
    main()
