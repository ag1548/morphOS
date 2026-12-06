#pragma once

namespace Console {

void debug_out(const char *format, ...);
void init();

} // namespace Console

using Console::debug_out;
