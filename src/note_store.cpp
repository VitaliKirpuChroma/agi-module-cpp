#include "agimodule/note_store.hpp"

#include <fstream>
#include <stdexcept>
#include <utility>

namespace agimodule {

namespace fs = std::filesystem;

FileNoteStore::FileNoteStore(fs::path file) : file_(std::move(file)) {}

void FileNoteStore::append(const std::string& note) {
  std::lock_guard<std::mutex> lock(mu_);
  if (file_.has_parent_path()) fs::create_directories(file_.parent_path());
  std::ofstream f(file_, std::ios::app | std::ios::binary);
  if (!f) throw std::runtime_error("cannot open " + file_.filename().string());
  f << note << '\n';
}

std::vector<std::string> FileNoteStore::list() const {
  std::lock_guard<std::mutex> lock(mu_);
  std::vector<std::string> notes;
  std::ifstream f(file_, std::ios::binary);
  for (std::string line; std::getline(f, line);) notes.push_back(line);
  return notes;
}

}
