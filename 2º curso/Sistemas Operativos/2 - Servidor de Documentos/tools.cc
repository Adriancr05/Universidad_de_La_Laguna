#include "tools.h"

bool verbose = false;

std::string get_env(const std::string& name) {
  char* value = getenv(name.c_str());
  if (value) {
    return std::string(value);
  } else {
    return std::string();
  }
}

std::expected<program_options, parse_args_errors> parse_args(int argc, char* argv[]) {
  std::vector<std::string_view> args(argv + 1, argv + argc);
  program_options options;
  for (auto it = args.begin(), end = args.end(); it != end; ++it) {
    if (*it == "-h" || *it == "--help") {
      options.show_help = true;
    } else if (*it == "-v" || *it == "--verbose") {
      verbose = true;
    } else if (*it == "-p" || *it == "--port") {
      if (++it != end && !it->starts_with("-")) {
        options.port = static_cast<uint16_t>(std::stoi(std::string(*it)));
      } else {
        return std::unexpected(parse_args_errors::missing_argument);
      }
    } else if (*it == "-b" || *it == "--base") {
      if (++it != end && !it->starts_with("-")) {
        options.path = *it;
      } else {
        return std::unexpected(parse_args_errors::missing_argument);
      }
    } else {
      return std::unexpected(parse_args_errors::unknown_option);
    }
  }
  if (options.port == 0) {
    std::string port_str = get_env("DOCSERVER_PORT");
    options.port = (port_str == "") ? 8080 : static_cast<uint16_t>(std::stoi(port_str));
  }
  if (options.path == "") {
    std::string path_str = get_env("DOCSERVER_BASEDIR");
    if (path_str == "") {
      char buffer[256];
      if (getcwd(buffer, sizeof(buffer)) != nullptr) {
        options.path = buffer;
      } else {
        return std::unexpected(parse_args_errors::unknown_error);
      }
    } else {
      options.path = path_str;
    }
  }
  return options;
}

void print_usage() {
  std::cout << "docserver [-v | --verbose] [-h | --help]" << std::endl
            << "          [-p <puerto> | --port <puerto>]" << std::endl
            << "          [-b <ruta> | --base <ruta>]" << std::endl << std::endl
            << "-h | --help                       Muestra la ayuda del programa" << std::endl
            << "-v | --verbose                    Activa el modo detallado" << std::endl
            << "-p <puerto> | --port <puerto>     Permite indicar el puerto en el que el programa escuchará las conexiones" << std::endl
            << "-b <ruta> | --base <ruta>         Permite indicar el directorio base donde buscarán los archivos" << std::endl;
}

int send_response(const SafeFD& socket, std::string_view header, std::string_view body) {
  std::ostringstream stream;
  stream << header << std::endl;
  if (!body.empty()) {
    stream << std::endl << body << std::endl;
  }
  std::string message_text = stream.str();
  ssize_t bytes_sent = send(socket.get(), message_text.data(), message_text.size(), 0);
  if (bytes_sent < 0) {
    return errno;
  }
  if (verbose) {
    std::cerr << "send: se envía un mensaje de " << message_text.size() << " bytes" << std::endl;
  }
  return EXIT_SUCCESS;
}

std::expected<SafeFD, int> open_file(const std::string& path, int flags, mode_t mode) {
  int fd = open(path.c_str(), flags, mode);
  if (fd == -1) {
    return std::unexpected(errno);
  }
  return SafeFD {fd};
}

std::expected<SafeFD, int> make_socket(uint16_t port) {
  int fd = socket(AF_INET, SOCK_STREAM, 0);
  if (fd < 0) {
    return std::unexpected(errno);
  }
  if (verbose) {
    std::cerr << "socket: se crea un socket" << std::endl;
  }
  sockaddr_in local_address {};
  local_address.sin_family = AF_INET;
  local_address.sin_addr.s_addr = htonl(INADDR_ANY);
  local_address.sin_port = htons(port);
  int result = bind(fd, reinterpret_cast<const sockaddr*>(&local_address), sizeof(local_address));
  if (result < 0) {
    return std::unexpected(errno);
  }
  if (verbose) {
    std::cerr << "bind: se asigna al socket el puerto " << port << std::endl;
  }
  return SafeFD {fd};
}

int listen_connection(const SafeFD& socket) {
  int result = listen(socket.get(), 5);
  if (result < 0) {
    return errno;
  }
  if (verbose) {
    std::cerr << "listen: se pone el socket a la escucha" << std::endl;
  }
  return EXIT_SUCCESS;
}

std::expected<SafeFD, int> accept_connection(const SafeFD& socket, sockaddr_in& client_addr) {
  socklen_t client_addr_length;
  int new_fd = accept(socket.get(), reinterpret_cast<sockaddr*>(&client_addr), &client_addr_length);
  if (new_fd < 0) {
    return std::unexpected(errno);
  }
  if (verbose) {
    std::cerr << "accept: se acepta la conexión entrante de la dirección " << inet_ntoa(client_addr.sin_addr) << std::endl;
  }
  return SafeFD {new_fd};
}

int receive_request(const SafeFD& socket, std::string& request, size_t max_size) {
  if (request.size() < max_size) {
    request.resize(max_size);
  }
  ssize_t bytes_read = recv(socket.get(), request.data(), request.size(), 0);
  if (bytes_read < 0) {
    return errno;
  }
  request.resize(static_cast<std::string::size_type>(bytes_read));
  if (verbose) {
    std::cerr << "recv: se leen " << bytes_read << " bytes" << std::endl;
  }
  return EXIT_SUCCESS;
}

std::expected<SafeMap, int> read_all(const std::string& path) {
  auto result = open_file(path, O_RDONLY);
  if (!result.has_value()) {
    return std::unexpected(result.error());
  }
  if (verbose) {
    size_t pos = path.rfind('/');
    std::string file = (pos != std::string::npos) ? path.substr(pos + 1) : path;
    std::cerr << "open: se abre el archivo \"" << file << '"' << std::endl;
  }
  SafeFD fd = std::move(result.value());
  off_t length = lseek(fd.get(), 0, SEEK_END);
  if (length == 0) {
    return SafeMap {};
  }
  if (lseek(fd.get(), 0, SEEK_SET) == -1) {
    return std::unexpected(errno);
  }
  void* mem = mmap(NULL, static_cast<size_t>(length), PROT_READ, MAP_PRIVATE, fd.get(), 0);
  if (mem == MAP_FAILED) {
    return std::unexpected(errno);
  }
  if (verbose) {
    size_t pos = path.rfind('/');
    std::string file = (pos != std::string::npos) ? path.substr(pos + 1) : path;
    std::cerr << "read: se leen " << length << " bytes del archivo \"" << file << '"' << std::endl;
  }
  return SafeMap {mem, static_cast<size_t>(length)};
}

std::expected<std::string, int> read_pipe(const int fd) {
  std::string output;
  std::array<char, 1024> read_buffer;
  ssize_t bytes_read = 1;
  while (bytes_read > 0) {
    bytes_read = read( fd, read_buffer.data(), read_buffer.size() );
    if (bytes_read < 0) {
      return std::unexpected(errno);
    } else if (bytes_read > 0) {
      output.append(read_buffer.data(), static_cast<std::string::size_type>(bytes_read));
    }
  }
  return output;
}

std::expected<std::string, execute_program_error> execute_program(const std::string& path, const std::vector<std::string>& env) {
  if (access(path.c_str(), X_OK) == -1) {
    execute_program_error error {EXIT_FAILURE, errno};
    return std::unexpected(error);
  }
  std::array<int, 2> fds;
  int return_code = pipe(fds.data());
  if (return_code < 0) {
    execute_program_error error {EXIT_FAILURE, errno};
    return std::unexpected(error);
  }
  pid_t pid = fork();
  if (pid == 0) {
    close(fds[0]);
    dup2(fds[1], STDOUT_FILENO);
    close(fds[1]);
    std::vector<const char*> env_vars;
    for (const auto& var : env) {
      env_vars.push_back(var.c_str());
    }
    env_vars.push_back(nullptr);
    execle(path.c_str(), path.c_str(), nullptr, env_vars.data());
    _exit(EXIT_FAILURE);
  } else if (pid > 0) {
    close(fds[1]);
    auto output = read_pipe(fds[0]);
    close(fds[0]);
    if (!output.has_value()) {
      execute_program_error error {EXIT_FAILURE, output.error()};
      return std::unexpected(error);
    }
    int status;
    waitpid(pid, &status, 0);
    if (!(WIFEXITED(status) && WEXITSTATUS(status) == EXIT_SUCCESS)) {
      execute_program_error error {WEXITSTATUS(status), errno};
      return std::unexpected(error);
    }
    return output.value();
  } else {
    close(fds[0]);
    close(fds[1]);
    execute_program_error error {EXIT_FAILURE, errno};
    return std::unexpected(error);
  }
}
