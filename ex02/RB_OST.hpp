#ifndef RB_OST_HPP
#define RB_OST_HPP

#include <stdexcept>

enum Color {RED, BLACK};

typedef struct s_OST
{
    int x;
    s_OST *left;
    s_OST *right;
    s_OST *parent;
    int size;
    Color color;
} t_OST;


class RB_OST
{
    public:
        static void 	MoveTo(t_OST*& a, t_OST*& b, int src, int dst);
        static int      GetAtIndex(t_OST *x, int i);
        static int      GetSize(t_OST* t);

        RB_OST();
        ~RB_OST();

    private:
        static void     update_size(t_OST* t);
        static void     rotate_left(t_OST*& root, t_OST* x);
        static void     rotate_right(t_OST*& root, t_OST* x);
        static void     fix_insert(t_OST*& root, t_OST* z);
        static void     update_sizes_up(t_OST* node);
        static t_OST    *insert_at(t_OST* root, int pos, t_OST *new_node);
        static t_OST    *find_min( t_OST* node);
        static void     transplant(t_OST*& root, t_OST* u, t_OST* v);
        static void     fix_delete(t_OST*& root, t_OST* x, t_OST* x_parent);
        static t_OST    *erase_at(t_OST* root, int pos);
        static t_OST    *select(t_OST* t, int k);
};

#endif
