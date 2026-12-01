#ifndef _TICTACTOE_VIEW_H_
#define _TICTACTOE_VIEW_H_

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

    // range structure
    struct range_usage
    {
        size_t left;     // left/bottom range boudary/index
        size_t right;    // right/upper range boundary/index
        bool use;
    };

    // inner iterator 
    class iterator
    {
        using base_iterator = std::ranges::iterator_t<V>;
        using base_sentinel = std::ranges::sentinel_t<V>;

        base_iterator current;
        base_sentinel end;
        std::string tictactoe_pattern;
        std::vector<range_usage> subranges;

        // tictactoe_pattern string to subranges vector
        void pattern2subranges()
        {
            // print out the pattern to vector
            //std::cout << "log ttt_steps vector:" << std::endl;
            //for (auto v : ttt_steps)
            //   std::cout << v << "/";
            //std::cout << std::endl;
        }

        // simplify pattern, XXOO -> XO, XXXOOO -> XO etc.
        std::string simplify_pattern()
        {
           std::string simplified_pattern = tictactoe_pattern;
           return simplified_pattern;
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

