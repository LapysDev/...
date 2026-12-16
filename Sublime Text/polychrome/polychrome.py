# %AppData%/Sublime Text/Packages/Polychrome/polychrome.py
# Queued → Encoding (Cache) → Parsing → Painting → Ready
from __future__ import annotations
from array      import array
from typing     import Any, Dict, Final, Generator, List, Literal, Match, Optional, Set, Tuple, TYPE_CHECKING, cast

import bisect, io, json, os, re
import sublime, sublime_plugin # pyright: ignore[reportMissingModuleSource]

# ...
BUFFER_CHARACTER_LIMIT : Final[int]                                     = 67108864 # ->> 64 million characters
CHANGE_LISTENERS       : Final[Dict[int, PolychromeTextChangeListener]] = {}
CHUNK_SIZE             : Final[int]                                     = 16384 # ->> Shared encoding and painting chunk size
COLORS                 : Final[Tuple    [str,           ...]]           = ("#FF6060", "#FF9F3F", "#FFCF60", "#60CF60", "#60FFFF", "#6090FF", "#C060FF", "#FF60C0")
DELIMITERS             : Final[Tuple    [CharacterPair, ...]]           = (("(", ")"), ("[", "]"), ("{", "}"), ("᚛", "᚜"), ("‹", "›"), ("«", "»"), ("❨", "❩"), ("❪", "❫"), ("❬", "❭"), ("❮", "❯"), ("❰", "❱"), ("❲", "❳"), ("❴", "❵"), ("⟅", "⟆"), ("⟦", "⟧"), ("⟨", "⟩"), ("⟪", "⟫"), ("⟬", "⟭"), ("⟮", "⟯"), ("⦃", "⦄"), ("⦅", "⦆"), ("⦗", "⦘"), ("⧘", "⧙"), ("⧚", "⧛"), ("⸨", "⸩"), ("〈", "〉"), ("《", "》"), ("「", "」"), ("『", "』"), ("【", "】"), ("〔", "〕"), ("〖", "〗"), ("〘", "〙"), ("〚", "〛"), ("﴾", "﴿"), ("﹙", "﹚"), ("﹛", "﹜"), ("﹝", "﹞"), ("（", "）"), ("［", "］"), ("｛", "｝"), ("｟", "｠"), ("｢", "｣"))
DELIMITER_MAP          : Final[Dict     [str,           str]]           = dict     ((closing, opening) for opening, closing in DELIMITERS)
DELIMITER_SET          : Final[frozenset[str]]                          = frozenset("".join(opening + closing for opening, closing in DELIMITERS))
DOCUMENT_CACHE         : Final[Dict     [int, "DocumentCache"]]         = {}
DOCUMENT_VIEWPORT_CACHE: Final[Dict     [int, "ViewportCache"]]         = {}
IGNORED_SCOPE_SELECTOR : Final[str]                                     = "comment, constant"
MULTI_LINE_QUOTES      : Final[Tuple[CharacterPair, ...]]               = (("'", "'"), ("\"", "\""), ("“", "”"), ("`", "`"), ("ˋ", "ˊ"), ("⹁", ","), ("❛", "❜"), ("❝", "❞"), ("«", "»"), ("「", "」"), ("『", "』"))
PACKAGE_NAME           : Final[str]                                     = "Polychrome"
PACKAGE_VERSION        : Final[str]                                     = "3.5.4"
PENDING_CHANGES        : Final[Dict[int, PendingChanges]]               = {}
POSITION_LIMIT         : Final[int]                                     = (1 << 32) - 1 # ->> Unsigned 32-bit character positions
POLYCHROME_SCOPES      : Final[Tuple[str, ...]]                         = tuple("polychrome.depth." + str(depth) for depth in range(len(COLORS)))
PREPROCESSOR_PATTERNS  : Final[Dict [str, re.Pattern[str]]]             = {"cpp": re.compile(r"#[ \t]*(elifdef|elifndef|elif|else|endif|ifdef|ifndef|if)\b"), "haxe": re.compile(r"#[ \t]*(elseif|else|end|if)\b"), "swift": re.compile(r"#[ \t]*(elseif|else|endif|if)\b"), "vb": re.compile(r"#[ \t]*(elseif|else|end[ \t]+if|if)\b", re.IGNORECASE)}
QUOTE_MAP              : Final[Dict [str, str]]                         = dict(MULTI_LINE_QUOTES + (("/", "/"), ("‘", "’")))
REGION_FLAGS           : Final[sublime.RegionFlags]                     = cast("sublime.RegionFlags", sublime.DRAW_NO_OUTLINE | getattr(sublime, "HIDE_ON_MINIMAP", 0))
REGION_KEYS            : Final[Tuple[str, ...]]                         = POLYCHROME_SCOPES
REGION_SCOPES          : Final[Tuple[str, ...]]                         = ("region.redish", "region.orangish", "region.yellowish", "region.greenish", "region.cyanish", "region.bluish", "region.purplish", "region.pinkish")
REPAINT_DELAY          : Final[int]                                     = 150
REPAINT_JOBS           : Final[Dict[int, RepaintJob]]                   = {}
REPAINT_STEP_DELAY     : Final[int]                                     = 2
SINGLE_LINE_QUOTES     : Final[Tuple[CharacterPair, ...]]               = (("‘", "’"), ) # --> (…, ("/", "/"))
SINGLE_LINE_QUOTE_MAP  : Final[Dict [str,           str]]               = dict(SINGLE_LINE_QUOTES)
STATUS_KEY             : Final[str]                                     = "polychrome.progress"
SYNTAX_HIGHLIGHT_LIMIT : Final[int]                                     = 16384
TOKEN_CHARACTERS       : Final[Tuple     [str, ...]]                    = tuple(sorted(DELIMITER_SET | frozenset("".join(opening + closing for opening, closing in MULTI_LINE_QUOTES + SINGLE_LINE_QUOTES)) | frozenset("#\\\r\n")))
TOKEN_INDEX            : Final[Dict      [str, int]]                    = dict ((token, index) for index, token in enumerate(TOKEN_CHARACTERS))
TOKEN_PATTERN          : Final[re.Pattern[str]]                         = re.compile("[" + re.escape("".join(TOKEN_CHARACTERS)) + "]")
VIEWPORT_POLL_DELAY    : Final[int]                                     = 250
VIEWPORT_POLLING       : bool                                           = False

# ...
CharacterPair     = Tuple    [str, str]
DelimiterStack    = List     [str]
Interval          = Tuple    [int,   int]
LayoutPoint       = Tuple    [float, float]
PaintPoints       = List     [List[int]]
PositionCode      = Tuple    [int,            int]
PreprocessorFrame = Tuple    [DelimiterStack, Optional[DelimiterStack], bool, bool]
RepaintRevision   = Tuple    [int,            int,                      int,  int, int, Any, LayoutPoint, LayoutPoint]
RepaintSteps      = Generator[int,            None,                     None]
RepaintJob        = Tuple    [int,            int,                      int, int, int, Any, LayoutPoint, LayoutPoint, RepaintSteps]
ScopedRegion      = Tuple    [sublime.Region, str]
StringDelimiter   = List     [Any]
StringStackEntry  = Tuple    [str,         int]
TextChange        = Tuple    [int,         int, str]
PendingChanges    = Tuple    [int,         List[TextChange]]
ViewportLayout    = Tuple    [LayoutPoint, LayoutPoint]

class DocumentCache:
  def __init__(self, revision: int, syntax: Any) -> None:
    self.after        : Interval                       = (0, 0)
    self.before       : Interval                       = (0, 0)
    self.codes        : Final[array[int]]              = array("I")
    self.covered      : int                            = 0
    self.paint_window : Interval                       = (-1, -1)
    self.points       : array[int]                     = array("I")
    self.ready        : bool                           = False
    self.revision     : int                            = revision
    self.scope_ids    : Final[Dict[str, int]]          = {}
    self.scope_ignored: Final[Dict[str, bool]]         = {}
    self.status_bytes : int                            = 0
    self.syntax       : Final   [Any]                  = syntax
    self.viewport     : Optional[ViewportCache]        = None

  def ensure_position_capacity(self, size: int) -> None:
    points         : array[int]
    viewport_points: Optional[array[int]]

    # ... ->> Upgrade in place when the full active document exceeds `uint32` and never downgrade before this document cache is discarded
    if size <= POSITION_LIMIT or self.points.typecode == "Q":
      return

    points          = array("Q", self.points)
    viewport_points = array("Q", self.viewport.points) if self.viewport is not None else None
    self.points     = points

    if self.viewport is not None and viewport_points is not None:
      self.viewport.points = viewport_points

class PolychromeEventListener(sublime_plugin.EventListener):
  def on_activated_async(self, view: sublime.View) -> None:
    _schedule_repaint(view, 0, True)

  def on_clone_async(self, view: sublime.View) -> None:
    _schedule_repaint(view, 0, True)

  def on_close(self, view: sublime.View) -> None:
    DOCUMENT_CACHE         .pop(view.id(), None)
    DOCUMENT_VIEWPORT_CACHE.pop(view.id(), None)
    PENDING_CHANGES        .pop(view.id(), None)
    REPAINT_JOBS           .pop(view.id(), None)

    _prune_inactive()

  def on_deactivated_async(self, view: sublime.View) -> None:
    del view # ->> Required by the event API but unused here
    _prune_inactive()

  def on_load_async(self, view: sublime.View) -> None:
    DOCUMENT_CACHE         .pop(view.id(), None)
    DOCUMENT_VIEWPORT_CACHE.pop(view.id(), None)
    PENDING_CHANGES        .pop(view.id(), None)
    REPAINT_JOBS           .pop(view.id(), None)

    _schedule_repaint(view, 0, True)

  def on_modified_async(self, view: sublime.View) -> None:
    _schedule_repaint(view)

  def on_new_async(self, view: sublime.View) -> None:
    _schedule_repaint(view, 0, True)

  def on_post_save_async(self, view: sublime.View) -> None:
    _schedule_repaint(view, 0)

  def on_reload_async(self, view: sublime.View) -> None:
    DOCUMENT_CACHE         .pop(view.id(), None)
    DOCUMENT_VIEWPORT_CACHE.pop(view.id(), None)
    PENDING_CHANGES        .pop(view.id(), None)
    REPAINT_JOBS           .pop(view.id(), None)

    _schedule_repaint(view, 0, True)

  def on_revert_async(self, view: sublime.View) -> None:
    DOCUMENT_CACHE         .pop(view.id(), None)
    DOCUMENT_VIEWPORT_CACHE.pop(view.id(), None)
    PENDING_CHANGES        .pop(view.id(), None)
    REPAINT_JOBS           .pop(view.id(), None)

    _schedule_repaint(view, 0, True)

  def on_syntax_changed_async(self, view: sublime.View) -> None:
    DOCUMENT_CACHE.pop(view.id(), None)
    _schedule_repaint(view, 0)

class PolychromeRepaintCommand(sublime_plugin.ApplicationCommand):
  def run(self) -> None:
    _reset_all()

    for window in sublime.windows():
      for group in range(window.num_groups()):
        view: Optional[sublime.View] = window.active_view_in_group(group)
        _schedule_repaint(view, 0, True)

if TYPE_CHECKING or hasattr(sublime_plugin, "TextChangeListener"):
  class PolychromeTextChangeListener(sublime_plugin.TextChangeListener):
    def on_text_changed_async(self, changes: List[sublime.TextChange]) -> None:
      updates: Final[List[TextChange]] = [(change.a.pt, change.b.pt, change.str) for change in changes]

      # ...
      for view in self.buffer.views():
        if _is_active_view(view):
          PENDING_CHANGES[view.id()] = (view.change_count(), updates)
          _schedule_repaint(view)

class ViewportCache:
  def __init__(self, begin: int, end: int, revision: int, position_typecode: Literal["I", "Q"] = "I") -> None:
    self.begin   : Final[int]        = begin
    self.codes   : Final[array[int]] = array("I")
    self.end     : Final[int]        = end
    self.layout  : ViewportLayout    = ((0.0, 0.0), (0.0, 0.0))
    self.points  : array[int]        = array(position_typecode)
    self.revision: Final[int]        = revision

# ...
def _encode(view: sublime.View, cache: DocumentCache, begin: int, end: int) -> Generator[int, None, ViewportCache]:
  segment: Final[ViewportCache] = ViewportCache(begin, end, view.change_count(), cast("Literal['I', 'Q']", cache.points.typecode))

  # ... ->> Positions follow the document width; Scope/ token codes remain `uint32`
  for position in range(begin, end, CHUNK_SIZE):
    chunk_end  : int                          = min(position + CHUNK_SIZE, end)
    scope_end  : int                          = position
    scope_index: int                          = 0
    scope_name : str                          = ""
    scopes     : Optional[List[ScopedRegion]] = None
    text       : str                          = view.substr(sublime.Region(position, chunk_end))

    # ...
    for match in TOKEN_PATTERN.finditer(text):
      point: int = match.start() + position
      token: str = match.group(0)

      # ...
      if scopes is None:
        scopes = view.extract_tokens_with_scopes(sublime.Region(position, chunk_end))

      if point >= scope_end:
        while scope_index < len(scopes) and point >= scopes[scope_index][0].end():
          scope_index += 1

        if scope_index < len(scopes):
          scope_end  = scopes[scope_index][0].end()
          scope_name = scopes[scope_index][1]
        else:
          scope_end  = chunk_end
          scope_name = ""

      if scope_name not in cache.scope_ignored:
        cache.scope_ignored[scope_name] = sublime.score_selector(scope_name, IGNORED_SCOPE_SELECTOR) > 0

      if token not in ("\r", "\n") and cache.scope_ignored[scope_name]:
        continue

      if scope_name not in cache.scope_ids:
        cache.scope_ids[scope_name] = len(cache.scope_ids)

      # ->> Eight low bits encode the character; Upper bits identify its full syntax scope
      segment.codes .append((cache.scope_ids[scope_name] << 8) | TOKEN_INDEX[token])
      segment.points.append(point)

    _set_status(view, "Encoding", 1 + 8 * (chunk_end - begin) // max(1, end - begin))
    yield REPAINT_STEP_DELAY

  return segment

def _is_active_view(view: Optional[sublime.View]) -> bool:
  window: Optional[sublime.Window]

  # ...
  if view is None or not view.is_valid() or view.is_loading() or view.settings().get("is_widget", False):
    return False

  window = view.window()

  if window is None:
    return False

  for group in range(window.num_groups()):
    active_view: Optional[sublime.View] = window.active_view_in_group(group)

    # ...
    if active_view is not None and active_view.id() == view.id():
      return True

  return False

def _paint(view: sublime.View, revision: int, points_by_depth: PaintPoints) -> RepaintSteps:
  scopes: Final[Tuple[str, ...]] = POLYCHROME_SCOPES if int(sublime.version()) >= 3150 and bool(view.settings().get("color_scheme")) else REGION_SCOPES

  # ...
  for depth, points in enumerate(points_by_depth):
    regions: List[sublime.Region] = [sublime.Region(point, point + 1) for point in points]

    # ...
    if not _is_active_view(view) or view.change_count() != revision:
      return

    if view.get_regions(REGION_KEYS[depth]) != regions:
      if regions:
        view.add_regions(REGION_KEYS[depth], regions, scopes[depth], "", REGION_FLAGS)
      else:
        view.erase_regions(REGION_KEYS[depth])

    _set_status(view, "Painting", 81 + 18 * (depth + 1) // len(COLORS))
    yield REPAINT_STEP_DELAY

def _paint_string_pairs(entries: List[StringDelimiter], points_by_depth: PaintPoints, begin: int, end: int) -> None:
  depth: int = 0

  # ... ->> Matched strings alone contribute nesting depth; unmatched openings do not.
  for point, opening, matched, paintable in entries:
    if not matched:
      continue

    if opening:
      if begin <= point < end and paintable:
        points_by_depth[depth % len(COLORS)].append(point)
      depth += 1
    else:
      depth -= 1
      if begin <= point < end and paintable:
        points_by_depth[depth % len(COLORS)].append(point)

def _parse(view: sublime.View, cache: DocumentCache, revision: int, begin: int, end: int) -> RepaintSteps:
  closing_positions : Final[Dict[str, array[int]]]   = dict((quote, array(cast("Literal['I', 'Q']", cache.points.typecode))) for quote in set(QUOTE_MAP.values()))
  escaped           : bool                           = False
  filename          : Final[str]                     = (view.file_name() or "").lower() if hasattr(view, "file_name") else ""
  last_point        : int                            = -2
  line_ends         : Final[List[int]]               = []
  line_index        : int                            = 0
  line_starts       : Final[List[int]]               = [begin]
  newlines          : Final[array[int]]              = array(cast("Literal['I', 'Q']", cache.points.typecode))
  paint_text        : Final[str]                     = view.substr(sublime.Region(begin, end))
  paintable         : bool                           = False
  points_by_depth   : Final[PaintPoints]             = [[] for _ in COLORS]
  powershell        : bool                           = filename.endswith((".ps1", ".ps1xml", ".psd1", ".psm1", ".psrc", ".pssc")) or "powershell" in str(cache.syntax).lower()
  preprocessor      : Final[List[PreprocessorFrame]] = []
  preprocessor_style: str                            = ""
  quote             : Optional[str]                  = None
  stack             : DelimiterStack                 = []
  string_delimiters : List [StringDelimiter]         = []
  string_stack      : List [StringStackEntry]        = []
  syntax_name       : Final[str]                     = str(cache.syntax).replace("\\", "/").rsplit("/", 1)[-1].lower().replace(".sublime-syntax", "")

  # ... ->> Parse only the validated prefix; produce regions only in the bounded paint window
  for match in re.finditer("[\r\n]", paint_text):
    line_ends  .append(begin + match.start())
    line_starts.append(begin + match.end  ())

  line_ends.append(end)

  # ... ->> Select only languages with hash-prefixed conditional compilation directives
  #           Their branch spellings differ, but delimiter-stack reconciliation is shared
  if syntax_name == "haxe":
    preprocessor_style = "haxe"
  elif syntax_name == "swift":
    preprocessor_style = "swift"
  elif syntax_name in ("basic", "visual basic", "visual basic .net", "vb", "vb.net", "vbnet"):
    preprocessor_style = "vb"
  elif syntax_name in ("assembly", "c", "c#", "c++", "cg", "cuda", "f#", "fortran", "fsharp", "glsl", "hlsl", "metal", "objective c", "objective c++", "objective-c", "objective-c++", "opencl", "shaderlab"):
    preprocessor_style = "cpp"

  if not preprocessor_style and hasattr(view, "match_selector"):
    for selector, style in (("source.haxe, source.hx", "haxe"), ("source.swift", "swift"), ("source.vb, source.vbnet", "vb"), ("source.c, source.c++, source.cs, source.objc, source.objc++, source.cuda, source.glsl, source.hlsl, source.metal, source.opencl, source.fortran, source.fsharp, source.fs, source.assembly", "cpp")):
      try:
        if view.match_selector(0, selector):
          preprocessor_style = style
          break
      except Exception:
        pass

  if not preprocessor_style and not cache.syntax:
    if filename.endswith(".hx"):
      preprocessor_style = "haxe"
    elif filename.endswith(".swift"):
      preprocessor_style = "swift"
    elif filename.endswith(".vb"):
      preprocessor_style = "vb"
    elif filename.endswith((".c", ".c++", ".cc", ".cl", ".cpp", ".cs", ".cu", ".cuh", ".cxx", ".f", ".f03", ".f08", ".f90", ".f95", ".for", ".fs", ".fsi", ".fsx", ".fx", ".glsl", ".h", ".h++", ".hh", ".hlsl", ".hpp", ".hxx", ".inl", ".ipp", ".metal", ".mm", ".tpp", ".vert", ".frag", ".geom", ".comp")):
      preprocessor_style = "cpp"

  # ... ->> Syntax modes and embedded PowerShell are recognised independently of extensions
  if not powershell and hasattr(view, "match_selector"):
    try:
      powershell = bool(view.match_selector(min(begin, max(0, view.size() - 1)), "source.powershell"))
    except Exception:
      pass

  for index, point in enumerate(cache.points):
    token: str

    # ...
    if point >= end:
      break

    if index and (index & (CHUNK_SIZE - 1)) == 0:
      yield REPAINT_STEP_DELAY

    token = TOKEN_CHARACTERS[cache.codes[index] & 0xFF]

    if point != last_point + 1:
      escaped = False

    last_point = point

    if token == "\\":
      escaped = not escaped
      continue

    if token == "\n" or token == "\r":
      newlines.append(point)

    if not escaped and token in closing_positions:
      closing_positions[token].append(point)

    escaped = False

  escaped    = False
  last_point = -2
  _set_status(view, "Parsing", 10)

  for index, point in enumerate(cache.points):
    opening: Optional[str]
    token  : str

    # ...
    if point >= end:
      break

    if index and (index & (CHUNK_SIZE - 1)) == 0:
      _set_status(view, "Parsing", 10 + 70 * point // max(1, end))
      yield REPAINT_STEP_DELAY

    token = TOKEN_CHARACTERS[cache.codes[index] & 0xFF]

    if point != last_point + 1:
      escaped = False

    last_point = point
    paintable  = False

    if begin <= point < end:
      while line_index + 1 < len(line_starts) and line_starts[line_index + 1] <= point:
        line_index += 1

      paintable = line_ends[line_index] - line_starts[line_index] < SYNTAX_HIGHLIGHT_LIMIT

    if token == "\n" or token == "\r":
      if quote in SINGLE_LINE_QUOTE_MAP:
        _paint_string_pairs(string_delimiters, points_by_depth, begin, end)

        quote             = None
        string_delimiters = []
        string_stack      = []

      escaped = False
      continue

    if token == "\\":
      escaped = not escaped
      continue

    if powershell and token == "`" and not escaped and quote != "`" and point + 1 < end and view.substr(point + 1) in QUOTE_MAP and (quote is not None or not closing_positions.get("`") or bisect.bisect_right(closing_positions["`"], point) >= len(closing_positions["`"])):
      escaped = True
      continue

    if escaped:
      escaped = False
      continue

    if preprocessor_style and token == "#" and quote is None:
      line: sublime.Region = view.line(point)

      # ...
      if not view.substr(sublime.Region(line.begin(), point)).strip() and not view.substr(sublime.Region(max(0, line.begin() - 3), line.begin())).endswith(("\\\n", "\\\r\n")):
        directive_match: Optional[Match[str]] = PREPROCESSOR_PATTERNS[preprocessor_style].match(view.substr(sublime.Region(point, min(point + 32, line.end()))))

        # ...
        if directive_match is not None:
          directive: str = directive_match.group(1).lower().replace(" ", "").replace("\t", "")

          # ...
          if directive in ("if", "ifdef", "ifndef"):
            preprocessor.append((stack[:], None, False, False)) # ->> Nested conditionals independently save the delimiter stack on entry
          elif preprocessor:
            base, previous, divergent, has_else = preprocessor[-1]

            if directive in ("elif", "elifdef", "elifndef", "elseif", "else") and not has_else:
              divergent        = divergent or (previous is not None and previous != stack)
              previous         = stack[:] if previous is None else previous
              preprocessor[-1] = (base, previous, divergent, directive == "else")
              stack            = base[:]
            elif directive in ("endif", "end"): # ->> An absent `#else` never invents an empty alternate branch, one explicit branch carries forward, and multiple branches must agree
              preprocessor.pop()

              if divergent or (previous is not None and previous != stack):
                stack = base[:]
              elif previous is not None:
                stack = previous[:]

          continue

    if quote is not None:
      if token == QUOTE_MAP[quote]:
        _paint_string_pairs(string_delimiters, points_by_depth, begin, end)

        quote             = None
        string_delimiters = []
        string_stack      = []

        continue

      if token in DELIMITER_SET:
        opening: Optional[str] = DELIMITER_MAP.get(token)

        # ...
        if opening is None:
          string_stack     .append((token, len(string_delimiters)))
          string_delimiters.append([point, True, False, paintable])
        elif string_stack and string_stack[-1][0] == opening:
          opening_index: int = string_stack.pop()[1]

          # ...
          string_delimiters[opening_index][2] = True
          string_delimiters.append([point, False, True, paintable])

      continue

    if token in QUOTE_MAP:
      if token in SINGLE_LINE_QUOTE_MAP:
        closers      : array[int] = closing_positions[QUOTE_MAP[token]]
        next_pos     : int        = bisect.bisect_right(closers, point)
        line_position: int        = bisect.bisect_left (newlines, point)
        line_limit   : int        = newlines[line_position] if line_position < len(newlines) else end

        # ...
        if next_pos == len(closers) or closers[next_pos] >= line_limit:
          continue

      quote             = token
      string_delimiters = []
      string_stack      = []

      continue

    if token not in DELIMITER_SET:
      continue

    opening = DELIMITER_MAP.get(token)

    if opening is None:
      if paintable:
        points_by_depth[len(stack) % len(COLORS)].append(point)
      stack.append(token)
    elif stack and stack[-1] == opening:
      if paintable:
        points_by_depth[(len(stack) - 1) % len(COLORS)].append(point)
      stack.pop()

  if quote is not None:
    _paint_string_pairs(string_delimiters, points_by_depth, begin, end)

  if _is_active_view(view) and view.change_count() == revision:
    yield from _paint(view, revision, points_by_depth)

def _poll_viewports() -> None:
  if not VIEWPORT_POLLING:
    return

  _prune_inactive()

  for window in sublime.windows():
    for group in range(window.num_groups()):
      view: Optional[sublime.View] = window.active_view_in_group(group)
      _schedule_repaint(view, 0)

  sublime.set_timeout_async(_poll_viewports, VIEWPORT_POLL_DELAY)

def _prune_inactive() -> None:
  active : Final[Set[int]] = set()
  buffers: Final[Set[int]] = set()

  # ... ->> Inactive views are always forgotten, including those never reaching “Ready”
  for window in sublime.windows():
    for group in range(window.num_groups()):
      view: Optional[sublime.View] = window.active_view_in_group(group)

      # ...
      if view is not None and _is_active_view(view):
        active .add(view.id       ())
        buffers.add(view.buffer_id())

  for view_id in set(DOCUMENT_CACHE) | set(DOCUMENT_VIEWPORT_CACHE) | set(PENDING_CHANGES) | set(REPAINT_JOBS):
    if view_id in active:
      continue

    DOCUMENT_CACHE         .pop(view_id, None)
    DOCUMENT_VIEWPORT_CACHE.pop(view_id, None)
    PENDING_CHANGES        .pop(view_id, None)
    REPAINT_JOBS           .pop(view_id, None)

    for window in sublime.windows():
      for view in window.views():
        if view.is_valid() and view.id() == view_id:
          view.erase_status(STATUS_KEY)

          for region_key in REGION_KEYS:
            view.erase_regions(region_key)

  for buffer_id in list(CHANGE_LISTENERS):
    if buffer_id not in buffers:
      try:
        CHANGE_LISTENERS.pop(buffer_id).detach()
      except Exception:
        pass

def _repaint(view: sublime.View, revision: int, visible_begin: int, visible_end: int, paint_begin: int, paint_end: int, layout: ViewportLayout) -> RepaintSteps:
  cache         : Optional[DocumentCache]            = DOCUMENT_CACHE.get(view.id())
  changes       : Final   [Optional[PendingChanges]] = PENDING_CHANGES.get(view.id())
  key_changed   : bool                               = False
  local         : bool                               = False
  location_known: bool
  modified      : bool
  old_paint     : Interval
  old_view      : Optional[ViewportCache]
  syntax        : Final   [Any] = view.settings().get("syntax")

  # ...
  if cache is None or cache.syntax != syntax:
    cache                     = DocumentCache(revision, syntax)
    DOCUMENT_CACHE[view.id()] = cache

  cache.ensure_position_capacity(view.size()) # ->> Size-based pessimistic promotion persists even if the document shrinks

  # ... ->> Read only the three-page window to measure its UTF-8 length accurately
  if cache.paint_window != (paint_begin, paint_end) or cache.revision != revision:
    cache.status_bytes = 0

    for position in range(paint_begin, paint_end, CHUNK_SIZE):
      cache.status_bytes += len(view.substr(sublime.Region(position, min(position + CHUNK_SIZE, paint_end))).encode("utf-8"))

  location_known = bool(changes and changes[0] == revision and cache.revision + 1 == revision and changes[1])
  modified       = cache.revision != revision
  old_paint      = cache.paint_window
  old_view       = cache.viewport

  if modified:
    if location_known and changes is not None and old_view is not None:
      local = all(old_view.begin <= begin <= finish <= old_view.end for begin, finish, _ in changes[1])

    if local and changes is not None and old_view is not None:
      lower        : int               = bisect.bisect_left(cache.points, old_view.begin)
      upper        : int               = bisect.bisect_left(cache.points, old_view.end)
      mapped_codes : Final[array[int]] = array("I")
      mapped_points: Final[array[int]] = array(cast("Literal['I', 'Q']", cache.points.typecode))
      delta        : Final[int]        = sum(len(replacement) - (finish - begin) for begin, finish, replacement in changes[1])

      # ... ->> The three-part chain leaves the prefix untouched, rebuilds the viewport child, and only shifts suffix positions when length changes
      for old_point, code in zip(cache.points[lower:upper], cache.codes[lower:upper]):
        point  : int  = old_point
        removed: bool = False

        # ...
        for begin, finish, replacement in changes[1]:
          if point >= finish:
            point += len(replacement) - (finish - begin)
          elif point >= begin:
            removed = True
            break

        if not removed:
          mapped_points.append(point)
          mapped_codes .append(code)

      if delta:
        cache.points[upper:] = array(cast("Literal['I', 'Q']", cache.points.typecode), (point + delta for point in cache.points[upper:]))

      cache.points[lower:upper] = mapped_points
      cache.codes [lower:upper] = mapped_codes
      cache.covered            += delta
    else:
      target_end    : int
      updated       : ViewportCache
      start         : Final[int]        = min(begin for begin, _, _ in changes[1]) if location_known and changes is not None else 0
      previous_start: Final[int]        = bisect.bisect_left(cache.points, start)
      old_points    : Final[array[int]] = cache.points[previous_start:]
      old_codes     : Final[array[int]] = cache.codes [previous_start:]

      # ... ->> Outside or ambiguous edits require rebuilding from the first edited point
      del cache.points[previous_start:]
      del cache.codes [previous_start:]
      cache.covered = min(start, cache.covered)

      # ... ->> Compare the rebuilt suffix with the previous revision; retain the prefix. A previously explored distant page must never expand the current scan
      target_end = paint_end

      if cache.covered < target_end:
        updated = yield from _encode(view, cache, cache.covered, target_end)
      else:
        updated = ViewportCache(cache.covered, target_end, revision, cast("Literal['I', 'Q']", cache.points.typecode))

      if not _is_active_view(view) or view.change_count() != revision:
        return

      cache.points.extend(updated.points)
      cache.codes .extend(updated.codes)
      cache.covered = max(cache.covered, target_end)

      if location_known and changes is not None:
        mapped: Final[List[PositionCode]] = []

        # ...
        for old_point, code in zip(old_points, old_codes):
          point  : int  = old_point
          removed: bool = False

          # ...
          for begin, finish, replacement in changes[1]:
            if point >= finish:
              point += len(replacement) - (finish - begin)
            elif point >= begin:
              removed = True
              break

          if not removed and point < target_end:
            mapped.append((point, code))

        key_changed = start < paint_end and mapped != list(zip(updated.points, updated.codes))
      else:
        key_changed = True

  # ... ->> Scrolling forward extends only to the current page-after boundary
  if cache.covered < paint_end:
    extension: ViewportCache = yield from _encode(view, cache, cache.covered, paint_end)

    # ...
    if not _is_active_view(view) or view.change_count() != revision:
      return

    cache.points.extend(extension.points)
    cache.codes .extend(extension.codes)

    cache.covered = paint_end

  if cache.viewport is None or modified or cache.viewport.begin != visible_begin or cache.viewport.end != visible_end or cache.viewport.layout != layout:
    lower: int
    upper: int
    child: Final[ViewportCache] = yield from _encode(view, cache, visible_begin, visible_end) # ->> A viewport move or edit recreates the entire small child cache

    # ...
    if not _is_active_view(view) or view.change_count() != revision:
      return

    lower = bisect.bisect_left(cache.points, visible_begin)
    upper = bisect.bisect_left(cache.points, visible_end)

    if cache.points[lower:upper] != child.points or cache.codes[lower:upper] != child.codes:
      key_changed = True

    # ... ->> The main chain is `[before range, child, after range]`. The backing arrays are shared; replacing the child never re-encodes preceding document text
    cache.points[lower:upper]          = child.points
    cache.codes [lower:upper]          = child.codes
    child.layout                       = layout
    cache.viewport                     = child
    DOCUMENT_VIEWPORT_CACHE[view.id()] = child

    if local and key_changed:
      lower: int = bisect.bisect_left(cache.points, visible_end)

      # ... ->> A changed comment/ quotation boundary can alter scopes after the viewport. Re-validate the adjacent page, but do not reconstruct the entire document
      del cache.points[lower:]
      del cache.codes [lower:]

      cache.covered = visible_end

      if paint_end > visible_end:
        extension: ViewportCache = yield from _encode(view, cache, visible_end, paint_end)

        # ...
        if not _is_active_view(view) or view.change_count() != revision:
          return

        cache.points.extend(extension.points)
        cache.codes .extend(extension.codes)

        cache.covered = paint_end

  lower: int = bisect.bisect_left(cache.points, cache.viewport.begin)
  upper: int = bisect.bisect_left(cache.points, cache.viewport.end)

  # ...
  cache.before = (0, lower)
  cache.after  = (upper, len(cache.points))

  cache.revision = revision
  PENDING_CHANGES.pop(view.id(), None)

  # ... ->> Unchanged significant tokens and an unchanged three-page paint window need neither the rainbow parser nor Sublime region updates
  if not key_changed and cache.ready and old_paint == (paint_begin, paint_end) and old_view is not None:
    cache.ready = True
    _set_status(view, "Ready", 100)

    return

  cache.ready = False
  yield from _parse(view, cache, revision, paint_begin, paint_end)

  if _is_active_view(view) and view.change_count() == revision:
    cache.paint_window = (paint_begin, paint_end)
    cache.ready        = True

    _set_status(view, "Ready", 100)

def _reset_all() -> None:
  DOCUMENT_CACHE         .clear()
  DOCUMENT_VIEWPORT_CACHE.clear()
  PENDING_CHANGES        .clear()
  REPAINT_JOBS           .clear()

  for listener in CHANGE_LISTENERS.values():
    try:
      listener.detach()
    except Exception:
      pass

  CHANGE_LISTENERS.clear()

  for window in sublime.windows():
    for view in window.views():
      if view.is_valid():
        view.erase_status(STATUS_KEY)
        for region_key in REGION_KEYS:
          view.erase_regions(region_key)

def _schedule_repaint(view: Optional[sublime.View], delay: int = REPAINT_DELAY, ensure_overlay: bool = False) -> None:
  cached       : Optional[DocumentCache]
  change_count : int
  extent       : LayoutPoint
  layout       : ViewportLayout
  paint_begin  : int
  paint_end    : int
  position     : LayoutPoint
  repaint      : RepaintSteps
  revision     : RepaintRevision
  visible      : sublime.Region
  visible_begin: int
  visible_end  : int

  # ...
  if view is None or not _is_active_view(view):
    return

  change_count  = view.change_count()
  cached        = DOCUMENT_CACHE.get(view.id())
  extent        = view.viewport_extent  ()
  position      = view.viewport_position()
  visible       = view.visible_region   ()
  visible_begin = max(visible.begin(), 0)
  visible_end   = min(visible.end  (), view.size())
  paint_begin   = max(min(visible_begin, view.layout_to_text((position[0],             max(position[1] - extent[1], 0)))), 0)
  paint_end     = min(max(visible_end,   view.layout_to_text((position[0] + extent[0], position[1] + 2 * extent[1]))),     view.size())
  layout        = (position, extent)
  revision      = (change_count, visible_begin, visible_end, paint_begin, paint_end, view.settings().get("syntax"), position, extent)

  if paint_end > BUFFER_CHARACTER_LIMIT:
    DOCUMENT_CACHE         .pop(view.id(), None)
    DOCUMENT_VIEWPORT_CACHE.pop(view.id(), None)
    PENDING_CHANGES        .pop(view.id(), None)
    REPAINT_JOBS           .pop(view.id(), None)
    view.erase_status(STATUS_KEY)

    return

  if ensure_overlay and int(sublime.version()) >= 3150:
    color_scheme: Final[object] = view.settings().get("color_scheme")

    # ...
    if isinstance(color_scheme, str) and color_scheme:
      background: Any = "#000000"

      # ...
      try:
        background = view.style().get("background", background)
      except Exception:
        pass
      else:
        content           : str
        directory         : Final[str]                     = os.path.join    (sublime.packages_path(), "User", "Color Schemes", PACKAGE_NAME)
        filename          : Final[str]                     = os.path.splitext(color_scheme.replace("\\", "/").rsplit("/", 1)[-1])[0] + ".sublime-color-scheme"
        nearest_background: Any                            = background
        path              : Final   [str]                  = os.path.join(directory, filename)
        previous_text     : Optional[str]                  = None
        rules             : Final   [List[Dict[str, str]]] = []

        # ...
        if isinstance(background, str) and len(background) == 7 and background.startswith("#"):
          try:
            value: Final[int] = int(background[1:], 16)
            red  : Final[int] = (value >> 16) & 0xFF
            nearest_background = "#" + hex(red + 1 if red < 255 else red - 1)[2:].upper().zfill(2) + background[3:]
          except ValueError:
            nearest_background = "#000001"
        elif not isinstance(background, str):
          nearest_background = "#000001"

        for depth, foreground in enumerate(COLORS):
          rules.append({"background": nearest_background, "foreground": foreground, "name": "Polychrome depth " + str(depth + 1), "scope": POLYCHROME_SCOPES[depth]})

        content = json.dumps({"name": "Polychrome generated overlay", "rules": rules}, indent=2, sort_keys=True) + "\n"

        try:
          with io.open(path, "r", encoding="utf-8") as source_file:
            previous_text = source_file.read()
        except (IOError, OSError):
          pass

        if previous_text != content:
          try:
            if not os.path.isdir(directory):
              os.makedirs(directory)
            with io.open(path, "w", encoding="utf-8") as destination_file:
              destination_file.write(content)
            delay = max(delay, 120)
          except (IOError, OSError):
            pass

  if int(sublime.version()) >= 4081 and hasattr(sublime_plugin, "TextChangeListener") and view.buffer_id() not in CHANGE_LISTENERS:
    try:
      buffer  : Final[sublime.Buffer] = view.buffer()
      listener: PolychromeTextChangeListener

      # ...
      listener = PolychromeTextChangeListener()
      listener.attach(buffer)
      CHANGE_LISTENERS[view.buffer_id()] = listener
    except Exception:
      pass

  if cached is not None and cached.ready and cached.revision == change_count and cached.syntax == revision[5] and cached.viewport is not None and (cached.viewport.begin, cached.viewport.end) == (visible_begin, visible_end) and cached.paint_window == (paint_begin, paint_end) and cached.viewport.layout == layout and (cached.points.typecode == "Q" or view.size() <= POSITION_LIMIT):
    return

  if view.id() in REPAINT_JOBS and REPAINT_JOBS[view.id()][:8] == revision:
    return

  repaint                 = _repaint(view, change_count, visible_begin, visible_end, paint_begin, paint_end, layout)
  REPAINT_JOBS[view.id()] = revision + (repaint, )

  _set_status(view, "Queued", 1)

  def step() -> None:
    if REPAINT_JOBS.get(view.id()) != revision + (repaint,):
      return

    if not _is_active_view(view) or view.change_count() != change_count:
      REPAINT_JOBS.pop(view.id(), None)
      return

    try:
      wait: Final[int] = next(repaint)
    except StopIteration:
      incomplete: Optional[DocumentCache]

      # ...
      REPAINT_JOBS.pop(view.id(), None)
      incomplete = DOCUMENT_CACHE.get(view.id())

      if incomplete is not None and not incomplete.ready:
        DOCUMENT_CACHE         .pop(view.id(), None)
        DOCUMENT_VIEWPORT_CACHE.pop(view.id(), None)
        PENDING_CHANGES        .pop(view.id(), None)

      return
    sublime.set_timeout_async(step, wait)

  sublime.set_timeout_async(step, delay)

def _set_status(view: sublime.View, action: str, progress: int, processed: Optional[int] = None, total: Optional[int] = None) -> None:
  cache    : Final[Optional[DocumentCache]] = DOCUMENT_CACHE.get(view.id())
  formatted: Final[List    [str]]           = []
  status   : str
  units    : Final[Tuple[str, ...]] = ("bytes", "KB", "MB", "GB", "TB")

  # ... ->> Progress sizes describe the three-page paint window, never the whole file. The total is measured in UTF-8 bytes without reading beyond that window
  if total is None:
    total = cache.status_bytes if cache is not None else 0

  if processed is None:
    processed = total * max(0, min(progress, 100)) // 100

  for amount in (max(0, min(processed, total)), max(0, total)):
    scaled: float = float(amount)
    unit  : str   = units[0]

    # ...
    for candidate in units[1:]:
      if scaled < 1024.0:
        break

      scaled /= 1024.0
      unit    = candidate

    formatted.append((str(int(scaled)) if unit == "bytes" else ("%.1f" % scaled).rstrip("0").rstrip(".")) + " " + unit)

  status = PACKAGE_NAME + ": " + action + " (" + str(progress) + "% · " + formatted[0] + " / " + formatted[1] + ")"

  if view.get_status(STATUS_KEY) != status:
    view.set_status(STATUS_KEY, status)

# Main
def plugin_loaded() -> None:
  global VIEWPORT_POLLING

  path   : Final   [str] = os.path.join(sublime.packages_path(), "User", "Polychrome.sublime-commands")
  content: Final   [str] = json.dumps([{"caption": "Polychrome: Repaint", "command": "polychrome_repaint"}], indent=2, sort_keys=True) + "\n"
  current: Optional[str] = None

  # ... ->> Generate rather than bundle the Command Palette entry
  try:
    with io.open(path, "r", encoding="utf-8") as source_file:
      current = source_file.read()
  except (IOError, OSError):
    pass

  if current != content:
    try:
      if not os.path.isdir(os.path.dirname(path)):
        os.makedirs(os.path.dirname(path))

      with io.open(path, "w", encoding="utf-8") as destination_file:
        destination_file.write(content)
    except (IOError, OSError):
      pass

  for window in sublime.windows():
    for group in range(window.num_groups()):
      _schedule_repaint(window.active_view_in_group(group), 0, True)

  if not VIEWPORT_POLLING:
    VIEWPORT_POLLING = True
    sublime.set_timeout_async(_poll_viewports, VIEWPORT_POLL_DELAY)

def plugin_unloaded() -> None:
  global VIEWPORT_POLLING

  # ...
  VIEWPORT_POLLING = False
  _reset_all()
