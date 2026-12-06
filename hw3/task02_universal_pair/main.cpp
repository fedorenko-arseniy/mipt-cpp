// Pair requires printable and equality-comparable element types.
// Pair<std::vector<int>, int> is rejected because std::vector<int> is not
// printable.
// swapWith exchanges corresponding fields when both types are swappable.

#include <concepts>
#include <iostream>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

template <typename T>
concept Printable =
    requires(std::ostream& out, const T& value) { out << value; };

template <typename T>
concept EqualityComparable = requires(const T& left, const T& right) {
  { left == right } -> std::convertible_to<bool>;
};

template <typename T1, typename T2>
  requires Printable<T1> && Printable<T2> && EqualityComparable<T1> &&
           EqualityComparable<T2>
class Pair {
 public:
  T1 first;
  T2 second;
  Pair(T1 firstValue, T2 secondValue)
      : first(firstValue), second(secondValue) {}
  bool operator==(const Pair& other) const {
    return first == other.first && second == other.second;
  }

  friend std::ostream& operator<<(std::ostream& out, const Pair& pair) {
    out << '(' << pair.first << ", " << pair.second << ")";
    return out;
  }

  void swapWith(Pair& other)
    requires std::swappable<T1> && std::swappable<T2>
  {
    std::swap(first, other.first);
    std::swap(second, other.second);
  }
};

template <typename T1, typename T2>
void printPairs(const std::vector<Pair<T1, T2>>& pairs) {
  if (pairs.empty()) {
    std::cout << "(empty)\n";
    return;
  }

  bool first = true;
  for (const Pair<T1, T2>& pair : pairs) {
    if (!first) {
      std::cout << ' ';
    }
    std::cout << pair;
    first = false;
  }
  std::cout << '\n';
}

void findRoom(const std::vector<Pair<std::string, int>>& room,
              const std::string& name) {
  for (const Pair<std::string, int>& pair : room) {
    if (pair.first == name) {
      std::cout << pair << '\n';
      return;
    }
  }
  std::cout << "error\n";
}

template <typename T1, typename T2>
void printEquality(const std::vector<Pair<T1, T2>>& pairs, int i, int j) {
  if (i < 0 || j < 0 || static_cast<std::size_t>(i) >= pairs.size() ||
      static_cast<std::size_t>(j) >= pairs.size()) {
    std::cout << "error\n";
    return;
  }

  if (pairs[i] == pairs[j]) {
    std::cout << "equal\n";
  } else {
    std::cout << "not equal\n";
  }
}

int main() {
  std::vector<Pair<std::string, int>> room;
  std::vector<Pair<int, std::string>> course;

  std::string line;

  while (std::getline(std::cin, line)) {
    std::istringstream input(line);
    std::string command;
    input >> command;
    if (command == "quit") {
      break;
    } else if (command == "put") {
      std::string target;
      if (!(input >> target)) {
        std::cout << "error\n";
        continue;
      }

      if (target == "room") {
        std::string name;
        int aud;
        if (!(input >> name >> aud)) {
          std::cout << "error\n";
          continue;
        }
        room.emplace_back(name, aud);
      } else if (target == "course") {
        int slot;
        std::string title;
        if (!(input >> slot >> title)) {
          std::cout << "error\n";
          continue;
        }
        course.emplace_back(slot, title);
      } else {
        std::cout << "error\n";
      }
    } else if (command == "print") {
      std::string target;
      if (!(input >> target)) {
        std::cout << "error\n";
        continue;
      }

      if (target == "room") {
        printPairs(room);
      } else if (target == "course") {
        printPairs(course);
      } else {
        std::cout << "error\n";
      }
    } else if (command == "find") {
      std::string target;
      std::string name;
      if (!(input >> target >> name) || target != "room") {
        std::cout << "error\n";
        continue;
      }
      findRoom(room, name);
    } else if (command == "eq") {
      std::string target;
      int i;
      int j;
      if (!(input >> target >> i >> j)) {
        std::cout << "error\n";
        continue;
      }

      if (target == "room") {
        printEquality(room, i, j);
      } else if (target == "course") {
        printEquality(course, i, j);
      } else {
        std::cout << "error\n";
      }
    } else {
      std::cout << "error\n";
    }
  }
}
