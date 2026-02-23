NAME = PmergeMe

SRCS = main.cpp PmergeMe.cpp RB_OST.cpp VectRB.cpp
HEADERS = PmergeMe.hpp FordJohnsonSort.hpp FordJohnsonSort.tpp RB_OST.hpp VectRB.hpp
OBJS = $(SRCS:.cpp=.o)
CXX = c++
CXXFLAGS = -Wall -Wextra -Werror -std=c++98 
# CXXFLAGS += -g
CXXFLAGS += -O3
# CXXFLAGS += -flto -Wno-alloc-size-larger-than
# CXXFLAGS += -ffunction-sections -finline-functions

all: $(NAME)

$(NAME): $(OBJS) $(HEADERS)
	$(CXX) $(CXXFLAGS) $(OPTFLAGS) -o $(NAME) $(OBJS)

%.o: %.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) $(OPTFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
