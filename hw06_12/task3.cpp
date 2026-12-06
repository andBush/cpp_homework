// Copy assignment uses copy-and-swap. Move assignment uses move-and-swap.
// move a a keeps the text in a, and the next append works normally.

#include "Input.hpp"

#include <algorithm>
#include <cstddef>
#include <iostream>
#include <limits>
#include <map>
#include <stdexcept>
#include <utility>

class Draft {
    char* data_ = nullptr;
    std::size_t size_ = 0;
    std::size_t capacity_ = 0;

    void reserve(std::size_t required) {
        if (required <= capacity_) {
            return;
        }

        const auto limit = std::numeric_limits<std::size_t>::max();
        std::size_t capacity = required;
        if (capacity_ <= limit / 2) {
            capacity = std::max(required, capacity_ * 2);
        }
        char* newData = new char[capacity];
        if (size_ > 0) {
            std::copy_n(data_, size_, newData);
        }
        newData[size_] = '\0';

        delete[] data_;
        data_ = newData;
        capacity_ = capacity;
    }

public:
    Draft() = default;

    ~Draft() {
        delete[] data_;
    }

    Draft(const Draft& other) {
        if (other.size_ > 0) {
            reserve(other.size_ + 1);
            std::copy_n(other.data_, other.size_ + 1, data_);
            size_ = other.size_;
        }
    }

    Draft(Draft&& other) noexcept
        : data_(other.data_), size_(other.size_), capacity_(other.capacity_) {
        other.data_ = nullptr;
        other.size_ = 0;
        other.capacity_ = 0;
    }

    void swap(Draft& other) noexcept {
        std::swap(data_, other.data_);
        std::swap(size_, other.size_);
        std::swap(capacity_, other.capacity_);
    }

    Draft& operator=(const Draft& other) {
        Draft copy(other);
        swap(copy);
        return *this;
    }

    Draft& operator=(Draft&& other) noexcept {
        Draft moved(std::move(other));
        swap(moved);
        return *this;
    }

    void append(const std::string& text) {
        if (text.empty()) {
            return;
        }
        if (text.size() > std::numeric_limits<std::size_t>::max() - size_ - 1) {
            throw std::length_error("draft is too long");
        }

        reserve(size_ + text.size() + 1);
        std::copy(text.begin(), text.end(), data_ + size_);
        size_ += text.size();
        data_[size_] = '\0';
    }

    void clear() {
        size_ = 0;
        if (data_ != nullptr) {
            data_[0] = '\0';
        }
    }

    friend std::ostream& operator<<(std::ostream& out, const Draft& draft) {
        if (draft.size_ == 0) {
            return out << "(empty)";
        }
        return out.write(draft.data_, static_cast<std::streamsize>(draft.size_));
    }
};

int main() {
    std::map<std::string, Draft> drafts;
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

        std::string name;
        if (!(input >> name)) {
            std::cout << "error\n";
            continue;
        }
        if (command == "new" && atEnd(input)) {
            drafts[name].clear();
            continue;
        }

        auto draft = drafts.find(name);
        if (draft == drafts.end()) {
            std::cout << "error\n";
            continue;
        }

        if (command == "append") {
            std::string text;
            if ((input >> text) && atEnd(input)) {
                draft->second.append(text);
            } else {
                std::cout << "error\n";
            }
        } else if (command == "show" && atEnd(input)) {
            std::cout << draft->second << '\n';
        } else if (command == "copy" || command == "move") {
            std::string sourceName;
            if (!(input >> sourceName) || !atEnd(input)) {
                std::cout << "error\n";
                continue;
            }
            auto source = drafts.find(sourceName);
            if (source == drafts.end()) {
                std::cout << "error\n";
            } else if (command == "copy") {
                draft->second = source->second;
            } else {
                draft->second = std::move(source->second);
            }
        } else {
            std::cout << "error\n";
        }
    }
    return 0;
}
