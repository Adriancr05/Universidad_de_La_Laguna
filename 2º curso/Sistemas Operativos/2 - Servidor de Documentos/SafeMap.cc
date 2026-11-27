#include "SafeMap.h"

SafeMap::SafeMap() noexcept
  : sv_ {""},
    mem_ {MAP_FAILED},
    length_ {0}
{}

SafeMap::SafeMap(void* mem, size_t length) noexcept
  : mem_ {mem},
    length_ {length}
{
  if (mem != MAP_FAILED && length > 0) {
    sv_ = std::string_view(static_cast<char*>(mem), length);
  } else {
    sv_ = "";
  }
}

SafeMap::SafeMap(SafeMap&& other) noexcept
  : sv_ {other.sv_},
    mem_ {other.mem_},
    length_ {other.length_}
{
  other.sv_ = "";
  other.mem_ = MAP_FAILED;
  other.length_ = 0;
}

SafeMap& SafeMap::operator=(SafeMap&& other) noexcept {
  if (this != &other && mem_ != other.mem_) {
    munmap(mem_, length_);
    sv_ = other.sv_;
    mem_ = other.mem_;
    length_ = other.length_;
    other.sv_ = "";
    other.mem_ = MAP_FAILED;
    other.length_ = 0;
  }
  return *this;
}

SafeMap::~SafeMap() noexcept {
  if (mem_ != MAP_FAILED) {
    munmap(mem_, length_);
  }
}

[[nodiscard]] const std::string_view SafeMap::get_sv() const noexcept {
  if (mem_ == MAP_FAILED || length_ == 0) {
    return "";
  }
  return sv_;
}

[[nodiscard]] size_t SafeMap::get_length() const noexcept {
  if (mem_ == MAP_FAILED || length_ == 0) {
    return 0;
  }
  return length_;
}
