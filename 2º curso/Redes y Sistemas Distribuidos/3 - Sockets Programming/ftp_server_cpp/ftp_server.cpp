#include <csignal>
#include <cstring>
#include <iostream>

#include "common.h"
#include "FTPServer.h"

FTPServer* server;

extern "C" void sighandler(int signal, siginfo_t* info, void* ptr) {
  std::cout << "Shutting down gracefully..." << std::endl;
  if (server) {
    server->stop();
    delete server;
    server = nullptr;
  }
  fflush(stdout);
  fflush(stderr);
  exit(0);
}

void exit_handler() {
  server->stop();
}

void print_usage() {
  std::cout << "Usage: ftp_server [port]" << std::endl;
}

int main(int argc, char** argv) {
  struct sigaction action;
  memset(&action, 0, sizeof(action));
  action.sa_sigaction = sighandler;
  action.sa_flags = SA_SIGINFO | SA_RESETHAND;
  sigaction(SIGINT, &action, nullptr);
  sigaction(SIGTERM, &action, nullptr);
  if (argc == 1) {  // any port
    server = new FTPServer(0);
  } else {
    int port;
    if (sscanf(argv[1], "%i", &port) != 1) {
      print_usage();
      errexit("\tport must be an integer\n");
    }
    server = new FTPServer(port);
  }
  atexit(exit_handler);
  server->run();
}
