// for learning the unhinged syntax of c++23

import std;
import utilities;

struct Hash {
    usize operator()(const std::pair<i32,i32> &p) const {
        return static_cast<usize>(p.first) ^ (static_cast<usize>(p.second) << 32);
    }
};

// SplitMix64
inline usize mix(usize h) {
    h ^= h >> 33;
    h *= 0xff51afd7ed558ccdULL;
    h ^= h >> 33;
    h *= 0xc4ceb9fe1a85ec53ULL;
    h ^= h >> 33;
    return h;
}

// hash a single coordinate (order-dependent internally: (x, y) != (y, x))
inline usize hash_coord(i32 x, i32 y) {
    usize h1 = std::hash<i32>{}(x);
    usize h2 = std::hash<i32>{}(y);
    return mix(h1 ^ (h2 * 0x9e3779b97f4a7c15ULL));
}

// order independent hash for 4 coordinates
usize hash_square(i32 x0, i32 y0, i32 x1, i32 y1, i32 x2, i32 y2, i32 x3, i32 y3) {
    return hash_coord(x0, y0) + hash_coord(x1,y1) + hash_coord(x2,y2) + hash_coord(x3,y3);
}

u64 part1(const std::string& input) {
    i32 w = input.find_first_of('\n');
    i32 h = std::ranges::count(input, '\n');

    // copyless reading of the input data
    auto span = std::mdspan(input.data(), h, w+1); // h rows x w columns

    u64 ans{};
    for(i32 y{}; y < h; ++y) {
        for(i32 x{}; x < w; ++x) {
            if (span[y, x] != '#') {
                continue;
            }
            
            i32 maxdim = std::min(w - x - 1,h - y - 1);
            for(i32 s=1; s <= maxdim; ++s) {
                ans += static_cast<u64>(
                   span[y, x] == span[y + s, x] && span[y, x] == span[y, x + s] && span[y, x] == span[y + s, x + s] 
                );
            }            
        }
    }

    return ans;
}

u64 part2(const std::string& input) {
    i32 w = input.find_first_of('\n');
    i32 h = std::ranges::count(input, '\n');

    // copyless reading of the input data
    auto span = std::mdspan(input.data(), h, w+1); // h rows x w columns

    std::unordered_set<std::pair<i32, i32>, Hash> points{};
    std::unordered_set<u64> squares{};

    for(i32 y{}; y < h; ++y) {
        for(i32 x{}; x < w; ++x) {
            if(span[y, x] == '#') {
                points.emplace(x, y);
            }
        }
    }

    u64 ans{};
    for(const auto& [x0, y0] : points) {
        for(const auto& [x1, y1] : points) {
            if(x0 == x1 && y0 == y1) {
                continue;
            }

            i32 dx = x1 - x0;
            i32 dy = y1 - y0;
            
            // check if the pattern between p0-p1 follows for p1-p2, p2-p3 and p3-p1
            // rotate dx and dy by 90deg clockwise (with y+ down)
            i32 t = dx;
            dx = -dy;
            dy = t;

            i32 x2 = x1+dx;
            i32 y2 = y1+dy;

            if(x2 < 0 || x2 >= w || y2 < 0 || y2 >= h) {
                continue;
            }
            if(span[y2,x2] != '#') {
                continue;
            }
            
            t = dx;
            dx = -dy;
            dy = t;

            i32 x3 = x2+dx;
            i32 y3 = y2+dy;

            if(x3 < 0 || x3 >= w || y3 < 0 || y3 >= h) {
                continue;
            }
            if(span[y3,x3] != '#') {
                continue;
            }

            t = dx;
            dx = -dy;
            dy = t;

            i32 nx0 = x3+dx;
            i32 ny0 = y3+dy;

            if(x0 != nx0 || y0 != ny0) {
                continue;
            }

            usize sqhash = hash_square(x0, y0, x1, y1, x2, y2, x3, y3);
            if(squares.contains(sqhash)) {
                continue;
            }
            squares.insert(sqhash);

            ans += 1;
        }
    }

    return ans;
}

i32 main() {
    util::run_day(DAY_NUMBER, part1, part2);
}