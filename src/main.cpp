// A custom module for SINNON.NET AGI, in C++17. This is the composition root:
// the only place that makes concrete things and wires them together. Add your
// tool's #include and its tools.add(...) line here, next to the others.
#include "agimodule/auth.hpp"
#include "agimodule/clock.hpp"
#include "agimodule/config.hpp"
#include "agimodule/http_server.hpp"
#include "agimodule/mcp_server.hpp"
#include "agimodule/note_store.hpp"
#include "agimodule/registry.hpp"
#include "agimodule/tools/get_time.hpp"
#include "agimodule/tools/list_notes.hpp"
#include "agimodule/tools/save_note.hpp"

#include <cstdio>
#include <memory>

using namespace agimodule;

static const char* const kVersion = "0.1.0";

int main() {
  const Config config = fromEnvironment();

  SystemClock clock;
  FileNoteStore notes(config.dataDir / "notes.txt");

  ToolRegistry tools;
  tools.add(std::make_unique<GetTime>(clock));
  tools.add(std::make_unique<SaveNote>(notes, clock));
  tools.add(std::make_unique<ListNotes>(notes));

  McpServer mcp(tools, config.moduleId, kVersion);
  KeyAuth auth(config.key);
  HttpServer http(mcp, auth, config.moduleId, kVersion);

  std::printf("%s %s listening on 127.0.0.1:%d\n", config.moduleId.c_str(), kVersion, config.port);
  std::fflush(stdout);
  if (!http.listen("127.0.0.1", config.port)) {
    std::fprintf(stderr, "cannot listen on 127.0.0.1:%d\n", config.port);
    return 1;
  }
  return 0;
}
