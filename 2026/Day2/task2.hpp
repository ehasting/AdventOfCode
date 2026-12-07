//
// Created by eh on 05/12/23.
//

#ifndef DAY2_TASK2_HPP
#define DAY2_TASK2_HPP
#include <cmath>
#include <iostream>

class task2
{
public:
    void Run();
    void nextIteration(int &last_chain_idx, size_t listSize);
    int distanceFromTo(const std::string &from, const std::string &to);
};


#endif //DAY1_TASK2_HPP
