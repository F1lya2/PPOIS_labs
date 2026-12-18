#include "TestSupport.h"

#include "cli/Console.h"

#include <sstream>
#include <string>

namespace {

std::string session(const std::string& commands)
{
    std::istringstream input(commands);
    std::ostringstream output;
    CHECK(lab::runConsole(input, output) == 0);
    return output.str();
}

void sortingSession()
{
    const auto result = session("\nhelp\ndemo\nsort 8 -3 8 0\nsort\nsort a\nsort 8-3\nsort 9999999999999999999\nquit\ndemo\n");
    CHECK(result.find("Quicksort / int array: -3 -3 1 8 13") != std::string::npos);
    CHECK(result.find("Sorting network / Flight vector: NE18") != std::string::npos);
    CHECK(result.find("Sorting network: -3 0 8 8\nMatches std::sort: yes") != std::string::npos);
    CHECK(result.find("Expected integers within the int range") != std::string::npos);
    CHECK(result.find("Separate integers with spaces") != std::string::npos);
    CHECK(result.find("Quicksort:\nSorting network:\nMatches std::sort: yes") != std::string::npos);
}

void graphSession()
{
    const auto result = session(
        "vertex A\nvertex B\nvertex A\narc A B\narc B A\narc A A\narc A A\n"
        "inspect A\nedge-degree A A\nshow\nunlink B A\ndrop A\ninspect B\nclear\nshow\n"
        "inspect B\narc A\nvertex A B\narc A B\nunknown\n");
    CHECK(result.find("Vertex already exists") != std::string::npos);
    CHECK(result.find("Arc already exists") != std::string::npos);
    CHECK(result.find("A in=2 out=2 total=4\nIncident: A->B B->A A->A\nNeighbors in reverse: A B") != std::string::npos);
    CHECK(result.find("Edge degree: 2") != std::string::npos);
    CHECK(result.find("Vertices: A B\nArcs: A->B B->A A->A") != std::string::npos);
    CHECK(result.find("Graph cleared\n> Vertices:\nArcs:\n") != std::string::npos);
    CHECK(result.find("B in=0 out=0 total=0") != std::string::npos);
    CHECK(result.find("Error: Vertex is absent") != std::string::npos);
    CHECK(result.find("Error: Invalid arguments") != std::string::npos);
    CHECK(result.find("Unknown command.") != std::string::npos);
}

} // namespace

int main()
{
    return runTestSuite([] {
        sortingSession();
        graphSession();
        CHECK(session("").find("variant 14") != std::string::npos);
    });
}
