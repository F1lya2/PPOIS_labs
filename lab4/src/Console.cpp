#include "cli/Console.h"
#include "graph/WirthGraph.h"
#include "model/Flight.h"
#include "sorting/QuickSort.tpp"
#include "sorting/SortingNetwork.tpp"

#include <algorithm>
#include <cctype>
#include <functional>
#include <istream>
#include <ostream>
#include <sstream>
#include <string>
#include <vector>

namespace lab {
namespace {

using Routes = WirthGraph<std::string>;

constexpr auto menu = "Lab 4 / variant 14\n"
    "  demo                  sort sample numbers and flights\n"
    "  sort NUMBER...        compare both sorts on your integers\n"
    "  vertex NAME          add a vertex\n"
    "  arc FROM TO           add a directed arc\n"
    "  drop NAME            remove a vertex\n"
    "  unlink FROM TO        remove a directed arc\n"
    "  inspect NAME         show degrees, incident arcs and outgoing neighbors\n"
    "  edge-degree FROM TO   count other arcs sharing endpoints\n"
    "  show                 print the graph\n"
    "  clear                clear the graph\n"
    "  help                 show commands\n"
    "  quit                 exit\n";

template<class Range>
void printSequence(std::ostream& out, const char* title, const Range& values)
{
    out << title;
    for (const auto& value : values) {
        out << ' ' << value;
    }
    out << '\n';
}

void sortNumbers(std::vector<int> values, std::ostream& out)
{
    auto network = values;
    auto reference = values;
    sorting::quickSort(values);
    sorting::networkSort(network);
    std::sort(reference.begin(), reference.end());
    printSequence(out, "Quicksort:", values);
    printSequence(out, "Sorting network:", network);
    out << "Matches std::sort: " << (values == reference && network == reference ? "yes" : "no") << '\n';
}

void sortDemo(std::ostream& out)
{
    int numbers[]{8, -3, 13, 1, -3};
    sorting::quickSort(numbers);
    printSequence(out, "Quicksort / int array:", numbers);
    sorting::networkSort(numbers, std::greater<>{});
    printSequence(out, "Sorting network / int array descending:", numbers);

    Flight flights[]{{"OR72", 95}, {"NE18", 42}, {"PO36", 95}, {"CR40", 130}};
    const auto byMinutes = [](const Flight& left, const Flight& right) { return left.minutes() < right.minutes(); };
    std::vector<Flight> vectorFlights(std::begin(flights), std::end(flights));
    sorting::quickSort(flights, byMinutes);
    sorting::networkSort(vectorFlights, byMinutes);
    printSequence(out, "Quicksort / Flight array:", flights);
    printSequence(out, "Sorting network / Flight vector:", vectorFlights);
    sortNumbers({8, -3, 13, 1, -3}, out);
}

template<class... Args>
void readArguments(std::istream& input, Args&... args)
{
    if (!((input >> args) && ...) || (input >> std::ws).peek() != std::char_traits<char>::eof()) {
        throw std::invalid_argument("Invalid arguments. See help.");
    }
}

std::vector<int> readNumbers(std::istream& input)
{
    std::vector<int> numbers;
    while ((input >> std::ws).peek() != std::char_traits<char>::eof()) {
        int value{};
        if (!(input >> value)) {
            throw std::invalid_argument("Expected integers within the int range");
        }
        numbers.push_back(value);
        const int next = input.peek();
        if (next != std::char_traits<char>::eof() && !std::isspace(static_cast<unsigned char>(next))) {
            throw std::invalid_argument("Separate integers with spaces");
        }
    }
    return numbers;
}

void inspect(const Routes& graph, const std::string& name, std::ostream& out)
{
    const auto in = graph.inDegree(name);
    const auto outDegree = graph.outDegree(name);
    out << name << " in=" << in << " out=" << outDegree << " total=" << graph.degree(name) << '\n';
    out << "Incident:";
    for (const auto& arc : graph.incident(name)) {
        out << ' ' << arc.first << "->" << arc.second;
    }
    out << '\n';
    const auto neighbors = graph.adjacent(name);
    out << "Neighbors in reverse:";
    std::for_each(neighbors.rbegin(), neighbors.rend(), [&](const auto& neighbor) { out << ' ' << neighbor; });
    out << '\n';
}

void vertexCommand(const std::string& command, std::istream& args, Routes& graph, std::ostream& out)
{
    std::string name;
    readArguments(args, name);
    if (command == "vertex") {
        out << (graph.addVertex(name) ? "Vertex added\n" : "Vertex already exists\n");
    } else if (command == "drop") {
        graph.removeVertex(name);
        out << "Vertex removed\n";
    } else {
        inspect(graph, name, out);
    }
}

void arcCommand(const std::string& command, std::istream& args, Routes& graph, std::ostream& out)
{
    std::string source;
    std::string target;
    readArguments(args, source, target);
    if (command == "arc") {
        out << (graph.addEdge(source, target) ? "Arc added\n" : "Arc already exists\n");
    } else if (command == "unlink") {
        graph.removeEdge(source, target);
        out << "Arc removed\n";
    } else {
        const auto degree = graph.edgeDegree(source, target);
        out << "Edge degree: " << degree << '\n';
    }
}

bool runCommand(const std::string& command, std::istream& args, Routes& graph, std::ostream& out)
{
    if (command == "vertex" || command == "drop" || command == "inspect") {
        vertexCommand(command, args, graph, out);
        return true;
    }
    if (command == "arc" || command == "unlink" || command == "edge-degree") {
        arcCommand(command, args, graph, out);
        return true;
    }
    if (command == "sort") {
        sortNumbers(readNumbers(args), out);
        return true;
    }

    readArguments(args);
    if (command == "quit") {
        return false;
    }
    if (command == "help") {
        out << menu;
    } else if (command == "demo") {
        sortDemo(out);
    } else if (command == "show") {
        out << graph << '\n';
    } else if (command == "clear") {
        graph.clear();
        out << "Graph cleared\n";
    } else {
        out << "Unknown command. See help.\n";
    }
    return true;
}

} // namespace

int runConsole(std::istream& input, std::ostream& output)
{
    Routes graph;
    output << menu;
    for (std::string line; output << "> " && std::getline(input, line);) {
        std::istringstream commandLine(line);
        std::string command;
        if (commandLine >> command) {
            try {
                if (!runCommand(command, commandLine, graph, output)) break;
            } catch (const std::logic_error& error) {
                output << "Error: " << error.what() << '\n';
            }
        }
    }
    return 0;
}

} // namespace lab
