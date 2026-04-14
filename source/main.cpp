#include <iostream>

#include "analyze.hpp"
#include "help.hpp"

int main() {
    al::LoopAnalyzer analyzer;
    std::string line;

    std::cout << "Enter edges (format: {from, to} with separation with commas):\n";
    std::getline(std::cin, line);
    size_t start_pos = line.find(help::kOpenBracket, 0);

    for (size_t i = 0; i != std::string::npos;) {
        size_t comma_pos = line.find(help::kComma, start_pos);
        size_t end_pos = line.find(help::kCloseBracket, start_pos);

        if (start_pos == std::string::npos ||
            comma_pos == std::string::npos ||
            end_pos == std::string::npos) {
            return EXIT_FAILURE;
        }

        std::string from = line.substr(start_pos + 1, comma_pos - start_pos - 1);
        help::eraseFreeSpace(from);
        std::string to = line.substr(comma_pos + 1, end_pos - comma_pos - 1);
        help::eraseFreeSpace(to);

        size_t fromIdx = analyzer.addNode(from);
        size_t toIdx = analyzer.addNode(to);
        analyzer.addEdge(fromIdx, toIdx);

        start_pos = line.find(help::kOpenBracket, end_pos);
        i = line.find(help::kComma, end_pos);
    }

    analyzer.setStartStop("start", "stop");
    analyzer.analyzeLoops();
    analyzer.printResults();

    return EXIT_SUCCESS;
}

