#pragma once

#include <common.h>
#include <Console.h>
#include <ConsoleColors.h>

class QuickIndicator {

public:
    static QuickIndicator &the();

    QuickIndicator();
    ~QuickIndicator();

    void show();
    void hide();

private:
    constexpr static unsigned int xpos = COLUMNS - 1;
    constexpr static unsigned int ypos = 0;

    bool is_showing = {false};
};
