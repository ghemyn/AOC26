// for learning the unhinged syntax of c++23

import std;
import utilities;

constexpr std::string_view PATTERN{"roygbv"};

auto part1(const std::string& input) -> u64 {
    std::string_view input_view(input.begin(), input.begin() + input.find_first_of('\n'));

    u64 i = 0;
    for (const auto& c : input_view) {
        do {
            i++;
        } while(PATTERN[i % PATTERN.size()] != c);
    }

    return i;
}

auto part2(const std::string& input) -> u64 {
    std::string_view input_view(input.begin(), input.begin() + input.find_first_of('\n'));

    std::unordered_map<char, i32> colors{};
    for (const auto& c : input_view) {
        colors[c]++;
    }

    u64 i = 0;
    while(!colors.empty()) {
        char chosen_color{};
        u64 max_jump{};

        for (const auto& [c, _] : colors) {
            u64 j{};
            do {
                j++;
            } while(PATTERN[(i+j) % PATTERN.size()] != c);

            if(j > max_jump) {
                max_jump = j;
                chosen_color = c;
            }
        }

        if(--colors[chosen_color] == 0) {
            colors.erase(chosen_color);
        }

        i += max_jump;
    }

    return i;
}



auto main() -> i32 {
    auto read_result = util::read_input(2);
    
    if (!read_result) {
        std::println("Error reading file: {}", static_cast<i32>(read_result.error()));
    }

    const auto& input = read_result.value();

    auto [ans1, dur1] = util::run_and_time(part1, input);
    std::println("Part 1: {}, took: {:.6f}ms", ans1, dur1);

    auto [ans2, dur2] = util::run_and_time(part2, input);
    std::println("Part 2: {}, took: {:.6f}ms", ans2, dur2);
}