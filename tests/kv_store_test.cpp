#include "lsm/kv_store.h"

#include <gtest/gtest.h>

#include <filesystem>
#include <fstream>
#include <string>
#include <vector>

namespace lsm {
namespace {

class KVStoreTest : public ::testing::Test {
 protected:
  void SetUp() override {
    const auto* info = ::testing::UnitTest::GetInstance()->current_test_info();
    dir_ = std::filesystem::path(::testing::TempDir()) /
           (std::string("lsm_") + info->name());
    std::filesystem::remove_all(dir_);
    std::filesystem::create_directories(dir_);
    wal_path_ = (dir_ / "wal.log").string();
  }

  void TearDown() override { std::filesystem::remove_all(dir_); }

  std::vector<std::string> WalLines() const {
    std::ifstream in(wal_path_);
    std::vector<std::string> lines;
    std::string line;
    while (std::getline(in, line)) {
      lines.push_back(line);
    }
    return lines;
  }

  std::filesystem::path dir_;
  std::string wal_path_;
};

TEST_F(KVStoreTest, ReturnsStoredValue) {
  KVStore store(wal_path_);
  store.put("ali", "100");
  EXPECT_EQ(store.get("ali"), "100");
}

TEST_F(KVStoreTest, MissingKeyReturnsNullopt) {
  KVStore store(wal_path_);
  EXPECT_EQ(store.get("ali"), std::nullopt);
}

TEST_F(KVStoreTest, PutOverwritesExistingValue) {
  KVStore store(wal_path_);
  store.put("ali", "100");
  store.put("ali", "200");
  EXPECT_EQ(store.get("ali"), "200");
}

TEST_F(KVStoreTest, EmptyValueIsNotMissing) {
  KVStore store(wal_path_);
  store.put("ali", "");
  EXPECT_EQ(store.get("ali"), "");
}

TEST_F(KVStoreTest, RemovedKeyIsMissing) {
  KVStore store(wal_path_);
  store.put("ali", "100");
  store.remove("ali");
  EXPECT_EQ(store.get("ali"), std::nullopt);
}

TEST_F(KVStoreTest, RemovingMissingKeyIsHarmless) {
  KVStore store(wal_path_);
  store.put("ali", "100");
  store.remove("can");
  EXPECT_EQ(store.get("ali"), "100");
}

TEST_F(KVStoreTest, PutAppendsToWal) {
  KVStore store(wal_path_);
  store.put("ali", "100");
  EXPECT_EQ(WalLines(), std::vector<std::string>{"PUT ali 100"});
}

TEST_F(KVStoreTest, RemoveAppendsToWal) {
  KVStore store(wal_path_);
  store.put("ali", "100");
  store.remove("ali");
  EXPECT_EQ(WalLines(), (std::vector<std::string>{"PUT ali 100", "DEL ali"}));
}

TEST_F(KVStoreTest, ReopeningKeepsEarlierWalLines) {
  {
    KVStore store(wal_path_);
    store.put("ali", "100");
  }
  KVStore store(wal_path_);
  store.put("can", "50");
  EXPECT_EQ(WalLines(),
            (std::vector<std::string>{"PUT ali 100", "PUT can 50"}));
}

}  // namespace
}  // namespace lsm
