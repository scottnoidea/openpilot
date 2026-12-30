"""AU Outback independent lateral veto. The camera reports selection, not button presses."""


class OutbackLkas:
  def __init__(self):
    self._locked = False
    self._unexpected_request = False
    self._stamp = 0
    self._counter = 0
    self._clear = 0
    self._idle_ticks = 0

  def update(self, *, main: bool, fault: bool, dash: int, counter: int, stamp: int,
             request: bool, request_stamp: int, hands: bool, alert_stamp: int, main_stamp: int) -> bool:
    # A camera cancellation after a hands warning must never arm comma steering.
    # Only a fresh MAIN-off observation can clear this lockout.
    stamps = (stamp, request_stamp, alert_stamp, main_stamp)
    now = max(stamps)
    fresh = min(stamps) > 0 and now - min(stamps) <= 250_000_000 and now - request_stamp <= 100_000_000
    if hands or (main and self._stamp and (fault or not fresh)):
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
    # Some stock requests start while the display is still OFF. Ending a
    # request is not a selection. Require a new mode cycle in that case.
    if fresh and not fault and (not main or dash in (1, 2)):
      self._unexpected_request = False
    elif request and self._clear == 2:
      self._unexpected_request = True
    if not main or fault or not fresh or self._locked or self._unexpected_request or dash != 0 or request:
      self._clear = 0
    elif self._clear == 2 and 0 <= stamp - self._stamp <= 250_000_000:
      # Bursts may skip a counter in the parser's last-value view. An unchanged
      # confirmed OFF level is not another button action.
      pass
    elif new:
      self._clear = min(2, self._clear + 1) if continuous else 1
    elif stamp != self._stamp or counter != self._counter:
      self._clear = 0
    self._stamp, self._counter = stamp, counter
    return self._clear < 2
