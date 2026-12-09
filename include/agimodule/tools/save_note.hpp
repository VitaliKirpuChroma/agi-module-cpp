// save_note: keeps a note, stamped with the time. It changes something, so
// it is not read-only.
#pragma once

#include "agimodule/clock.hpp"
#include "agimodule/note_store.hpp"
#include "agimodule/tool.hpp"

#include <stdexcept>

namespace agimodule {

class SaveNote : public Tool {
 public:
  SaveNote(NoteStore& notes, const Clock& clock) : notes_(notes), clock_(clock) {}

  std::string name() const override { return "save_note"; }
  std::string description() const override { return "Keep a short note in this module's notes."; }
  json inputSchema() const override {
    return {{"type", "object"},
            {"properties", {{"text", {{"type", "string"}, {"description", "the note, one or two sentences"}}}}},
            {"required", json::array({"text"})}};
  }
  bool readOnly() const override { return false; }

  std::string call(const json& args) const override {
    std::string text = args.contains("text") && args["text"].is_string()
                           ? args["text"].get<std::string>() : "";
    const char* space = " \t\r\n";
    auto first = text.find_first_not_of(space);
    if (first == std::string::npos) throw std::runtime_error("text is empty");
    text = text.substr(first, text.find_last_not_of(space) - first + 1);
    notes_.append(formatTime(clock_.now(), "%Y-%m-%d %H:%M") + " " + text);
    return "Saved.";
  }

 private:
  NoteStore& notes_;
  const Clock& clock_;
};

}
