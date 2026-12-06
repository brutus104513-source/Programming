// Копирующее присваивание обменивается с временной копией (copy-and-swap).
// Перемещающее присваивание обменивается с временным объектом (move-and-swap).
// При move a a содержимое сохраняется.

#include <algorithm>
#include <cstring>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <utility>

class Draft {
    char* data = nullptr;
    std::size_t size = 0;
    std::size_t capacity = 0;

    void swap(Draft& other) noexcept {
        std::swap(data, other.data);
        std::swap(size, other.size);
        std::swap(capacity, other.capacity);
    }

public:
    Draft() = default;
    ~Draft() { delete[] data; }

    Draft(const Draft& other) : Draft() {
        if (other.size > 0)
            append(other.data);
    }

    Draft(Draft&& other) noexcept {
        swap(other);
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

    void append(const char* text) {
        std::size_t length = std::strlen(text);
        if (length == 0)
            return;
        std::size_t needed = size + length + 1;
        if (needed > capacity) {
            std::size_t newCapacity = std::max(needed, capacity * 2);
            char* buffer = new char[newCapacity];
            if (size > 0)
                std::memcpy(buffer, data, size);
            std::memcpy(buffer + size, text, length + 1);
            delete[] data;
            data = buffer;
            capacity = newCapacity;
        } else {
            std::memcpy(data + size, text, length + 1);
        }
        size += length;
    }

    void clear() {
        delete[] data;
        data = nullptr;
        size = 0;
        capacity = 0;
    }

    friend std::ostream& operator<<(std::ostream& out, const Draft& draft) {
        return out << (draft.size == 0 ? "(empty)" : draft.data);
    }
};

int main() {
    std::map<std::string, Draft> drafts;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::istringstream input(line);
        std::string command, name, arg, extra;
        input >> command;
        if (command == "quit" && !(input >> extra))
            break;

        if (!(input >> name)) {
            std::cout << "error\n";
            continue;
        }
        if (command == "new" && !(input >> extra)) {
            drafts[name].clear();
            continue;
        }

        auto dst = drafts.find(name);
        if (dst == drafts.end()) {
            std::cout << "error\n";
        } else if (command == "show" && !(input >> extra)) {
            std::cout << dst->second << '\n';
        } else if (command == "append" && input >> arg && !(input >> extra)) {
            dst->second.append(arg.c_str());
        } else if ((command == "copy" || command == "move") &&
                   input >> arg && !(input >> extra)) {
            auto src = drafts.find(arg);
            if (src == drafts.end())
                std::cout << "error\n";
            else if (command == "copy")
                dst->second = src->second;
            else
                dst->second = std::move(src->second);
        } else {
            std::cout << "error\n";
        }
    }
}
