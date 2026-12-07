// list_notes: the notes kept so far.
#pragma once

#include "agimodule/note_store.hpp"
#include "agimodule/tool.hpp"

namespace agimodule {

class ListNotes : public Tool {
 public:
  explicit ListNotes(const NoteStore& notes) : notes_(notes) {}

  std::string name() const override { return "list_notes"; }
  std::string description() const override { return "The notes kept so far, newest last."; }
  json inputSchema() const override { return noArguments(); }
  bool readOnly() const override { return true; }

  std::string call(const json&) const override {
    std::string out;
    for (const auto& note : notes_.list()) out += note + "\n";
    return out.empty() ? "No notes yet." : out;
  }

 private:
  const NoteStore& notes_;
};

}
