// for learning the unhinged syntax of c++23

import std;
import utilities;

constexpr std::string_view PATTERN{"roygbv"};

u64 part1(const std::string& input) {
    std::string_view input_view = util::trim(input, '\n');

    u64 i = 0;
    for (const auto& c : input_view) {
        do {
            i++;
        } while(PATTERN[i % PATTERN.size()] != c);
    }

    return i;
}

u64 part2(const std::string& input) {
    std::string_view input_view = util::trim(input, '\n');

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

        i += max_jump;

        --colors[chosen_color]; // guaranteed to end up as >= 0

        // repeatedly jump to the next occurrence of the chosen color in 
        // the pattern because that is guaranteed to be the next farthest 
        // jump we can make for that color
        i += PATTERN.size() * colors[chosen_color];
        colors.erase(chosen_color);
    }

    return i;
}

i32 main() {
    util::run_day(DAY_NUMBER, part1, part2);
}