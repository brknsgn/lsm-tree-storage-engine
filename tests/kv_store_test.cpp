#include "stratadb/kv_store.h"

#include <gtest/gtest.h>

namespace stratadb {
namespace {

TEST(KVStoreTest, ReturnsStoredValue) {
  KVStore store;
  store.put("ali", "100");
  EXPECT_EQ(store.get("ali"), "100");
}

TEST(KVStoreTest, MissingKeyReturnsNullopt) {
  KVStore store;
  EXPECT_EQ(store.get("ali"), std::nullopt);
}

TEST(KVStoreTest, PutOverwritesExistingValue) {
  KVStore store;
  store.put("ali", "100");
  store.put("ali", "200");
  EXPECT_EQ(store.get("ali"), "200");
}

TEST(KVStoreTest, EmptyValueIsNotMissing) {
  KVStore store;
  store.put("ali", "");
  EXPECT_EQ(store.get("ali"), "");
}

TEST(KVStoreTest, RemovedKeyIsMissing) {
  KVStore store;
  store.put("ali", "100");
  store.remove("ali");
  EXPECT_EQ(store.get("ali"), std::nullopt);
}

TEST(KVStoreTest, RemovingMissingKeyIsHarmless) {
  KVStore store;
  store.put("ali", "100");
  store.remove("can");
  EXPECT_EQ(store.get("ali"), "100");
}

}  // namespace
}  // namespace stratadb
