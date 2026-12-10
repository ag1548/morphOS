#pragma once

#define COLUMNS 80
#define LINES   24
#define VIDEO   0xB8000

namespace Console {

extern volatile unsigned char *video;

extern "C" void printf(const char *format, ...);
void            putchar(int c);

void backspace();

void debug_out_putchar(int c);
void debug_out(const char *format, ...);

void hide_text_cursor();
void show_text_cursor(unsigned char scanline_start, unsigned char scanline_end);
void move_text_cursor(unsigned int row, unsigned int column);
void update_text_cursor();

void cls();
void init();

} // namespace Console

using Console::debug_out;
