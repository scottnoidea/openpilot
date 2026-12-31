"""AU Outback combines the Legacy camera path with the 2023 Outback angle command."""
import pytest

from opendbc.car.subaru.startup import prepare, selected
from opendbc.car.subaru.stock_aol import qualified
from opendbc.car.subaru.tests.test_ascent_angle import setup_controller, step
from opendbc.car.subaru.values import CAR
from opendbc.safety.tests.libsafety import libsafety_py


@pytest.mark.parametrize('speed', [2., 8., 25.])
@pytest.mark.parametrize('acc', [False, True])
def test_outback_angle_and_manual_veto(speed, acc):
  def drive(car):
    cp, controller, command, state = setup_controller(car)
    cp.alternativeExperience = 32
    assert qualified(cp) and not cp.openpilotLongitudinalControl and not cp.alphaLongitudinalAvailable
    assert controller.angle_filter is None
    command.enabled = state.out.cruiseState.enabled = acc
    state.out.vEgo = state.out.vEgoRaw = speed
    trace = []
    for target in [15.] * 20 + [-12.] * 40 + [0.] * 20:
      command.actuators.steeringAngleDeg = target
      frame, angle = step(controller, command, state)
      assert angle['LKAS_Request']
      state.out.steeringAngleDeg = angle['LKAS_Output']
      trace.append(frame)
    if car == CAR.SUBARU_OUTBACK_2022_AU:
      # A stale active command must not override the driver's camera-button veto.
      state.lateral_off = True
      assert not step(controller, command, state)[1]['LKAS_Request']
    return trace

  assert drive(CAR.SUBARU_OUTBACK_2022_AU) == drive(CAR.SUBARU_OUTBACK_2023)


@pytest.mark.parametrize('stop_start,word', [(False, 145), (True, 16785)])
def test_stock_camera_steering_blocked_with_or_without_stop_start(stop_start, word):
  cp, _, _, _ = setup_controller(CAR.SUBARU_OUTBACK_2022_AU)
  prepare(cp, stop_start)
  cp.alternativeExperience = 32
  assert selected(cp) == stop_start and qualified(cp, marked_only=True)
  cfg = cp.safetyConfigs[0]
  assert cfg.safetyParam == word
  safety = libsafety_py.libsafety
  try:
    safety.set_alternative_experience(32)
    assert safety.set_safety_hooks(cfg.safetyModel.raw, word) == 0
    safety.init_tests()
    for address in (0x124, 0x321, 0x322, 0x3C4):
      assert safety.safety_fwd_hook(2, address) == -1
    assert safety.safety_fwd_hook(2, 0x221) == 0
  finally:
    safety.set_alternative_experience(0)
    safety.set_safety_hooks(0, 0)
