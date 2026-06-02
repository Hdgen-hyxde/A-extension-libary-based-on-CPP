#include "input.hpp"
#include <iostream>
#include <string>
#include<thread>
#include <chrono>
//#include <limits>

namespace input{
    template<typename T> T SafeNumberInput(const std::string&str) {
        while (true) {
            std::cout << str<<std::endl;
            if (T temp; std::cin>>temp) {
                return temp;
            }else {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << "please input a number"<<std::endl;
                std::this_thread::sleep_for(std::chrono::seconds(2));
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
                std::this_thread::sleep_for(std::chrono::seconds(2));
                system("cls");
            }
        }
    }
    int ChooseInput(std::string const&str,int const ChooseRange) {
        while (true) {
            std::cout << str<<std::endl;
            if (int temp; std::cin>>temp) {
                if (temp<ChooseRange&&temp>0) {
                    return temp;
                }else {
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    std::this_thread::sleep_for(std::chrono::seconds(2));
                    system("cls");
                }
            }
        }
    }
    int ChooseInput(std::string const&str,int const MinRange,int const MaxRange) {
        while (true) {
            std::cout << str<<std::endl;
            if (int temp; std::cin>>temp) {
                if (temp<MaxRange&&temp>MinRange) {
                    return temp;
                }else {
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    std::this_thread::sleep_for(std::chrono::seconds(2));
                    system("cls");
                }
            }
        }
    }
}

