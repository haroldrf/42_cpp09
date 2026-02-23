#ifndef VECTRB_HPP
#define VECTRB_HPP

#include <vector>
#include "FordJohnsonSort.hpp"
#include "RB_OST.hpp"


class VectRB : public FordJohnsonSort<std::vector<int> >, public RB_OST
{
    public:
        VectRB();
        VectRB(const VectRB& other);
        VectRB& operator=(const VectRB& other);
        ~VectRB();
    
    private:
        t_OST           *OST_nodes;
        int             OST_counter;
    
        void            Sort();
        t_OST           *MergeInsertion(t_OST *&res, int n, int rank);
        void	        Insertion(t_OST *&a, t_OST *&b, int rank);
        t_OST           *ApplyHistoryToSmalls(int idx, int n, int rank, bool add_one);
        void            MoveSmallIntoMainChain(t_OST *&a, t_OST *&b, int i, int last, int rank);
        void 	        MoveTo(t_OST*& a, t_OST*& b, int src, int dst);
        void            BuildBackVector(t_OST *node, std::vector<int>::iterator &it);
        t_OST*          MakeOST(int x);
};

#endif
