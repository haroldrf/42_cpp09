#include "VectRB.hpp"

// ORTHODOX CANONICAL FORM
VectRB::VectRB() : FordJohnsonSort<std::vector<int> >("Vector + RB_OST"), RB_OST(),
        OST_nodes(NULL), OST_counter(0) {}

VectRB::VectRB(const VectRB& other) 
    : FordJohnsonSort<std::vector<int> >(other), RB_OST(other), 
      OST_nodes(NULL), OST_counter(other.OST_counter) {
    if (other.OST_nodes != NULL && other.OST_counter > 0)
    {
        OST_nodes = new t_OST[OST_counter];
        for (int i = 0; i < OST_counter; i++)
            OST_nodes[i] = other.OST_nodes[i];
    }
}

VectRB& VectRB::operator=(const VectRB& other)
{
    if (this != &other)
    {
        FordJohnsonSort<std::vector<int> >::operator=(other);
        RB_OST::operator=(other);
        
        delete[] OST_nodes;
        OST_counter = other.OST_counter;
        
        if (other.OST_nodes != NULL && other.OST_counter > 0)
        {
            OST_nodes = new t_OST[OST_counter];
            for (int i = 0; i < OST_counter; i++)
                OST_nodes[i] = other.OST_nodes[i];
        }
        else
            OST_nodes = NULL;
    }
    return *this;
}

VectRB::~VectRB()
{
    delete[] OST_nodes;
}
/////////////////////////////////////////////////////////

void 	VectRB::MoveTo(t_OST*& a, t_OST*& b, int src, int dst)
{
    RB_OST::MoveTo(a, b, src, dst);
}


void VectRB::Sort()
{
    t_OST   *b;
    t_OST   *res;
    int     N = A.size();
    
    if (N == 1)
        return;

    OST_nodes = new t_OST[N];
    OST_counter = 0;

    SplitInTwo(N);
    b = MergeInsertion(res, N, 1);
    Insertion(res, b, 0);
    std::vector<int>::iterator it = A.begin();
    BuildBackVector(res, it);
}

t_OST *VectRB::MergeInsertion(t_OST *&res, int n, int rank)
{
	int     n_big = n / 2;
    int     n_small = n - n_big;
    t_OST	*b;
    
    if (n_big == 1)
	{
		res = MakeOST(A[0]);
        b = MakeOST(A[1]);
        if (n_small == 2)
        {
            t_OST *b2 = MakeOST(A[2]);
            MoveTo(b, b2, 0, 1);
        }
		return (b);
	}
	
	SplitInTwo(n_big);
    b = MergeInsertion(res, n_big, rank + 1);
    Insertion(res, b, rank);
    return (ApplyHistoryToSmalls(n_big, n_big, rank, (n_small > n_big ? true : false)));
}

void VectRB::Insertion(t_OST *&a, t_OST *&b, int rank)
{
	int		n_small = b->size;
	int		tk_minus = 0;
	int		k_JT = 1;

	while (n_small)
	{
		int	tk = (k_JT == 1 ? 1 : pow(2, k_JT) - tk_minus);
		int n_elem_to_move = std::min(tk - tk_minus, n_small);
		int	chain_length = pow(2, k_JT) - 1 - (tk - tk_minus - n_elem_to_move) ;
		for (int idx = n_elem_to_move - 1; idx >= 0; --idx)
            MoveSmallIntoMainChain(a, b, idx, chain_length - 1, rank);
        n_small -= n_elem_to_move;
		++k_JT;
		tk_minus = tk;
	}
}

t_OST *VectRB::ApplyHistoryToSmalls(int idx, int n, int rank, bool add_one)
{
    int     n_big = n / 2;
    int     n_small = n - n_big;
    t_OST   *a;
    t_OST   *b;
    
    typename std::vector<IntTriple>::iterator   move = history[rank].begin();
    while (move != history[rank].end() && move->type == 0)
    {
        std::swap(A[move->src + idx], A[move->dst + idx]);
        ++move;
    }
    
    if ((size_t)rank == history.size() - 1)
    {
        a = MakeOST(A[idx]);
        b = MakeOST(A[idx + 1]);
        if (n == 3)
        {
            t_OST *b2 = MakeOST(A[idx + 2]);
            MoveTo(b, b2, 0, 1);
        }
    }
    else 
    {
        a = ApplyHistoryToSmalls(idx, n_big, rank + 1, false);
        b = ApplyHistoryToSmalls(idx + n_big, n_big, rank + 1, (n_big < n_small ? true : false));
    }
    while (move != history[rank].end())
    {
        MoveTo(a, b, move->src, move->dst); 
        ++move;
    }
    if (add_one)
    {
        t_OST *last_alone = MakeOST(A[idx + n]);
        MoveTo(a, last_alone, 0, a->size);
    }
    return (a);
}

void VectRB::MoveSmallIntoMainChain(t_OST *&a, t_OST *&b, int i, int last, int rank)
{
	int first = 0;
    int value_to_insert = GetAtIndex(b, i);

	if (last == 0)	//optimize it - no need to split and then move back ?
	{
		MoveTo(a, b, i, 0);
        IntTriple move = {1, i, 0};
		history[rank].push_back(move);
		return;
	}
	int	to_check;
	while (first != last)
	{
		to_check = first + (last - first) / 2;
		++comparisonCount;
		if (value_to_insert > GetAtIndex(a, to_check))
			first = to_check + 1;
		else
		{
			if (to_check == first) break;
			last = to_check - 1;
		}
	}
	if (to_check == first)
	{
		MoveTo(a, b, i, first);
        IntTriple move = {1, i, first};
		history[rank].push_back(move);
		return;
	}
	++comparisonCount;
	if ((value_to_insert > GetAtIndex(a, first)) )
	{
		MoveTo(a, b, i, first + 1);
        IntTriple move = {1, i, first + 1};
		history[rank].push_back(move);
	}
	else
	{
		MoveTo(a, b, i, first);
        IntTriple move = {1, i, first};
		history[rank].push_back(move);
	}
}

void VectRB::BuildBackVector(t_OST *node, std::vector<int>::iterator &it)
{
    if (node == NULL)
        return;
    BuildBackVector(node->left, it);
    *(it++) = node->x;
    BuildBackVector(node->right, it);
}

t_OST* VectRB::MakeOST(int x)
{
    t_OST   *node = OST_nodes + OST_counter++;

    node->x = x;
    node->left = node->right = node->parent = NULL;
    node->size = 1;
    node->color = RED;
    return node;
}