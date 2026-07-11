//
// The MIT License (MIT)
//
// Copyright (c) 2022 Livox. All rights reserved.
//
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:
//
// The above copyright notice and this permission notice shall be included in
// all copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
// SOFTWARE.
//

#ifndef LIVOX_DRIVER_FRAME_PUBLISH_POLICY_H_
#define LIVOX_DRIVER_FRAME_PUBLISH_POLICY_H_

#include <stdint.h>

namespace livox_ros {

inline bool ShouldPublishSyncedFrame(uint64_t base_time,
                                     uint64_t recent_time,
                                     uint64_t min_frame_duration) {
  if (base_time == 0 || recent_time == 0 || min_frame_duration == 0) {
    return false;
  }
  if (recent_time <= base_time) {
    return false;
  }
  return recent_time - base_time >= min_frame_duration;
}

}  // namespace livox_ros

#endif  // LIVOX_DRIVER_FRAME_PUBLISH_POLICY_H_
