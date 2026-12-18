#include "TestSupport.h"

#include "model/Flight.h"
#include "sorting/QuickSort.tpp"
#include "sorting/SortingNetwork.tpp"

#include <algorithm>
#include <array>
#include <limits>
#include <memory>
#include <random>

namespace {

void checkAgainstStandard(const std::vector<int>& values)
{
    auto expected = values;
    auto quick = values;
    auto network = values;
    std::sort(expected.begin(), expected.end());
    sorting::quickSort(quick);
    sorting::networkSort(network);
    CHECK(quick == expected);
    CHECK(network == expected);
}

void exhaustBinaryInputs()
{
    constexpr unsigned maxWires = 10;
    for (unsigned wires = 0; wires <= maxWires; ++wires) {
        for (unsigned pattern = 0; pattern < (1U << wires); ++pattern) {
            std::vector<int> input;
            for (unsigned index = 0; index < wires; ++index) {
                input.push_back((pattern >> index) & 1U);
            }
            checkAgainstStandard(input);
        }
    }
}

void compareRandomInputs()
{
    std::mt19937 engine(1404);
    std::uniform_int_distribution<int> scores(-400, 400);
    for (std::size_t size = 1; size <= 80; ++size) {
        std::vector<int> input(size);
        std::generate(input.begin(), input.end(), [&] { return scores(engine); });
        checkAgainstStandard(input);
    }
}

void builtInRanges()
{
    int values[]{7, -5, 3, 5, -2, 5};
    sorting::quickSort(values, std::greater<>{});
    CHECK(std::is_sorted(std::begin(values), std::end(values), std::greater<>{}));
    sorting::networkSort(values);
    CHECK(std::is_sorted(std::begin(values), std::end(values)));

    std::array<int, 6> part{99, 7, 0, -1, 10, -99};
    auto networkPart = part;
    sorting::quickSort(part.begin() + 1, part.end() - 1);
    sorting::networkSort(networkPart.begin() + 1, networkPart.end() - 1);
    CHECK(part == std::array<int, 6>{99, -1, 0, 7, 10, -99});
    CHECK(part == networkPart);
}

void userDefinedTypes()
{
    using lab::Flight;
    Flight records[]{{"WS9", 80}, {"AB5", 70}, {"CD4", 80}, {"AK1", 15}};
    auto const byMinutes = [](const Flight& left, const Flight& right) { return left.minutes() < right.minutes(); };
    std::vector<Flight> vectorRecords(std::begin(records), std::end(records));
    sorting::networkSort(records, byMinutes);
    CHECK(records[1].code() == "AB5");
    CHECK(records[2].code() == "WS9" && records[3].code() == "CD4");

    sorting::quickSort(vectorRecords, byMinutes);
    CHECK(std::is_sorted(vectorRecords.begin(), vectorRecords.end(), byMinutes));
    const auto byCode = [](const Flight& left, const Flight& right) { return left.code() < right.code(); };
    sorting::networkSort(vectorRecords, byCode);
    CHECK(vectorRecords.front().code() == "AB5" && vectorRecords.back().code() == "WS9");
}

void moveOnlyValues()
{
    std::vector<std::unique_ptr<int>> values;
    for (int value : {2, 7, 1, 9}) {
        values.push_back(std::make_unique<int>(value));
    }
    auto ascending = [](const auto& left, const auto& right) { return *left < *right; };
    sorting::quickSort(values, ascending);
    CHECK(*values.front() == 1 && *values.back() == 9);
    sorting::networkSort(values, [&](const auto& left, const auto& right) { return ascending(right, left); });
    CHECK(*values.front() == 9 && *values.back() == 1);
}

} // namespace

int main()
{
    return runTestSuite([] {
        exhaustBinaryInputs();
        compareRandomInputs();
        checkAgainstStandard({std::numeric_limits<int>::max(), 0, std::numeric_limits<int>::min()});
        builtInRanges();
        userDefinedTypes();
        moveOnlyValues();
    });
}
