// avg calculates and prints the average score of all records. If the journal is
// empty, it prints avg: (empty)
// Example input:
// add 1 8
// add 2 10
// avg
// stop
// Output: avg: 9

#include <exception>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

struct Record {
  int id;
  int score;
};

class LabError : public std::exception {
 public:
  const char* what() const noexcept override { return "lab error"; }
};

class ParseError : public LabError {
 public:
  const char* what() const noexcept override {
    return "unknown command or missing arguments";
  }
};

class RangeError : public LabError {
 public:
  const char* what() const noexcept override { return "score out of range"; }
};

class StateError : public LabError {
 public:
  const char* what() const noexcept override { return "nothing to undo"; }
};

void addRecord(std::vector<Record>& journal, int id, int score) {
  if (score < 0 || score > 10) {
    throw RangeError{};
  }
  journal.push_back(Record{id, score});
}

void undoLast(std::vector<Record>& journal) {
  if (journal.empty()) {
    throw StateError{};
  }

  journal.pop_back();
}

void printRecords(const std::vector<Record>& journal) {
  if (journal.empty()) {
    std::cout << "(empty)\n";
  } else {
    bool first = true;

    for (const Record& record : journal) {
      if (!first) {
        std::cout << ' ';
      }
      std::cout << record.id << ':' << record.score;
      first = false;
    }
    std::cout << '\n';
  }
}

void printAverage(const std::vector<Record>& journal) {
  if (journal.empty()) {
    std::cout << "avg: (empty)\n";
  } else {
    double sum{0};
    for (const Record& record : journal) {
      sum += record.score;
    }
    std::cout << "avg: " << sum / journal.size() << '\n';
  }
}

void requireEnd(std::istream& input) {
  std::string extra;
  if (input >> extra) {
    throw ParseError{};
  }
}

int main() {
  std::vector<Record> journal;
  std::string line;

  while (std::getline(std::cin, line)) {
    std::istringstream input(line);
    std::string command;
    input >> command;

    try {
      if (command == "stop") {
        requireEnd(input);
        break;
      }
      if (command == "add") {
        int id;
        int score;

        if (!(input >> id >> score)) {
          throw ParseError{};
        }

        requireEnd(input);

        addRecord(journal, id, score);
      } else if (command == "undo") {
        requireEnd(input);
        undoLast(journal);
      } else if (command == "list") {
        requireEnd(input);
        printRecords(journal);
      } else if (command == "avg") {
        requireEnd(input);
        printAverage(journal);
      } else {
        throw ParseError{};
      }

    } catch (const LabError& error) {
      std::cout << "error: " << error.what() << '\n';
    }
  }
}
