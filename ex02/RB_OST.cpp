// TODO => double check all of that...

#include "RB_OST.hpp"

RB_OST::RB_OST() {}

RB_OST::~RB_OST() {}

int RB_OST::GetSize(t_OST* t)
{ 
    return t ? t->size : 0; 
}

void RB_OST::update_size(t_OST* t)
{
    if (t) t->size = 1 + GetSize(t->left) + GetSize(t->right);
}

int RB_OST::GetAtIndex(t_OST* t, int k)
{
    int n = GetSize(t);
    if (k < 0 || k >= n) throw std::runtime_error("get_at: index out of bounds");
    while (t)
    {
        int ls = GetSize(t->left);
        if (k < ls) t = t->left;
        else if (k == ls) return t->x;
        else { k -= ls + 1; t = t->right; }
    }
    throw std::runtime_error("get_at: unexpected null");
}

// Rotate left
void RB_OST::rotate_left(t_OST*& root, t_OST* x)
{
    t_OST* y = x->right;
    x->right = y->left;
    
    if (y->left) y->left->parent = x;
    y->parent = x->parent;
    
    if (!x->parent) root = y;
    else if (x == x->parent->left) x->parent->left = y;
    else x->parent->right = y;
    
    y->left = x;
    x->parent = y;
    
    update_size(x);
    update_size(y);
}

// Rotate right
void RB_OST::rotate_right(t_OST*& root, t_OST* y)
{
    t_OST* x = y->left;
    y->left = x->right;
    
    if (x->right) x->right->parent = y;
    x->parent = y->parent;
    
    if (!y->parent) root = x;
    else if (y == y->parent->left) y->parent->left = x;
    else y->parent->right = x;
    
    x->right = y;
    y->parent = x;
    
    update_size(y);
    update_size(x);
}

// Fix insertion violations
void RB_OST::fix_insert(t_OST*& root, t_OST* z)
{
    while (z->parent && z->parent->color == RED && z->parent->parent)
    {
        if (z->parent == z->parent->parent->left)
        {
            t_OST* y = z->parent->parent->right;
            if (y && y->color == RED)
            {
                z->parent->color = BLACK;
                y->color = BLACK;
                z->parent->parent->color = RED;
                z = z->parent->parent;
            }
            else
            {
                if (z == z->parent->right)
                {
                    z = z->parent;
                    rotate_left(root, z);
                }
                z->parent->color = BLACK;
                z->parent->parent->color = RED;
                rotate_right(root, z->parent->parent);
            }
        }
        else
        {
            t_OST* y = z->parent->parent->left;
            if (y && y->color == RED)
            {
                z->parent->color = BLACK;
                y->color = BLACK;
                z->parent->parent->color = RED;
                z = z->parent->parent;
            }
            else
            {
                if (z == z->parent->left)
                {
                    z = z->parent;
                    rotate_right(root, z);
                }
                z->parent->color = BLACK;
                z->parent->parent->color = RED;
                rotate_left(root, z->parent->parent);
            }
        }
    }
    if (root) root->color = BLACK;
}

// Update sizes up to root
void RB_OST::update_sizes_up(t_OST* node)
{
    while (node)
    {
        update_size(node);
        node = node->parent;
    }
}

// Insert at specific position
t_OST* RB_OST::insert_at(t_OST* root, int pos, t_OST *new_node)
{
    new_node->left = new_node->right = new_node->parent = NULL;
    new_node->size = 1;
    new_node->color = RED;
    
    if (!root)
    {
        new_node->color = BLACK;
        return new_node;
    }
    
    t_OST* current = root;
    t_OST* parent = NULL;
    bool go_left = false;
    
    while (current)
    {
        parent = current;
        current->size++;
        
        int left_size = GetSize(current->left);
        
        if (pos <= left_size)
        {
            go_left = true;
            current = current->left;
        } 
        else
        {
            go_left = false;
            pos -= left_size + 1;
            current = current->right;
        }
    }
    
    new_node->parent = parent;
    if (go_left)
        parent->left = new_node;
    else
        parent->right = new_node;
    
    fix_insert(root, new_node);
    return root;
}

// Find minimum node in subtree
t_OST* RB_OST::find_min(t_OST* node)
{
    while (node->left) node = node->left;
    return node;
}

// Replace node u with node v
void RB_OST::transplant(t_OST*& root, t_OST* u, t_OST* v)
{
    if (!u->parent) root = v;
    else if (u == u->parent->left) u->parent->left = v;
    else u->parent->right = v;
    
    if (v) v->parent = u->parent;
}

// Fix deletion violations
void RB_OST::fix_delete(t_OST*& root, t_OST* x, t_OST* x_parent)
{
    while (x != root && (!x || x->color == BLACK)) {
        if (x == x_parent->left) {
            t_OST* w = x_parent->right;
            if (w->color == RED)
            {
                w->color = BLACK;
                x_parent->color = RED;
                rotate_left(root, x_parent);
                w = x_parent->right;
            }
            if ((!w->left || w->left->color == BLACK) && (!w->right || w->right->color == BLACK))
            {
                w->color = RED;
                x = x_parent;
                x_parent = x->parent;
            }
            else
            {
                if (!w->right || w->right->color == BLACK)
                {
                    if (w->left) w->left->color = BLACK;
                    w->color = RED;
                    rotate_right(root, w);
                    w = x_parent->right;
                }
                w->color = x_parent->color;
                x_parent->color = BLACK;
                if (w->right) w->right->color = BLACK;
                rotate_left(root, x_parent);
                x = root;
            }
        }
        else
        {
            t_OST* w = x_parent->left;
            if (w->color == RED)
            {
                w->color = BLACK;
                x_parent->color = RED;
                rotate_right(root, x_parent);
                w = x_parent->left;
            }
            if ((!w->right || w->right->color == BLACK) && (!w->left || w->left->color == BLACK)) 
            {
                w->color = RED;
                x = x_parent;
                x_parent = x->parent;
            }
            else
            {
                if (!w->left || w->left->color == BLACK)
                {
                    if (w->right) w->right->color = BLACK;
                    w->color = RED;
                    rotate_left(root, w);
                    w = x_parent->left;
                }
                w->color = x_parent->color;
                x_parent->color = BLACK;
                if (w->left) w->left->color = BLACK;
                rotate_right(root, x_parent);
                x = root;
            }
        }
    }
    if (x) x->color = BLACK;
}

// Delete node at specific position
t_OST *RB_OST::erase_at(t_OST* root, int pos)
{
    if (!root) return NULL;
    
    t_OST* current = root;
    
    while (current)
    {
        int left_size = GetSize(current->left);
        
        if (pos < left_size)
            current = current->left;
        else if (pos == left_size)
            break;
        else
        {
            pos -= left_size + 1;
            current = current->right;
        }
    }
    
    if (!current) return root;
    
    t_OST* y = current;
    t_OST* x;
    t_OST* x_parent;
    Color y_original_color = y->color;
    
    if (!current->left)
    {
        x = current->right;
        x_parent = current->parent;
        transplant(root, current, current->right);
    }
    else if (!current->right)
    {
        x = current->left;
        x_parent = current->parent;
        transplant(root, current, current->left);
    }
    else
    {
        y = find_min(current->right);
        y_original_color = y->color;
        x = y->right;
        x_parent = y->parent;
        
        if (y->parent == current)
            x_parent = y;
        else 
        {
            transplant(root, y, y->right);
            y->right = current->right;
            y->right->parent = y;
            x_parent = y->parent;
        }
        
        transplant(root, current, y);
        y->left = current->left;
        y->left->parent = y;
        y->color = current->color;
    }
    
    update_sizes_up(x_parent);
    
    if (y_original_color == BLACK && root)
        fix_delete(root, x, x_parent);

    return root;
}

t_OST *RB_OST::select(t_OST* t, int k)
{
    if (!t) throw std::runtime_error("Index out of bounds");
    
    int left_size = GetSize(t->left);
    if (k < left_size) return select(t->left, k);
    else if (k == left_size) return t;
    else return select(t->right, k - left_size - 1);
}

// Move element from position src in tree b to position dst in tree a
void RB_OST::MoveTo(t_OST*& a, t_OST*& b, int src, int dst)
{
    t_OST *node = select(b, src);
    b = erase_at(b, src);
    a = insert_at(a, dst, node);
}
