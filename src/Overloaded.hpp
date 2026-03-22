#ifndef OVERLOADED_HPP
#define OVERLOADED_HPP

#include <utility>

// Helper took from all my parsers/lexers projects to handle std::visit with lambdas

template<class... Ts>
struct overloaded : Ts... {
    using Ts::operator()...;
};

template<class... Ts>
overloaded(Ts...) -> overloaded<Ts...>;

#endif // OVERLOADED_HPP