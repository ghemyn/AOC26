cmake_minimum_required(VERSION 4.5)
get_filename_component(DAY_PROJECT_NAME "${CMAKE_CURRENT_SOURCE_DIR}" NAME)
project(${DAY_PROJECT_NAME} LANGUAGES C CXX)
include("${CMAKE_CURRENT_LIST_DIR}/../common/Day.cmake")