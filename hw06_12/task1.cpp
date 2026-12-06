// best prints the first entry with the highest score. An empty journal gives StateError.

#include "Input.hpp"

#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <vector>

class LabError : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

class ParseError : public LabError {
public:
    using LabError::LabError;
};

class RangeError : public LabError {
public:
    using LabError::LabError;
};

class StateError : public LabError {
public:
    using LabError::LabError;
};

struct Entry {
    int id;
    int score;
};

void addEntry(std::istringstream& input, std::vector<Entry>& journal) {
    Entry entry{};
    if (!readInt(input, entry.id) || !readInt(input, entry.score) || !atEnd(input)) {
        throw ParseError("expected add id score");
    }
    if (entry.score < 0 || entry.score > 10) {
        throw RangeError("score out of range");
    }
    journal.push_back(entry);
}

void undoEntry(std::vector<Entry>& journal) {
    if (journal.empty()) {
        throw StateError("nothing to undo");
    }
    journal.pop_back();
}

void printJournal(const std::vector<Entry>& journal) {
    if (journal.empty()) {
        std::cout << "(empty)\n";
        return;
    }
    for (std::size_t i = 0; i < journal.size(); ++i) {
        if (i != 0) {
            std::cout << ' ';
        }
        std::cout << journal[i].id << ':' << journal[i].score;
    }
    std::cout << '\n';
}

void printBest(const std::vector<Entry>& journal) {
    if (journal.empty()) {
        throw StateError("empty journal");
    }
    Entry best = journal.front();
    for (const Entry& entry : journal) {
        if (entry.score > best.score) {
            best = entry;
        }
    }
    std::cout << best.id << ':' << best.score << '\n';
}

bool executeCommand(const std::string& line, std::vector<Entry>& journal) {
    std::istringstream input(line);
    std::string command;
    if (!(input >> command)) {
        return true;
    }
    if (command == "add") {
        addEntry(input, journal);
        return true;
    }
    if (command != "undo" && command != "list" && command != "best" && command != "stop") {
        throw ParseError("unknown command");
    }
    if (!atEnd(input)) {
        throw ParseError("unexpected arguments");
    }
    if (command == "stop") {
        return false;
    }
    if (command == "undo") {
        undoEntry(journal);
    } else if (command == "list") {
        printJournal(journal);
    } else {
        printBest(journal);
    }
    return true;
}

int main() {
    std::vector<Entry> journal;
    std::string line;

    while (std::getline(std::cin, line)) {
        try {
            if (!executeCommand(line, journal)) {
                break;
            }
        } catch (const LabError& error) {
            std::cout << "error: " << error.what() << '\n';
        }
    }
    return 0;
}
