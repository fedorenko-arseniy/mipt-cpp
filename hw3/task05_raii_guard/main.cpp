// Models a lab printer; usageMicroseconds() reports how long it is acquired.
// The exception demo prints "released" before the catch message, then "free".

#include <chrono>
#include <iostream>
#include <stdexcept>
#include <string>

class PrinterGuard {
  std::string name;
  bool acquired = false;
  std::chrono::steady_clock::time_point acquiredAt;
  inline static int activeCount = 0;

 public:
  explicit PrinterGuard(const std::string& resourceName)
      : name(resourceName),
        acquired(true),
        acquiredAt(std::chrono::steady_clock::now()) {
    ++activeCount;
    std::cout << "acquired " << name << '\n';
  }

  ~PrinterGuard() {
    if (acquired) {
      acquired = false;
      --activeCount;
      std::cout << "released " << name << '\n';
    }
  }

  void use() {
    if (acquired == true) {
      std::cout << "using " << name << '\n';
    }
  }

  PrinterGuard(const PrinterGuard&) = delete;
  PrinterGuard& operator=(const PrinterGuard&) = delete;

  static bool isFree() { return activeCount == 0; }

  long long usageMicroseconds() const {
    const auto elapsed = std::chrono::steady_clock::now() - acquiredAt;
    const auto elapsedMicroseconds =
        std::chrono::duration_cast<std::chrono::microseconds>(elapsed);
    return elapsedMicroseconds.count();
  }
};

int main() {
  {
    PrinterGuard guard("lab-printer");
    guard.use();
  }
  std::cout << (PrinterGuard::isFree() ? "free\n" : "busy\n");

  try {
    {
      PrinterGuard guard("lab-printer");
      guard.use();
      throw std::runtime_error("simulated failure");
    }
  } catch (const std::exception& error) {
    std::cout << "error: " << error.what() << '\n';
  }
  std::cout << (PrinterGuard::isFree() ? "free\n" : "busy\n");
}
