// for learning the unhinged syntax of c++23

#include <unordered_map>
import std;
import utilities;

auto obtain_number_map(const std::string& input) {
    std::unordered_map<u64, u64> number_map{};
    for (const auto& number : 
        std::views::split(input, '\n') | 
        std::views::transform([](const auto& part) {
            std::string_view sv(part.begin(), part.end());
            
            u64 number = 0;
            auto [ptr, ec] = std::from_chars(sv.begin(), sv.end(), number);
            if (ec != std::errc{}) {
                std::println("Error parsing number: {}", static_cast<int>(ec));
            }

            return number;
        })
    ) {
        number_map[number]++;
    }

    return number_map;
}

auto part1(const std::string& input) -> u64 {
    auto number_map = obtain_number_map(input);
    
    // multiply top three most frequent numbers
    u64 product = 1u; 
    for(u64 i = 0; i < 3u; ++i) {
        auto max_key = std::ranges::max_element(
            number_map, {}, [](const auto& pair) { return pair.second; }
        );
        
        product *= max_key->first;
        number_map.erase(max_key->first);
    }

    return product;
}

auto part2(const std::string& input) -> u64 {
    auto number_map = obtain_number_map(input);
    
    // multiply top three least frequent numbers
    u64 product = 1u; 
    for(u64 i = 0; i < 3u; ++i) {
        auto min_key = std::ranges::min_element(
            number_map, {}, [](const auto& pair) { return pair.second; }
        );
        
        product *= min_key->first;
        number_map.erase(min_key->first);
    }

    return product;
}


auto main() -> int {
    auto read_result = util::read_input(1);
    
    if (!read_result) {
        std::println("Error reading file: {}", static_cast<int>(read_result.error()));
    }

    const auto& input = read_result.value();
  
    std::println("Part 1: {}", part1(input));
    std::println("Part 2: {}", part2(input));
}