#ifndef _TICTACTOE_VIEW_H_
#define _TICTACTOE_VIEW_H_

#include <iostream>
#include <vector>
#include <ranges>
#include <iterator>
#include <utility>
#include <string>
#include <cstddef>

namespace alex {

// tictactoe patter range view
template<std::ranges::view V> requires std::ranges::input_range<V>
class tictactoe_view : public std::ranges::view_interface<tictactoe_view<V>>
{
    using difference_type = std::ranges::range_difference_t<V>;

    V base;
    std::string tictactoe_pattern;

public:

    tictactoe_view(V base_param, const char* tictactoe_pattern_param) : base(std::move(base_param)), tictactoe_pattern(std::string(tictactoe_pattern_param)) {}
    tictactoe_view(V base_param, std::string tictactoe_pattern_param) : base(std::move(base_param)), tictactoe_pattern(tictactoe_pattern_param) {}

    // inner iterator 
    class iterator
    {
        using base_iterator = std::ranges::iterator_t<V>;
        using base_sentinel = std::ranges::sentinel_t<V>;

        base_iterator current;
        base_sentinel end;
        std::string tictactoe_pattern;
        size_t ttt_item;
        std::vector<difference_type> ttt_steps;

        // tictactoe_pattern string to steps vector
        void pattern2steps()
        {
            size_t range_length = std::ranges::distance(current, end);
            size_t pattern_length = tictactoe_pattern.size();
            //std::cout << "pattern2steps pattern:" << tictactoe_pattern << " rl:" << range_length << " pl:" << pattern_length<< std::endl;

            ttt_steps.clear();

            // zero range_length
            if (range_length == 0)
            {
                //std::cout << "range length is zero!" << std::endl;
                ttt_steps.push_back(1);
                return;
            }

            // only X in pattern, so it is empty range
            if (tictactoe_pattern.find('O') == std::string::npos)
            {
                if (range_length < 2)
                    range_length = 2;

                //std::cout << "empty view! range lenth:" << range_length << std::endl;
                ttt_steps.push_back(range_length);
                return;
            }

            // only O in pattern, so it is full range
            if (tictactoe_pattern.find('X') == std::string::npos)
            {
                //std::cout << "full view!" << std::endl;
                for(int i=0;i<range_length;i++)
                ttt_steps.push_back(1);
                return;
            }

            size_t ratio = range_length/pattern_length;

            //std::cout << "range/pattern ratio:" << ratio << std::endl;

            // iterate the pattern
            for(int i=0; i<pattern_length; i++)
            {
                // pattern is longer than range data
                if (i == range_length)
                    break;

                // include into the view    
                if (tictactoe_pattern[i] == 'O')
                { 
                    for (int i=0;i<ratio-1; i++)
                    {
                        //std::cout << "O push: 1" << std::endl;
                        ttt_steps.push_back(1);
                    }
                }

                // exclude from the view
                if (tictactoe_pattern[i] == 'X')
                {
                    int add;
                    if (i==0)
                       add=0;
                    else
                       add=1;

                    if (i==pattern_length-1)
                       add=ratio;   

                    int step = ratio+add;
                    //std::cout << "X push:" << step << std::endl;
                    ttt_steps.push_back(step);
                }
            }

            // print out the pattern to vector
            //std::cout << "log ttt_steps vector:" << std::endl;
            //for (auto v : ttt_steps)
            //   std::cout << v << "/";
            //std::cout << std::endl;
        }

    public:

        using iterator_concept = std::input_iterator_tag;
        using value_type = std::ranges::range_value_t<V>;

        iterator(base_iterator current_param, base_sentinel end_param, std::string tictactoe_pattern_param)
            : current(std::move(current_param)),
              end(std::move(end_param)),
              tictactoe_pattern(tictactoe_pattern_param), ttt_item(0) 
              { 
                
                pattern2steps(); 
            
                 // advance current forward if first ttt_step is 'X'
                 if (tictactoe_pattern[0] == 'X')
                 {
                   std::ranges::advance(current, ttt_steps[ttt_item], end);
                   ttt_item++;
                 }
              }

        decltype(auto) operator*() const
        {
            return *current;
        }

        iterator& operator++()
        {
            //std::cout << "iter++ ttt_steps:" << ttt_steps[ttt_item] << " ttt_item:" << ttt_item << std::endl;

            if (ttt_item == ttt_steps.size())
            {
                //std::cout << "====" << std::endl;
                std::ranges::advance(current, 1, end);
                return *this;
            }

            // ignore advance with zero step
            //if (ttt_steps[ttt_item] == 0)
            //    ttt_item++;

            std::ranges::advance(current, ttt_steps[ttt_item], end);
            ttt_item++;
	        
            return *this;
        }

        void operator++(int)
        {
            //std::cout << "void operator++(int)" << std::endl;
            ++(*this);
        }

        bool operator==(std::default_sentinel_t) const
        {
            return current == end;
        }

        bool finished()
        {
            return current == end;
        }

    };

    auto begin()
    {
        return iterator(std::ranges::begin(base), std::ranges::end(base), tictactoe_pattern);
    }

    auto end() const
    {
        return std::default_sentinel;
    }

    auto size() requires std::ranges::sized_range<V>
    {
        return std::ranges::size(base);
    }
};


// specialization
template<class R>
tictactoe_view(R&&, std::ranges::range_difference_t<R>)
    -> tictactoe_view<std::views::all_t<R>>;


// range view adaptor
class tictactoe
    : public std::ranges::range_adaptor_closure<tictactoe>
{
    std::string tictactoe_pattern;

public:

    explicit tictactoe(std::string tictactoe_pattern_param) : tictactoe_pattern(tictactoe_pattern_param) {}
    explicit tictactoe(const char* tictactoe_pattern_param) : tictactoe_pattern(std::string(tictactoe_pattern_param)) {}

    template<std::ranges::viewable_range R> requires std::ranges::input_range<R>
    auto operator()(R&& range) const
    {
        return tictactoe_view(
            std::views::all(std::forward<R>(range)),
            tictactoe_pattern
        );
    }
};


// tictactoe literal _ttt for easier view adaptor usage
auto operator""_ttt(const char* pattern, std::size_t len)
{
    if (len==0)
        return tictactoe("");

    return tictactoe(pattern);
}

}
#endif

