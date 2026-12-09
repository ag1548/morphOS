#pragma once

namespace Keymap {

extern unsigned char map[256];
extern unsigned char shift_map[256];

void init_map();
void init_shift_map();
void init();

} // namespace Keymap
