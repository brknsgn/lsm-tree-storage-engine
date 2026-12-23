#include "stratadb/kv_store.h"

namespace stratadb {

void KVStore::put(const std::string& key, const std::string& value) {
  data_[key] = value;
    
}

std::optional<std::string> KVStore::get(const std::string& key) const {
  auto it = data_.find(key);
  if (it == data_.end()) {
    return std::nullopt;
  }
    return it->second;
}

void KVStore::remove(const std::string& key) {
  data_.erase(key);
}


}  // namespace stratadb
