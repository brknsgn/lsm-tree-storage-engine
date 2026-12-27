#include "lsm/kv_store.h"

namespace lsm {

KVStore::KVStore(const std::string& wal_path) : wal_(wal_path, std::ios::app) {}

void KVStore::put(const std::string& key, const std::string& value) {
  wal_ << "PUT " << key << " " << value << "\n";
  wal_.flush();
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
  wal_ << "DEL " << key << "\n";
  wal_.flush();
  data_.erase(key);
}


}  // namespace lsm
