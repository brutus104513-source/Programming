// best печатает запись с наибольшим баллом. При равенстве берётся первая.

#include <algorithm>
#include <exception>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

class LabError : public std::exception {
    const char* message;
public:
    explicit LabError(const char* message) : message(message) {}
    const char* what() const noexcept override { return message; }
};

struct ParseError : LabError { using LabError::LabError; };
struct RangeError : LabError { using LabError::LabError; };
struct StateError : LabError { using LabError::LabError; };

struct Record {
    int id;
    int score;
};

void best(const std::vector<Record>& records) {
    if (records.empty())
        throw StateError("journal is empty");
    auto it = std::max_element(records.begin(), records.end(),
        [](const Record& a, const Record& b) { return a.score < b.score; });
    std::cout << it->id << ':' << it->score << '\n';
}

int main() {
    std::vector<Record> records;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::istringstream input(line);
        std::string command, extra;
        input >> command;

        try {
            if (command == "add") {
                Record record;
                if (!(input >> record.id >> record.score) || input >> extra)
                    throw ParseError("expected add id score");
                if (record.score < 0 || record.score > 10)
                    throw RangeError("score out of range");
                records.push_back(record);
                continue;
            }

            if (input >> extra)
                throw ParseError("unexpected argument");

            if (command == "stop") {
                break;
            } else if (command == "undo") {
                if (records.empty())
                    throw StateError("nothing to undo");
                records.pop_back();
            } else if (command == "list") {
                if (records.empty())
                    std::cout << "(empty)";
                for (std::size_t i = 0; i < records.size(); ++i) {
                    if (i > 0)
                        std::cout << ' ';
                    std::cout << records[i].id << ':' << records[i].score;
                }
                std::cout << '\n';
            } else if (command == "best") {
                best(records);
            } else {
                throw ParseError("unknown command");
            }
        } catch (const LabError& error) {
            std::cout << "error: " << error.what() << '\n';
        }
    }
}
