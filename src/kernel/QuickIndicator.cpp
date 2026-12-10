#include <QuickIndicator.h>

QuickIndicator *s_the;

QuickIndicator &QuickIndicator::the() {
    if (!s_the) {
        CRASH("QuickIndicator not instantiated!\n");
    }
    return *s_the;
}

QuickIndicator::QuickIndicator() {
    if (s_the) {
        CRASH("Should only be one QuickIndicator...\n");
    } else {
        s_the = this;
    }
}

QuickIndicator::~QuickIndicator() {
}

void QuickIndicator::show() {
    // *(Console::video + (xpos + ypos * COLUMNS) * 2)     = c & 0xFF;
    *(Console::video + (xpos + ypos * COLUMNS) * 2 + 1) = GREEN_BG;

    is_showing = true;
}

void QuickIndicator::hide() {
    // *(Console::video + (xpos + ypos * COLUMNS) * 2)     = c & 0xFF;
    *(Console::video + (xpos + ypos * COLUMNS) * 2 + 1) = WHITE_FG;

    is_showing = false;
}
