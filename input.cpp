#include <input.hpp>
#include <iostream>
#include <limits>
#include <string>
#include<synchapi.h>

namespace hpp{
    int SafeIntInput(const std::string&str) {
        while (true) {
            std::cout << str<<std::endl;
            if (int temp; std::cin>>temp) {
                return temp;
            }else {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << "please input a int"<<std::endl;
                Sleep(2000);
                system("cls");
            }
        }
    }
    char SafeCharInput(const std::string&str) {
        while (true) {
            std::cout << str<<std::endl;
            if (char temp; std::cin>>temp) {
                return temp;
            }else {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << "please input a char"<<std::endl;
                Sleep(2000);
                system("cls");
            }
        }
    }
}

