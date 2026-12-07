//
// Created by eh on 05/12/23.
//

#ifndef DAY1_TASK1_HPP
#define DAY1_TASK1_HPP
#include <cmath>
#include <iostream>
#include <unordered_map>

class task1
{
public:
    void Run();
    bool isPositive(int num)
    {
        return num > 0;
    }
    void nextIteration(int &last_chain_idx, size_t listSize);
};


#endif //DAY1_TASK1_HPP
