#include <gtest/gtest.h>
#include <string.h>
#include <string>
#include <helpers/TxLedCommand.h>

class FakeStore : public KeyValueStore {
public:
  std::string key, value;
  bool fail = false;
  bool setByKey(const char* k, const char* v) override {
    if (fail) return false;
    key = k; value = v;
    return true;
  }
};

TEST(TxLedCommand, SetsGetsAndSaves) {
  FakeStore store;
  bool enabled = true;
  char reply[64] = "";
  EXPECT_TRUE(handleTxLedCommand("set leds off", reply, &store, enabled));
  EXPECT_FALSE(enabled);
  EXPECT_EQ(store.key, "leds");
  EXPECT_EQ(store.value, "0");
  EXPECT_STREQ(reply, "OK - leds off");
  EXPECT_TRUE(handleTxLedCommand("get leds", reply, &store, enabled));
  EXPECT_STREQ(reply, "> off");
  EXPECT_TRUE(handleTxLedCommand("set leds on", reply, &store, enabled));
  EXPECT_TRUE(enabled);
  EXPECT_EQ(store.value, "1");
}

TEST(TxLedCommand, RejectsBadInput) {
  FakeStore store;
  bool enabled = true;
  char reply[64] = "";
  EXPECT_TRUE(handleTxLedCommand("set leds maybe", reply, &store, enabled));
  EXPECT_STREQ(reply, "Error: state must be on or off");
  EXPECT_TRUE(enabled);

  store.fail = true;
  EXPECT_TRUE(handleTxLedCommand("set leds off", reply, &store, enabled));
  EXPECT_STREQ(reply, "Error: failed to save leds setting");
  EXPECT_TRUE(enabled);

  EXPECT_FALSE(handleTxLedCommand("set ledsoff", reply, &store, enabled));
}

int main(int argc, char** argv) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
