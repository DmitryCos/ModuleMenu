#include <iostream>
#include <algorithm>
#include <map>
#include <functional>
#include <limits>
#include <vector>
#include <variant>

class Menu
{
    private:
        struct MenuItem
        {
            std::string label;
            std::function<void()> func;
        };
        std::vector<MenuItem> functions;
        // std::vector<std::pair<std::string, std::function<void()>>> functions;
        // std::map<std::string, std::function<void()>> functions;
        // const int MAX = std::numeric_limits<std::streamsize>::max();
        // const std::string litter = ".,;:'\"!?/\\|`~@#$%^&*()-_=+<>";
    public:
        void AddAction(std::string label, std::function<void()> func)
        {
            functions.emplace_back(label, func);
            // functions.emplace(std::make_pair(label,func));
        }

        int GetSize()
        {
            return functions.size();
        }

        // FUNCTION TO DISPLAY MENU
        void ShowMenu()
        {
            std::cout << "\nMenu: " << std::endl;
            for (int i = 0; i < functions.size(); i++)
            {
                std::cout << i << ") " << functions[i].label << std::endl;
                if (i ==functions.size() - 1)
                {
                    std::cout << std::endl;
                }
            }
        }

        // UTILITY FUNCTIONS
        bool isNumeric(const std::string& str)
        {
            for (char c : str)
            {
                if (!isdigit(c))
                {
                    return false;
                }
            }          
            return true;
        }

        int GetNumeric(const std::string& str)
        {
            if (str == "exit")
            {
                return -1000;
            }
            auto it = std::find_if(functions.begin(), functions.end(),
                [&str](const MenuItem item){return item.label== str});
            // на будущее добавить проверку наличия одинаковых пуктов меню
            if (it == functions.begin())
            {
                std::cout << "Function, the label you entered, doestn exist"  << std::endl;
                return -1;
            }
            int numeric = std::distance(functions.begin(),it);
            return numeric; 
        }

        int GetInput()
        {
            std::string input;
            std::cout << "Enter function name or number of function to run: " << std::endl;
            std::cin >> input;
            for_each(input.begin(),input.end(),[](char& c){return c = std::tolower(c);});

            if (isNumeric(input))
            {
                int num = 0;
                num = std::stoi(input);
                return num;
            }
            else
            {
                return GetNumeric(input);
            }
        }

        // END OF UTILITY FUNCTIONS
        
        void RunAction()
        {
            while (true)
            {
                ShowMenu();
                int choice = GetInput();
                if (choice  < 0 || choice >functions.size())
                {
                    std::cout << "There is no such a menu function, please, try again" << std::endl;
                } 
                if (choice != -1)
                {
                    functions[choice].func;
                }
                else if (choice == -1000) //если пользователь ввел команду выхода, выходим из цикла
                {
                    break;
                }
                else if (choice == -1) // если пользователь ввел неправильный ввод, пропускаем итерацию
                {
                    continue;
                }
                std::cin.clear();
            }
        }

};