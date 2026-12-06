// filter_priority k keeps requests with priority greater than or equal to k.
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

void filterRequests(std::vector<Request>& requests,
                    const std::function<bool(const Request&)>& predicate) {
  requests.erase(std::remove_if(requests.begin(), requests.end(),
                                [&predicate](const Request& request) {
                                  return !predicate(request);
                                }),
                 requests.end());
}

int main() {
  std::vector<Request> requests;

  std::string line;

  while (std::getline(std::cin, line)) {
    std::istringstream input(line);
    std::string command;
    input >> command;
    if (command == "quit") {
      break;
    } else if (command == "add") {
      int id, course, priority;
      if (!(input >> id >> course >> priority)) {
        std::cout << "error\n";
        continue;
      }
      requests.push_back({id, course, priority});
    } else if (command == "print") {
      if (requests.empty()) {
        std::cout << "(empty)\n";
      } else {
        bool first = true;
        for (const auto& request : requests) {
          if (!first) {
            std::cout << ' ';
          }

          std::cout << request.id << ':' << request.course << ':'
                    << request.priority;
          first = false;
        }
        std::cout << '\n';
      }
    } else if (command == "filter_course") {
      int course;
      if (!(input >> course)) {
        std::cout << "error\n";
        continue;
      }
      filterRequests(requests, IsCourse{course});
    } else if (command == "sort_priority") {
      std::sort(requests.begin(), requests.end(),
                [](const Request& left, const Request& right) {
                  return left.priority > right.priority;
                });
    } else if (command == "filter_priority") {
      int k;
      if (!(input >> k)) {
        std::cout << "error\n";
        continue;
      }
      filterRequests(requests, [k](const Request& request) {
        return request.priority >= k;
      });
    } else {
      std::cout << "error\n";
    }
  }
}
