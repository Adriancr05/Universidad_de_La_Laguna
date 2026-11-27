#if !defined ClientConnection_H
#define ClientConnection_H

#include <cstdio>
#include <cstdint>
#include <pthread.h>

int connect_TCP(uint32_t, uint16_t);

const int MAX_BUFF = 8192;

class ClientConnection {
 public:
  ClientConnection(int s);
  ~ClientConnection();
  void WaitForRequests();
  void stop();

 private:
  bool ok;                 // Flag that prevents the server from listening if initialization errors occurred.
  bool is_passive;         // Flag for passive mode
  FILE* control_fd;        // C file descriptor.
  char command[MAX_BUFF];  // Buffer for saving the command.
  char arg[MAX_BUFF];      // Buffer for saving the arguments.
  int data_socket = -1;    // Data socket descriptor
  int control_socket;      // Control socket descriptor
  bool stop_server;

  // Auxiliary methods
  void CommandPWD();
  void CommandUSER();
  bool CommandPASS();
  bool CommandPORT();
  bool CommandPASV();
  bool CommandSTOR();
  bool CommandRETR();
  bool CommandLIST();
  void CommandSYST();
  void CommandTYPE();
  void CommandQUIT();
  void UnknownCommand();
};

#endif
