//
// Created by eh on 05/12/23.
//

#include "task1.hpp"
#include <iostream>
#include <fstream>
#include <string>
#include <regex>
#include <vector>
#include <source_location>

void task1::nextIteration(int &last_chain_idx, size_t listSize) {
    if (last_chain_idx == listSize - 1) {
        last_chain_idx = 0;
    }
    else {
        last_chain_idx++;
    }
}


void task1::Run()
{
    std::vector<std::string> colorchain{"r", "o", "y", "g", "b", "v"};
    std::cout << "Task :: " << std::source_location::current().function_name() << std::endl;
    std::ifstream file("payload.txt");
    std::string line;
    std::regex digits_regex("([roygbv])");
    std::unordered_map<int, int> ids;
    long iterator_cnt = -1;
    int local_cnt = 0;
    int last_chain_idx = 0;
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
            local_cnt = 0;
            bool running = true;
            while (running) {
                local_cnt++;
                if (colorchain[last_chain_idx] == m.str(1)) {
                    iterator_cnt = iterator_cnt + local_cnt;
                    nextIteration(last_chain_idx, colorchain.size());

                    break;
                }
                nextIteration(last_chain_idx, colorchain.size());


            }
            std::cout << iterator_cnt << std::endl;
        }
    }

}
