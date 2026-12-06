#include <Console.h>

#include <IO.h>

#define WHITE_FG 0b00001111

#define COLUMNS  80
#define LINES    24
#define VIDEO    0xB8000

namespace Console {

static int                     xpos;
static int                     ypos;
static volatile unsigned char *video;

static void itoa(char *buf, int base, int d);
static void cls(void);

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

static bool start_new_line_on_next_char = false;
static void putchar(int c) {
    if (c == '\n' || c == '\r') {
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
                // if (!p) {
                //     p = "(null)";
                // }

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

static void cls(void) {

    video = (unsigned char *)VIDEO;

    for (int i = 0; i < COLUMNS * LINES * 2; i++) {
        *(video + i) = 0;
    }

    xpos = 0;
    ypos = 0;
}

static void hide_text_cursor() {
    // FIXME: Don't use magic values
    IO::outb(0x3D4, 0x0A);
    IO::outb(0x3D5, 0x20);
}

void init() {

    cls();

    hide_text_cursor();
}

} // namespace Console
