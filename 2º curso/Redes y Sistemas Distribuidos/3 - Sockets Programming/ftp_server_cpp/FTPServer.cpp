//****************************************************************************//
//                                                                            //
//                        REDES Y SISTEMAS DISTRIBUIDOS                       //
//                                                                            //
//                   2º de grado de Ingeniería Informática                    //
//                                                                            //
//                        Main class of the FTP server.                       //
//                                                                            //
//****************************************************************************//

#include <list>
#include <cerrno>
#include <cstring>
#include <iostream>
#include <unistd.h>
#include <pthread.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

#include "common.h"
#include "FTPServer.h"
#include "ClientConnection.h"

// Defines a TCP socket
int define_socket_TCP(int port) {
  // Creates socket
  int s = socket(AF_INET,SOCK_STREAM, 0);
  if (s < 0) errexit("Cannot create socket: %s\n", strerror(errno));

  // Allows quick port reuse
  int optval = 1;
  if (setsockopt(s, SOL_SOCKET, SO_REUSEADDR, &optval, sizeof(optval)) < 0)
    errexit("Cannot set SO_REUSEADDR: %s\n", strerror(errno));

  #ifdef SO_REUSEPORT
  if (setsockopt(s, SOL_SOCKET, SO_REUSEPORT, &optval, sizeof(optval)) < 0)
    errexit("Cannot set SO_REUSEPORT: %s\n", strerror(errno));
  #endif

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
  sin.sin_addr.s_addr = INADDR_ANY;
  sin.sin_port = htons(port);

  // Binds socket
  if(bind(s, (struct sockaddr*)& sin, sizeof(sin)) < 0)
    errexit("Cannot bind to port %i: %s\n", port, strerror(errno));

  // Starts listening
  if (listen(s, 5) < 0) errexit("Error in listen: %s\n", strerror(errno));

  return s;  // Returns socket handler
}

// Constructor
FTPServer::FTPServer(int port) {
  this->port = port;
}

// This function is executed when the thread is executed.
void* run_client_connection(void* c) {
  ClientConnection* connection = (ClientConnection*) c;
  connection->WaitForRequests();
  delete connection;
  pthread_exit(nullptr);
}

// Stops the server
void FTPServer::stop() {
  for (auto* connection : connection_list) {
    connection->stop();
    delete connection;
  }
  connection_list.clear();

  if (msock != -1) {
    shutdown(msock, SHUT_RDWR);
    close(msock);
    msock = -1;
  }
}

// Starts the server
void FTPServer::run() {
  struct sockaddr_in fsin;
  int ssock;
  socklen_t alen = sizeof(fsin);
  msock = define_socket_TCP(port);

  // Gets the port number
  struct sockaddr_in sin;
  socklen_t len = sizeof(sin);
  getsockname(msock, (struct sockaddr *)&sin, &len);
  port = ntohs(sin.sin_port);
  std::cout << "Listening on port " << port << std::endl;

  while (true) {
    pthread_t thread;
    ssock = accept(msock, (struct sockaddr*) &fsin, &alen);
    if (ssock < 0) {
      if (errno == EINTR) break;  // Interrupted by signal
      errexit("Error in accept: %s\n", strerror(errno));
    }

    auto* connection = new ClientConnection(ssock);
    connection_list.push_back(connection);

    pthread_attr_t attr;
    pthread_attr_init(&attr);
    pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_DETACHED);
    pthread_create(&thread, &attr, run_client_connection, (void*) connection);
    pthread_attr_destroy(&attr);
  }
}
