#include "console.hpp"
#include "display.hpp"
#include "game.hpp"

#include <exception>
#include <iostream>

int main()
{
    monopoly::console::Setup();
    try
    {
        while (monopoly::display::MainMenu())
        {
            monopoly::Game game;
            game.Start();
        }
    }
    catch (const monopoly::console::EndOfInput&)
    {
        return 0;
    }
    catch (const std::exception& error)
    {
        std::cerr << "Ошибка игры: " << error.what() << '\n';
        return 1;
    }
    return 0;
}
