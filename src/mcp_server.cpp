#include "agimodule/mcp_server.hpp"

#include <exception>
#include <utility>

namespace agimodule {

json rpcError(const json& id, int code, const std::string& message) {
  return {{"jsonrpc", "2.0"}, {"id", id}, {"error", {{"code", code}, {"message", message}}}};
}

static std::string stringField(const json& obj, const char* name, const std::string& fallback) {
  return obj.contains(name) && obj[name].is_string() ? obj[name].get<std::string>() : fallback;
}

static json objectField(const json& obj, const char* name) {
  return obj.contains(name) && obj[name].is_object() ? obj[name] : json::object();
}

McpServer::McpServer(const ToolCatalog& tools, std::string name, std::string version)
    : tools_(tools), name_(std::move(name)), version_(std::move(version)) {}

json McpServer::handle(const json& message) const {
  if (!message.is_array()) return handleOne(message);
  json answers = json::array();
  for (const auto& m : message) {
    json a = handleOne(m);
    if (!a.is_null()) answers.push_back(a);
  }
  return answers.empty() ? json() : answers;
}

json McpServer::handleOne(const json& msg) const {
  if (!msg.is_object()) return rpcError(nullptr, -32600, "not a JSON-RPC request");
  if (!msg.contains("id") || msg["id"].is_null()) return nullptr;
  const json& id = msg["id"];
  const std::string method = stringField(msg, "method", "");
  const json params = objectField(msg, "params");

  json result;
  if (method == "initialize") {
    result = {{"protocolVersion", stringField(params, "protocolVersion", "2025-06-18")},
              {"capabilities", {{"tools", json::object()}}},
              {"serverInfo", {{"name", name_}, {"version", version_}}}};
  } else if (method == "ping") {
    result = json::object();
  } else if (method == "tools/list") {
    result = listTools();
  } else if (method == "tools/call") {
    return callTool(id, params);
  } else {
    return rpcError(id, -32601, "no method " + method);
  }
  return {{"jsonrpc", "2.0"}, {"id", id}, {"result", result}};
}

json McpServer::listTools() const {
  json list = json::array();
  for (const Tool* t : tools_.all()) {
    json annotations = {{"readOnlyHint", t->readOnly()}};
    if (t->destructive()) annotations["destructiveHint"] = true;
    list.push_back({{"name", t->name()},
                    {"description", t->description()},
                    {"inputSchema", t->inputSchema()},
                    {"annotations", annotations}});
  }
  return {{"tools", list}};
}

json McpServer::callTool(const json& id, const json& params) const {
  const std::string name = stringField(params, "name", "");
  const Tool* tool = tools_.find(name);
  if (!tool) return rpcError(id, -32602, "no tool " + name);

  json result;
  try {
    std::string text = tool->call(objectField(params, "arguments"));
    result = {{"content", json::array({{{"type", "text"}, {"text", text}}})}};
  } catch (const std::exception& e) {
    result = {{"content", json::array({{{"type", "text"}, {"text", e.what()}}})}, {"isError", true}};
  }
  return {{"jsonrpc", "2.0"}, {"id", id}, {"result", result}};
}

}
