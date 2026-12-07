// HTTP server: GET /health and POST /mcp, on top of cpp-httplib.
// It checks the key with an Authenticator and hands messages to an
// McpHandler; it knows nothing of tools.
#pragma once

#include "agimodule/auth.hpp"
#include "agimodule/mcp_server.hpp"

#include <memory>
#include <string>

namespace httplib {
class Server;
}

namespace agimodule {

class HttpServer {
 public:
  HttpServer(const McpHandler& mcp, const Authenticator& auth, std::string moduleId,
             std::string version);
  ~HttpServer();

  bool listen(const std::string& host, int port);

  int bindToAnyPort(const std::string& host);
  bool listenAfterBind();
  void waitUntilReady() const;
  void stop();

 private:
  std::unique_ptr<httplib::Server> server_;
};

}
