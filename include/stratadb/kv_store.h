#pragma once

#include <map>
#include <optional>
#include <string>

namespace stratadb {

class KVStore {
 public:
  // Overwrites the previous value if the key already exists.
  void put(const std::string& key, const std::string& value);

  // Returns a copy so the result stays valid after later writes.
  std::optional<std::string> get(const std::string& key) const;

  // Removing a missing key is not an error.
  void remove(const std::string& key);

 private:
  // Sorted order lets a flush write keys to disk sequentially.
  std::map<std::string, std::string> data_;
};

}  // namespace stratadb
