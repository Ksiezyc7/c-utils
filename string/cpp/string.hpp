#include <array>
#include <cstddef>
#include <string_view>
#ifndef CUTILS_CPP_STRING__
#define CUTILS_CPP_STRING__
namespace cutils::string {
template<typename T>
class basic_string_split_iterator
{
private:
    std::basic_string_view<T> src;
    std::basic_string_view<T> delimiter;
    std::basic_string_view<T> value;
    bool valid;

public:
    using iterator_category = std::input_iterator_tag;
    using value_type = const std::basic_string_view<T>;
    using pointer = value_type*;
    using reference = value_type&;
    using difference_type = ssize_t;

    constexpr basic_string_split_iterator<T>& operator++()
    {
        if(src.size() == 0)
        {
            valid = false;
            return *this;
        }
        std::size_t fpos = src.find(delimiter);
        if(fpos == value_type::npos)
        {
            if(src.size() != 0)
            {
                value = src;
                src = src.substr(0,0);
            }
            return *this;
        }
        value = src.substr(0, fpos);
        src = src.substr(fpos + delimiter.size());
        return *this;
    }

    constexpr basic_string_split_iterator<T> operator++(int)
    {
        auto temp = *this;
        operator++();
        return temp;
    }

    constexpr basic_string_split_iterator(std::basic_string_view<T> src, std::basic_string_view<T> delimiter) : 
    src{src},
    delimiter{delimiter}
    {
        valid = true;
        operator++();
    }

    constexpr basic_string_split_iterator()
    {
        valid = false;
    }

    constexpr reference operator*() const { return value; }
    constexpr reference operator->() { return &value; }

    template<typename T2>
    constexpr friend bool operator== (const basic_string_split_iterator<T2>& a, const basic_string_split_iterator<T2>& b) { return !(a.valid || b.valid) || (a.src == b.src && a.delimiter == b.delimiter && a.value == b.value); };
    template<typename T2>
    constexpr friend bool operator!= (const basic_string_split_iterator<T2>& a, const basic_string_split_iterator<T2>& b) { return !(a == b); };

    constexpr value_type rest() const { return src; }
};

template<typename T>
struct basic_split_string
{
    std::basic_string_view<T> src;
    std::basic_string_view<T> delimiter;
    constexpr basic_string_split_iterator<T> begin()
    {
        return basic_string_split_iterator{src, delimiter};
    }
    constexpr basic_string_split_iterator<T> end()
    {
        return basic_string_split_iterator<T>{};
    }

    constexpr basic_split_string(std::basic_string_view<T> src, std::basic_string_view<T> delimiter) :
    src{src},
    delimiter{delimiter}
    { }
};
using split_string = basic_split_string<char>;

template<size_t N>
std::array<std::string_view, N> split_max(std::string_view src, std::string_view delimiter)
{
    size_t i = 0;
    std::array<std::string_view, N> a;
    for (auto &&s : split_string(src, delimiter))
    {
        a[i++] = s;
        if(i >= N) return a;
    }
    return a;
}

template<size_t N>
std::array<std::string_view, N> split_max_rest(std::string_view src, std::string_view delimiter)
{
    std::array<std::string_view, N> a;
    auto ss = split_string{src, delimiter};
    auto begin = ss.begin();
    auto end = ss.end();
    for (size_t i = 0;; i++)
    {
        a[i] = *begin;
        if(i+1 >= N-1) break;
        ++begin;
        if(begin == end) return a;
    }
    a[N-1] = begin.rest();
    
    return a;
}

std::string_view nth_field(std::string_view src, std::string_view delimiter, size_t n)
{
    size_t i = 0;
    for (auto &&s : split_string(src, delimiter))
    {
        if(i == n)
            return s;
        i++;
    }
    return src.substr(0,0);
}

template<typename T>
constexpr std::basic_string_view<T> rstrip(std::basic_string_view<T> source, const T* characters)
{
    
    return source.substr(0, std::min(source.find_last_not_of(characters)+1, source.size()));
}

template<typename T>
constexpr std::basic_string_view<T> lstrip(std::basic_string_view<T> source, const T* characters)
{
    auto p = source.find_first_not_of(characters);
    if(p == std::basic_string_view<T>::npos)
        return source.substr(0,0);
    return source.substr(p);
}

template<typename T>
constexpr std::basic_string_view<T> strip(std::basic_string_view<T> source, const T* characters)
{

    return lstrip(rstrip(source, characters), characters);
}
}
#endif CUTILS_CPP_STRING__