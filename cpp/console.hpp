#pragma once

#include <string>
#include <string_view>

namespace monopoly::console
{

struct EndOfInput {};

void Setup();
void Clear();
[[nodiscard]] bool HasColour();
[[nodiscard]] std::string PlayerNumber(int id, std::string_view restoreStyle = "0");
[[nodiscard]] int Width();
[[nodiscard]] int Choice(std::string_view prompt, int first, int last, int onEnter = -1);
[[nodiscard]] bool Confirm(std::string_view prompt);
[[nodiscard]] std::string ReadName(int id);
void Pause(std::string_view prefix = "\n");

} // namespace monopoly::console
