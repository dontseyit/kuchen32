// Host test for ImuCal: pio test -e native
#include <math.h>
#include <unity.h>

#include "ImuCal.h"

static const float kAccBias[3] = {0.11f, 0.12f, -0.01f};  // the offsets measured on the first unit
static const float kGyrBias[3] = {1.5f, -0.7f, 0.2f};

void setUp() {}
void tearDown() {}

// Rests the simulated device for one window with `axis` vertical (sign +1 = up),
// leaning `tiltDeg` toward the next axis. `shake` adds an alternating error.
static bool rest(ImuCal& cal, int axis, float sign, float tiltDeg = 0, float shake = 0) {
  const float tilt = tiltDeg * (float)M_PI / 180;
  bool done = false;
  for (int i = 0; i < ImuCal::kWindow; ++i) {
    float acc[3] = {kAccBias[0], kAccBias[1], kAccBias[2]};
    acc[axis] += sign * cosf(tilt) + (i % 2 ? shake : -shake);
    acc[(axis + 1) % 3] += sinf(tilt);
    done = cal.feed(acc, kGyrBias) || done;
  }
  return done;
}

static void test_six_faces_recover_the_bias() {
  ImuCal cal;
  cal.start();
  for (int axis = 0; axis < 3; ++axis) {
    TEST_ASSERT_FALSE(rest(cal, axis, +1));
    TEST_ASSERT_EQUAL(axis == 2, rest(cal, axis, -1));  // finishes on the sixth face only
  }
  TEST_ASSERT_FALSE(cal.active);
  for (int k = 0; k < 3; ++k) {
    TEST_ASSERT_FLOAT_WITHIN(0.001f, kAccBias[k], cal.accOff[k]);
    TEST_ASSERT_FLOAT_WITHIN(0.001f, 1.0f, cal.accScale[k]);
    TEST_ASSERT_FLOAT_WITHIN(0.01f, kGyrBias[k], cal.gyrOff[k]);
  }
}

static void test_sloppy_poses_stay_within_tolerance() {
  ImuCal cal;
  cal.start();
  for (int axis = 0; axis < 3; ++axis) {
    rest(cal, axis, +1, 8);  // 8 degrees off on one side, straight on the other
    rest(cal, axis, -1, 0);
  }
  TEST_ASSERT_FALSE(cal.active);
  for (int k = 0; k < 3; ++k) TEST_ASSERT_FLOAT_WITHIN(0.01f, kAccBias[k], cal.accOff[k]);
}

static void test_motion_and_off_face_poses_are_ignored() {
  ImuCal cal;
  cal.start();
  rest(cal, 2, +1, 0, 0.05f);  // shaking
  rest(cal, 2, +1, 40);        // leaning 40 degrees
  TEST_ASSERT_EQUAL_UINT8(0, cal.faces);
  rest(cal, 2, +1);
  rest(cal, 2, +1);            // the same face twice counts once
  TEST_ASSERT_EQUAL_UINT8(1 << 4, cal.faces);
  TEST_ASSERT_TRUE(cal.active);
}

int main() {
  UNITY_BEGIN();
  RUN_TEST(test_six_faces_recover_the_bias);
  RUN_TEST(test_sloppy_poses_stay_within_tolerance);
  RUN_TEST(test_motion_and_off_face_poses_are_ignored);
  return UNITY_END();
}
