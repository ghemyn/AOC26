get_filename_component(DAY_DIRECTORY_NAME "${CMAKE_CURRENT_SOURCE_DIR}" NAME)
if(NOT DAY_DIRECTORY_NAME MATCHES "^day([0-9]+)$")
    message(FATAL_ERROR "Expected day directory name like day1, got '${DAY_DIRECTORY_NAME}'")
endif()
set(DAY_NUMBER "${CMAKE_MATCH_1}")

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_CXX_MODULE_STD ON)
set(CMAKE_BUILD_TYPE Release)

add_executable(${PROJECT_NAME} main.cpp)
target_compile_definitions(${PROJECT_NAME} PRIVATE DAY_NUMBER=${DAY_NUMBER})

target_sources(${PROJECT_NAME} PRIVATE
    FILE_SET CXX_MODULES
    BASE_DIRS "${CMAKE_CURRENT_LIST_DIR}"
    FILES "${CMAKE_CURRENT_LIST_DIR}/utilities.cppm"
)

# AI-generated optimization flags:
# 1. Enable Interprocedural Optimization (LTO / ThinLTO)
include(CheckIPOSupported)
check_ipo_supported(RESULT lto_supported OUTPUT lto_error)

if(lto_supported)
    set_property(TARGET ${PROJECT_NAME} PROPERTY INTERPROCEDURAL_OPTIMIZATION_RELEASE TRUE)
endif()

# 2. Hide symbols by default to allow more aggressive inlining and smaller binaries
set_target_properties(${PROJECT_NAME} PROPERTIES
    CXX_VISIBILITY_PRESET hidden
    VISIBILITY_INLINES_HIDDEN ON
)

# 3. CPU-specific instruction tuning (-march=native)
include(CheckCXXCompilerFlag)
check_cxx_compiler_flag("-march=native" HAS_MARCH_NATIVE)
if(HAS_MARCH_NATIVE)
    target_compile_options(${PROJECT_NAME} PRIVATE $<$<CONFIG:Release>:-march=native>)
endif()

# 4. Safe floating-point & unrolling tweaks (No -ffast-math)
if(CMAKE_CXX_COMPILER_ID MATCHES "Clang")
    target_compile_options(${PROJECT_NAME} PRIVATE
        $<$<CONFIG:Release>:-fno-math-errno>
        $<$<CONFIG:Release>:-fno-trapping-math>
    )
endif()