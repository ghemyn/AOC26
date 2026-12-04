// for learning the unhinged syntax of c++23

import std;
import utilities;

u64 min_len(const std::string_view& line) {
    for(usize len = 1; /**/; ++len) {
        usize padded_size = util::div_ceil(line.size(), len) * len;

        std::string padded(line);
        for(usize i = padded.size(); i < padded_size; ++i) {
            padded.push_back('?');
        }
        
        bool ok = true;
        std::string pattern(len, '?');
        usize steps = padded.size() / len;
        for(usize i{}; i < steps; ++i) {
            for(usize j{}; j < len; ++j) {
                if(padded[i*len + j] != '?') {
                    if(pattern[j] == '?') {
                        pattern[j] = padded[i*len + j]; 
                    } else if(pattern[j] != padded[i*len + j]) {
                        // exit the inner loop
                        ok = false;
                        i = steps;
                        j = len;
                    }
                }
            }
        }

        if(ok) {
            return static_cast<u64>(len);
        }
    }

    return 0ull;
}

u64 part1(const std::string& input) {
    auto lines = input | 
                    std::views::split('\n') | 
                    std::views::filter([](auto&& sp){ 
                        return !sp.empty();
                    });

    // how can you not love C++23 ;)
    return std::ranges::fold_left(
        lines | std::views::transform([](auto&& l) {
            return min_len(std::string_view(l));
        }),
        0,
        std::plus{}
    );
}

u64 part2(const std::string& input) {
    auto line = input | std::views::filter([](auto&& sp){ 
        return sp != '\n';
    }) | std::ranges::to<std::string>();

    return min_len(std::string_view(line));
}

i32 main() {
    util::run_day(DAY_NUMBER, part1, part2);
}