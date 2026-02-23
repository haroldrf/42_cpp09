#include "FordJohnsonSort.hpp"

// ORTHODOX CANONICAL FORM
template <typename Container>
FordJohnsonSort<Container>::FordJohnsonSort(const std::string name) 
    : A(), name(name), comparisonCount(0), elapsed_us(0), history() {}

template <typename Container>
FordJohnsonSort<Container>::FordJohnsonSort() 
    : A(), name(""), comparisonCount(0), elapsed_us(0), history() {}

template <typename Container>
FordJohnsonSort<Container>::FordJohnsonSort(const FordJohnsonSort& other) 
    : A(other.A), name(other.name), comparisonCount(other.comparisonCount), 
      elapsed_us(other.elapsed_us), history(other.history) {}

template <typename Container>
FordJohnsonSort<Container>& FordJohnsonSort<Container>::operator=(const FordJohnsonSort& other)
{
    if (this != &other) {
        A = other.A;
        name = other.name;
        comparisonCount = other.comparisonCount;
        elapsed_us = other.elapsed_us;
        history = other.history;
    }
    return *this;
}

template <typename Container>
FordJohnsonSort<Container>::~FordJohnsonSort() {}

///////////////////////////////////////////////////

template <typename Container>
void FordJohnsonSort<Container>::run(char** input, int N)
{
    struct timeval t_start, t_end;
    
    comparisonCount = 0;
    gettimeofday(&t_start, NULL);
    ParseIntoContainer(input, N);
    std::cout << "### RESULTS for " << name << " ###" << std::endl;
    std::cout << "Before:\t\t" << PrintA() << std::endl;
    Sort();
    std::cout << "After:\t\t"  << PrintA() << std::endl;
    gettimeofday(&t_end, NULL);
    elapsed_us = (t_end.tv_sec - t_start.tv_sec) * 1000000 + (t_end.tv_usec - t_start.tv_usec);

    std::cout << "Is Sorted ?\t" << (IsSorted() ? "yes" : "no") << std::endl;
    std::cout << "N_Comparisons:\t" << comparisonCount << std::endl;
    std::cout << "Time to process a range of " << A.size() << " elements: ";
    std::cout << std::scientific << static_cast<double>(elapsed_us) / 1000000 << "s" << std::endl << std ::endl;
}

template <typename Container>
void FordJohnsonSort<Container>::ParseIntoContainer(char **input, int N)
{
    // A.reserve(argc - 1);  // TODO : works only for vector, specialize/overload that...
    for (int i = 0; i < N; ++i)
    {
        char* endptr;
        long num = std::strtol(input[i], &endptr, 10);
        
        if (*endptr != '\0' || input[i][0] == '\0')
            throw std::invalid_argument("Error: invalid input");
        
        if (num < 0)
            throw std::invalid_argument("Error: invalid input");
        
        if (num > INT_MAX)
            throw std::invalid_argument("Error: invalid input");
        
        A.push_back(static_cast<int>(num));
    }
}

template <typename Container>
void FordJohnsonSort<Container>::Sort()
{
    int         N = A.size();

    if (N == 1)
        return;

    SplitInTwo(N);
    MergeInsertion(N, 1);
    Insertion(N, 0);
}

template <typename Container>
void FordJohnsonSort<Container>::MergeInsertion(int n, int rank)
{
    int      n_big = n / 2;

    if (n_big == 1)
        return;

    SplitInTwo(n_big);
    MergeInsertion(n_big, rank + 1);
    Insertion(n_big, rank);
    ApplyHistoryToSmalls(n_big, n_big, rank);
}

template <typename Container>
void FordJohnsonSort<Container>::SplitInTwo(int n)
{
    int n2 = n / 2;

    history.push_back(std::vector<IntTriple>());
    history.back().reserve(n);
    
    for (int i = 0; i < n2; ++i)
    {
        ++comparisonCount;
        if (A[i] < A[i + n2])
        {
            std::swap(A[i], A[i + n2]);
            IntTriple swap = {0, i, i + n2};
            history.back().push_back(swap);
        }
    }
}

template <typename Container>
void FordJohnsonSort<Container>::Insertion(int n, int rank)
{
    int     n_big = n / 2;
    int     n_small = n - n_big;
    int     tk_minus = 0;
    int     k = 1;

    while (n_small)
    {
        int tk = (k == 1 ? 1 : pow(2, k) - tk_minus);
        int n_elem_to_move = std::min(tk - tk_minus, n_small);
        int chain_length = pow(2, k) - 1 - (tk - tk_minus - n_elem_to_move) ;
        int idx = n_big + n_elem_to_move - 1;
        while (n_elem_to_move--)
        {
            MoveSmallIntoMainChain(idx, chain_length - 1, rank);   
            --n_small;
            ++n_big;
        }
        ++k;
        tk_minus = tk;
    }
}
template <typename Container>
void FordJohnsonSort<Container>::MoveSmallIntoMainChain(int i, int last, int rank)
{
    int first = 0;

    if (last == 0)  // TODO : optimize it -> no need to split and then move back ?...
    {
        MoveTo(i, 0);
        IntTriple move = {1, i, 0};
        history[rank].push_back(move);
        return;
    }
    int to_check;
    while (first != last)
    {
        to_check = first + (last - first) / 2;
        ++comparisonCount;
        if (A[i] > A[to_check])
            first = to_check + 1;
        else
        {
            if (to_check == first) break;
            last = to_check - 1;
        }
    }
    if (to_check == first)
    {
        MoveTo(i, first);
        IntTriple move = {1, i, first};
        history[rank].push_back(move);
        return;
    }
    ++comparisonCount;
    if (A[i] > A[first])
    {
        MoveTo(i, first + 1);
        IntTriple move = {1, i, first + 1};
        history[rank].push_back(move);
    }
    else
    {
        MoveTo(i, first);
        IntTriple move = {1, i, first};
        history[rank].push_back(move);
    }
} // TODO: split that fct, too long...

template <typename Container>
void FordJohnsonSort<Container>::MoveTo(int src_idx, int dst_idx)
{
    (void)src_idx;
    (void)dst_idx;

    typename Container::iterator    src = A.begin() + src_idx;
    typename Container::iterator    dst = A.begin() + dst_idx;

    if (src < dst) 
        // std::rotate(src, src + 1, dst + 1);
        std::cerr << "Moving Forward => that must be a bug !!" << std::endl;
    else if (src > dst)
        std::rotate(dst, src, src + 1);
}

template <typename Container>
void FordJohnsonSort<Container>::ApplyHistoryToSmalls(int idx, int n, int rank)
{
    int     n_big = n / 2;
    
    if ((size_t)rank == history.size())
        return;
    
    typename std::vector<IntTriple>::iterator   move = history[rank].begin();
    while (move != history[rank].end() && move->type == 0)
    {
        std::swap(A[move->src + idx], A[move->dst + idx]);
        ++move;
    }

    ApplyHistoryToSmalls(idx, n_big, rank + 1);
    ApplyHistoryToSmalls(idx + n_big, n_big, rank + 1);
    
    while (move != history[rank].end())
    {
        MoveTo(move->src + idx, move->dst + idx); 
        ++move;
    }
}

template <typename Container>
bool FordJohnsonSort<Container>::IsSorted()
{
    for (size_t i = 0; i < A.size() - 1; ++i)
    {
        if (A[i] > A[i+1])
            return false;
    }   
    return true;
}

template <typename Container>
std::string FordJohnsonSort<Container>::PrintA()
{
    std::ostringstream res;

    if (A.size() <= 5)
    {
        for (size_t i = 0; i < A.size(); ++i)
            res << A[i] << " ";
    }
    else
    {
        for (size_t i = 0; i < 4; ++i)
            res << A[i] << " ";
        res << "[...]";
    }
    return res.str();
}
