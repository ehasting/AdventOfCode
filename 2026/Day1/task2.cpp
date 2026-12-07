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

void task2::Run()
{
    std::cout << "Task :: " << std::source_location::current().function_name() << std::endl;
    std::ifstream file("payload.txt");
    std::string line;
    std::regex digits_regex("(\\d*)");
    std::unordered_map<int, int> ids;
    while(getline(file, line))
    {
        std::vector<std::string> digit;
        for (std::sregex_iterator n(line.begin(), line.end(), digits_regex), end; n != end; ++n)
        {
            const std::smatch& m = *n;
            if (m.str(1).empty()) {
                continue;
            }
            //std::cout << "DEBUG: " << m.str(1) << std::endl;
            auto num = std::stoi(m.str(1));
            //std::cout << num << std::endl;
            if (auto it = ids.find(num); it != ids.end()) {
                it->second++;
            } else {
                ids[num] = 1;
            }
        }
    }

    std::vector<std::pair<int, int>> sorted_list(ids.begin(), ids.end());

    std::sort(sorted_list.begin(), sorted_list.end(), [](const auto& a, const auto& b) {
        return a.second < b.second; // Use > for descending order
    });
    long sum = 1;
    const int top = 3;
    int cnt = 0;
    for (const auto& [name, score] : sorted_list) {
        cnt++;
        std::cout << name << ": " << score << "\n";
        sum = sum * name;
        if (cnt == top) break;

    }
    std::cout << sum << std::endl;
}
