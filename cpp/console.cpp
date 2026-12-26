#include "console.hpp"

#include <algorithm>
#include <array>
#include <charconv>
#include <iostream>

#ifdef _WIN32
#include <windows.h>
#else
#include <sys/ioctl.h>
#include <unistd.h>
#endif

namespace monopoly::console
{

namespace
{

bool hasColour = false;

std::string ReadLine()
{
    std::cout.flush();
    std::string line;
#ifdef _WIN32
    // В консоли Windows читаем имя в Unicode, чтобы сохранить кириллицу
    const HANDLE input = GetStdHandle(STD_INPUT_HANDLE);
    DWORD mode{};
    if (GetConsoleMode(input, &mode))
    {
        std::wstring text;
        do
        {
            wchar_t buffer[256];
            DWORD count{};
            if (!ReadConsoleW(input, buffer, 256, &count, nullptr) || count == 0 || buffer[0] == 26)
            {
                throw EndOfInput{};
            }
            text.append(buffer, count);
        } while (text.back() != L'\n');
        const int length = static_cast<int>(text.size());
        const int size = WideCharToMultiByte(CP_UTF8, 0, text.data(), length, nullptr, 0, nullptr, nullptr);
        line.resize(size);
        WideCharToMultiByte(CP_UTF8, 0, text.data(), length, line.data(), size, nullptr, nullptr);
    }
    else
#endif
    if (!std::getline(std::cin, line))
    {
        throw EndOfInput{};
    }

    const auto first = line.find_first_not_of(" \t\r\n");
    if (first == std::string::npos)
    {
        return {};
    }
    return line.substr(first, line.find_last_not_of(" \t\r\n") - first + 1);
}

} // namespace

void Setup()
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    const HANDLE output = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode{};
    hasColour = GetConsoleMode(output, &mode) &&
        SetConsoleMode(output, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
#else
    hasColour = isatty(STDOUT_FILENO);
#endif
}

bool HasColour()
{
    return hasColour;
}

std::string PlayerNumber(int id, std::string_view restoreStyle)
{
    static constexpr std::array<std::string_view, 4> colours{
        "255;102;110", // Красный
        "89;165;255",  // Синий
        "76;222;135",  // Зелёный
        "255;222;71"   // Жёлтый
    };

    const std::string number = std::to_string(id);
    if (!hasColour || id < 1 || id > static_cast<int>(colours.size()))
    {
        return number;
    }

    // На тёмном фоне цифра видна и на подсвеченной клетке
    return "\033[1;48;2;18;26;40;38;2;" + std::string{ colours[id - 1] } + "m" + number
        + "\033[" + std::string{ restoreStyle } + "m";
}

int Width()
{
#ifdef _WIN32
    CONSOLE_SCREEN_BUFFER_INFO info{};
    if (GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &info))
    {
        return info.srWindow.Right - info.srWindow.Left + 1;
    }
#else
    winsize size{};
    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &size) == 0 && size.ws_col > 0)
    {
        return size.ws_col;
    }
#endif
    return 120;
}

void Clear()
{
    std::cout << (hasColour ? "\033[0m\033[2J\033[H" : "\n");
}

int Choice(std::string_view prompt, int first, int last, int onEnter)
{
    for (;;)
    {
        std::cout << prompt;
        const std::string line = ReadLine();
        if (line.empty() && onEnter >= first && onEnter <= last)
        {
            return onEnter;
        }

        int value{};
        const char* end = line.data() + line.size();
        const auto result = std::from_chars(line.data(), end, value);
        if (result.ec == std::errc{} && result.ptr == end && value >= first && value <= last)
        {
            return value;
        }
        std::cout << "Введите целое число от " << first << " до " << last << ".\n";
    }
}

bool Confirm(std::string_view prompt)
{
    std::cout << prompt << "   [1] Да   [2] Нет\n";
    return Choice("Ваш выбор > ", 1, 2) == 1;
}

std::string ReadName(int id)
{
    for (;;)
    {
        std::cout << "Имя игрока " << PlayerNumber(id) << " > ";
        const std::string name = ReadLine();
        // В UTF-8 продолжения одного символа начинаются с битов 10
        const auto length = std::ranges::count_if(name, [](unsigned char ch)
        {
            return (ch & 0xC0) != 0x80;
        });
        if (length >= 1 && length <= 16 && std::ranges::none_of(name, [](unsigned char ch) { return ch < 32; }))
        {
            return name;
        }
        std::cout << "Имя должно содержать от 1 до 16 символов.\n";
    }
}

void Pause(std::string_view prefix)
{
    std::cout << prefix << "Нажмите Enter, чтобы продолжить...";
    ReadLine();
}

} // namespace monopoly::console
