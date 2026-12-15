# %AppData%/Sublime Text/Packages/Polytrail/polytrail.py
# Edit/ Selection Sampling → Bounded Trails → Foreground Resolution → Colour Cycling/ Opacity Stepping → Painting → Expiry
from __future__ import annotations
from typing     import Callable, Dict, List, Mapping, Optional, Set, Tuple

import bisect, io, json, math, os, time
import sublime, sublime_plugin

# ...
CARET_ANIMATION_TIMING: Callable[[float], float]          = lambda progress: (1.0 - progress) ** 2.0
CARET_CHARACTER_LIMIT : int                               = 4096                                                                                     # ->> Total active trail cells per view (empty regions count as one)
CARET_COLORS          : Tuple[str, ...]                   = ("#FF6060", "#FF9F3F", "#FFCF60", "#60CF60", "#60FFFF", "#6090FF", "#C060FF", "#FF60C0") # --> ("#006FCF", )
CARET_DURATION        : float                             = 0.5                                                                                      # ->> Seconds
CARET_MAXIMUM         : int                               = 3
CARET_OPACITY         : float                             = 0.35
CARET_OPACITY_STEPS   : int                               = 48
CARET_RUNNING         : bool                              = False
FRAMES_PER_SECOND     : int                               = 120
FRAME_DELAY           : int                               = max(round(1000 / max(FRAMES_PER_SECOND, 1)), 1)
PACKAGE_VERSION       : str                               = "0.2.0"
PALETTE_DELAY         : int                               = 150 # ->> Milliseconds for Sublime to reload a newly written scheme
PALETTES              : Dict[str, Palette]                = {}
REGION_FLAGS          : sublime.RegionFlags               = sublime.DRAW_EMPTY | sublime.DRAW_NO_OUTLINE | getattr(sublime, "HIDE_ON_MINIMAP", 0)
REGION_KEYS           : Tuple[Tuple[str, ...], ...]       = tuple(tuple("polytrail.opacity." + str(level) + ".color." + str(index) for index in range(len(CARET_COLORS))) for level in range(1, CARET_OPACITY_STEPS + 1))
VIEWS                 : Dict [int,             ViewState] = {}

# Class
ColoredInterval = Tuple[int,      int, int]
Interval        = Tuple[int,      int]
PaintBucket     = Tuple[int,      int, str]
ScopedInterval  = Tuple[int,      int, str]
Selection       = Tuple[Interval, ...]
Trail           = Tuple[int,      int, float, Optional[int]] # ->> Colour origin; None follows the nearest current caret

class Palette:
  def __init__(self) -> None:
    self.colors : Set[str] = set()
    self.ready  : float    = 0.0
    self.version: int      = 0

class PolytrailEventListener(sublime_plugin.EventListener):
  def on_activated(self, view: sublime.View) -> None:
    _state(view)

  def on_close(self, view: sublime.View) -> None:
    _discard(view)

  def on_deactivated(self, view: sublime.View) -> None:
    _discard(view)

  def on_load(self, view: sublime.View) -> None:
    _discard(view)
    _state  (view)

  def on_modified(self, view: sublime.View) -> None:
    _queue(view)

  def on_post_text_command(self, view: sublime.View, command_name: str, args: Optional[Mapping[str, object]]) -> None:
    state: Optional[ViewState]

    # ... ->> Sublime supplies these arguments; sample jumps after the command has moved the carets
    del args, command_name
    state = VIEWS.get(view.id())

    if state is not None:
      if state.deleting or state.jumping or state.revision != view.change_count():
        _sample(view)

      state.deleting = False
      state.jumping  = False

  def on_selection_modified(self, view: sublime.View) -> None:
    state: Optional[ViewState] = _state(view)

    if state is not None and not state.deleting and not state.jumping:
      if state.revision == view.change_count():
        _sample(view)
      else:
        _queue(view)

  def on_text_command(self, view: sublime.View, command_name: str, args: Optional[Mapping[str, object]]) -> None:
    state: Optional[ViewState] = _state(view)

    # ... ->> Treat word, page and boundary navigation as jumps, not ordinary arrows or mouse clicks
    if state is not None:
      state.deleting = command_name == "left_delete" or (command_name == "delete_word" and args is not None and args.get("forward") is False)
      state.jumping  = command_name == "move_to"     or (command_name == "move"        and args is not None and args.get("by")      in ("pages", "stops", "subword_ends", "subwords", "word_ends", "words"))

class ViewState:
  def __init__(self, view: sublime.View, scheme: str, filename: str) -> None:
    self.deleting:         bool                                              = False
    self.filename:         str                                               = filename
    self.foregrounds:      Dict[str, str]                                    = {}
    self.jumping:          bool                                              = False
    self.painted:          Dict[PaintBucket, Optional[Tuple[Interval, ...]]] = {}
    self.palette_verified: Set [Tuple[int, str]]                             = set()
    self.palette_version:  int                                               = -1
    self.pending:          bool                                              = False
    self.revision:         int                                               = view.change_count()
    self.scheme:           str                                               = scheme
    self.selection:        Optional[Selection]                               = _selection(view)
    self.size:             int                                               = view.size()
    self.ticking:          bool                                              = False
    self.token_bounds:     Optional[Tuple[int, int, int, object]]            = None
    self.token_ends:       List[int]                                         = []
    self.tokens:           List[ScopedInterval]                              = []
    self.trails:           List[Trail]                                       = [] # ->> Equal endpoints represent empty regions
    self.view:             sublime.View                                      = view

# ...
def _add(state: ViewState, begin: int, end: int, now: float, origin: Optional[int] = None) -> None:
  bounded  : List[Trail] = []
  remaining: int         = CARET_CHARACTER_LIMIT
  trails   : List[Trail] = []

  # ... ->> New trails replace overlapping older trails instead of accumulating opacity
  for left, right, birth, old_origin in state.trails:
    if left == right:
      if begin != left and not (begin <= left < end):
        trails.append((left, right, birth, old_origin))
    elif begin == end or right <= begin or end <= left:
      trails.append((left, right, birth, old_origin))
    else:
      if left < begin:
        trails.append((left, begin, birth, old_origin))
      if end < right:
        trails.append((end, right, birth, old_origin))

  trails.append((begin, end, now, origin))

  # ... ->> Keep the newest trails within the shared active character budget
  for left, right, birth, old_origin in reversed(trails):
    if remaining == 0:
      break

    bounded.append((left, min(right, left + remaining), birth, old_origin))
    remaining -= min(remaining, max(1, right - left))

  state.trails = list(reversed(bounded))

def _clear(state: ViewState) -> None:
  if state.view.is_valid():
    for level, color_index, foreground in state.painted:
      state.view.erase_regions(REGION_KEYS[level - 1][color_index] + (".fg." + foreground[1:] if foreground else ""))

  state.painted.clear()
  state.trails = []

def _discard(view: sublime.View) -> None:
  state: Optional[ViewState] = VIEWS.pop(view.id(), None)

  if state is not None:
    _clear(state)

def _eligible(view: sublime.View) -> bool:
  active: Optional[sublime.View]
  window: Optional[sublime.Window]

  # ...
  if not CARET_RUNNING or not view.is_valid() or view.is_loading() or view.settings().get("is_widget", False):
    return False

  window = view.window()

  if window is None:
    return False

  active = window.active_view()

  return active is not None and active.id() == view.id()

def _foreground(state: ViewState, scope: str) -> str:
  color: object

  # ... ->> Resolve colours through Sublime rather than assuming a scheme's global foreground
  if scope not in state.foregrounds:
    color                    = state.view.style_for_scope(scope).get("foreground")
    state.foregrounds[scope] = color.upper() if isinstance(color, str) and len(color) == 7 and color.startswith("#") else ""

  return state.foregrounds[scope]

def _merge(intervals: List[Interval]) -> List[Interval]:
  merged: List[Interval] = []

  # ...
  for begin, end in sorted(intervals):
    if merged and begin <= merged[-1][1] and merged[-1][0] != merged[-1][1] and begin != end:
      merged[-1] = (merged[-1][0], max(merged[-1][1], end))
    elif not merged or (begin, end) != merged[-1]:
      merged.append((begin, end))

  return merged

def _palette(state: ViewState, colors: Set[str]) -> Optional[Palette]:
  directory  : str
  foregrounds: List    [str]
  palette    : Optional[Palette] = PALETTES.get(state.filename)
  path       : str
  rules      : List[Dict[str, str]] = []

  # ... ->> Generate one explicit foreground variant per observed colour, trail colour and opacity level
  if palette is None:
    palette = Palette()
    PALETTES[state.filename] = palette

  colors = palette.colors | (colors - {""})

  if palette.version and colors == palette.colors:
    return palette

  directory   = os.path.join(sublime.packages_path(), "User", "Color Schemes", "Polytrail")
  foregrounds = sorted(colors)
  path        = os.path.join(directory, state.filename)

  try:
    background: str
    content   : str
    previous  : Optional[str] = None

    # ...
    for level, scopes in enumerate(REGION_KEYS, 1):
      for color, scope in zip(CARET_COLORS, scopes):
        background = color.upper() + "%02X" % max(0, min(255, round(255 * CARET_OPACITY * level / CARET_OPACITY_STEPS)))
        rules.append({"background": background, "scope": scope})

        for foreground in foregrounds:
          rules.append({"background": background, "foreground": foreground, "scope": scope + ".fg." + foreground[1:]})

    content = json.dumps({"rules": rules}, indent=2, sort_keys=True) + "\n"

    try:
      with io.open(path, "r", encoding="utf-8") as source:
        previous = source.read()
    except (IOError, OSError, UnicodeError):
      pass

    if content != previous:
      if not os.path.isdir(directory):
        os.makedirs(directory)

      with io.open(path + ".tmp", "w", encoding="utf-8") as destination:
        destination.write(content)

      os.replace(path + ".tmp", path)
      palette.ready = time.monotonic() + PALETTE_DELAY / 1000.0
    else:
      palette.ready = time.monotonic()

    palette.colors = colors
    palette.version += 1
  except (IOError, OSError, UnicodeError):
    return None # ->> No fallback colour (or diagnostics) when the palette cannot be written

  return palette

def _point(state: ViewState, point: int, now: float, origin: Optional[int] = None) -> None:
  # ... ->> Highlight the cell to the right of a vacated caret; use a bar at End-of-File or End-of-Line
  _add(state, point, point + 1 if point < state.view.line(point).end() else point, now, origin)

def _queue(view: sublime.View) -> None:
  state: Optional[ViewState] = _state(view)

  # ...
  def sample() -> None:
    if VIEWS.get(view.id()) is state and state is not None:
      state.pending = False
      _sample(view)

  # ...
  if state is None or state.pending:
    return

  state.pending = True
  sublime.set_timeout(sample, 0)

def _sample(view: sublime.View) -> None:
  current : Optional[Selection]
  now     : float
  previous: Optional[Selection]
  revision: int
  size    : int
  state   : Optional[ViewState] = _state(view)

  # ...
  if state is None:
    return

  current  = _selection(view)
  now      = time.monotonic()
  previous = state.selection
  revision = view.change_count()
  size     = view.size        ()

  if current is None or previous is None:
    _clear(state) # ->> Above `CARET_MAXIMUM`, suspend all effects until the count returns to the limit
  elif revision != state.revision:
    count: int = len(current)
    delta: int = size - state.size

    # ...
    if state.deleting and delta < 0:
      deletions   : List[Interval] = []
      destinations: List[int]      = []
      removed     : int            = 0
      trails      : List[Trail]    = []
      valid       : bool           = count == len(previous)

      # ... ->> Recover backward deletion intervals in the old buffer, including unequal-width deletions at multiple carets
      if valid:
        for (old_anchor, old_caret), (new_anchor, new_caret) in zip(previous, current):
          begin: int = new_caret + removed
          end  : int = max(old_anchor, old_caret)

          # ...
          if new_anchor != new_caret or begin < 0 or end < begin or (deletions and begin < deletions[-1][1]) or (old_anchor != old_caret and begin != min(old_anchor, old_caret)):
            valid = False
            break

          if begin < end:
            deletions   .append((begin, end))
            destinations.append(new_caret)

            removed += end - begin

      if valid and removed == -delta:
        # ... ->> Retain only surviving portions of older trails and translate them into the edited buffer
        for begin, end, birth, origin in state.trails:
          shift: int

          if begin == end:
            if not any(left <= begin < right for left, right in deletions):
              shift = sum(right - left for left, right in deletions if right <= begin)
              trails.append((begin - shift, end - shift, birth, None if origin is None else origin - shift))
            continue

          for left, right in _subtract(begin, end, deletions):
            shift = sum(stop - start for start, stop in deletions if stop <= left)
            trails.append((left - shift, right - shift, birth, None if origin is None else origin - shift))

        state.painted = {level: None for level in state.painted}
        state.trails  = trails
      else:
        # ... ->> Paired deletions or merged carets may not fit the backward-only mapping; discard stale coordinates
        _clear(state)
        destinations = [caret for anchor, caret in current if anchor == caret]

      for point in destinations:
        line: sublime.Region = view.line(point)

        # ... ->> Deleted glyphs no longer exist; tint the surviving cell at the deletion boundary, or the preceding cell at End-of-Line
        if point < line.end():
          _point(state, point, now)
        elif line.begin() < point:
          _point(state, point - 1, now)

    # ... ->> Recognise equal-length insertions at each previously empty caret
    elif 0 == count or count != len(previous) or delta <= 0 or 0 != delta % count:
      _clear(state)
    else:
      length: int = delta // count

      # ...
      if any(old_anchor != old_caret or new_anchor != new_caret or new_caret != old_caret + index * length for index, ((old_anchor, old_caret), (new_anchor, new_caret)) in enumerate(zip(previous, current), 1)):
        _clear(state) # ->> Complex edits are not reliably mappable by this insertion heuristic
      else:
        points: Tuple[int, ...] = tuple(caret for _, caret in previous)
        trails: List [Trail]    = []

        # ...
        for begin, end, birth, origin in state.trails:
          cuts : Tuple[int, ...]
          shift: int

          # ... ->> Split old regions at insertion boundaries so new text never inherits old timestamps
          if begin == end:
            shift = length * sum(point <= begin for point in points)
            trails.append((begin + shift, end + shift, birth, None if origin is None else origin + shift))
            continue

          cuts = (begin, ) + tuple(point for point in points if begin < point < end) + (end, )

          for left, right in zip(cuts, cuts[1:]):
            shift = length * sum(point <= left for point in points)
            trails.append((left + shift, right + shift, birth, None if origin is None else origin + shift))

        # ... ->> Sublime has already moved the previously painted native regions so invalidate their cached coordinates, retaining the keys for cleanup
        state.painted = {level: None for level in state.painted}
        state.trails  = trails

        for index, point in enumerate(points):
          _point(state, point + index * length, now)

  elif current != previous:
    carets   : Set [int]      = {caret for _, caret in current}
    remaining: int            = CARET_CHARACTER_LIMIT
    selected : List[Interval] = _merge([(min(anchor, caret), max(anchor, caret)) for anchor, caret in current if anchor != caret])
    visible  : sublime.Region = view.visible_region()

    # ...
    for index, (anchor, caret) in enumerate(previous):
      destination: int
      limit      : int

      # ... ->> Share the event budget between the remaining carets, carrying unused capacity forward
      limit = remaining // (len(previous) - index)
      if limit == 0:
        continue

      if anchor != caret:
        intervals       : List[Interval] = _subtract(min(anchor, caret), max(anchor, caret), selected)
        selection_origin: int            = caret - 1 if anchor < caret else caret

        # ... ->> For large deselections, prioritise visible characters nearest the active caret end
        for begin, end in reversed(intervals) if anchor < caret else intervals:
          if limit == 0:
            break

          if anchor < caret:
            if limit < end - begin and begin < visible.end() and visible.begin() < end:
              end = min(end, visible.end())

            begin = max(begin, end - limit)
          else:
            if limit < end - begin and begin < visible.end() and visible.begin() < end:
              begin = max(begin, visible.begin())

            end = min(end, begin + limit)

          _add(state, begin, end, now, selection_origin)
          limit     -= end - begin
          remaining -= end - begin
      elif state.jumping and len(current) == len(previous) and current[index][0] == current[index][1]:
        destination = current[index][1]

        # ... ->> Bound the crossed interval nearest the landing position, excluding the destination cell
        if caret + 1 < destination:
          _add(state, max(caret, destination - limit), destination, now, destination - 1)
          remaining -= min(limit, destination - caret)
          continue
        if destination + 1 < caret:
          _add(state, destination + 1, min(caret + 1, destination + 1 + limit), now, destination + 1)
          remaining -= min(limit, caret - destination)
          continue

      if limit and caret not in carets and not any(begin <= caret < end for begin, end in selected):
        # ->> Former selections’ endpoint gets its own caret trail as well
        _point(state, caret, now, caret if anchor != caret else None)
        remaining -= 1

  state.revision  = revision
  state.selection = current
  state.size      = size

  if state.trails and not state.ticking:
    state.ticking = True
    _tick(state)

def _selection(view: sublime.View) -> Optional[Selection]:
  selection: sublime.Selection = view.sel()

  # ...
  if CARET_MAXIMUM < len(selection):
    return None

  return tuple(sorted(((region.a, region.b) for region in selection), key=lambda region: min(region)))

def _state(view: sublime.View) -> Optional[ViewState]:
  state: Optional[ViewState]

  # ...
  if not _eligible(view):
    _discard(view)
    return None

  scheme = view.settings().get("color_scheme")

  if not isinstance(scheme, str) or not scheme:
    _discard(view)
    return None

  state = VIEWS.get(view.id())

  if state is None or state.scheme != scheme:
    filename: str

    # ...
    _discard(view)
    filename = os.path.splitext(scheme.replace("\\", "/").rsplit("/", 1)[-1])[0] + ".sublime-color-scheme" # ->> Generate a same-named scheme fragment in a dedicated User subdirectory

    state = ViewState(view, scheme, filename)

    # ... ->> Warm the palette using the visible syntax
    _tokens(state, view.visible_region())
    if _palette(state, set(state.foregrounds.values())) is None:
      return None

    VIEWS[view.id()] = state

  return state

def _subtract(begin: int, end: int, masks: List[Interval]) -> List[Interval]:
  result: List[Interval] = []

  # ... ->> Subtract a sorted collection of half-open intervals without enumerating characters
  for left, right in masks:
    if right <= begin:
      continue
    if end <= left:
      break
    if begin < left:
      result.append((begin, left))

    begin = max(begin, right)

    if end <= begin:
      break

  if begin < end:
    result.append((begin, end))

  return result

def _tick(state: ViewState) -> None:
  buckets: Dict[int, List[ColoredInterval]]
  carets : Set [int]
  colors : Set [str]
  current: Selection
  live   : List[Trail]
  masks  : List[Interval]
  now    : float
  palette: Optional[Palette]
  painted: Dict    [PaintBucket, List[Interval]]
  visible: sublime.Region
  view   : sublime.View = state.view

  # ...
  if not CARET_RUNNING or VIEWS.get(view.id()) is not state:
    return
  if not _eligible(view) or state.scheme != view.settings().get("color_scheme"):
    _discard(view)
    return
  if state.revision != view.change_count():
    _sample(view)

  now     = time.monotonic()
  palette = PALETTES.get(state.filename)

  if palette is None:
    _clear(state)
    state.ticking = False

    return

  if now < palette.ready:
    sublime.set_timeout(lambda: _tick(state), max(1, math.ceil((palette.ready - now) * 1000)))
    return

  if state.palette_version != palette.version:
    state.palette_verified.clear()
    state.palette_version = palette.version

  buckets = {}
  current = state.selection or ()
  carets  = {caret for _, caret in current}
  live    = []
  masks   = _merge([(min(anchor, caret), max(anchor, caret)) for anchor, caret in current if anchor != caret])
  visible = view.visible_region()

  for begin, end, birth, origin in state.trails:
    level   : int
    progress: float = max(0.0, (now - birth) / CARET_DURATION)
    root    : int

    # ...
    if 1.0 <= progress:
      continue

    live.append((begin, end, birth, origin))
    level = round(max(0.0, min(1.0, float(CARET_ANIMATION_TIMING(progress)))) * CARET_OPACITY_STEPS)

    if 0 == level:
      continue

    # ... ->> Point trails follow the nearest current caret; selection and jump trails retain their original colour origin
    if origin is None:
      root  = min(carets, key=lambda caret: (abs(caret - begin), caret), default=begin)
      root += (begin > root) - (begin < root)
    else:
      root = origin

    if begin == end:
      if visible.begin() <= begin <= visible.end() and begin not in carets and not any(left <= begin < right for left, right in masks):
        buckets.setdefault(level, []).append((begin, end, root))
    else:
      left:  int = max(begin, visible.begin())
      right: int = min(end, visible.end())

      if left < right:
        buckets.setdefault(level, []).extend((start, stop, root) for start, stop in _subtract(left, right, masks))

  state.trails = live
  painted      = {}

  if buckets:
    _tokens(state, visible)

    for level, colored_intervals in buckets.items():
      for begin, end, root in colored_intervals:
        if begin == end:
          painted.setdefault((level, abs(begin - root) % len(CARET_COLORS), ""), []).append((begin, end))
          continue

        # ... ->> Clip to syntax-token boundaries
        for index in range(bisect.bisect_right(state.token_ends, begin), len(state.tokens)):
          foreground: str
          left      : int
          right     : int

          # ...
          left, right, foreground = state.tokens[index]

          if end <= left:
            break

          left, right = max(begin, left), min(end, right)

          if left < right and foreground:
            # ... ->> Preserve whole token runs for a single colour; otherwise cycle by character distance from the caret
            if len(CARET_COLORS) == 1:
              painted.setdefault((level, 0, foreground), []).append((left, right))
            else:
              for point in range(left, right):
                painted.setdefault((level, abs(point - root) % len(CARET_COLORS), foreground), []).append((point, point + 1))

    colors  = {foreground for _, _, foreground in painted if foreground}
    palette = _palette(state, colors)

  for level, color_index, foreground in sorted(set(state.painted) | set(painted)):
    bucket   : PaintBucket          = (level, color_index, foreground)
    intervals: Tuple[Interval, ...] = tuple(_merge(painted.get(bucket, [])))
    scope    : str                  = REGION_KEYS[level - 1][color_index] + (".fg." + foreground[1:] if foreground else "")
    variant  : Tuple[int, str]      = (color_index, foreground)

    # ... ->> Do not draw a fallback colour while the generated scope is still loading
    if intervals and (palette is None or (foreground and (foreground not in palette.colors or (variant not in state.palette_verified and now < palette.ready)))):
      intervals = ()

    if intervals and variant not in state.palette_verified:
      style: Mapping[str, object] = view.style_for_scope(REGION_KEYS[-1][color_index] + (".fg." + foreground[1:] if foreground else ""))

      if style.get("background") and (not foreground or str(style.get("foreground", "")).upper() == foreground):
        state.palette_verified.add(variant)
      else:
        intervals = ()

    if intervals == state.painted.get(bucket):
      continue

    if intervals:
      view.add_regions(scope, [sublime.Region(begin, end) for begin, end in intervals], scope, "", REGION_FLAGS)
      state.painted[bucket] = intervals
    elif bucket in state.painted:
      view.erase_regions(scope)
      state.painted.pop(bucket, None)

  if live:
    sublime.set_timeout(lambda: _tick(state), FRAME_DELAY)
  else:
    state.ticking = False

def _tokens(state: ViewState, visible: sublime.Region) -> None:
  bounds: Tuple[int, int, int, object] = (visible.begin(), visible.end(), state.view.change_count(), state.view.settings().get("syntax"))
  cursor: int                          = visible.begin()
  view  : sublime.View                 = state.view

  # ... ->> Cache visible token runs until the viewport, syntax or buffer revision changes
  if bounds == state.token_bounds:
    return

  state.token_bounds = bounds
  state.tokens       = []

  state.foregrounds.clear()

  for region, scope in view.extract_tokens_with_scopes(visible):
    begin: int = max(cursor, region.begin())
    end  : int = min(visible.end(), region.end())

    # ...
    if begin < end:
      if cursor < begin:
        state.tokens.append((cursor, begin, _foreground(state, view.scope_name(cursor))))

      state.tokens.append((begin, end, _foreground(state, scope)))
      cursor = end

  if cursor < visible.end():
    state.tokens.append((cursor, visible.end(), _foreground(state, view.scope_name(cursor))))

  state.token_ends = [end for _, end, _ in state.tokens]

# Main
def plugin_loaded() -> None:
  global CARET_RUNNING

  # ...
  if int(sublime.version()) < 4050 or CARET_DURATION <= 0 or FRAMES_PER_SECOND <= 0 or CARET_MAXIMUM <= 0 or CARET_CHARACTER_LIMIT <= 0 or CARET_OPACITY_STEPS <= 0:
    return
  if not CARET_COLORS or not 0.0 <= CARET_OPACITY <= 1.0:
    return
  if any(len(color) != 7 or not color.startswith("#") or any(character not in "0123456789ABCDEFabcdef" for character in color[1:]) for color in CARET_COLORS):
    return

  CARET_RUNNING = True

  for window in sublime.windows():
    view: Optional[sublime.View] = window.active_view()
    if view is not None:
      _state(view)

def plugin_unloaded() -> None:
  global CARET_RUNNING

  # ...
  CARET_RUNNING = False

  for state in list(VIEWS.values()):
    _discard(state.view)

  PALETTES.clear()
