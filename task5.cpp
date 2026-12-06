// Страж занимает общий принтер. Метод pagesPrinted() показывает число напечатанных страниц.
// При исключении released появляется перед error, а после catch состояние снова free.

#include <iostream>
#include <stdexcept>
#include <string>

class PrinterGuard {
    std::string name;
    int pages = 0;
    inline static bool busy = false;

public:
    explicit PrinterGuard(const std::string& name) : name(name) {
        if (busy)
            throw std::runtime_error("printer is busy");
        std::cout << "acquired " << name << '\n';
        busy = true;
    }

    ~PrinterGuard() {
        busy = false;
        std::cout << "released " << name << '\n';
    }

    PrinterGuard(const PrinterGuard&) = delete;
    PrinterGuard& operator=(const PrinterGuard&) = delete;

    void use() {
        if (busy) {
            std::cout << "using " << name << '\n';
            ++pages;
        }
    }

    int pagesPrinted() const { return pages; }

    static bool isFree() { return !busy; }
};

int main() {
    int pages;
    {
        PrinterGuard printer("lab-printer");
        printer.use();
        pages = printer.pagesPrinted();
    }
    std::cout << (PrinterGuard::isFree() ? "free" : "busy") << '\n';

    try {
        {
            PrinterGuard printer("lab-printer");
            throw std::runtime_error("simulated failure");
        }
    } catch (const std::runtime_error& error) {
        std::cout << "error: " << error.what() << '\n';
    }
    std::cout << (PrinterGuard::isFree() ? "free" : "busy") << '\n';
    std::cout << "pages printed: " << pages << '\n';
}
