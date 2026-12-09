<p align="center">
  <a href="https://www.sinnon.net"><img src=".github/logo.svg" width="84" height="84" alt="SINNON.NET AGI"></a>
</p>

<h1 align="center">My module</h1>

<p align="center"><b>Give your AGI new abilities in C++17: fast, native, built with CMake. Write a tool, and the agent can use it.</b></p>

<p align="center">
  <a href="../../actions/workflows/ci.yml"><img src="../../actions/workflows/ci.yml/badge.svg" alt="Tests"></a>
  <img src="https://img.shields.io/badge/C%2B%2B-17-00599C?logo=cplusplus&logoColor=white" alt="C++">
  <a href="LICENSE"><img src="https://img.shields.io/badge/license-MIT-blue" alt="MIT license"></a>
  <a href="https://www.sinnon.net"><img src="https://img.shields.io/badge/for-SINNON.NET%20AGI-1f5fbf?logo=data:image/svg%2bxml;base64,PHN2ZyB4bWxucz0iaHR0cDovL3d3dy53My5vcmcvMjAwMC9zdmciIHZpZXdCb3g9IjAgMCAyNiAyNiI+PGRlZnM+PHJhZGlhbEdyYWRpZW50IGlkPSJjb3JlIiBjeD0iNTAlIiBjeT0iNTAlIiByPSI1MCUiPjxzdG9wIG9mZnNldD0iMCIgc3RvcC1jb2xvcj0iI2ZmZmZmZiIvPjxzdG9wIG9mZnNldD0iLjM1IiBzdG9wLWNvbG9yPSIjOWZkMGZmIi8+PHN0b3Agb2Zmc2V0PSIxIiBzdG9wLWNvbG9yPSIjNGQ5ZmZmIiBzdG9wLW9wYWNpdHk9IjAiLz48L3JhZGlhbEdyYWRpZW50PjwvZGVmcz48cGF0aCBmaWxsPSIjZTlmMWZmIiBzdHJva2U9IiMwMDAwMDAzZCIgc3Ryb2tlLXdpZHRoPSIuMzUiIHN0cm9rZS1saW5lam9pbj0icm91bmQiIGQ9Ik0xMyAuMyAyNCA2LjY1IDEzIDEzIDIgNi42NVoiLz48cGF0aCBmaWxsPSIjMGExNDI2IiBkPSJNMiAxOS4zNSAxMyAyNS43IDEzIDEzIDIgNi42NVoiLz48cGF0aCBmaWxsPSIjMWY1ZmJmIiBkPSJNMjQgMTkuMzUgMTMgMjUuNyAxMyAxMyAyNCA2LjY1WiIvPjxwYXRoIGZpbGw9Im5vbmUiIHN0cm9rZT0iIzRkOWZmZiIgc3Ryb2tlLXdpZHRoPSIuNyIgZD0iTTQuMiA5LjZ2Ni44TTYuNiAxMXY2LjhNOC45IDEyLjR2Ni44TTE3LjEgMTIuNHY2LjhNMTkuNCAxMXY2LjhNMjEuOCA5LjZ2Ni44IiBvcGFjaXR5PSIuNTUiLz48Y2lyY2xlIGN4PSIxMyIgY3k9IjEzIiByPSI1IiBmaWxsPSJ1cmwoI2NvcmUpIi8+PGNpcmNsZSBjeD0iMTMiIGN5PSIxMyIgcj0iMS42IiBmaWxsPSIjZmZmIi8+PC9zdmc+Cg==" alt="For SINNON.NET AGI"></a>
</p>

<p align="center">
  <a href="https://www.sinnon.net"><b>sinnon.net</b></a> ·
  <a href="https://www.sinnon.net/support">Request a module or a feature</a> ·
  <a href="https://www.sinnon.net/support">Something does not work</a>
</p>

A custom module for SINNON.NET AGI in C++17, with
[cpp-httplib](https://github.com/yhirose/cpp-httplib) and
[nlohmann/json](https://github.com/nlohmann/json), which CMake downloads
the first time it builds. It gives the agent three tools: `get_time`,
`save_note` and `list_notes`. Change them into your own.

The code is a small teaching template: each part has one job, and adding a
tool means adding one file and one line.

**Needs CMake (3.14 or newer) and a C++17 compiler** on `PATH`: Visual
Studio's "Desktop development with C++" (run from its developer prompt, or
have CMake find it), or MinGW-w64, or `g++`/`clang++` on Linux and macOS.
The AGI does not check for these, so install them first. The first build
needs the internet. Whatever the generator, the program lands at
`bin/agimodule` (`bin\agimodule.exe` on Windows), which is what
`module.json` runs.

## Quick start

In the AGI: **Modules → + → Make a new module…**, pick C++. The AGI makes
your module from this template, ready to change.

Or on GitHub: **Use this template** to make your own repository, clone it,
then in the AGI **Modules → + → Get a module… → A folder on this PC**,
choose the folder and tick **I am making it**, so the AGI runs it from
there while you edit it. **Add and approve** builds and starts it.

After a change to the code, press **Rebuild** on its page. A change to
`module.json` waits for your approval again.

## Layout

```
module.json                              what the AGI reads: id, name, setup, run
CMakeLists.txt                           builds the library, the program and the tests
src/main.cpp                             composition root: makes the parts and connects them
include/agimodule/config.hpp             the environment (AGI_MODULE_*) -> a Config value
include/agimodule/auth.hpp               checks the key: Authorization: Bearer <key>
include/agimodule/mcp_server.hpp         MCP / JSON-RPC: initialize, ping, tools/list, tools/call, batches
include/agimodule/http_server.hpp        HTTP: GET /health, POST /mcp (key check, status codes)
include/agimodule/tool.hpp               the Tool interface every tool implements
include/agimodule/registry.hpp           the list of tools, found by name
include/agimodule/tools/get_time.hpp     tool: the date and time
include/agimodule/tools/save_note.hpp    tool: keep a note
include/agimodule/tools/list_notes.hpp   tool: the notes so far
include/agimodule/note_store.hpp         the NoteStore interface, and a file that keeps notes
include/agimodule/clock.hpp              the Clock interface, and the PC's clock
src/*.cpp                                the code behind each header
tests/tests.cpp                          unit tests, run by ctest
.github/workflows/ci.yml                 CI: builds and runs the tests on Linux and Windows
```

Each part only knows the small interfaces it needs (`Tool`, `NoteStore`,
`Clock`, `ToolCatalog`, `McpHandler`, `Authenticator`). Only `main.cpp`
picks the real ones, so tests can give fakes.

## Add a tool

1. Write a new header in `include/agimodule/tools/`, say `weather.hpp`,
   with a class that implements `Tool`:

   ```cpp
   #pragma once
   #include "agimodule/tool.hpp"

   namespace agimodule {

   class Weather : public Tool {
    public:
     std::string name() const override { return "weather"; }
     std::string description() const override { return "The weather in a city today."; }
     json inputSchema() const override {
       return {{"type", "object"},
               {"properties", {{"city", {{"type", "string"}, {"description", "the city, like Helsinki"}}}}},
               {"required", json::array({"city"})}};
     }
     bool readOnly() const override { return true; }

     std::string call(const json& args) const override {
       return "Sunny in " + args.value("city", std::string()) + ".";
     }
   };

   }  // namespace agimodule
   ```

2. Register it in `src/main.cpp`, next to the others (with its `#include`):

   ```cpp
   tools.add(std::make_unique<Weather>());
   ```

Nothing else changes, not even `CMakeLists.txt`. If your tool needs
something (the note store, the clock, a setting), take it in its
constructor and pass it in `main.cpp`.

`name()` reaches the agent as `<id>__<name>`; `description()` is what the
agent reads to choose it; `inputSchema()` is the JSON Schema of its
arguments (`noArguments()` when it takes none).

A setting in `module.json`, say `city`, arrives as `AGI_SETTING_CITY`: add
a field to `Config` (`config.hpp`) and read it in `fromEnvironment`
(`src/config.cpp`).

Mark it honestly: `readOnly()` true when it only looks (the agent uses it
freely), false when it changes something (it follows the person's autonomy
setting). Override `destructive()` to return true as well when what it
changes cannot be undone (deletes, sends, pays). Throw a
`std::runtime_error` to report a failure, with a sentence the agent can act
on. Keep files in `AGI_MODULE_DATA` (`config.dataDir`), not next to the
code.

## Test it

```
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
agi module check -setup .
```

`ctest` runs the unit tests (`tests/tests.cpp`, plain C++ with no test
framework; each test is a function, add yours to the list in `main()`). `agi module check` (the AGI's own program) builds the module,
starts it as the AGI does and tries everything; it exits 1 when something
fails, so you can put it in CI. The AGI's own build (`setup` in
`module.json`) leaves the tests out, to be quicker.

To run it by hand:

```
set AGI_MODULE_PORT=47450
set AGI_MODULE_KEY=test
bin\agimodule
curl http://127.0.0.1:47450/health
```

## The contract in brief

- The AGI starts it with `AGI_MODULE_ID`, `AGI_MODULE_PORT` (listen on
  127.0.0.1), `AGI_MODULE_KEY`, `AGI_MODULE_DATA` (its data folder),
  `AGI_MODULE_DIR`, `AGI_URL` and `AGI_SETTING_<KEY>` for each setting.
- `GET /health` (no key) answers
  `{"ok": true, "module": "<AGI_MODULE_ID>", "version": "..."}`.
- `POST /mcp` with `Authorization: Bearer <key>` (anything else: 401) is
  MCP over HTTP, JSON-RPC 2.0: `initialize`, `notifications/*` (202, no
  body), `ping`, `tools/list`, `tools/call`, and batches.
- A tool failure is a result with `"isError": true`; an unknown method is
  error -32601, an unknown tool -32602, bad JSON -32700 with HTTP 400.
- Its tools reach the agent as `my-module__<tool>`.

The whole contract: [SINNON.NET AGI module docs](https://github.com/VitaliKirpuChroma).

## License

MIT, see [LICENSE](LICENSE).

## Requests and help

- A module you wish your AGI had, or something this one should do:
  [request it](https://www.sinnon.net/support).
- Something does not work: [tell us](https://www.sinnon.net/support),
  with what `agi module check` says.
- SINNON.NET AGI itself: [sinnon.net](https://www.sinnon.net).
