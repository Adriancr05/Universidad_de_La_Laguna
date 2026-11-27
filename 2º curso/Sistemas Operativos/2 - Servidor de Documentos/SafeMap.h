#pragma once

#include <string_view>     // std::string_view
#include <sys/mman.h>      // munmap()

class SafeMap {
public:
  explicit SafeMap() noexcept;
  explicit SafeMap(void* mem, size_t length) noexcept;
  SafeMap(const SafeMap&) = delete;
  SafeMap& operator=(const SafeMap&) = delete;
  SafeMap(SafeMap&& other) noexcept;
  SafeMap& operator=(SafeMap&& other) noexcept;
  ~SafeMap() noexcept;
  [[nodiscard]] const std::string_view get_sv() const noexcept;
  [[nodiscard]] size_t get_length() const noexcept;
private:
  std::string_view sv_;
  void* mem_;
  size_t length_;
};
