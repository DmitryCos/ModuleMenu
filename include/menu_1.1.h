#pragma once

#include <iostream>
#include <vector>
#include <string>
#include <functional>

class Menu
{
private:
    struct MenuItem
    {
        std::string label;
        std::function<void()> func;
        MenuItem(const std::string& l, std::function<void()> f) : label(l), func(f) {}
    };
    std::vector<MenuItem> functions;

    bool isNumeric(const std::string& str);
    int GetNumeric(const std::string& str);
    int GetInput();

public:
    void AddAction(std::string label, std::function<void()> func);
    int GetSize();
    void ShowMenu();
    void RunAction();
};

