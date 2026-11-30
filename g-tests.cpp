#include <gtest/gtest.h>
#include <iostream>
#include <vector>
#include <list>
#include <algorithm>
#include <ranges>
#include "tictactoe_view.h"

using namespace alex;

// test #1
TEST(TicTacToe, FullRangeO)
{
    std::vector<int> data{0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11};

    auto view = data | tictactoe("O");

    int i=0;
    for(auto v : view)
    {
        //std::cout << "data:" << data[i] << " full view:" << v << std::endl;
        EXPECT_EQ(data[i], v);
        i++;
    }
}

// test #2
TEST(TicTacToe, FullRangeLiteralO)
{
    std::vector<int> data{0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11};

    auto view = data | "O"_ttt;

    int i=0;
    for(auto v : view)
    {
        //std::cout << "data:" << data[i] << " full view:" << v << std::endl;
        EXPECT_EQ(data[i], v);
        i++;
    }
}

// test #3
TEST(TicTacToe, FullRangeOO)
{
    std::vector<int> data{0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11};

    auto view = data | tictactoe("OO");

    int i=0;
    for(auto v : view)
    {
        //std::cout << "data:" << data[i] << " full view:" << v << std::endl;
        EXPECT_EQ(data[i], v);
        i++;
    }
}

// test #4
TEST(TicTacToe, FullRangeLiteralOO)
{
    std::vector<int> data{0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11};

    auto view = data | tictactoe("OO");

    int i=0;
    for(auto v : view)
    {
        //std::cout << "data:" << data[i] << " full view:" << v << std::endl;
        EXPECT_EQ(data[i], v);
        i++;
    }
}

// test #5
TEST(TicTacToe, LongestPatternO)
{
    std::list<char> data{'a', 'b', 'c', 'd', 'e', 'f', 'g', 'h', 'i', 'j'};

    auto view = data | tictactoe("OOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOO");

    EXPECT_EQ(data.size(), std::ranges::size(view));
}

// test #6
TEST(TicTacToe, LinkedListFull)
{
    std::list<char> data{'a', 'b', 'c', 'd', 'e', 'f', 'g', 'h', 'i', 'j'};

    auto view = data | tictactoe("O");
    
    //for (auto c : view)
    //    std::cout << c << " ";
    //std::cout << std::endl;

    EXPECT_EQ(data.size(), std::ranges::size(view));
}

// test #7
TEST(TicTacToe, EmptyRange)
{
    std::vector<int> data{0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11};

    auto view = data | tictactoe("X");

    size_t vsize = 0;

    for (auto v : view)
        vsize++;

    //std::cout << "vsize: " << vsize << std::endl;     
    EXPECT_EQ(vsize, 0);
}

// test #8
TEST(TicTacToe, EmptyRangeLiteral)
{
    std::vector<int> data{0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11};

    auto view = data | "X"_ttt;

    size_t vsize = 0;

    for (auto v : view)
        vsize++;

    //std::cout << "vsize: " << vsize << std::endl;     
    EXPECT_EQ(vsize, 0);
}

// test #9
TEST(TicTacToe, LongestPatternXLiteral)
{
    std::list<char> data{'a', 'b', 'c', 'd', 'e', 'f', 'g', 'h', 'i', 'j'};

    auto view = data | "XXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXX"_ttt;

    int count = 0;
    for (auto v : view)
        count++;

    EXPECT_EQ(count, 0);
}

// test #10
TEST(TicTacToe, LiteralCheckOXOX)
{
    std::vector<int> data{0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11};
    std::vector<int> wanted_output{0, 1, 2, 6, 7, 8};

    auto view = data | "OXOX"_ttt;

    /*for (auto v : view)
    {
        
       std::cout << "v:" << v << ", ";
    }
    std::cout << std::endl;*/
    

    int i=0;

    for (auto v : view)
    {

       EXPECT_EQ(wanted_output[i], v);
       i++;
    }
}

// test #11
TEST(TicTacToe, LiteralCheckXOXO)
{
    std::vector<int> data{0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11};
    std::vector<int> wanted_output{3, 4, 5, 9, 10, 11};

    auto view = data | "XOXO"_ttt;

    /*
    for (auto v : view)
    {
        
       std::cout << "v:" << v << ", ";
    }
    std::cout << std::endl;
    */

    int i=0;

    for (auto v : view)
    {

       EXPECT_EQ(wanted_output[i], v);
       i++;
    }
}

// test #12
TEST(TicTacToe, EmptyVectorPatternO)
{
    std::vector<int> data;

    auto view = data | "O"_ttt;

    int count = 0;
    for (auto v : view)
    {
       count++; 
       //std::cout << "v:" << v << ", ";
    }
    //std::cout << std::endl;
    EXPECT_EQ(count, 0);
}

// test #13
TEST(TicTacToe, EmptyVectorPatternX)
{
    std::vector<int> data;

    auto view = data | "X"_ttt;

    int count = 0;
    for (auto v : view)
    {
       count++; 
       //std::cout << "v:" << v << ", ";
    }
    //std::cout << std::endl;
    EXPECT_EQ(count, 0);
}

// test #14
TEST(TicTacToe, VectorSize4PatternOX)
{
    std::vector<int> data{22,33,44,55};

    auto view = data | "OX"_ttt;

    int count = 0;
    int value[2] {0,0};
    for (auto v : view)
    { 
       value[count] = v;
       count++;
       //std::cout << "v:" << v << ", ";
    }
    //std::cout << std::endl;
    EXPECT_EQ(count, 2);
    EXPECT_EQ(value[0], 22);
    EXPECT_EQ(value[1], 33);
}

// test #15
TEST(TicTacToe, TestIterator)
{
    std::vector<int> data{11,22,33,44,55,66,77,88,99,111,222,333,444,555,666,777};

    //       O             X               O                X
    // [11,22,33,44],[55,66,77,88],[99,111,222,333],[444,555,666,777]

    using V = std::ranges::ref_view<std::vector<int>>;
    tictactoe_view<V>::iterator test_iter (data.begin(), data.end(), "OXOX");

    int count=0;
    int values[8] {0,0,0,0,0,0,0,0};

    while (!test_iter.finished())
    {
        //std::cout << *test_iter << " ";
        values[count]=*test_iter;
        ++test_iter;
        ++count;
    } 

    std::cout << std::endl;
    EXPECT_EQ(count, 8);

    EXPECT_EQ(values[0], 11);
    EXPECT_EQ(values[1], 22);
    EXPECT_EQ(values[2], 33);
    EXPECT_EQ(values[3], 44);
    EXPECT_EQ(values[4], 99);
    EXPECT_EQ(values[5], 111);
    EXPECT_EQ(values[6], 222);
    EXPECT_EQ(values[7], 333);   
}
