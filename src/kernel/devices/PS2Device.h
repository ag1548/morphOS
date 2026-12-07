#pragma once

/*

https://wiki.osdev.org/PS/2

Protocol
========

The serial communication typically runs at a baud rate of 10 KHz to 16.7 KHz. Each byte sent by a device to a controller is transmitted as a packet containing 11 bits. The "device to host" packet has the following bits:

    1 start bit (always 0)
    8 data bits (least significant bit first)
    1 parity bit (odd parity)
    1 stop bit (always 1)

Each byte sent by a controller to a device is transmitted as a packet containing 12 bits. The "host to device" packet has the following bits:

    1 start bit (always 0)
    8 data bits (least significant bit first)
    1 parity bit (odd parity)
    1 stop bit (always 1)
    1 acknowledgement bit

Driver Model
============

There are various types of PS/2 port controllers; including "bit banging" general purpose IO, special support built into the system's chipset and add-on PCI cards. There are also various types of PS/2 devices (keyboard, mouse, touch-pad, bar code scanner, magnetic card/stripe reader, fingerprint reader, etc).

Obviously you don't want to duplicate the code for every type of PS/2 device within each different PS/2 controller driver. You want to separate them, so that any driver for a PS/2 device can talk to any PS/2 controller driver (and so that the PS/2 device's code can be ported to different architectures without any changes). This is relatively simple to do - PS/2 controller drivers only need to be able to send and receive bytes (there's no baud rate control or anything) and a simple "byte stream" approach suffices.

*/

#include <common.h>
#include <IO.h>

#define PS2_DATA_PORT          0x60
#define PS2_STATUS_PORT        0x64
#define PS2_ACK                0xFA
#define PS2_BYTE_READY         1

#define PS2_ENABLE_SECOND_PORT 0xA8

class PS2Device {

public:
    static void init() {
        enable_ps2_aux_port();
    }

    static void enable_ps2_aux_port() {
        // wait_to_write
        for (;;) {
            if (!(IO::inb(PS2_STATUS_PORT) & 2)) {
                break;
            }
        }

        // write
        IO::outb(PS2_STATUS_PORT, PS2_ENABLE_SECOND_PORT);
    }

    /*

    All output to ports
        0x60 PS2_DATA_PORT
        0x64 PS2_STATUS_PORT
    must be preceded by waiting for bit 1 (value=2) of port 0x64 to become clear.

    */
    void wait_to_write() {
        for (;;) {
            if (!(IO::inb(PS2_STATUS_PORT) & 2)) {
                return;
            }
        }
    }

    void write(unsigned short port, unsigned char data) {
        wait_to_write();
        IO::outb(port, data);
    }

    // Bytes cannot be read from port 0x60 PS2_DATA_PORT until bit 0 (value=1) of port 0x64 is set.
    void wait_to_read() {
        for (;;) {
            if (IO::inb(PS2_STATUS_PORT) & 1) {
                return;
            }
        }
    }

    unsigned char read() {
        wait_to_read();
        return IO::inb(PS2_DATA_PORT);
    }

    /*

    FIXME: The command isn't completed until you've received an ACK for it. For example, if you send a command and the keyboard responds with "0xFE (resend)" then you have to send the command again (possibly limited to 3 retries before you give up and assume the keyboard doesn't support the command you're sending or there's been a hardware failure)

    */
    void ack() {
        unsigned char data = read();
        if (data != PS2_ACK) {
            CRASH("PS2 ACK missed!\n\n");
        }
    }
};
