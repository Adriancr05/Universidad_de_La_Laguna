//****************************************************************************//
//                                                                            //
//                        REDES Y SISTEMAS DISTRIBUIDOS                       //
//                                                                            //
//                   2º de grado de Ingeniería Informática                    //
//                                                                            //
//                  This class processes an FTP transaction.                  //
//                                                                            //
//****************************************************************************//

#include <cstdio>
#include <fcntl.h>
#include <cstring>
#include <unistd.h>
#include <iostream>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>

#include "common.h"
#include "ClientConnection.h"

// Conects to a TCP socket
int connect_TCP(uint32_t address, uint16_t port) {
  // Creates socket
  int s = socket(AF_INET, SOCK_STREAM, 0);
  if(s < 0) errexit("Cannot create socket: %s\n", strerror(errno));

  // Timeout options
  struct timeval tv;
  tv.tv_sec = 5;
  tv.tv_usec = 0;
  setsockopt(s, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv));
  setsockopt(s, SOL_SOCKET, SO_SNDTIMEO, &tv, sizeof(tv));

  // Configures address structure
  struct sockaddr_in sin;
  memset(&sin, 0, sizeof(sin));
  sin.sin_family = AF_INET;
  sin.sin_addr.s_addr = htonl(address);
  sin.sin_port = htons(port);

  // Establishes connection
  if(connect(s, (struct sockaddr *)&sin, sizeof(sin)) < 0) {
    close(s);
    errexit("Cannot connect to %s:%d: %s\n", inet_ntoa(sin.sin_addr), port, strerror(errno));
  }

  return s;  // Returns socket handler
}

// Constructor
ClientConnection::ClientConnection(int s) {
  control_socket = s;
  control_fd = fdopen(s, "a+");
  if (control_fd == nullptr) {
    std::cout << "Connection closed" << std::endl;
    fclose(control_fd);
    close(control_socket);
    ok = false;
    return;
  }
  ok = true;
  is_passive = false;
  data_socket = -1;
  stop_server = false;
}

// Destructor
ClientConnection::~ClientConnection() {
  fclose(control_fd);
  close(control_socket);
}

// Stops the connection with the client
void ClientConnection::stop() {
  if (data_socket != -1) {
    close(data_socket);
    data_socket = -1;
  }
  if (control_socket != -1) {
    close(control_socket);
    control_socket = -1;
  }
  stop_server = true;
}

#define COMMAND(cmd) strcmp(command, cmd) == 0

// Command USER
void ClientConnection::CommandUSER() {
  fscanf(control_fd, "%s", arg);
  fprintf(control_fd, "331 User name ok, need password\n");
  fflush(control_fd);
}

// Command PWD
void ClientConnection::CommandPWD() {
  char current_dir[MAX_BUFF];
  if (getcwd(current_dir, MAX_BUFF) != NULL) {
    fprintf(control_fd, "257 \"%s\" is current directory\n", current_dir);
    fflush(control_fd);
  } else {
    fprintf(control_fd, "550 Failed to get current directory\n");
    fflush(control_fd);
  }
}

// Command PASS
bool ClientConnection::CommandPASS() {
  fscanf(control_fd, "%s", arg);
  if (strcmp(arg, "1234") == 0) {
    fprintf(control_fd, "230 User logged in\n");
    fflush(control_fd);
    return true;
  } else {
    fprintf(control_fd, "530 Not logged in.\n");
    fflush(control_fd);
    stop_server = true;
    return false;
  }
}

// Command PORT
bool ClientConnection::CommandPORT() {
  is_passive = false;

  // Closes any existing data connection
  if (data_socket != -1) {
    close(data_socket);
    data_socket = -1;
  }

  // Reads PORT parameters
  unsigned a1, a2, a3, a4, p1, p2;
  if (fscanf(control_fd, "%u,%u,%u,%u,%u,%u", &a1, &a2, &a3, &a4, &p1, &p2) != 6) {
    fprintf(control_fd, "501 Syntax error in parameters or arguments\n");
    fflush(control_fd);
    return false;
  }

  // Validates parameters
  if (a1 > 255 || a2 > 255 || a3 > 255 || a4 > 255 || p1 > 255 || p2 > 255) {
    fprintf(control_fd, "501 Syntax error in parameters or arguments\n");
    fflush(control_fd);
    return false;
  }

  // Combines parameters into IP and port
  uint32_t ip = (a1 << 24) | (a2 << 16) | (a3 << 8) | a4;
  uint16_t port = (p1 << 8) | p2;

  // Establishes connection with timeout
  data_socket = socket(AF_INET, SOCK_STREAM, 0);
  if (data_socket < 0) {
    fprintf(control_fd, "425 Can't open data connection\n");
    fflush(control_fd);
    return false;
  }

  // Sets socket to non-blocking for connect timeout
  int flags = fcntl(data_socket, F_GETFL, 0);
  fcntl(data_socket, F_SETFL, flags | O_NONBLOCK);

  struct sockaddr_in sin;
  memset(&sin, 0, sizeof(sin));
  sin.sin_family = AF_INET;
  sin.sin_addr.s_addr = htonl(ip);
  sin.sin_port = htons(port);

  int ret = connect(data_socket, (struct sockaddr*)&sin, sizeof(sin));
  if (ret < 0 && errno != EINPROGRESS) {
    close(data_socket);
    data_socket = -1;
    fprintf(control_fd, "425 Can't open data connection\n");
    fflush(control_fd);
    return false;
  }

  // Waits for connection with timeout
  fd_set set;
  FD_ZERO(&set);
  FD_SET(data_socket, &set);
  struct timeval timeout;
  timeout.tv_sec = 5;
  timeout.tv_usec = 0;

  ret = select(data_socket + 1, nullptr, &set, nullptr, &timeout);
  if (ret <= 0) {
    close(data_socket);
    data_socket = -1;
    fprintf(control_fd, "425 Can't open data connection\n");
    fflush(control_fd);
    return false;
  }

  // Sets socket back to blocking
  fcntl(data_socket, F_SETFL, flags & ~O_NONBLOCK);

  fprintf(control_fd, "200 OK\n");
  fflush(control_fd);
  return true;
}

// Command PASV
bool ClientConnection::CommandPASV() {
  is_passive = true;

  // Closes previous data connection if it exists
  if (data_socket != -1) {
    close(data_socket);
    data_socket = -1;
  }

  // Creates passive socket
  int passive_socket = socket(AF_INET, SOCK_STREAM, 0);
  if (passive_socket < 0) {
    fprintf(control_fd, "425 Can't open data connection\n");
    fflush(control_fd);
    return false;
  }

  // Adds timeout
  struct timeval tv;
  tv.tv_sec = 5;
  tv.tv_usec = 0;
  setsockopt(passive_socket, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv));

  // Configures address structure
  struct sockaddr_in sin;
  memset(&sin, 0, sizeof(sin));
  sin.sin_family = AF_INET;
  sin.sin_addr.s_addr = INADDR_ANY;
  sin.sin_port = 0;

  // Binds to any available port
  if (bind(passive_socket, (struct sockaddr*)&sin, sizeof(sin)) < 0) {
    close(passive_socket);
    fprintf(control_fd, "425 Can't open data connection\n");
    fflush(control_fd);
    return false;
  }

  // Starts listening
  if (listen(passive_socket, 1) < 0) {
    close(passive_socket);
    fprintf(control_fd, "425 Can't open data connection\n");
    fflush(control_fd);
    return false;
  }

  // Gets port number
  socklen_t len = sizeof(sin);
  getsockname(passive_socket, (struct sockaddr*)&sin, &len);
  uint16_t port = ntohs(sin.sin_port);

  // Gets server's IP
  struct sockaddr_in local_addr;
  socklen_t addr_len = sizeof(local_addr);
  getsockname(control_socket, (struct sockaddr*)& local_addr, &addr_len);
  uint32_t ip = ntohl(local_addr.sin_addr.s_addr);

  // Formats response
  uint8_t* ip_bytes = reinterpret_cast<uint8_t*>(&ip);
  fprintf(control_fd, "227 Entering Passive Mode (%i,%i,%i,%i,%i,%i)\n",
          ip_bytes[3], ip_bytes[2], ip_bytes[1], ip_bytes[0],
          port >> 8, port & 0xFF);
  fflush(control_fd);

  // Stores the listening socket for later accept()
  data_socket = passive_socket;
  return true;
}

// Command STOR
bool ClientConnection::CommandSTOR() {
  // Checks for data connection
  if (data_socket == -1) {
    fprintf(control_fd, "425 Can't open data connection\n");
    fflush(control_fd);
    return false;
  }

  // Gets filename
  char filename[MAX_BUFF];
  if (fscanf(control_fd, "%s", filename) != 1) {
    fprintf(control_fd, "501 Syntax error in parameters or arguments\n");
    fflush(control_fd);
    return false;
  }

  // Security check
  if (strstr(filename, "..") != NULL) {
    fprintf(control_fd, "553 Requested action not taken. File name not allowed\n");
    fflush(control_fd);
    return false;
  }

  // Accepts the connection for passive mode
  int data_conn = data_socket;
  if (is_passive) {
    struct sockaddr_in client_addr;
    socklen_t addr_len = sizeof(client_addr);
    data_conn = accept(data_socket, (struct sockaddr*)&client_addr, &addr_len);
    if (data_conn < 0) {
      fprintf(control_fd, "425 Can't open data connection\n");
      fflush(control_fd);
      return false;
    }
  }

  // Tries to create the file
  FILE* file = fopen(filename, "wb");
  if (!file) {
    if (is_passive) close(data_conn);
    fprintf(control_fd, "550 Requested action not taken. File unavailable\n");
    fflush(control_fd);
    return false;
  }

  // Sends preliminary response
  fprintf(control_fd, "150 File status okay; about to open data connection\n");
  fflush(control_fd);

  // Transfers file
  char buffer[MAX_BUFF];
  ssize_t bytes_received;
  size_t total_bytes = 0;

  while ((bytes_received = recv(data_conn, buffer, MAX_BUFF, 0)) > 0) {
    if (fwrite(buffer, 1, bytes_received, file) != (size_t)bytes_received) {
      fclose(file);
      if (is_passive) close(data_conn);
      fprintf(control_fd, "452 Storage error\n");
      fflush(control_fd);
      return false;
    }
    total_bytes += bytes_received;
    fflush(file);
  }

  // Cleanup
  fclose(file);
  if (is_passive) {
    close(data_conn);
  } else {
    close(data_socket);
    data_socket = -1;
  }

  if (bytes_received < 0) {
    fprintf(control_fd, "426 Connection closed; transfer aborted\n");
    fflush(control_fd);
    return false;
  }

  fprintf(control_fd, "226 Closing data connection. Requested file action successful\n");
  fflush(control_fd);
  return true;
}

// Command RETR
bool ClientConnection::CommandRETR() {
  // Checks for data connection
  if (data_socket == -1) {
    fprintf(control_fd, "425 Can't open data connection\n");
    fflush(control_fd);
    return false;
  }

  // Gets filename
  char filename[MAX_BUFF];
  if (fscanf(control_fd, "%s", filename) != 1) {
    fprintf(control_fd, "501 Syntax error in parameters or arguments\n");
    fflush(control_fd);
    return false;
  }

  // Security check
  if (strstr(filename, "..") != NULL) {
    fprintf(control_fd, "553 Requested action not taken. File name not allowed\n");
    fflush(control_fd);
    return false;
  }

  // Checks file exists and is readable
  FILE* file = fopen(filename, "rb");
  if (!file) {
    fprintf(control_fd, "550 File not found or permission denied\n");
    fflush(control_fd);
    return false;
  }

  // Establishes data connection
  int data_conn = data_socket;
  if (is_passive) {
    struct sockaddr_in client_addr;
    socklen_t addr_len = sizeof(client_addr);
    data_conn = accept(data_socket, (struct sockaddr*)&client_addr, &addr_len);
    if (data_conn < 0) {
      fclose(file);
      fprintf(control_fd, "425 Can't open data connection\n");
      fflush(control_fd);
      return false;
    }
  }

  // Sends preliminary response
  fprintf(control_fd, "150 File status okay; about to open data connection\n");
  fflush(control_fd);

  // Restores blocking mode if needed
  int flags = fcntl(data_conn, F_GETFL, 0);
  fcntl(data_conn, F_SETFL, flags & ~O_NONBLOCK);

  // Transfers file
  char buffer[MAX_BUFF];
  size_t bytes_read;
  size_t total_bytes = 0;

  while ((bytes_read = fread(buffer, 1, MAX_BUFF, file)) > 0) {
    if (send(data_conn, buffer, bytes_read, 0) != (ssize_t)bytes_read) {
      fclose(file);
      close(data_conn);
      fprintf(control_fd, "426 Connection closed; transfer aborted\r\n");
      fflush(control_fd);
      return false;
    }
    total_bytes += bytes_read;
    if (total_bytes % (MAX_BUFF * 8) == 0) {
      fflush(file);
      fsync(fileno(file));
    }
  }

  // Cleanup
  fclose(file);
  if (data_conn != -1) {
    if (data_conn != data_socket) {
      close(data_conn);
    }
    if (data_socket != -1) {
      close(data_socket);
      data_socket = -1;
    }
  }

  fprintf(control_fd, "226 Closing data connection. Requested file action successful\n");
  fflush(control_fd);
  return true;
}

// Command LIST
bool ClientConnection::CommandLIST() {
  // Checks for data connection
  if (data_socket == -1) {
    fprintf(control_fd, "425 Can't open data connection\n");
    fflush(control_fd);
    return false;
  }

  // Establishes data connection
  int data_conn = data_socket;
  if (is_passive) {  // PASV mode
    struct sockaddr_in client_addr;
    socklen_t addr_len = sizeof(client_addr);
    data_conn = accept(data_socket, (struct sockaddr*)&client_addr, &addr_len);
    if (data_conn < 0) {
      fprintf(control_fd, "425 Can't open data connection\n");
      fflush(control_fd);
      return false;
    }
  }

  // Sends preliminary response
  fprintf(control_fd, "150 File status okay; about to open data connection\n");
  fflush(control_fd);

  // Executes ls command and sends results
  FILE* ls_output = popen("ls", "r");
  if (!ls_output) {
    if (data_conn != data_socket) close(data_conn);
    fprintf(control_fd, "450 Requested file action not taken. File unavailable\n");
    fflush(control_fd);
    return false;
  }

  // Sends directory listing through data connection
  char buffer[MAX_BUFF];
  while (fgets(buffer, MAX_BUFF, ls_output) != NULL) {
    if (send(data_conn, buffer, strlen(buffer), 0) < 0) {
      pclose(ls_output);
      if (data_conn != data_socket) close(data_conn);
      fprintf(control_fd, "426 Connection closed; transfer aborted\n");
      fflush(control_fd);
      return false;
    }
  }

  // Cleanup
  pclose(ls_output);
  if (data_conn != -1) {
    if (data_conn != data_socket) {
      close(data_conn);
    }
    if (data_socket != -1) {
      close(data_socket);
      data_socket = -1;
    }
  }

  fprintf(control_fd, "226 Closing data connection. Requested file action successful\n");
  fflush(control_fd);
  return true;
}

// Command SYST
void ClientConnection::CommandSYST() {
  fprintf(control_fd, "215 UNIX Type: L8.\n");
  fflush(control_fd);
}

// Command TYPE
void ClientConnection::CommandTYPE() {
  fscanf(control_fd, "%s", arg);
  fprintf(control_fd, "200 OK\n");
  fflush(control_fd);
}

// Command QUIT
void ClientConnection::CommandQUIT() {
  fprintf(control_fd, "221 Service closing control connection. Logged out if appropriate.\n");
  fflush(control_fd);
  close(data_socket);
  stop_server = true;
}

// Handles unknown commands
void ClientConnection::UnknownCommand() {
  fprintf(control_fd, "502 Command not implemented.\n");
  fflush(control_fd);
  printf("Command : %s %s\n", command, arg);
  printf("Internal server error\n");
}

// Processes the requests
void ClientConnection::WaitForRequests() {
  if (!ok) return;
  fprintf(control_fd, "220 Service ready\n");
  fflush(control_fd);
  while (!stop_server) {
    fscanf(control_fd, "%s", command);
    if (COMMAND("USER")) {
      CommandUSER();
    } else if (COMMAND("PWD")) {
      CommandPWD();
    } else if (COMMAND("PASS")) {
      if (!CommandPASS()) break;
    } else if (COMMAND("PORT")) {
      if (!CommandPORT()) break;
    } else if (COMMAND("PASV")) {
      if (!CommandPASV()) break;
    } else if (COMMAND("STOR")) {
      if (!CommandSTOR()) break;
    } else if (COMMAND("RETR")) {
      if (!CommandRETR()) break;
    } else if (COMMAND("LIST")) {
      if (!CommandLIST()) break;
    } else if (COMMAND("SYST")) {
      CommandSYST();
    } else if (COMMAND("TYPE")) {
      CommandTYPE();
    } else if (COMMAND("QUIT")) {
      CommandQUIT(); break;
    } else UnknownCommand();
  }
  fclose(control_fd);
};
