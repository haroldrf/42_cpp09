#include <list>
#include <iostream>

static int errmsg()
{
    std::cerr << "Error" << std::endl;
    return (1);
}

static int process_operator(std::list<float> &stack, char op)
{
    float   b;

    if (stack.size() < 2)
        return (1);
    b = stack.front();
    stack.pop_front();
    switch (op)
    {
        case '*' :
            stack.front() = stack.front() * b;
            break;
        case '/' :
            stack.front() = stack.front() / b;
            break;
        case '+' :
            stack.front() = stack.front() + b;
            break;
        case '-' :
            stack.front() = stack.front() - b;
    }
    return (0);
}
// quit a minimalistic implementation, spaces ' ' are just ignored !
int     main(int argc, char *argv[])
{
    std::list<float>    stack;
    char                *x = argv[1];
    std::string         operators("+-*/");                

    if (argc != 2)
        return (errmsg());
    while (*x)
    {        
        if (std::isdigit(*x))
            stack.push_front(*x - '0');
        else if (operators.find(*x) != std::string::npos)
        {
            if (process_operator(stack, *x))
                return (errmsg());
        }
        else if (*x != ' ')
            return (errmsg());
        ++x;
    }
    if (stack.size() > 1)
        return(errmsg());
    std::cout << stack.front() << std::endl;
    return (0);
}
