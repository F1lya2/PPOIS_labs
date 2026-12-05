#include <exception>
#include <iostream>
#include <iterator>
#include <string_view>

#define THEATER_TEST(name) void name();
#include "TestCases.inc"
#undef THEATER_TEST

namespace {
using Test = void (*)();

struct TestCase {
    std::string_view name;
    Test action;
};

const TestCase cases[]{
#define THEATER_TEST(name) {#name, name},
#include "TestCases.inc"
#undef THEATER_TEST
};

bool run(const TestCase& test) {
    try {
        test.action();
        std::cout << test.name << ": passed\n";
        return true;
    } catch (const std::exception& error) {
        std::cerr << test.name << ": " << error.what() << '\n';
        return false;
    }
}
}

int main(int argc, char* argv[]) {
    if (argc == 2) {
        for (const auto& test : cases) {
            if (test.name == argv[1]) return run(test) ? 0 : 1;
        }
        std::cerr << "Unknown test: " << argv[1] << '\n';
        return 2;
    }
    if (argc > 2) {
        std::cerr << "Usage: theater_tests [test_name]\n";
        return 2;
    }

    std::size_t passed = 0;
    for (const auto& test : cases) {
        if (run(test)) ++passed;
    }
    std::cout << "Passed " << passed << " of " << std::size(cases) << " test cases.\n";
    return passed == std::size(cases) ? 0 : 1;
}
