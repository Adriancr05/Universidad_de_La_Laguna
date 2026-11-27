#include "SafeFD.h"

SafeFD::SafeFD() noexcept
  : fd_ {-1}
{}

SafeFD::SafeFD(int fd) noexcept
  : fd_ {fd}
{}

SafeFD::SafeFD(SafeFD&& other) noexcept
  : fd_ {other.fd_}
{
  other.fd_ = -1;
}

SafeFD& SafeFD::operator=(SafeFD&& other) noexcept {
  if (this != &other && fd_ != other.fd_) {
    close(fd_);
    fd_ = other.fd_;
    other.fd_ = -1;
  }
  return *this;
}

SafeFD::~SafeFD() noexcept {
  if (fd_ >= 0) {
    close(fd_);
  }
}

[[nodiscard]] bool SafeFD::is_valid() const noexcept {
  return fd_ >= 0;
}

[[nodiscard]] int SafeFD::get() const noexcept {
  return fd_;
}
