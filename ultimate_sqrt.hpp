#pragma once

#include <cmath>
#include <vector>
#include <list>
#include <forward_list>
#include <map>
#include <unordered_map>
#include <set>
#include <unordered_set>
#include <string>
#include <concepts>
#include <iterator>
#include <ranges>

template <typename T>
concept SqrtSupported = std::is_arithmetic_v<T>;

// Скаляр
template <SqrtSupported T>
auto ultimate_sqrt(T value) {
    return std::sqrt(value);
}

// map и unordered_map
template <typename Container>
concept MapLike = requires {
    typename Container::key_type;
    typename Container::mapped_type;
    requires SqrtSupported<std::decay_t<typename Container::mapped_type>>;
};

template <MapLike Container>
auto ultimate_sqrt(const Container& container) -> Container {
    Container result;
    for (const auto& [key, value] : container) {
        result[key] = ultimate_sqrt(value);
    }
    return result;
}

// vector, list, set, unordered_set
template <typename Container>
concept ValueContainer = 
    std::ranges::input_range<Container> &&
    (!MapLike<Container>) &&
    SqrtSupported<std::decay_t<std::ranges::range_value_t<Container>>>;

template <ValueContainer Container>
auto ultimate_sqrt(const Container& container) -> Container {
    Container result;

    if constexpr (requires { result.reserve(container.size()); }) {
        result.reserve(container.size());
    }

    if constexpr (std::same_as<Container, std::forward_list<typename Container::value_type>>) {
        auto it = result.before_begin();
        for (const auto& elem : container) {
            it = result.insert_after(it, ultimate_sqrt(elem));
        }
    } else if constexpr (requires { result.insert(result.end(), typename Container::value_type{}); }) {
        // vector, list
        for (const auto& elem : container) {
            result.insert(result.end(), ultimate_sqrt(elem));
        }
    } else {
        // set, unordered_set
        for (const auto& elem : container) {
            result.insert(ultimate_sqrt(elem));
        }
    }

    return result;
}