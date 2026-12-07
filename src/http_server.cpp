// GET /health needs no key, so the AGI can see the module is up; POST /mcp
// needs it. Every request is logged as one line. <httplib.h> comes first: on
// Windows it must come before <windows.h>.
#include <httplib.h>

#include "agimodule/http_server.hpp"

#include <cstdio>

namespace agimodule {

static void send(httplib::Response& res, int status, const json& body) {
  res.status = status;
  res.set_content(body.dump(-1, ' ', false, json::error_handler_t::replace), "application/json");
}

HttpServer::HttpServer(const McpHandler& mcp, const Authenticator& auth, std::string moduleId,
                       std::string version)
    : server_(std::make_unique<httplib::Server>()) {
  server_->Get("/health", [moduleId, version](const httplib::Request&, httplib::Response& res) {
    send(res, 200, {{"ok", true}, {"module", moduleId}, {"version", version}});
  });

  server_->Post("/mcp", [&mcp, &auth](const httplib::Request& req, httplib::Response& res) {
    if (!auth.allows(req.get_header_value("Authorization")))
      return send(res, 401, {{"error", "send the module's key: Authorization: Bearer <AGI_MODULE_KEY>"}});
    json msg = json::parse(req.body.empty() ? std::string("{}") : req.body, nullptr, false);
    if (msg.is_discarded()) return send(res, 400, rpcError(nullptr, -32700, "not JSON"));
    json answer = mcp.handle(msg);
    if (answer.is_null()) {
      res.status = 202;
      return;
    }
    send(res, 200, answer);
  });

  server_->set_error_handler([](const httplib::Request&, httplib::Response& res) {
    if (res.status == 404 && res.body.empty()) send(res, 404, {{"error", "not found"}});
  });

  server_->set_logger([](const httplib::Request& req, const httplib::Response& res) {
    std::printf("%s %s %d\n", req.method.c_str(), req.path.c_str(), res.status);
    std::fflush(stdout);
  });
}

HttpServer::~HttpServer() = default;

bool HttpServer::listen(const std::string& host, int port) { return server_->listen(host, port); }
int HttpServer::bindToAnyPort(const std::string& host) { return server_->bind_to_any_port(host); }
bool HttpServer::listenAfterBind() { return server_->listen_after_bind(); }
void HttpServer::waitUntilReady() const { server_->wait_until_ready(); }
void HttpServer::stop() { server_->stop(); }

}
