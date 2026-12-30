"""AU Outback independent lateral veto. The camera reports selection, not button presses."""


class OutbackLkas:
  def __init__(self):
    self._locked = False
    self._reselect = False
    self._previous_on = False
    self._stamp = 0
    self._counter = 0
    self._selected = 0
    self._idle_ticks = 0

  def update(self, *, main: bool, fault: bool, dash: int, counter: int, stamp: int,
             request: bool, request_stamp: int, hands: bool, alert_stamp: int, main_stamp: int) -> bool:
    # Fault and stale-data lockouts require a fresh MAIN-off observation.
    stamps = (stamp, request_stamp, alert_stamp, main_stamp)
    now = max(stamps)
    fresh = min(stamps) > 0 and now - min(stamps) <= 250_000_000 and now - request_stamp <= 100_000_000
    if main and self._stamp and (fault or not fresh):
      self._locked = True
    elif not main and fresh and not fault:
      self._locked = False

    # Camera frames can arrive together. The latest level is authoritative even if
    # its counter skipped or the timestamp did not change. Never count a repeated
    # control tick as a second confirmation. CarState runs at 100 Hz.
    new = stamp > self._stamp
    self._idle_ticks = 0 if new else self._idle_ticks + 1
    continuous = (0 < stamp - self._stamp <= 200_000_000 and
                  counter == (self._counter + 1) % 16)
    if main and self._idle_ticks > 25:
      self._locked = True
    # Clearing a prompt alone must never resume steering. Require MAIN off
    # or a fresh selected -> off transition after the prompt has cleared.
    if hands:
      self._reselect = True
      self._previous_on = False
    elif fresh and not fault and (not main or (continuous and self._previous_on and dash == 0)):
      self._reselect = False
    if not main or not fresh or fault or dash not in (1, 2):
      self._previous_on = False
    elif new and not hands:
      self._previous_on = True

    # 0 = off, 1 = ready, 2 = active. The camera's steering request is
    # independent of selection. Its timestamp still participates in freshness.
    if not main or fault or not fresh or self._locked or self._reselect or dash not in (1, 2):
      self._selected = 0
    elif self._selected == 2 and 0 <= stamp - self._stamp <= 200_000_000:
      # A coalesced counter or ready/active transition is not a new selection.
      pass
    elif new:
      self._selected = min(2, self._selected + 1) if continuous else 1
    elif stamp != self._stamp or counter != self._counter:
      self._selected = 0
    self._stamp, self._counter = stamp, counter
    return self._selected < 2
