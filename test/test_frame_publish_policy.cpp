#include <cstdint>
#include <iostream>

#include "comm/frame_publish_policy.h"

namespace {

bool ExpectTrue(const bool value, const char *message) {
  if (value) {
    return true;
  }
  std::cerr << "expected true: " << message << std::endl;
  return false;
}

bool ExpectFalse(const bool value, const char *message) {
  if (!value) {
    return true;
  }
  std::cerr << "expected false: " << message << std::endl;
  return false;
}

}  // namespace

int main() {
  constexpr uint64_t kOneSecondNs = 1000000000ULL;
  constexpr uint64_t kMinFrameDurationNs = 99000000ULL;

  bool ok = true;
  ok &= ExpectTrue(
      livox_ros::ShouldPublishSyncedFrame(kOneSecondNs,
                                          kOneSecondNs + 199000000ULL,
                                          kMinFrameDurationNs),
      "a synchronized frame should publish after a missed exact 100 ms boundary");
  ok &= ExpectTrue(
      livox_ros::ShouldPublishSyncedFrame(kOneSecondNs,
                                          kOneSecondNs + 100000000ULL,
                                          kMinFrameDurationNs),
      "a synchronized frame should publish at the nominal 100 ms boundary");
  ok &= ExpectFalse(
      livox_ros::ShouldPublishSyncedFrame(kOneSecondNs,
                                          kOneSecondNs + 98000000ULL,
                                          kMinFrameDurationNs),
      "a synchronized frame should wait before the minimum frame duration");
  ok &= ExpectFalse(
      livox_ros::ShouldPublishSyncedFrame(0, kOneSecondNs, kMinFrameDurationNs),
      "a zero base timestamp should not publish");
  ok &= ExpectFalse(
      livox_ros::ShouldPublishSyncedFrame(kOneSecondNs, kOneSecondNs - 1,
                                          kMinFrameDurationNs),
      "non-monotonic timestamps should not publish");

  return ok ? 0 : 1;
}
