// Auth: who may call /mcp. KeyAuth lets in only "Bearer <key>", the key the
// AGI gave the module, and with no key at all it lets nobody in.
#pragma once

#include <string>

namespace agimodule {

class Authenticator {
 public:
  virtual ~Authenticator() = default;
  virtual bool allows(const std::string& authorizationHeader) const = 0;
};

class KeyAuth : public Authenticator {
 public:
  explicit KeyAuth(std::string key);
  bool allows(const std::string& authorizationHeader) const override;

 private:
  std::string key_;
};

}
