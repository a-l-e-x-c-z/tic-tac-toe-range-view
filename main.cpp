#include "tictactoe_view.h"
#include <iterator>

using namespace alex;

int main()
{
    std::vector<int> data{0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11};
    
    std::cout << " ---------- data -----------" << std::endl;
    for (auto v : data)
        std::cout << v << " ";

    auto view = data | tictactoe("OXO");

    std::cout << std::endl << " ---------- view -----------" << std::endl;
    
    for (auto v : view)
        std::cout << v << " ";
    
    
    std::cout << std::endl << " ----------- data ----------" << std::endl;
    for (auto v : data)
        std::cout << v << " ";
    

    // not divisible size and pattern length
    std::vector<int> data2 {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    auto view2 = data2 | "OX"_ttt;

    std::cout << std::endl << " ---------- view literal -----------" << std::endl;
    
    for (auto v2 : view2)
        std::cout << v2 << " ";    
    
    std::cout << "\n";
}


