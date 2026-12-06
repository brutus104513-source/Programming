// filter_priority k оставляет заявки с приоритетом не ниже k.

#include <algorithm>
#include <functional>
#include <iostream>
#include <sstream>
#include <string>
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

void filter(std::vector<Request>& requests,
            const std::function<bool(const Request&)>& keep) {
    std::erase_if(requests, [&](const Request& request) { return !keep(request); });
}

int main() {
    std::vector<Request> requests;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::istringstream input(line);
        std::string command, extra;
        input >> command;
        Request request;
        int value;

        if (command == "add" && input >> request.id >> request.course >> request.priority &&
            !(input >> extra)) {
            requests.push_back(request);
        } else if (command == "print" && !(input >> extra)) {
            if (requests.empty())
                std::cout << "(empty)";
            for (std::size_t i = 0; i < requests.size(); ++i) {
                if (i > 0)
                    std::cout << ' ';
                const auto& item = requests[i];
                std::cout << item.id << ':' << item.course << ':' << item.priority;
            }
            std::cout << '\n';
        } else if (command == "filter_course" && input >> value && !(input >> extra)) {
            filter(requests, IsCourse{value});
        } else if (command == "filter_priority" && input >> value && !(input >> extra)) {
            filter(requests, [value](const Request& item) { return item.priority >= value; });
        } else if (command == "sort_priority" && !(input >> extra)) {
            std::stable_sort(requests.begin(), requests.end(),
                [](const Request& a, const Request& b) { return a.priority > b.priority; });
        } else if (command == "quit" && !(input >> extra)) {
            break;
        } else {
            std::cout << "error\n";
        }
    }
}
