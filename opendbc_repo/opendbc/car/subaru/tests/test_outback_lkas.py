import unittest

from opendbc.car.subaru.outback_lkas import OutbackLkas


class TestOutbackLkas(unittest.TestCase):
  def setUp(self):
    self.toggle = OutbackLkas()
    self.tick = 14

  def frame(self, dash, *, elapsed=1, main=True, fault=False, request=False, hands=False, skip=0):
    self.tick += elapsed
    stamp = self.tick * 100_000_000
    return self.toggle.update(main=main, fault=fault, dash=dash, counter=(self.tick + skip) % 16, stamp=stamp,
                              request=request, request_stamp=stamp, hands=hands, alert_stamp=stamp, main_stamp=stamp)

  def test_absolute_selection_and_counter_wrap(self):
    # True is a veto. Ready and active are one selection.
    self.assertTrue(self.frame(1))
    self.assertFalse(self.frame(2, request=True))
    self.assertFalse(self.frame(1))
    self.assertTrue(self.frame(0, request=True))
    self.assertTrue(self.frame(0))
    self.assertTrue(self.frame(2, main=False))
    self.assertTrue(self.frame(2, request=True))
    self.assertFalse(self.frame(2, request=True))

  def test_coalesced_off_and_repeated_tick(self):
    self.assertTrue(self.frame(1))
    self.assertTrue(self.frame(1, elapsed=0))
    self.assertFalse(self.frame(1))
    self.assertFalse(self.frame(2, skip=1))
    self.assertTrue(self.frame(0, elapsed=0, skip=2))
    self.assertTrue(self.frame(1, elapsed=0, skip=3))
    self.assertTrue(self.frame(1))
    self.assertFalse(self.frame(1))
    self.assertTrue(self.frame(3))

  def test_warning_or_fault_cannot_restore_steering(self):
    for reason in (dict(hands=True), dict(fault=True)):
      self.frame(2)
      self.assertTrue(self.frame(2, **reason))
      for dash in (0, 0, 1, 1, 2):
        self.assertTrue(self.frame(dash))
      self.frame(0, main=False)
      self.assertTrue(self.frame(1))
      self.assertFalse(self.frame(1))

  def test_reselection_after_prompt_without_cycling_main(self):
    self.frame(1)
    self.assertFalse(self.frame(2))
    self.assertTrue(self.frame(2, hands=True))
    for dash in (0, 0, 1, 2):  # cancellation and recovery alone cannot re-arm
      self.assertTrue(self.frame(dash))
    self.assertTrue(self.frame(0))
    self.assertTrue(self.frame(1))
    self.assertFalse(self.frame(2))

  def test_stock_request_without_a_selection(self):
    for request in (False, False, True, True, False, False):
      self.assertTrue(self.frame(0, request=request))

  def test_frozen_camera(self):
    self.frame(1)
    self.assertFalse(self.frame(1))
    for _ in range(26):
      off = self.frame(1, elapsed=0)
    self.assertTrue(off)
    self.assertTrue(self.frame(1))
    self.assertTrue(self.frame(1))

  def test_fresh_state_blocks_stale_controls_without_cancelling_acc(self):
    from opendbc.car.subaru.tests.test_ascent_angle import setup_controller, step
    from opendbc.car.subaru.values import CAR
    from opendbc.safety.tests.test_subaru_gen2_angle_pair import TestSubaruGen2AnglePair

    car = CAR.SUBARU_OUTBACK_2022_AU
    cp, controller, command, state = setup_controller(car)
    cp.alternativeExperience = 32
    parsers = state.get_can_parsers(cp)
    state.update(parsers)
    packer, frames = TestSubaruGen2AnglePair.sources(CAR.SUBARU_OUTBACK_2023)  # D-platform bus layout
    frames += [packer.make_can_msg(name, 2, {}) for name in ('ES_LKAS_ANGLE', 'ES_LKAS_Alert')]
    for parser in parsers.values():
      parser.update([(1_000_000_000, frames)])
    state.out = state.update(parsers)
    for n, (dash, expected) in enumerate(((0, 0), (1, 0), (2, 1), (1, 1), (0, 0), (0, 0)), start=1):
      camera = [packer.make_can_msg('ES_LKAS_State', 2, {'LKAS_Dash_State': dash}),
                packer.make_can_msg('ES_DashStatus', 2, {'Cruise_On': 1}),
                packer.make_can_msg('ES_LKAS_ANGLE', 2, {'LKAS_Request': int(dash == 2)}),
                packer.make_can_msg('ES_LKAS_Alert', 2, {})]
      for parser in parsers.values():
        parser.update([(1_000_000_000 + n * 100_000_000, camera)])
      state.out = state.update(parsers)
      self.assertTrue(state.out.cruiseState.enabled and state.out.cruiseState.available)
      self.assertEqual(state.out.genericToggle, not expected)
      # Deliberately keep the old, enabled command throughout the button cycle.
      _, decoded = step(controller, command, state)
      self.assertEqual(decoded['LKAS_Request'], expected)
      self.assertTrue(command.enabled and command.latActive)
      self.assertFalse(command.cruiseControl.cancel)
    command.latActive = False
    _, decoded = step(controller, command, state)
    self.assertEqual(decoded['LKAS_Request'], 0)
