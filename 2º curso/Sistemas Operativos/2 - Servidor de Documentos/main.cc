#include <iostream>
#include <sstream>
#include <cstring>
#include <format>

#include "tools.h"

int main(int argc, char* argv[]) {
  auto options = parse_args(argc, argv);
  if (!options.has_value()) {
    if (options.error() == parse_args_errors::missing_argument) {
      std::cerr << "Error: Falta un parámetro" << std::endl;
    } else if (options.error() == parse_args_errors::unknown_option) {
      std::cerr << "Error: Opción desconocida" << std::endl;
    } else if (options.error() == parse_args_errors::unknown_error) {
      std::cerr << "Error desconocido" << std::endl;
    }
    return EXIT_FAILURE;
  }
  if (options.value().show_help) {
    print_usage();
    return EXIT_SUCCESS;
  }
  auto socket = make_socket(options.value().port);
  if (!socket.has_value()) {
    int error = socket.error();
    std::cerr << "Error (" << error << ") en make_socket(): " << std::strerror(error) << std::endl;
    return EXIT_FAILURE;
  }
  int result = listen_connection(socket.value());
  if (result != EXIT_SUCCESS) {
    std::cerr << "Error (" << result << ") en listen_connection(): " << std::strerror(result) << std::endl;
    return EXIT_FAILURE;
  }
  while (true) {
    sockaddr_in client_addr {};
    auto conection = accept_connection(socket.value(), client_addr);
    if (!conection.has_value()) {
      int error = conection.error();
      std::cerr << "Error (" << error << ") en accept_connection(): " << std::strerror(error) << std::endl;
      return EXIT_FAILURE;
    }
    std::string request, get, path;
    result = receive_request(conection.value(), request);
    if (result == ECONNRESET) {
      std::cerr << "Error (" << result << ") en receive_request(): " << std::strerror(result) << std::endl;
    } else if (result != EXIT_SUCCESS) {
      std::cerr << "Error (" << result << ") en receive_request(): " << std::strerror(result) << std::endl;
      return EXIT_FAILURE;
    }
    std::istringstream is(request);
    is >> get >> path;
    if (request == "" || get != "GET") {
     send_response(conection.value(), "400 Bad Request");
     std::cerr << "Error: La petición no sigue el formato adecuado" << std::endl;
    } else {
      if (path.substr(0, 5) == "/bin/") {
        std::vector<std::string> env = {
          "REQUEST_PATH=" + path,
          "SERVER_BASEDIR=" + options.value().path,
          "REMOTE_PORT=" + std::to_string(client_addr.sin_port),
          "REMOTE_IP=" + std::string(inet_ntoa(client_addr.sin_addr))
        };
        auto output = execute_program(options.value().path + path, env);
        if (!output.has_value()) {
          int error = output.error().error_code;
          if (error == EACCES) {
            send_response(conection.value(), "403 Forbidden");
          } else if (error == ENOENT) {
            send_response(conection.value(), "404 Not Found");
          } else {
            send_response(conection.value(), "500 Internal Server Error");
          }
          std::cerr << "Error (" << error << ") en execute_program(): " << std::strerror(error) << std::endl;
        } else {
          int response = send_response(conection.value(), std::format("Content-Length: {}", output.value().length()), output.value());
          if (response != EXIT_SUCCESS) {
            if (response == ECONNRESET) {
              std::cerr << "Error (" << response << ") en send_response(): " << std::strerror(response) << std::endl;
            } else {
              std::cerr << "Error (" << response << ") en send_response(): " << std::strerror(response) << std::endl;
              return EXIT_FAILURE;
            }
          }
        }
      } else {
        auto file = read_all(options.value().path + path);
        if (!file.has_value()) {
          int error = file.error();
          if (error == EACCES) {
            send_response(conection.value(), "403 Forbidden");
            std::cerr << "Error (" << error << ") en read_all(): " << std::strerror(error) << std::endl;
          } else if (error == ENOENT) {
            send_response(conection.value(), "404 Not Found");
            std::cerr << "Error (" << error << ") en read_all(): " << std::strerror(error) << std::endl;
          } else {
            std::cerr << "Error (" << error << ") en read_all(): " << std::strerror(error) << std::endl;
            return EXIT_FAILURE;
          }
        } else {
          SafeMap text = std::move(file.value());
          if (text.get_sv().empty()) {
            int response = send_response(conection.value(), std::format("Content-Length: {}", text.get_length()), "Warning: El archivo está vacío");
            if (response != EXIT_SUCCESS) {
              if (response == ECONNRESET) {
                std::cerr << "Error (" << response << ") en send_response(): " << std::strerror(response) << std::endl;
              } else {
                std::cerr << "Error (" << response << ") en send_response(): " << std::strerror(response) << std::endl;
                return EXIT_FAILURE;
              }
            }
          } else {
            int response = send_response(conection.value(), std::format("Content-Length: {}", text.get_length()), text.get_sv());
            if (response != EXIT_SUCCESS) {
              if (response == ECONNRESET) {
                std::cerr << "Error (" << response << ") en send_response(): " << std::strerror(response) << std::endl;
              } else {
                std::cerr << "Error (" << response << ") en send_response(): " << std::strerror(response) << std::endl;
                return EXIT_FAILURE;
              }
            }
          }
        }
      }
    }
  }
}
