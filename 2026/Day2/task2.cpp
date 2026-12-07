//
// Created by eh on 05/12/23.
//

#include "task2.hpp"

#include <iostream>
#include <fstream>
#include <string>
#include <regex>
#include <vector>
#include <unordered_map>
#include <source_location>
#include <algorithm>

void task2::nextIteration(int &last_chain_idx, const size_t listSize) {
    if (last_chain_idx == listSize - 1) {
        last_chain_idx = 0;
    }
    else {
        last_chain_idx++;
    }
    //std::cout << "lst: " << last_chain_idx << std::endl;
}

int task2::distanceFromTo(const std::string &from, const std::string &to)
{
    int rval = 0;
    const std::vector<std::string> colorchain{"r", "o", "y", "g", "b", "v"};
    int local_cnt = 0;
    int from_idx = 0;
    for (auto &n : colorchain)
    {
        if (n == from) {
            break;
        }
        from_idx++;
    }
    int next = from_idx;
    while (true) {
        nextIteration(next, colorchain.size());
        //std::cout << colorchain[next] << " = " << to << std::endl;
        if (colorchain[next] == to) {
            return local_cnt+1;
        }
        local_cnt++;
    }
}

void task2::Run()
{
    std::cout << "Task :: " << std::source_location::current().function_name() << std::endl;

    /*rvvvbg
    std::cout << distanceFromTo("r", "r") << std::endl;
    std::cout << distanceFromTo("r", "o") << std::endl;
    std::cout << distanceFromTo("o", "r") << std::endl;
    std::cout << distanceFromTo("v", "r") << std::endl;
    exit(0);
    */
    std::vector<std::string> colorchain{"r", "o", "y", "g", "b", "v"};

    std::ifstream file("payload.txt");
    std::string line;
    std::regex digits_regex("([roygbv])");
    std::unordered_map<int, int> ids;
    std::vector<std::string> list_to_sort;
    long iterator_cnt = 0;
    std::string last_color = "r";
    while(getline(file, line))
    {
        std::vector<std::string> digit;
        for (std::sregex_iterator n(line.begin(), line.end(), digits_regex), end; n != end; ++n)
        {
            const std::smatch& m = *n;
            auto current_color = m.str(1);
            if (current_color.empty()) {
                continue;
            }
            list_to_sort.push_back(current_color);
        }
    }

    std::sort(list_to_sort.begin(), list_to_sort.end(),
        [this](const std::string& s1, const std::string& s2) {
            return distanceFromTo(s1, s2) > distanceFromTo(s2, s1);
        }   );
    for (auto &current_color: list_to_sort)
    {

        iterator_cnt = iterator_cnt + distanceFromTo(last_color, current_color);
        std::cout << current_color << "= "<<  iterator_cnt <<std::endl;
        last_color = current_color;
    }
    std::cout << iterator_cnt << std::endl;

}

