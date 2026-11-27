#pragma once

#include <unistd.h>     // close()

class SafeFD {
 public:
  explicit SafeFD() noexcept;
  explicit SafeFD(int fd) noexcept;
  SafeFD(const SafeFD&) = delete;
  SafeFD& operator=(const SafeFD&) = delete;
  SafeFD(SafeFD&& other) noexcept;
  SafeFD& operator=(SafeFD&& other) noexcept;
  ~SafeFD() noexcept;
  [[nodiscard]] bool is_valid() const noexcept;
  [[nodiscard]] int get() const noexcept;
 private:
  int fd_;
};
