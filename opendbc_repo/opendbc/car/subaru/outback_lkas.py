"""Outback EyeSight toggle. The camera reports mode, not a physical button bit."""


class OutbackLkas:
  def __init__(self):
    self.off = False
    self._previous: bool | None = None
    self._baseline_ready = False
    self._stamp = 0
    self._counter = 0
    self._confirm_resume = False

  def update(self, *, main: bool, fault: bool, dash: int, counter: int, stamp: int) -> bool:
    # Consume only new camera frames. MAIN starts a new session, as on the Crosstrek.
    if not main:
      self.off = False
    if not main or fault or dash not in (0, 1, 2) or not stamp:
      self._previous = None
      self._stamp = stamp
      self._confirm_resume = False
      return self.off
    if stamp == self._stamp:
      return self.off

    # A missing frame or recovery must not generate a button press. Keep a prior veto.
    contiguous = 0 < stamp - self._stamp <= 200_000_000 and counter == (self._counter + 1) % 16
    self._stamp, self._counter = stamp, counter
    camera_on = dash != 0  # ready <-> active is not a press
    if self._previous is None or not contiguous:
      self._baseline_ready = False
      self._confirm_resume = False
    elif camera_on == self._previous:
      self._baseline_ready = True
      self._confirm_resume = False
    elif not self._baseline_ready:
      # MAIN and camera status can arrive a frame apart. Establish a stable
      # baseline before interpreting a change, including after an OFF edge.
      self._confirm_resume = False
    elif self.off and not self._confirm_resume:
      # Require another fresh frame in the new mode before releasing a veto.
      self._confirm_resume = True
      return True
    else:
      self._baseline_ready = self.off  # resume has already had two matching frames
      self.off = not self.off
      self._confirm_resume = False
    self._previous = camera_on
    return self.off
