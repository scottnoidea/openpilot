import unittest

from opendbc.car.subaru.outback_lkas import OutbackLkas


class TestOutbackLkas(unittest.TestCase):
  def setUp(self):
    self.toggle = OutbackLkas()
    self.tick = 14

  def frame(self, dash, *, elapsed=1, main=True, fault=False):
    self.tick += elapsed
    return self.toggle.update(main=main, fault=fault, dash=dash, counter=self.tick % 16, stamp=self.tick * 100_000_000)

  def test_edge_during_cruise_and_confirmed_resume(self):
    self.assertFalse(self.frame(1))
    self.assertFalse(self.frame(2))  # ready to active, including a counter wrap
    self.assertTrue(self.frame(0))
    self.assertTrue(self.frame(0))
    self.assertTrue(self.frame(1))
    self.assertTrue(self.frame(1, elapsed=0))  # another control tick is not a new camera frame
    self.assertTrue(self.frame(0))  # transient state must not resume steering
    self.assertTrue(self.frame(1))
    self.assertFalse(self.frame(2))

  def test_recovery_never_releases_a_veto(self):
    self.assertFalse(self.frame(0))
    self.assertFalse(self.frame(0))
    self.assertTrue(self.frame(1))
    self.assertTrue(self.frame(0, fault=True))
    self.assertTrue(self.frame(0))
    self.assertTrue(self.frame(1, elapsed=3))
    self.assertTrue(self.frame(1))
    self.assertTrue(self.frame(3))
    self.assertTrue(self.frame(0))
    self.assertTrue(self.frame(0))
    self.assertFalse(self.frame(0, main=False))
    self.assertFalse(self.frame(0))  # MAIN is a new baseline
    self.assertFalse(self.frame(1))  # camera responds one frame later
    self.assertFalse(self.frame(2))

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
    for parser in parsers.values():
      parser.update([(1_000_000_000, frames)])
    state.out = state.update(parsers)
    for n, (dash, expected) in enumerate(((0, 1), (1, 0), (2, 0), (0, 0), (0, 1)), start=1):
      camera = packer.make_can_msg('ES_LKAS_State', 2, {'LKAS_Dash_State': dash})
      for parser in parsers.values():
        parser.update([(1_000_000_000 + n * 100_000_000, [camera])])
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
