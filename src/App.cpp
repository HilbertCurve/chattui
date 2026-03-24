#include "App.hpp"

#include <ncurses.h>
#include <panel.h>

App::App()
{
    // Initialize curses
    initscr();
};

// TODO: currently a dud
void App::update() {

};

App::~App()
{
    endwin();
};
