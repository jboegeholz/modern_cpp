cmake_minimum_required(VERSION 3.30)
project(modern_cpp)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
add_subdirectory(external/googletest)

enable_testing()

if (CMAKE_CXX_COMPILER_ID STREQUAL "Clang")
    message(STATUS "Compiler Clang")
    add_compile_options(-Wall -Wextra -Wpedantic)
    add_compile_options(-stdlib=libc++)
    add_link_options(-stdlib=libc++)

elseif (CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    message(STATUS "Compiler GCC")
    add_compile_options(-Wall -Wextra -Wpedantic)

elseif (CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
    message(STATUS "Compiler MSVC")
    add_compile_options(/W4 /WX /std:c++26preview)
endif ()

add_executable(demangling src/05_demangling.cpp)
add_executable(replace src/08_replace.cpp)
add_executable(async src/11_async.cpp)
add_executable(templates src/14_templates.cpp src/stackinst.cpp)
add_executable(memory_allocation src/15_memory_allocation.cpp)
add_executable(ostream src/17_ostream.cpp)
add_executable(calling_convetions src/21_calling_conventions.cpp)

# TDD

include(GoogleTest)

add_executable(google_test_examples tests/00_google_test.cpp)
target_link_libraries(google_test_examples gtest_main gmock)
gtest_discover_tests(google_test_examples)

add_executable(test_constexpr tests/01_test_constexpr.cpp)
target_link_libraries(test_constexpr gtest_main)
gtest_discover_tests(test_constexpr)

add_executable(std_print tests/01_test_std_print.cpp)
target_link_libraries(std_print gtest_main)
gtest_discover_tests(std_print DISCOVERY_MODE PRE_TEST EXTRA_ARGS --gtest_catch_exceptions=0)

add_executable(auto_keyword tests/02_test_auto_keyword.cpp)
target_link_libraries(auto_keyword gtest_main)
gtest_discover_tests(auto_keyword)

add_executable(test_iota tests/03_test_std_iota.cpp)
target_link_libraries(test_iota gtest_main)
gtest_discover_tests(test_iota)

add_executable(test_array tests/02_test_std_array.cpp)
target_link_libraries(test_array gtest_main)
gtest_discover_tests(test_array)

add_executable(test_vector tests/04_test_vector.cpp)
target_link_libraries(test_vector gtest_main)
gtest_discover_tests(test_vector)

add_executable(test_lambdas tests/05_test_lambdas.cpp)
target_link_libraries(test_lambdas gtest_main)
gtest_discover_tests(test_lambdas)

add_executable(test_ranges tests/07_test_ranges.cpp)
target_link_libraries(test_ranges gtest_main)
gtest_discover_tests(test_ranges)

add_executable(unique_pointers tests/08_0_unique_pointers.cpp)
target_link_libraries(unique_pointers gtest_main)
gtest_discover_tests(unique_pointers)

add_executable(test_smart_pointers tests/08_1_unique_pointer_own_impl.cpp)
target_link_libraries(test_smart_pointers gtest_main)
gtest_discover_tests(test_smart_pointers)

add_executable(test_shared_pointer tests/08_2_shared_pointer.cpp)
target_link_libraries(test_shared_pointer gtest_main)
gtest_discover_tests(test_shared_pointer)

add_executable(test_std_span tests/09_test_std_span.cpp)
target_link_libraries(test_std_span gtest_main)
gtest_discover_tests(test_std_span)

add_executable(test_optional tests/10_test_optional.cpp)
target_link_libraries(test_optional gtest_main)
gtest_discover_tests(test_optional)


add_executable(test_ctors tests/17_test_rule_of_three.cpp)
target_link_libraries(test_ctors gtest_main)
gtest_discover_tests(test_ctors)

add_executable(test_chrono tests/18_test_chrono.cpp)
target_link_libraries(test_chrono gtest_main)
gtest_discover_tests(test_chrono)

# C++26 Static Reflection (<meta> / P2996) not yet implemented in any compiler
# add_executable(test_meta tests/20_test_meta.cpp)
# target_link_libraries(test_meta gtest_main)
# gtest_discover_tests(test_meta)

add_executable(test_stuff tests/99_test_stuff.cpp)
target_link_libraries(test_stuff gtest_main)
gtest_discover_tests(test_stuff)

add_executable(coding_challenge tests/test_coding_challenge.cpp)
target_link_libraries(coding_challenge gtest_main)
target_include_directories(coding_challenge
        PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)
gtest_discover_tests(coding_challenge)


