#ifndef PMERGEME_HPP
#define PMERGEME_HPP

#include <vector>
#include <deque>
#include <cstdio>
#include "FordJohnsonSort.hpp"
#include "VectRB.hpp"

class PmergeMe
{
    public:
        static char                                 **GenerateRandomStringNumbers(int N);
        static void                                 CleanupRandomInput(char **input, int N);
        static int                                  UsageMsg();
        static FordJohnsonSort<std::deque<int> >    Deque;
        static FordJohnsonSort<std::vector<int> >   Vector;
        static VectRB                               Vector_RB;

    private:
        PmergeMe();
        ~PmergeMe();
};

#endif
