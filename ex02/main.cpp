#include "PmergeMe.hpp"

int     main(int argc, char *argv[])
{
    char        **input;
    int         N;
    bool        N_mode = true;
    int         ret = 0;
    
    if (argc == 1)
        return PmergeMe::UsageMsg();

    if (std::string(argv[1]) == "N" && argc == 3)
    {
        N = ::atoi(argv[2]);
        if (N > 0)
            input = PmergeMe::GenerateRandomStringNumbers(N);
        else
            return PmergeMe::UsageMsg();
    }
    else
    {
        input = argv + 1;
        N = argc - 1;
        N_mode = false;
    }

    try
    {
        PmergeMe::Deque.run(input, N);
        PmergeMe::Vector.run(input, N);
        PmergeMe::Vector_RB.run(input, N);
    }
    catch(const std::exception&)
    {
        ret = PmergeMe::UsageMsg();
    }
    
    if (N_mode)
        PmergeMe::CleanupRandomInput(input, N);
    
    return ret;
}
