module;
export module utilities;

import std;

export using f32 = float;
export using f64 = double;
 
export using usize = std::size_t;
 
export using i8 = std::int8_t;
export using i16 = std::int16_t;
export using i32 = std::int32_t;
export using i64 = std::int64_t;
 
export using u8 = std::uint8_t;
export using u16 = std::uint16_t;
export using u32 = std::uint32_t;
export using u64 = std::uint64_t;

namespace util {
    enum class FileError { NotFound, ReadFailed };

    auto read_file(const std::filesystem::path& path) -> std::expected<std::string, FileError> {
        if (!std::filesystem::exists(path)) {
            return std::unexpected(FileError::NotFound);
        }
        
        std::ifstream file(path, std::ios::binary);
        if (!file) {
            return std::unexpected(FileError::ReadFailed);
        }

        std::string content(std::filesystem::file_size(path), '\0');
        if (!file.read(content.data(), content.size())) {
            return std::unexpected(FileError::ReadFailed);
        }
        
        return content;
    }

    export auto read_input(u32 day) -> std::expected<std::string, FileError> {
        std::filesystem::path file_path = 
            std::filesystem::current_path() / std::format("day{}", day) / "input.txt";

        return read_file(file_path);
    }

    auto run_and_time(const std::function<u64(const std::string& input)>& fn, const std::string& input) -> std::pair<u64, f64> {
        auto start = std::chrono::high_resolution_clock::now();
        u64 res = fn(input);
        auto end = std::chrono::high_resolution_clock::now();
        auto dur = std::chrono::duration<f64>(end-start).count() * 1000.0;
        
        return std::make_pair(res, dur);
    }

    export auto run_day(
        u32 day, 
        const std::function<u64(const std::string&)>& part1,
        const std::function<u64(const std::string&)>& part2
    ) {
        auto read_result = util::read_input(day);
    
        if (!read_result) {
            std::println("Error reading file: {}", static_cast<i32>(read_result.error()));
        }

        const auto& input = read_result.value();

        auto [ans1, dur1] = util::run_and_time(part1, input);
        std::println("Part 1: {}, took: {:.6f}ms", ans1, dur1);

        auto [ans2, dur2] = util::run_and_time(part2, input);
        std::println("Part 2: {}, took: {:.6f}ms", ans2, dur2);
    }

    template <typename T>
    concept StringLike = requires(const T& s) {
        std::basic_string_view{s};
    };

    export auto trim(const StringLike auto& str, char delimiter) -> std::string_view {
        return std::string_view(str.begin(), str.begin() + str.find_first_of(delimiter));
    }

    export template <std::integral T>
    auto div_ceil(T a, T b) -> T {
        return static_cast<T>(1 + ((a - 1) / b));
    }

    export template <std::integral T>
    auto sv_to_num(std::string_view sv) -> T {
        T val{};

        auto [ptr, ec] = std::from_chars(sv.data(), sv.data() + sv.size(), val);

        if (ec == std::errc()) {
            return val;
        } else {
            if (ec == std::errc::invalid_argument) {
                std::println("invalid argument during parsing string_view: {}", sv);
            } else if (ec == std::errc::result_out_of_range) {
                std::println("result out of range during parsing string_view: {}", sv);
            } else {
                std::println("unknown error during parsing string_view: {}", sv);
            }

            return 0;
        }
    }

    export auto is_numeric(std::string_view sv) {
        return std::ranges::all_of(sv, [](char c){
            return std::isdigit(c);
        });
    }
}