// Copy assignment uses copy-and-swap; move assignment uses move-and-swap.
// Self-move assignment is a no-op.
#include <cstddef>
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

 public:
  Draft() = default;

  Draft(const Draft& other)
      : data(nullptr), size(other.size), capacity(other.capacity) {
    if (other.data != nullptr) {
      data = new char[capacity + 1];
      for (std::size_t i = 0; i <= size; ++i) {
        data[i] = other.data[i];
      }
    }
  }

  Draft(Draft&& other) noexcept
      : data(other.data), size(other.size), capacity(other.capacity) {
    other.data = nullptr;
    other.size = 0;
    other.capacity = 0;
  }

  Draft& operator=(Draft&& other) noexcept {
    if (this == &other) {
      return *this;
    }

    Draft temp = std::move(other);
    swap(temp);
    return *this;
  }

  ~Draft() { delete[] data; }

  void swap(Draft& other) noexcept {
    std::swap(data, other.data);
    std::swap(size, other.size);
    std::swap(capacity, other.capacity);
  }

  Draft& operator=(const Draft& other) {
    Draft copy(other);
    swap(copy);
    return *this;
  }

  void clear() {
    size = 0;
    if (data != nullptr) {
      data[0] = '\0';
    }
  }

  void append(const char* text) {
    const std::size_t textSize = std::strlen(text);
    if (textSize == 0) {
      return;
    }

    const std::size_t newSize = size + textSize;
    if (newSize > capacity) {
      std::size_t newCapacity = capacity == 0 ? 8 : capacity;
      while (newCapacity < newSize) {
        newCapacity *= 2;
      }

      char* newData = new char[newCapacity + 1];
      if (data != nullptr) {
        std::memcpy(newData, data, size);
      }
      std::memcpy(newData + size, text, textSize);
      newData[newSize] = '\0';

      delete[] data;
      data = newData;
      capacity = newCapacity;
    } else {
      std::memcpy(data + size, text, textSize);
      data[newSize] = '\0';
    }

    size = newSize;
  }

  friend std::ostream& operator<<(std::ostream& out, const Draft& draft) {
    if (draft.size == 0) {
      out << "(empty)";
    } else {
      out << draft.data;
    }
    return out;
  }
};

int main() {
  std::map<std::string, Draft> drafts;
  std::string line;

  while (std::getline(std::cin, line)) {
    std::istringstream input(line);
    std::string command;
    std::string name;
    std::string text;

    if (!(input >> command)) {
      std::cout << "error\n";
      continue;
    }

    if (command == "quit") {
      break;
    } else if (command == "new") {
      if (!(input >> name)) {
        std::cout << "error\n";
        continue;
      }
      drafts[name].clear();
    } else if (command == "append") {
      if (!(input >> name >> text)) {
        std::cout << "error\n";
        continue;
      }
      auto draft = drafts.find(name);
      if (draft == drafts.end()) {
        std::cout << "error\n";
        continue;
      }
      draft->second.append(text.c_str());
    } else if (command == "copy" || command == "move") {
      std::string sourceName;
      std::string extraArgument;
      if (!(input >> name >> sourceName) || (input >> extraArgument)) {
        std::cout << "error\n";
        continue;
      }

      auto destination = drafts.find(name);
      auto source = drafts.find(sourceName);
      if (destination == drafts.end() || source == drafts.end()) {
        std::cout << "error\n";
        continue;
      }

      if (command == "copy") {
        destination->second = source->second;
      } else {
        destination->second = std::move(source->second);
      }
    } else if (command == "show") {
      if (!(input >> name)) {
        std::cout << "error\n";
        continue;
      }
      auto draft = drafts.find(name);
      if (draft == drafts.end()) {
        std::cout << "error\n";
        continue;
      }
      std::cout << draft->second << '\n';
    } else {
      std::cout << "error\n";
    }
  }
}
