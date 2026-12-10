#include <Console.h>

#include <common.h>
#include <IO.h>

#define WHITE_FG 0b00001111

#define COLUMNS  80
#define LINES    24
#define VIDEO    0xB8000

namespace Console {

static char null_str[7] = "(null)";

static int                     xpos;
static int                     ypos;
static volatile unsigned char *video;

static void itoa(char *buf, int base, int d);
void        cls(void);

void back_one_character() {
    xpos--;
    if (xpos < 0) {
        ypos--;
        xpos = COLUMNS - 1;
    }
}

void backspace() {
    back_one_character();
    putchar(' ');
    back_one_character();
}

void debug_out_putchar(int c) {
    unsigned char c_ = static_cast<unsigned char>(c);
    asm volatile("outb %0, $0xe9"
                 :
                 : "a"(c_));
}

void debug_out(const char *format, ...) {

    char **arg = (char **)&format;
    int    c;
    char   buf[20];

    arg++;

    while ((c = *format++) != 0) {

        if (c != '%') {
            debug_out_putchar(c);
            continue;
        }

        char *p;
        char *p2;
        int   pad0 = 0;
        int   pad  = 0;

        c = *format++;
        if (c == '0') {
            pad0 = 1;
            c    = *format++;
        }

        if (c >= '0' && c <= '9') {
            pad = c - '0';
            c   = *format++;
        }

        switch (c) {
            case 'd':
            case 'u':
            case 'x':
                itoa(buf, c, *((int *)arg++));
                p = buf;
                goto string;
                break;

            case 's':
                p = *arg++;
                // if (!p) {
                //     p = "(null)";
                // }

            string:
                for (p2 = p; *p2; p2++)
                    ;
                for (; p2 < p + pad; p2++) {
                    debug_out_putchar(pad0 ? '0' : ' ');
                }
                while (*p) {
                    debug_out_putchar(*p++);
                }
                break;

            default:
                debug_out_putchar(*((int *)arg++));
                break;
        }
    }
}

/*

Move lines upwards.

*/
static void make_buffer_newline() {

    for (int i = 0; i < (LINES - 1) * COLUMNS * 2; i++) {
        video[i] = video[i + COLUMNS * 2];
    }

    for (int i = (LINES - 1) * COLUMNS * 2; i < LINES * COLUMNS * 2; i++) {
        video[i] = 0;
    }

    xpos = 0;
    ypos = LINES - 1;
}

static void start_new_line() {
    xpos = 0;
    ypos++;
    if (ypos >= LINES) {
        ypos--;
        make_buffer_newline();
    }
}

void update_text_cursor() {
    move_text_cursor(ypos, xpos);
}

static bool start_new_line_on_next_char = false;
void        putchar(int c) {
    if (c == '\n' || c == '\r') {
        if (start_new_line_on_next_char) {
            start_new_line();
        }
        start_new_line_on_next_char = true;
        return;
    }

    if (start_new_line_on_next_char) {
        start_new_line_on_next_char = false;
        start_new_line();
    }

    *(video + (xpos + ypos * COLUMNS) * 2)     = c & 0xFF;
    *(video + (xpos + ypos * COLUMNS) * 2 + 1) = WHITE_FG;

    xpos++;
    if (xpos >= COLUMNS) {
        start_new_line();
    }
}

/* Convert the integer D to a string and save the string in BUF. If
   BASE is equal to ’d’, interpret that D is decimal, and if BASE is
   equal to ’x’, interpret that D is hexadecimal. */
static void itoa(char *buf, int base, int d) {

    char         *p = buf;
    char         *p1, *p2;
    unsigned long ud      = d;
    int           divisor = 10;

    /* If %d is specified and D is minus, put ‘-’ in the head. */
    if (base == 'd' && d < 0) {
        *p++ = '-';
        buf++;
        ud = -d;
    } else if (base == 'x') {
        divisor = 16;
    }

    /* Divide UD by DIVISOR until UD == 0. */
    do {
        int remainder = ud % divisor;
        *p++          = (remainder < 10) ? remainder + '0' : remainder + 'a' - 10;
    } while (ud /= divisor);

    /* Terminate BUF. */
    *p = 0;

    /* Reverse BUF. */
    p1 = buf;
    p2 = p - 1;
    while (p1 < p2) {
        char tmp = *p1;
        *p1      = *p2;
        *p2      = tmp;
        p1++;
        p2--;
    }
}

extern "C" void printf(const char *format, ...) {

    char **arg = (char **)&format;
    int    c;
    char   buf[20];

    arg++;

    while ((c = *format++) != 0) {

        if (c != '%') {
            putchar(c);
            continue;
        }

        char *p;
        char *p2;
        int   pad0 = 0;
        int   pad  = 0;

        c = *format++;
        if (c == '0') {
            pad0 = 1;
            c    = *format++;
        }

        if (c >= '0' && c <= '9') {
            pad = c - '0';
            c   = *format++;
        }

        switch (c) {
            case 'd':
            case 'u':
            case 'x':
                itoa(buf, c, *((int *)arg++));
                p = buf;
                goto string;
                break;

            case 's':
                p = *arg++;
                if (!p) {
                    p = null_str;
                }

            string:
                for (p2 = p; *p2; p2++)
                    ;
                for (; p2 < p + pad; p2++) {
                    putchar(pad0 ? '0' : ' ');
                }
                while (*p) {
                    putchar(*p++);
                }
                break;

            default:
                putchar(*((int *)arg++));
                break;
        }
    }
}

void cls(void) {

    video = (unsigned char *)VIDEO;

    for (int i = 0; i < COLUMNS * LINES * 2; i += 2) {
        *(video + i)     = 0;
        *(video + i + 1) = WHITE_FG;
    }

    xpos = 0;
    ypos = 0;
}

/*

TODO: Needs to be verified

Start scanline bit layout
=========================

┌────────────┬───────┬───────────┐
│7          6│   5   │4         0│
│  Reserved  │Disable│   Start   │
│            │       │ scanline  │
└────────────┴───────┴───────────┘

End scanline bit layout
=========================

┌────────┬────────┬──────────┐
│   7    │6      5│4        0│
│Reserved│ Cursor │   End    │
│        │  Skew  │ scanline │
└────────┴────────┴──────────┘

*/

#define CURSOR_INDEX_PORT                   0x3D4
#define CURSOR_DATA_PORT                    0x3D5

#define CURSOR_START_SCANLINE_AND_DISABLE   0x0A
#define CURSOR_END_SCANLINE                 0x0B

#define CURSOR_LOCATION_HIGH                0x0E
#define CURSOR_LOCATION_LOW                 0x0F

#define CURSOR_DISABLE                      (1u << 5)

#define CURSOR_START_SCANLINE_RESERVED_MASK 0xC0
#define CURSOR_END_SCANLINE_RESERVED_MASK   0xE0

void hide_text_cursor() {
    IO::outb(CURSOR_INDEX_PORT, CURSOR_START_SCANLINE_AND_DISABLE);
    IO::outb(CURSOR_DATA_PORT, CURSOR_DISABLE);
}

void show_text_cursor(unsigned char scanline_start, unsigned char scanline_end) {

    IO::outb(CURSOR_INDEX_PORT, CURSOR_START_SCANLINE_AND_DISABLE);
    const unsigned char current_scanline_start = IO::inb(CURSOR_DATA_PORT) & CURSOR_START_SCANLINE_RESERVED_MASK; // Clears bit 5 - cursor disable
    IO::outb(CURSOR_DATA_PORT, current_scanline_start | scanline_start);

    IO::outb(CURSOR_INDEX_PORT, CURSOR_END_SCANLINE);
    const unsigned char current_scanline_end = IO::inb(CURSOR_DATA_PORT) & CURSOR_END_SCANLINE_RESERVED_MASK;
    IO::outb(CURSOR_DATA_PORT, current_scanline_end | scanline_end);
}

void move_text_cursor(unsigned int row, unsigned int column) {

    if (row >= LINES) {
        CRASH("row >= LINES : row(%d),LINES(%d)\n", row, LINES);
    }

    if (column >= COLUMNS) {
        CRASH("column >= COLUMNS : column(%d),COLUMNS(%d)\n", column, COLUMNS);
    }

    const unsigned int pos = row * COLUMNS + column;

    IO::outb(CURSOR_INDEX_PORT, CURSOR_LOCATION_LOW);
    IO::outb(CURSOR_DATA_PORT, static_cast<unsigned char>(pos & 0xFF));

    IO::outb(CURSOR_INDEX_PORT, CURSOR_LOCATION_HIGH);
    IO::outb(CURSOR_DATA_PORT, static_cast<unsigned char>((pos >> 8) & 0xFF));
}

void init() {
    cls();
}

} // namespace Console
