#ifndef FORDJOHNSONSORT_HPP
#define FORDJOHNSONSORT_HPP

#include <string>
#include <iostream>
#include <sstream>
#include <sys/time.h>
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <climits>

template <typename Container>
class FordJohnsonSort
{
    public:
        void     run(char** input, int N);
        
        // ORTHODOX CANONICAL FORM
        FordJohnsonSort(const std::string name);
        FordJohnsonSort();
        FordJohnsonSort(const FordJohnsonSort& other);
        FordJohnsonSort& operator=(const FordJohnsonSort& other);
        virtual ~FordJohnsonSort();

    protected:
        // SOME KEYWORDS
        struct IntTriple {int type, src, dst;};
        typedef std::vector<std::vector<IntTriple> >   History;
        
        // ATTRIBUTES
        Container       A;
        std::string     name;
        size_t          comparisonCount;
        long            elapsed_us;
        History         history;

        // PARSER
        void            ParseIntoContainer(char **input, int N);
        // ALGORITHM
        virtual void    Sort();
        void            MergeInsertion(int n, int rank);
        void            SplitInTwo(int n);
        void            Insertion(int n, int rank);
        void            ApplyHistoryToSmalls(int idx, int n, int rank);
        void            MoveSmallIntoMainChain(int i, int last, int rank);
        void            MoveTo(int src_idx, int dst_idx);
        // UTILS
        bool            IsSorted();
        std::string     PrintA();
};

#include "FordJohnsonSort.tpp"

#endif
