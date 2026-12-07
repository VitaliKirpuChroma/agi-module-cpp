// NoteStore: where notes are kept, oldest first. Tools only see the interface;
// FileNoteStore keeps one note per line in a text file, safe across threads.
#pragma once

#include <filesystem>
#include <mutex>
#include <string>
#include <vector>

namespace agimodule {

class NoteStore {
 public:
  virtual ~NoteStore() = default;
  virtual void append(const std::string& note) = 0;
  virtual std::vector<std::string> list() const = 0;
};

class FileNoteStore : public NoteStore {
 public:
  explicit FileNoteStore(std::filesystem::path file);
  void append(const std::string& note) override;
  std::vector<std::string> list() const override;

 private:
  std::filesystem::path file_;
  mutable std::mutex mu_;
};

}
