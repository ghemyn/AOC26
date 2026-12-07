// for learning the unhinged syntax of c++23

import std;
import utilities;

struct Hash {
    usize operator()(const std::pair<std::string_view,u64> &p) const {
        return static_cast<usize>(std::hash<std::string_view>{}(p.first)) ^ (static_cast<usize>(p.second) << 17);
    }
};

u64 button_action(u64 x, std::string_view button, bool limit9999 = false) {
    u64 newx{};
    if(util::is_numeric(button)) {
        u64 val = util::sv_to_num<u64>(button);
        
        newx = x*10 + val; // idk what direction to append
    } else if(button.starts_with('*')) {
        u64 val = util::sv_to_num<u64>(button.substr(1));
        newx = x * val;
    } else if(button.starts_with('/')) {
        u64 val = util::sv_to_num<u64>(button.substr(1));
        newx = x / val;
    } else if(button.contains("->")) {
        auto split_pos = button.find("->");
        
        u8 a = util::sv_to_num<u8>(button.substr(0, split_pos));
        u8 b = util::sv_to_num<u8>(button.substr(split_pos+2));

        std::vector<u8> digits{};
        if(x == 0) {
            digits.push_back(0);
        }
        while(x > 0) {
            digits.push_back(x % 10);
            x /= 10;
        }

        std::ranges::replace(digits, a, b);

        u64 pow = 1ull;
        for(const auto& d : digits) {
            newx += d * pow;
            pow *= 10;
        }
    } else if(button == "oct") {
        u64 octal{}, pow = 1;

        while (x != 0) {
            u64 rem = x % 8;
            octal += rem * pow;
            x /= 8;
            pow *= 10;
        }
        
        newx = octal;
    } else if(button == "bksp") {
        newx = x / 10;
    } else {
        std::println("unknown");
        newx = 0;
    }

    if(newx > 9999 && limit9999) {
        return x;
    } else {
        return newx;
    }
}

void p2recursive(u64 x, std::string_view button, std::unordered_set<u64>& reached, const std::vector<std::string_view>& buttons, int d = 0) {
    static std::unordered_map<std::pair<std::string_view, u64>, u64, Hash> memo{};
    auto pp = std::make_pair(button, x);
    if(memo.contains(pp)) {
        return; // skip already visited
    }
    
    u64 newx = button_action(x, button, true);
    memo[pp] = newx;

    reached.insert(newx);
    for(const auto& b : buttons) {
        p2recursive(newx, b, reached, buttons, d+1);
    }
}

u64 part1(const std::string& input) {
    auto buttons = input | std::views::split(' ') 
                         | std::views::transform([](const auto& part) {
                                std::string_view sv(part);
                                return sv.substr(1, sv.size() - 2);
                         }) 
                         | std::ranges::to<std::vector<std::string_view>>();
    
    std::unordered_set<u64> reached{};
    for(const auto& b0 : buttons) {
        u64 xi = button_action(0, b0);
        reached.insert(xi);

        for(const auto& b1 : buttons) {
            u64 xj = button_action(xi, b1);
            reached.insert(xj);

            for(const auto& b2 : buttons) {
                u64 xk = button_action(xj, b2);
                reached.insert(xk);
            }
        }
    }

    return std::ranges::fold_left(reached, 0, std::plus{});
}

u64 part2(const std::string& input) {
    auto buttons = input | std::views::split(' ') 
                         | std::views::transform([](const auto& part) {
                                std::string_view sv(part);
                                return sv.substr(1, sv.size() - 2);
                         }) 
                         | std::ranges::to<std::vector<std::string_view>>();
     
    std::unordered_set<u64> reached{};
    for(const auto& b : buttons) {
        p2recursive(0, b, reached, buttons);
    }

    return std::ranges::fold_left(reached, 0, std::plus{});
}

i32 main() {
    util::run_day(DAY_NUMBER, part1, part2);
}