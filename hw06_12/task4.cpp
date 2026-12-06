// filter_id_from minId keeps requests with id >= minId.

#include "Input.hpp"

#include <algorithm>
#include <cstddef>
#include <functional>
#include <iostream>
#include <vector>

struct Request {
    int id;
    int course;
    int priority;
};

struct IsCourse {
    int course;

    bool operator()(const Request& request) const {
        return request.course == course;
    }
};

void filterRequests(std::vector<Request>& requests,
                    const std::function<bool(const Request&)>& keep) {
    std::erase_if(requests, [&](const Request& request) {
        return !keep(request);
    });
}

void printRequests(const std::vector<Request>& requests) {
    if (requests.empty()) {
        std::cout << "(empty)\n";
        return;
    }
    for (std::size_t i = 0; i < requests.size(); ++i) {
        if (i != 0) {
            std::cout << ' ';
        }
        const Request& request = requests[i];
        std::cout << request.id << ':' << request.course << ':' << request.priority;
    }
    std::cout << '\n';
}

int main() {
    std::vector<Request> requests;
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

        if (command == "add") {
            Request request{};
            if (readInt(input, request.id) && readInt(input, request.course) &&
                readInt(input, request.priority) && atEnd(input)) {
                requests.push_back(request);
            } else {
                std::cout << "error\n";
            }
        } else if (command == "print" && atEnd(input)) {
            printRequests(requests);
        } else if (command == "filter_course") {
            int course;
            if (readInt(input, course) && atEnd(input)) {
                filterRequests(requests, IsCourse{course});
            } else {
                std::cout << "error\n";
            }
        } else if (command == "sort_priority" && atEnd(input)) {
            std::stable_sort(requests.begin(), requests.end(), [](const Request& a, const Request& b) {
                return a.priority > b.priority;
            });
        } else if (command == "filter_id_from") {
            int minId;
            if (readInt(input, minId) && atEnd(input)) {
                filterRequests(requests, [minId](const Request& request) {
                    return request.id >= minId;
                });
            } else {
                std::cout << "error\n";
            }
        } else {
            std::cout << "error\n";
        }
    }
    return 0;
}
