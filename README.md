# tic-tac-toe-range-view

## auto view = data | tictactoe("OXOXX");

Toy implementation of iterator, range view in C++.

The well know TicTacToe game uses O and X marks for playing the games on the grid.
In this implementation of C++ iterator and range view the mark X and O are used to declare ranges 
to be used (O) or not used (X) in the output view.

The iterator/view input is any container std::vector, std::array, std::list etc.
The output is the iterator/view with items selected from input container by TicTacToe pattern in std::string parameter.

For example there is container/array with integer numbers [0,1,2,3,4,5,6,7,8,9,10,11].
If the TicTacToe pattern is "O" the whole range is used and whole array is returned in view e.g. [0,1,2,3,4,5,6,7,8,9,10,11].
If the TicTacToe pattern is "X" the whole range is not used and empty view is returned e.g. [].

Any number of marks can be used in the pattern, if the pattern has more marks than the length of the container data, then the pattern
is trimmed and only the exact count of pattern marks equal to container length is used.

The pattern "OXOXOXOXOXOX" will return only the half of items e.g. [0,2,4,6,8,10].
The patterns "OOXX", "OOOXXX"  is same as the pattern "OX".

The pattern "OXO" has 3 subranges, and if the length of the container data is divisible by the subrange count, 
then the expected number of items in the subrange is returned or ignored.

The subrange count is calculated from integer values container dat length and tictactoe pattern length,
so in the case the container data length is not exctly divisible subrange count the result is still integer number 
of subrange count, but it depends on the integer divion.

This iterator/view can be used to sample data from data containers according to TicTacToe pattern.

Google Test framework is used for tests in the g-tests.cpp source file.

The file main.cpp is small example how the tictactoe iterator/range view can be used.

## How to build and run

cd tictactoe-view
mkdir build
cd build
cmake ..
make
./main
./fake-main
./g-tests
