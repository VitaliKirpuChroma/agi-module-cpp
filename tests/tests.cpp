// Unit tests: plain C++, no framework, with fakes for the clock and the notes.
// Run with ctest, or run agimodule_tests directly. Each test is a function;
// add yours to main(). <httplib.h> comes first, before <windows.h>.
#include <httplib.h>

#include "agimodule/auth.hpp"
#include "agimodule/config.hpp"
#include "agimodule/http_server.hpp"
#include "agimodule/mcp_server.hpp"
#include "agimodule/note_store.hpp"
#include "agimodule/registry.hpp"
#include "agimodule/tools/get_time.hpp"
#include "agimodule/tools/list_notes.hpp"
#include "agimodule/tools/save_note.hpp"

#include <cstdio>
#include <filesystem>
#include <map>
#include <memory>
#include <random>
#include <string>
#include <thread>
#include <vector>

using namespace agimodule;

static int failures = 0;

#define CHECK(cond)                                                          \
  do {                                                                       \
    if (!(cond)) {                                                           \
      std::fprintf(stderr, "%s:%d: failed: %s\n", __FILE__, __LINE__, #cond); \
      ++failures;                                                            \
    }                                                                        \
  } while (0)

class FakeClock : public Clock {
 public:
  std::tm now() const override {
    std::tm t{};
    t.tm_year = 2026 - 1900;
    t.tm_mon = 11;
    t.tm_mday = 7;
    t.tm_wday = 1;
    t.tm_yday = 340;
    t.tm_hour = 14;
    t.tm_min = 5;
    t.tm_isdst = -1;
    return t;
  }
};

class FakeNotes : public NoteStore {
 public:
  void append(const std::string& note) override { notes.push_back(note); }
  std::vector<std::string> list() const override { return notes; }
  std::vector<std::string> notes;
};

struct Module {
  FakeClock clock;
  FakeNotes notes;
  ToolRegistry tools;
  McpServer mcp{tools, "test-module", "0.1.0"};
  Module() {
    tools.add(std::make_unique<GetTime>(clock));
    tools.add(std::make_unique<SaveNote>(notes, clock));
    tools.add(std::make_unique<ListNotes>(notes));
  }
  json call(const std::string& tool, const json& args = json::object()) {
    return mcp.handle({{"jsonrpc", "2.0"}, {"id", 1}, {"method", "tools/call"},
                       {"params", {{"name", tool}, {"arguments", args}}}});
  }
};

static std::string text(const json& answer) { return answer["result"]["content"][0]["text"]; }
static bool isError(const json& answer) { return answer["result"].value("isError", false); }

static void testGetTime() {
  FakeClock clock;
  std::string got = GetTime(clock).call(json::object());
  CHECK(got.rfind("Monday 07 December 2026, 14:05 (", 0) == 0);
  CHECK(GetTime(clock).readOnly());
}

static void testSaveNote() {
  FakeClock clock;
  FakeNotes notes;
  SaveNote save(notes, clock);
  CHECK(save.call({{"text", "  buy milk \n"}}) == "Saved.");
  CHECK(notes.notes.size() == 1 && notes.notes[0] == "2026-12-07 14:05 buy milk");
  bool threw = false;
  try { save.call({{"text", "   "}}); } catch (const std::exception&) { threw = true; }
  CHECK(threw);
  threw = false;
  try { save.call({{"text", 5}}); } catch (const std::exception&) { threw = true; }
  CHECK(threw);
  CHECK(notes.notes.size() == 1);
  CHECK(!save.readOnly());
}

static void testListNotes() {
  FakeNotes notes;
  ListNotes list(notes);
  CHECK(list.call(json::object()) == "No notes yet.");
  notes.notes = {"2026-12-07 14:05 a", "2026-12-07 14:06 b"};
  CHECK(list.call(json::object()) == "2026-12-07 14:05 a\n2026-12-07 14:06 b\n");
  CHECK(list.readOnly());
}

static void testFileNoteStore() {
  namespace fs = std::filesystem;
  fs::path dir = fs::temp_directory_path() / ("agimodule-test-" + std::to_string(std::random_device{}()));
  FileNoteStore store(dir / "notes.txt");
  CHECK(store.list().empty());
  store.append("one");
  store.append("two");
  CHECK((store.list() == std::vector<std::string>{"one", "two"}));
  fs::remove_all(dir);
}

static void testConfig() {
  std::map<std::string, std::string> env = {
      {"AGI_MODULE_ID", "weather"}, {"AGI_MODULE_PORT", "47450"},
      {"AGI_MODULE_KEY", "k"}, {"AGI_MODULE_DATA", "/tmp/w"}};
  Config c = fromEnvironment([&](const char* name) -> const char* {
    auto it = env.find(name);
    return it == env.end() ? nullptr : it->second.c_str();
  });
  CHECK(c.moduleId == "weather");
  CHECK(c.port == 47450);
  CHECK(c.key == "k");
  CHECK(c.dataDir == std::filesystem::path("/tmp/w"));

  Config empty = fromEnvironment([](const char*) -> const char* { return nullptr; });
  CHECK(empty.port == 47400);
  CHECK(empty.key.empty());
}

static void testKeyAuth() {
  KeyAuth auth("secret");
  CHECK(auth.allows("Bearer secret"));
  CHECK(!auth.allows("Bearer secreT"));
  CHECK(!auth.allows("Bearer secret2"));
  CHECK(!auth.allows("secret"));
  CHECK(!auth.allows(""));
  CHECK(!KeyAuth("").allows("Bearer "));
}

static void testInitialize() {
  Module m;
  json a = m.mcp.handle({{"jsonrpc", "2.0"}, {"id", 1}, {"method", "initialize"},
                         {"params", {{"protocolVersion", "2025-03-26"}}}});
  CHECK(a["id"] == 1);
  CHECK(a["result"]["protocolVersion"] == "2025-03-26");
  CHECK(a["result"]["serverInfo"]["name"] == "test-module");
  CHECK(a["result"]["capabilities"].contains("tools"));
  json ping = m.mcp.handle({{"jsonrpc", "2.0"}, {"id", "p"}, {"method", "ping"}});
  CHECK(ping["result"] == json::object());
}

static void testToolsList() {
  Module m;
  json a = m.mcp.handle({{"jsonrpc", "2.0"}, {"id", 2}, {"method", "tools/list"}});
  const json& tools = a["result"]["tools"];
  CHECK(tools.size() == 3);
  CHECK(tools[0]["name"] == "get_time");
  CHECK(tools[1]["name"] == "save_note");
  CHECK(tools[2]["name"] == "list_notes");
  for (const auto& t : tools) {
    CHECK(t["inputSchema"]["type"] == "object");
    CHECK(t["annotations"]["readOnlyHint"].is_boolean());
  }
  CHECK(tools[1]["annotations"]["readOnlyHint"] == false);
}

static void testToolsCall() {
  Module m;
  json a = m.call("save_note", {{"text", "hello"}});
  CHECK(text(a) == "Saved.");
  CHECK(!isError(a));
  CHECK(text(m.call("list_notes")) == "2026-12-07 14:05 hello\n");
  json failed = m.call("save_note", {{"text", ""}});
  CHECK(isError(failed));
  CHECK(text(failed) == "text is empty");
}

static void testUnknownToolAndMethod() {
  Module m;
  CHECK(m.call("nope")["error"]["code"] == -32602);
  json a = m.mcp.handle({{"jsonrpc", "2.0"}, {"id", 3}, {"method", "nope/nope"}});
  CHECK(a["error"]["code"] == -32601);
  CHECK(a["id"] == 3);
}

static void testNotificationAndBatch() {
  Module m;
  CHECK(m.mcp.handle({{"jsonrpc", "2.0"}, {"method", "notifications/initialized"}}).is_null());
  json batch = json::array({
      {{"jsonrpc", "2.0"}, {"method", "notifications/initialized"}},
      {{"jsonrpc", "2.0"}, {"id", 1}, {"method", "ping"}},
      {{"jsonrpc", "2.0"}, {"id", 2}, {"method", "tools/list"}},
  });
  json a = m.mcp.handle(batch);
  CHECK(a.is_array() && a.size() == 2);
  CHECK(a[0]["id"] == 1 && a[1]["id"] == 2);
  CHECK(m.mcp.handle(json::array({{{"jsonrpc", "2.0"}, {"method", "notifications/x"}}})).is_null());
}

static void testHttp() {
  Module m;
  KeyAuth auth("k");
  HttpServer http(m.mcp, auth, "test-module", "0.1.0");
  int port = http.bindToAnyPort("127.0.0.1");
  CHECK(port > 0);
  std::thread serving([&] { http.listenAfterBind(); });
  http.waitUntilReady();

  httplib::Client cli("127.0.0.1", port);
  auto health = cli.Get("/health");
  CHECK(health && health->status == 200);
  if (health) {
    json h = json::parse(health->body);
    CHECK(h["ok"] == true && h["module"] == "test-module" && h["version"] == "0.1.0");
  }

  const std::string ping = R"({"jsonrpc":"2.0","id":1,"method":"ping"})";
  auto noKey = cli.Post("/mcp", ping, "application/json");
  CHECK(noKey && noKey->status == 401);
  auto wrongKey = cli.Post("/mcp", {{"Authorization", "Bearer x"}}, ping, "application/json");
  CHECK(wrongKey && wrongKey->status == 401);

  httplib::Headers key = {{"Authorization", "Bearer k"}};
  auto ok = cli.Post("/mcp", key, ping, "application/json");
  CHECK(ok && ok->status == 200);
  if (ok) CHECK(json::parse(ok->body)["id"] == 1);

  auto note = cli.Post("/mcp", key, R"({"jsonrpc":"2.0","method":"notifications/initialized"})",
                       "application/json");
  CHECK(note && note->status == 202 && note->body.empty());
  auto bad = cli.Post("/mcp", key, "{not json", "application/json");
  CHECK(bad && bad->status == 400);
  if (bad) CHECK(json::parse(bad->body)["error"]["code"] == -32700);

  http.stop();
  serving.join();
}

int main() {
  struct Test { const char* name; void (*run)(); };
  const Test tests[] = {
      {"get_time", testGetTime},
      {"save_note", testSaveNote},
      {"list_notes", testListNotes},
      {"file note store", testFileNoteStore},
      {"config", testConfig},
      {"key auth", testKeyAuth},
      {"initialize and ping", testInitialize},
      {"tools/list", testToolsList},
      {"tools/call", testToolsCall},
      {"unknown tool and method", testUnknownToolAndMethod},
      {"notification and batch", testNotificationAndBatch},
      {"http", testHttp},
  };
  for (const auto& t : tests) {
    int before = failures;
    t.run();
    std::printf("%s %s\n", failures == before ? "ok  " : "FAIL", t.name);
  }
  std::printf("%d failure(s)\n", failures);
  return failures == 0 ? 0 : 1;
}
