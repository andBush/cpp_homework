// PrinterGuard models a printer. useCopies(n) sends n copies through use().
// On failure, released appears before error, and the busy flag gives free.

#include <iostream>
#include <stdexcept>
#include <string>

class PrinterGuard {
    std::string name_;
    bool& busy_;

public:
    PrinterGuard(const std::string& name, bool& busy) : name_(name), busy_(busy) {
        if (busy_) {
            throw std::runtime_error("printer is busy");
        }
        busy_ = true;
        std::cout << "acquired " << name_ << '\n';
    }

    ~PrinterGuard() {
        busy_ = false;
        std::cout << "released " << name_ << '\n';
    }

    PrinterGuard(const PrinterGuard&) = delete;
    PrinterGuard& operator=(const PrinterGuard&) = delete;

    void use() const {
        if (busy_) {
            std::cout << "using " << name_ << '\n';
        }
    }

    void useCopies(int copies) const {
        for (int i = 0; i < copies; ++i) {
            use();
        }
    }
};

void printState(bool busy) {
    if (busy) {
        std::cout << "busy\n";
    } else {
        std::cout << "free\n";
    }
}

int main() {
    bool busy = false;
    {
        PrinterGuard printer("lab-printer", busy);
        printer.useCopies(1);
    }
    printState(busy);

    try {
        {
            PrinterGuard printer("lab-printer", busy);
            throw std::runtime_error("simulated failure");
        }
    } catch (const std::runtime_error& error) {
        std::cout << "error: " << error.what() << '\n';
    }
    printState(busy);
    return 0;
}
