// MCP server: answers JSON-RPC 2.0 messages (initialize, ping, tools/list,
// tools/call), one at a time or in a batch; null means nothing to answer
// (notifications only). It knows nothing of HTTP.
#pragma once

#include "agimodule/registry.hpp"

#include <nlohmann/json.hpp>

#include <string>

namespace agimodule {

using json = nlohmann::json;

class McpHandler {
 public:
  virtual ~McpHandler() = default;
  virtual json handle(const json& message) const = 0;
};

class McpServer : public McpHandler {
 public:
  McpServer(const ToolCatalog& tools, std::string name, std::string version);
  json handle(const json& message) const override;

 private:
  json handleOne(const json& message) const;
  json listTools() const;
  json callTool(const json& id, const json& params) const;

  const ToolCatalog& tools_;
  std::string name_, version_;
};

json rpcError(const json& id, int code, const std::string& message);

}
