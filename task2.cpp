// PairItem требует вывода в ostream и сравнения на равенство.
// Pair<std::vector<int>, int> не скомпилируется: у vector нет такого вывода.
// Метод reversed() возвращает новую пару с полями в обратном порядке.

#include <concepts>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

template<class T>
concept PairItem = std::equality_comparable<T> &&
    requires(std::ostream& out, const T& value) {
        { out << value } -> std::same_as<std::ostream&>;
    };

template<PairItem T, PairItem U>
class Pair {
public:
    T first;
    U second;

    Pair(const T& first, const U& second) : first(first), second(second) {}

    bool operator==(const Pair& other) const = default;

    friend std::ostream& operator<<(std::ostream& out, const Pair& pair) {
        return out << '(' << pair.first << ", " << pair.second << ')';
    }

    Pair<U, T> reversed() const {
        return Pair<U, T>(second, first);
    }
};

template<PairItem T, PairItem U>
bool journalCommand(const std::string& command, std::istringstream& input,
                    std::vector<Pair<T, U>>& journal) {
    std::string extra;
    if (command == "put") {
        T first;
        U second;
        if (!(input >> first >> second) || input >> extra)
            return false;
        journal.emplace_back(first, second);
    } else if (command == "print") {
        if (input >> extra)
            return false;
        for (std::size_t i = 0; i < journal.size(); ++i) {
            if (i > 0)
                std::cout << ' ';
            std::cout << journal[i];
        }
        std::cout << '\n';
    } else if (command == "eq") {
        int i, j;
        if (!(input >> i >> j) || input >> extra || i < 0 || j < 0 ||
            static_cast<std::size_t>(i) >= journal.size() ||
            static_cast<std::size_t>(j) >= journal.size())
            return false;
        std::cout << (journal[i] == journal[j] ? "equal" : "not equal") << '\n';
    } else {
        return false;
    }
    return true;
}

bool findRoom(std::istringstream& input,
              const std::vector<Pair<std::string, int>>& rooms) {
    std::string name, extra;
    if (!(input >> name) || input >> extra)
        return false;
    for (const auto& room : rooms) {
        if (room.first == name) {
            std::cout << room << '\n';
            return true;
        }
    }
    return false;
}

int main() {
    std::vector<Pair<std::string, int>> rooms;
    std::vector<Pair<int, std::string>> courses;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::istringstream input(line);
        std::string command, journal;
        input >> command;
        if (command == "quit" && !(input >> journal))
            break;
        input >> journal;

        bool ok = false;
        if (journal == "room") {
            if (command == "find")
                ok = findRoom(input, rooms);
            else
                ok = journalCommand(command, input, rooms);
        } else if (journal == "course") {
            ok = journalCommand(command, input, courses);
        }
        if (!ok)
            std::cout << "error\n";
    }
}
