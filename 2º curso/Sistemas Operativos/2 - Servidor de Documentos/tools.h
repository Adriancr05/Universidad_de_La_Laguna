#pragma once

#include <iostream>
#include <string>
#include <sstream>
#include <array>
#include <vector>
#include <string_view>
#include <expected>

// Librerías POSIX
#include <fcntl.h>
#include <sys/mman.h>
#include <unistd.h>
#include <netinet/ip.h>
#include <sys/wait.h>
#include <arpa/inet.h>
#include <cerrno>

#include "SafeFD.h"
#include "SafeMap.h"

enum class parse_args_errors {
  missing_argument,
  unknown_option,
  unknown_error,
};

struct program_options {
  bool show_help = false;
  uint16_t port = 0;
  std::string path = "";
};

struct execute_program_error {
  int exit_code;
  int error_code;
};

void print_usage();
int listen_connection(const SafeFD& socket);
int receive_request(const SafeFD& socket, std::string& request, size_t max_size = 4096);
int send_response(const SafeFD& socket, std::string_view header, std::string_view body = {});
std::string get_env(const std::string& name);
std::expected<SafeFD, int> make_socket(uint16_t port);
std::expected<std::string, int> read_pipe(const int fd);
std::expected<SafeMap, int> read_all(const std::string& path);
std::expected<program_options, parse_args_errors> parse_args(int argc, char* argv[]);
std::expected<SafeFD, int> accept_connection(const SafeFD& socket, sockaddr_in& client_addr);
std::expected<SafeFD, int> open_file(const std::string& path, int flags, mode_t mode = 0);
std::expected<std::string, execute_program_error> execute_program(const std::string& path, const std::vector<std::string>& env);
