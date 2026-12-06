// PairValue requires copying, equality and stream output. Pair<Hidden, int>
// is rejected if Hidden has no equality or stream output. swap_parts() returns a reversed pair.

#include "Input.hpp"

#include <concepts>
#include <cstddef>
#include <iostream>
#include <vector>

template<typename T>
concept PairValue = std::copy_constructible<T> && std::equality_comparable<T> &&
    requires(std::ostream& out, const T& value) {
        { out << value } -> std::same_as<std::ostream&>;
    };

template<typename T, typename U>
    requires PairValue<T> && PairValue<U>
class Pair {
public:
    T first;
    U second;

    Pair(const T& firstValue, const U& secondValue)
        : first(firstValue), second(secondValue) {}

    bool operator==(const Pair& other) const {
        return first == other.first && second == other.second;
    }

    friend std::ostream& operator<<(std::ostream& out, const Pair& pair) {
        return out << '(' << pair.first << ", " << pair.second << ')';
    }

    Pair<U, T> swap_parts() const {
        return Pair<U, T>(second, first);
    }
};

template<typename T>
void printJournal(const std::vector<T>& journal) {
    for (std::size_t i = 0; i < journal.size(); ++i) {
        if (i != 0) {
            std::cout << ' ';
        }
        std::cout << journal[i];
    }
    std::cout << '\n';
}

bool validIndex(int index, std::size_t size) {
    return index >= 0 && static_cast<std::size_t>(index) < size;
}

template<typename T>
void printEquality(const std::vector<T>& journal, int first, int second) {
    if (!validIndex(first, journal.size()) || !validIndex(second, journal.size())) {
        std::cout << "error\n";
        return;
    }
    if (journal[first] == journal[second]) {
        std::cout << "equal\n";
    } else {
        std::cout << "not equal\n";
    }
}

template<typename T>
void printSwapped(const std::vector<T>& journal, int index) {
    if (!validIndex(index, journal.size())) {
        std::cout << "error\n";
        return;
    }
    std::cout << journal[index].swap_parts() << '\n';
}

int main() {
    std::vector<Pair<std::string, int>> rooms;
    std::vector<Pair<int, std::string>> courses;
    std::string line;

    while (std::getline(std::cin, line)) {
        std::istringstream input(line);
        std::string command;
        if (!(input >> command)) {
            continue;
        }
        if (command == "quit" && atEnd(input)) {
            break;
        }

        std::string journal;
        if (!(input >> journal) || (journal != "room" && journal != "course")) {
            std::cout << "error\n";
            continue;
        }

        if (command == "put") {
            std::string text;
            int number;
            if (journal == "room" && (input >> text) && readInt(input, number) && atEnd(input)) {
                rooms.emplace_back(text, number);
            } else if (journal == "course" && readInt(input, number) && (input >> text) && atEnd(input)) {
                courses.emplace_back(number, text);
            } else {
                std::cout << "error\n";
            }
        } else if (command == "print" && atEnd(input)) {
            if (journal == "room") {
                printJournal(rooms);
            } else {
                printJournal(courses);
            }
        } else if (command == "find" && journal == "room") {
            std::string name;
            if (!(input >> name) || !atEnd(input)) {
                std::cout << "error\n";
                continue;
            }

            bool found = false;
            for (const auto& room : rooms) {
                if (room.first == name) {
                    std::cout << room << '\n';
                    found = true;
                    break;
                }
            }
            if (!found) {
                std::cout << "error\n";
            }
        } else if (command == "eq") {
            int first;
            int second;
            if (!readInt(input, first) || !readInt(input, second) || !atEnd(input)) {
                std::cout << "error\n";
            } else if (journal == "room") {
                printEquality(rooms, first, second);
            } else {
                printEquality(courses, first, second);
            }
        } else if (command == "swap") {
            int index;
            if (!readInt(input, index) || !atEnd(input)) {
                std::cout << "error\n";
            } else if (journal == "room") {
                printSwapped(rooms, index);
            } else {
                printSwapped(courses, index);
            }
        } else {
            std::cout << "error\n";
        }
    }
    return 0;
}
