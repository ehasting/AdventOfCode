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
#include <print>

void task2::nextIteration(int &last_chain_idx, const size_t listSize) {
    if (last_chain_idx == listSize - 1) {
        last_chain_idx = 0;
    }
    else {
        last_chain_idx++;
    }
}

int task2::distanceFromTo(const std::string &from, const std::string &to)
{
    const std::vector<std::string> colorchain{"r", "o", "y", "g", "b", "v"};
    int local_cnt = 1;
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
        if (colorchain[next] == to) {
            // std::println(" {} => {}: {}", from, to, local_cnt);
            return local_cnt;
        }
        local_cnt++;
    }
}

bool task2::hasLetter(std::vector<std::string> &list, std::string &letter)
{
    if(std::ranges::find(list, letter) != list.end())
    {
        return true;
    }
    return false;
}

void task2::Run()
{
    std::cout << "Task :: " << std::source_location::current().function_name() << std::endl;

    std::vector<std::string> colorchain{"r", "o", "y", "g", "b", "v"};

    std::ifstream file("payload.txt");
    std::string line;
    std::regex digits_regex("([roygbv])");
    std::unordered_map<int, int> ids;
    std::vector<std::string> list_to_sort;
    long iterator_cnt = 0;

    list_to_sort.push_back("r");

    while(getline(file, line))
    {
        std::vector<std::string> digit;
        for (std::sregex_iterator n(line.begin(), line.end(), digits_regex), end; n != end; ++n)
        {
            const std::smatch& m = *n;
            auto current_color = m.str(1);
            if (current_color.empty())
            {
                continue;
            }
            list_to_sort.push_back(current_color);
        }
    }
    std::string last_letter = "r";
    bool isfirst = true;
    std::vector<std::string> sorted_list;
    while  (!list_to_sort.empty())
    {
        if (isfirst)
        {
            isfirst = false;
            last_letter = "r";
        }
        else
        {
            last_letter = list_to_sort[0];
        }
        int bestCase = 0;
        auto bestInnerIndex = 0;
        std::string bestLetter;
        std::println("");

        for (int inner_idx = 1; inner_idx < list_to_sort.size(); inner_idx++)
        {
            const auto& inner_color = list_to_sort[inner_idx];
            auto currentdist = distanceFromTo(last_letter, inner_color);
            if (bestCase < currentdist)
            {
                bestCase = currentdist;
                bestLetter = inner_color;
                bestInnerIndex = inner_idx;
                std::println("({} -> {}) {} => {}: {}", last_letter, inner_color, bestCase, bestLetter, bestInnerIndex);
            }
            if (bestCase == 6)
                break;
        }

        if (!bestLetter.empty())
        {
            sorted_list.push_back(bestLetter);
            std::println("{}", bestLetter);
        }
        list_to_sort.erase(list_to_sort.begin() + bestInnerIndex);
        /*
        if (!list_to_sort.empty())
        {
            last_letter = list_to_sort[0];
        }
        */

    }

    std::println("done sort");

    std::string last_color = "r";
    for (auto &current_color: sorted_list)
    {

        iterator_cnt = iterator_cnt + distanceFromTo(last_color, current_color);
        std::cout << current_color << " = "<<  iterator_cnt <<std::endl;
        last_color = current_color;
    }
    std::cout << iterator_cnt << std::endl;

}

