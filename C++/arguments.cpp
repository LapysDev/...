#include <climits>  // --> INT_MAX, UINT_MAX
#include <cstddef>  // --> NULL; ::std::size_t
#include <cstdio>   // --> ::std::printf(…)
#include <cstdlib>  // --> EXIT_FAILURE, EXIT_SUCCESS; __argc, __argv, __wargv
#include <cstring>  // --> ::std::memcpy(…), ::std::memset(…), ::std::strlen(…)
#include <iso646.h> // --> and, not, or
#include <utility>  // --> ::std::pair
#if defined _WIN32
# include <windows.h> // --> CP_ACP, CP_UTF8, WC_ERR_INVALID_CHARS; ::DWORD, ::HMODULE, ::LPCCH, ::LPBOOL, ::LPSTR, ::LPWSTR; ::GetCommandLineA(…), ::GetCommandLineW(…), ::GetModuleFileNameA(…), ::GetModuleFileNameW(…), ::LocalFree(…), ::MultiByteToWideChar(…), ::WideCharToMultiByte(…)
#   include <shellapi.h> // --> ::CommandLineToArgvW(…)
# if defined _MSC_VER
#   pragma comment(lib, "kernel32.lib")
#   pragma comment(lib, "shell32.lib")
# endif
#elif defined __APPLE__
# include <crt_externs.h> // --> ::_NSGetArgc(…), ::_NSGetArgv(…)
# include <mach-o/dyld.h> // --> ::_NSGetExecutablePath(…)
# include <stdint.h>      // --> UINT32_MAX; ::uint32_t
# include <wordexp.h>     // --> WRDE_NOCMD, WRDE_NOSPACE, WRDE_UNDEF; ::wordexp_t; ::wordexp(…), ::wordfree(…)
#elif defined __FreeBSD__
# include <sys/sysctl.h>    // --> CTL_KERN, KERN_PROC, KERN_PROC_ARGS, KERN_PROC_PATHNAME; ::sysctl(…)
# include <sys/syslimits.h> // --> ARG_MAX
# include <sys/types.h>     //
# include <wordexp.h>       // --> WRDE_NOCMD, WRDE_NOSPACE, WRDE_UNDEF; ::wordexp_t; ::wordexp(…), ::wordfree(…)
#elif defined __ANDROID__ or defined __linux__ or defined __unix__
# include <cerrno>   // --> EINTR; errno
# include <fcntl.h>  // --> O_CLOEXEC, O_RDONLY; ::open(…)
# include <unistd.h> // --> ::ssize_t; ::close(…), ::read(…), ::readlink(…)
# if not defined __ANDROID__ and defined __linux__
#   include <wordexp.h> // --> WRDE_NOCMD, WRDE_NOSPACE, WRDE_UNDEF; ::wordexp_t; ::wordexp(…), ::wordfree(…)
# endif
#endif

/* ... */
#if defined _WIN32
  static ::std::size_t const COMMAND_LINE_MAXIMUM = 32768u; // ->> `::CreateProcessW(…)` UTF-16 code units NUL-terminated limit
#elif defined __FreeBSD__
  static ::std::size_t const COMMAND_LINE_ARGUMENT_MAXIMUM = ARG_MAX; // ->> `::exec(…)` argument limit --> 0 == ::sysctl(int[] {CTL_KERN, KERN_ARGMAX}, 2zu, &int maximum, &length = sizeof(int), (void*) NULL, 0u) ? length == sizeof(int) and maximum > 0 : false
#elif defined __ANDROID__ or defined __linux__ or defined __unix__
  static ::std::size_t const COMMAND_LINE_CHUNK_SIZE = 4096u;
#endif

/* ... */
struct vector /* final */ {
  enum next /* : signed char */ {
    ERROR_ARGUMENT = -1,
    NEXT_ARGUMENT  = +1,
    NO_ARGUMENT    =  0
  };

  enum source /* : unsigned char */ {
    C,                // ->> C runtime argument vector `argv`
    EMULATE_POSIX,    // ->> Preferred: POSIX-style command-line tokenizer
    EMULATE_UCRT,     // ->> Windows UCRT    parser
    EMULATE_WINSHELL, // ->> Windows Shell32 parser
    FREEBSD,          // ->> `::sysctl(…)`        command-line arguments snapshot
    POSIX,            // ->> `/proc/self/cmdline` command-line arguments
    UCRT,             // ->> C runtime `__argv` (or `__wargv`)
    WINSHELL,         // --> ::CommandLineToArgvW(…)
    WORD_EXP          // --> ::wordexp(…)
  };

  /* ... */
  ::std::size_t       index;
  enum vector::source source;
  union {
    struct /* final */ { char text[32768u]; ::std::size_t offset; } emulation;
    #if defined _WIN32
      union {
        union              { wchar_t **wide; char **narrow; }                                                                                                                                 runtime; // --> __argv; __wargv
        struct /* final */ { union { wchar_t /* const */ *text, **value; }; int count; union { struct /* final */ { wchar_t buffer[COMMAND_LINE_MAXIMUM]; } commandLine, executablePath; }; } shell;   // --> ::GetCommandLineW() == L"A" … L"B", ::CommandLineToArgvW(wchar_t*[], &int); …
      } native;
    #elif defined __APPLE__
      struct /* final */ { char **value; unsigned count; } native;    // --> *::_NSGetArgv(), *::_NSGetArgc()
      ::wordexp_t                                          expansion; //
    #elif defined __FreeBSD__ // ->> Otherwise uses `proc/self/cmdline` fallback
      struct /* final */ { char value[COMMAND_LINE_ARGUMENT_MAXIMUM]; ::std::size_t length, offset; } native;    // --> ::sysctl(…, …, char[], &size_t, …, …) == "A" "\0" "B" "\0"; …
      ::wordexp_t                                                                                     expansion; //
    #elif defined __ANDROID__ or defined __linux__ or defined __unix__
      struct /* final */ { unsigned char buffer[COMMAND_LINE_CHUNK_SIZE]; ::std::size_t bufferLength, offset; int descriptor; } native; // --> ::read(::open("/proc/self/cmdline", …), &unsigned char[], …)
      #if not defined __ANDROID__                                                                                                       //
        ::wordexp_t expansion;                                                                                                          //
      #endif                                                                                                                            //
    #endif
  };

  /* ... */
  bool begin(enum vector::source const method, char const commandLine[] = NULL, wchar_t const commandLineUnicode[] = NULL) /* noexcept */ {
    (void) commandLineUnicode;

    this -> index  = 0u;
    this -> source = method;

    switch (this -> source) {
      case vector::EMULATE_POSIX: {
        if (NULL == commandLine or ::std::strlen(commandLine) >= sizeof this -> emulation.text / sizeof(char))
        return false;

        this -> emulation.offset = 0u;
        (void) ::std::memcpy(this -> emulation.text, commandLine, ::std::strlen(commandLine) + 1u);
      } return true;
      #if defined _WIN32
        case vector::UCRT: {
          if      (NULL != __wargv) this -> native.runtime.wide   = __wargv;
          else if (NULL != __argv)  this -> native.runtime.narrow = __argv;
          else                      return false;
        } return __argc >= 0;

        case vector::EMULATE_UCRT:
        case vector::EMULATE_WINSHELL:
        case vector::WINSHELL: {
          this -> native.shell.count = 0;
          this -> native.shell.text  = NULL;

          // ... --> .shell.text = …;
          if (NULL == this -> native.shell.text)
          if (NULL != commandLineUnicode) {
            this -> native.shell.text = const_cast<wchar_t*>(commandLineUnicode);
          }

          if (NULL == this -> native.shell.text)
          if (NULL != commandLine) {
            if (0 == ::MultiByteToWideChar(CP_ACP, 0u, commandLine, -1, this -> native.shell.commandLine.buffer, static_cast<int>(COMMAND_LINE_MAXIMUM)))
            return false;

            this -> native.shell.text = this -> native.shell.commandLine.buffer;
          }

          if (NULL == this -> native.shell.text) {
            ::LPWSTR const text = ::GetCommandLineW();
            this -> native.shell.text = text;
          }

          if (NULL == this -> native.shell.text) {
            ::LPSTR const text = ::GetCommandLineA();

            // ...
            if (NULL == text or 0 == ::MultiByteToWideChar(CP_ACP, 0u, text, -1, this -> native.shell.commandLine.buffer, static_cast<int>(COMMAND_LINE_MAXIMUM)))
            return false;

            this -> native.shell.text = this -> native.shell.commandLine.buffer;
          }

          // ... --> .shell.value = …;
          if (vector::WINSHELL == this -> source) {
            this -> native.shell.value = ::CommandLineToArgvW(this -> native.shell.text, &this -> native.shell.count); // --> ::LocalAlloc(LMEM_FIXED, …)
            return NULL != this -> native.shell.value;
          }
        } return true;
      #elif defined __APPLE__
        case vector::C: {
          if (*::_NSGetArgc() < 0)
          return false;

          this -> native.count = *::_NSGetArgc();
          this -> native.value = *::_NSGetArgv();
        } return NULL != this -> native.value;
      #elif defined __FreeBSD__
        case vector::FREEBSD: {
          int const managementInformationBase[] = {CTL_KERN, KERN_PROC, KERN_PROC_ARGS, -1};

          // ...
          this -> native.length = sizeof this -> native.value;
          this -> native.offset = 0u;

          return 0 == ::sysctl(managementInformationBase, sizeof managementInformationBase / sizeof(int), this -> native.value, &this -> native.length, static_cast<void*>(NULL), 0u);
        } return true;
      #elif defined __ANDROID__ or defined __linux__ or defined __unix__
        case vector::POSIX: {
          this -> native.bufferLength = 0u;
          this -> native.descriptor   = ::open("/proc/self/cmdline", /* O_CLOEXEC | */ O_RDONLY);
          this -> native.offset       = 0u;
        } return this -> native.descriptor != -1;
      #endif
      #if defined __APPLE__ or defined __FreeBSD__ or (defined __linux__ and not defined __ANDROID__)
        case vector::WORD_EXP: {
          if (NULL == commandLine)
          return false;

          switch (::wordexp(commandLine, static_cast< ::wordexp_t*>(::std::memset(&this -> expansion, 0x00u, sizeof this -> expansion)), /* WRDE_SHOWERR | */ WRDE_NOCMD | WRDE_UNDEF)) {
            case 0: /* Do nothing… */                                              break;
            case WRDE_NOSPACE: (void) ::wordfree(&this -> expansion);              return false;
            default: /* --> WRDE_BADCHAR, WRDE_BADVAL, WRDE_CMDSUB, WRDE_SYNTAX */ return false;
          }
        } return true;
      #endif
      default:;
    }

    return false;
  }

  static int countof(enum vector::source const method, char const commandLine[] = NULL, wchar_t const commandLineUnicode[] = NULL) /* noexcept */ {
    struct vector     arguments = {};
    unsigned          count     = 0u;
    enum vector::next status    = vector::NO_ARGUMENT;

    // ...
    if (arguments.begin(method, commandLine, commandLineUnicode)) {
      for (; vector::NEXT_ARGUMENT == (status = arguments.next(NULL, 0u, NULL)); ++count)
      if (INT_MAX == static_cast<signed>(count)) {
        status = vector::ERROR_ARGUMENT;
        break;
      }

      arguments.end();

      if (vector::NO_ARGUMENT == status)
      return static_cast<signed>(count);
    }

    return -1;
  }

  void end() /* noexcept */ {
    switch (this -> source) {
      #if defined _WIN32
        case vector::WINSHELL: (void) ::LocalFree(this -> native.shell.value); this -> native.shell.value = NULL; break;
      #elif (defined __ANDROID__ or defined __linux__ or defined __unix__) and not (defined __APPLE__ or defined __FreeBSD__)
        case vector::POSIX: if (this -> native.descriptor != -1) { (void) ::close(this -> native.descriptor); /* ->> Otherwise sets `EBADF == errno` */ } this -> native.descriptor = -1; break;
      #endif
      #if defined __APPLE__ or defined __FreeBSD__ or (defined __linux__ and not defined __ANDROID__)
        case vector::WORD_EXP: (void) ::wordfree(&this -> expansion); break;
      #endif
      default:;
    }
  }

  static bool executableof(char executable[], ::std::size_t const capacity) /* noexcept */ {
    #if defined _WIN32
      wchar_t path[COMMAND_LINE_MAXIMUM];
      ::DWORD pathLength = ::GetModuleFileNameW(static_cast< ::HMODULE>(NULL), path, static_cast< ::DWORD>(COMMAND_LINE_MAXIMUM));

      // ...
      if (COMMAND_LINE_MAXIMUM > pathLength and 0u != pathLength)
      return INT_MAX >= capacity and 0 != ::WideCharToMultiByte(CP_UTF8, WC_ERR_INVALID_CHARS, path, -1, executable, static_cast<int>(capacity), static_cast< ::LPCCH>(NULL), static_cast< ::LPBOOL>(NULL));

      if (capacity <= static_cast< ::DWORD>(-1)) /* --> DWORD_MAX */ {
        pathLength = ::GetModuleFileNameA(static_cast< ::HMODULE>(NULL), executable, static_cast< ::DWORD>(capacity)); // ->> ANSI is otherwise in the active code page, not Unicode
        return capacity > pathLength and 0u != pathLength;
      }
    #elif defined __APPLE__
      if (UINT32_MAX >= capacity) /* --> UINT_MAX */ {
        uint32_t _ = capacity; // --> unsigned int
        return 0 == ::_NSGetExecutablePath(output, &_);
      }
    #elif defined __FreeBSD__
      ::std::size_t length                      = capacity;
      int const     managementInformationBase[] = {CTL_KERN, KERN_PROC, KERN_PROC_PATHNAME, -1};

      // ...
      if (0 == ::sysctl(managementInformationBase, sizeof managementInformationBase / sizeof(int), executable, &length, static_cast<void*>(NULL), 0u))
      return capacity >= length and length > 0u and '\0' == executable[length - 1u];
    #elif defined __ANDROID__ or defined __linux__ or defined __unix__
      ::ssize_t const length = ::readlink("/proc/self/exe", executable, capacity);

      if (capacity > static_cast< ::std::size_t>(length) and length > 0) {
        executable[length] = '\0';
        return true;
      }
    #endif

    return false;
  }

  #if 0
  enum vector::next next(char argument[], ::std::size_t const capacity, ::std::size_t* const length = NULL) /* noexcept */ {
    ::std::size_t &argumentLength = NULL != length ? *length : const_cast< ::std::size_t&>(static_cast< ::std::pair< ::std::size_t, bool> const&>(::std::pair< ::std::size_t, bool>()).first);

    // ...
    switch (this -> source) {
      case vector::EMULATE_POSIX: {
        bool                                                                  commandLineArgumentStarted = false;
        ::std::size_t                                                         index                      = this -> emulation.offset;
        enum /* : unsigned char */ { UNQUOTED, SINGLE_QUOTED, DOUBLE_QUOTED } state                      = UNQUOTED;

        // ->> Quotation state is local to each argument
        while (true) {
          bool isCharacter = true;

          // ... ->> Ended by NUL terminator; Empty quoted arguments (e.g. `""` or `''`) still counts as a started argument
          if ('\0' == this -> emulation.text[index]) {
            if      (DOUBLE_QUOTED == state or SINGLE_QUOTED == state) return vector::ERROR_ARGUMENT;
            else if (not commandLineArgumentStarted)                   return vector::NO_ARGUMENT;
            else                                                       break;
          }

          // ... ->> Ended by non-delimited whitespace
          if (commandLineArgumentStarted and UNQUOTED == state)
          if (this -> emulation.text[index] == ' ' or this -> emulation.text[index] == '\t') {
            index++; // ->> Future `.next(…)` skips remaining whitespace
            break;
          }

          // ...
          switch (state) {
            case DOUBLE_QUOTED: switch (this -> emulation.text[index + 0u]) {
              case '\\': switch (this -> emulation.text[index + 1u]) {
                case '\0':                                return vector::ERROR_ARGUMENT;
                case '\n':                                index += 2u; isCharacter = false; break;
                case '\"': case '$': case '\\': case '`': index++;                          break;
              } break;
              case '\"': index++; isCharacter = false; state = UNQUOTED;
            } break;

            case SINGLE_QUOTED: switch (this -> emulation.text[index + 0u]) {
              case '\'': ++index; isCharacter = false; state = UNQUOTED;
            } break;

            case UNQUOTED: switch (this -> emulation.text[index + 0u]) {
              case '\\': switch (this -> emulation.text[index + 1u]) {
                case '\0': return vector::ERROR_ARGUMENT;
                case '\n': index += 2u; isCharacter = false; break;
                default:   index++;
              } break;
              case ' ': case '\t':                                    index++; isCharacter = false; break;
              case '\'': case '"': commandLineArgumentStarted = true; index++; isCharacter = false; state = this -> emulation.text[index] == '\'' ? SINGLE_QUOTED : this -> emulation.text[index] == '\"' ? DOUBLE_QUOTED : UNQUOTED;
            } break;
          }

          if (isCharacter) {
            if (NULL != argument and argumentLength < capacity)
              argument[argumentLength] = this -> emulation.text[index];

            argumentLength++;
            commandLineArgumentStarted = true;
            index++;
          }
        }

        if (NULL != argument and argumentLength >= capacity)
        return vector::ERROR_ARGUMENT;

        if (NULL != argument)
          argument[argumentLength] = '\0';

        // ...
        this -> emulation.offset = index;
        this -> index++;
      } return vector::NEXT_ARGUMENT;
      #if defined _WIN32
        case vector::EMULATE_UCRT:
        case vector::EMULATE_WINSHELL: /* ->> Quotation state may be carried between arguments */ {
          union { struct /* final */ { wchar_t buffer[COMMAND_LINE_MAXIMUM]; } commandLineArgument, executablePath; };
          ::std::size_t index             = 0u;
          bool          isDelimiterQuoted = false;
          unsigned      quoteCount        = 0u;

          // ... ->> Empty command-line
          if (0u == this -> index and L'\0' == this -> native.shell.text[index]) {
            ::DWORD executablePathLength = ::GetModuleFileNameW(static_cast< ::HMODULE>(NULL), executablePath.buffer, static_cast< ::DWORD>(COMMAND_LINE_MAXIMUM));

            // ... --> executablePath = …
            if (COMMAND_LINE_MAXIMUM <= executablePathLength or 0u == executablePathLength) {
              char path[COMMAND_LINE_MAXIMUM];

              // ...
              executablePathLength = ::GetModuleFileNameA(static_cast< ::HMODULE>(NULL), path, static_cast< ::DWORD>(COMMAND_LINE_MAXIMUM));

              if (COMMAND_LINE_MAXIMUM <= executablePathLength or 0u == executablePathLength or 0 == ::MultiByteToWideChar(CP_ACP, 0u, path, -1, executablePath.buffer, static_cast<int>(COMMAND_LINE_MAXIMUM)))
              return vector::ERROR_ARGUMENT;
            }

            // ...
            switch (this -> source) {
              case vector::EMULATE_UCRT: // ->> Continue as if empty command-line is executable path
                this -> native.shell.text = static_cast<wchar_t*>(::std::memcpy(this -> native.shell.executablePath.buffer, executablePath.buffer, sizeof(wchar_t[COMMAND_LINE_MAXIMUM])));
                break;

              case vector::EMULATE_WINSHELL: /* ->> Return `argv[0]` as executable path */ {
                if (NULL != argument and (INT_MAX < capacity or 0u == capacity or 0 == ::WideCharToMultiByte(CP_UTF8, WC_ERR_INVALID_CHARS, executablePath.buffer, -1, argument, static_cast<int>(capacity), static_cast< ::LPCCH>(NULL), static_cast< ::LPBOOL>(NULL))))
                return vector::ERROR_ARGUMENT;

                ++this -> index;
              } return vector::NEXT_ARGUMENT;

              default:;
            }
          }

          // ... ->> Successive arguments ignore leading whitespace
          if (this -> index) {
            while (this -> native.shell.text[index] == L' ' or this -> native.shell.text[index] == L'\t')
            ++index;

            if (L'\0' == this -> native.shell.text[index]) // ->> Ended prematurely
            return vector::NO_ARGUMENT;
          }

          // ->> First argument is the executable path
          if (0u == this -> index)
          switch (this -> source) {
            case vector::EMULATE_UCRT: {
              while (L'\0' != this -> native.shell.text[index]) {
                if      ((this -> native.shell.text[index] == L'"'))                                                                        { index++; isDelimiterQuoted = not isDelimiterQuoted; } // ->> Double-quote `"` delimiters are themselves not copied
                else if ((this -> native.shell.text[index] == L' ' or this -> native.shell.text[index] == L'\t') and not isDelimiterQuoted) break;                                                  // ->> Ended by unquoted whitespace
                else if (COMMAND_LINE_MAXIMUM - 1u <= argumentLength)                                                                       return vector::ERROR_ARGUMENT;
                else                                                                                                                        commandLineArgument.buffer[argumentLength++] = this -> native.shell.text[index++];
              }
            } break;

            case vector::EMULATE_WINSHELL: {
              if (this -> native.shell.text[index] == L'"') /* ->> Begun by double-quote `"` delimiter */ {
                index++; // ->> Double-quote `"` delimiters are themselves not copied

                while (L'\0' != this -> native.shell.text[index]) {
                  if      (this -> native.shell.text[index] == L'"')    break; // ->> Ended by double-quote `"` delimiter
                  else if (COMMAND_LINE_MAXIMUM - 1u <= argumentLength) return vector::ERROR_ARGUMENT;
                  else                                                  commandLineArgument.buffer[argumentLength++] = this -> native.shell.text[index++];
                }

                index += this -> native.shell.text[index] == L'"'; // ->> Double-quote `"` delimiters are themselves not copied
              }

              else while (L'\0' != this -> native.shell.text[index]) {
                if      (this -> native.shell.text[index] == L' ' or this -> native.shell.text[index] == L'\t') break; // ->> Ended by unquoted whitespace
                else if (COMMAND_LINE_MAXIMUM - 1u <= argumentLength)                                           return vector::ERROR_ARGUMENT;
                else                                                                                            commandLineArgument.buffer[argumentLength++] = this -> native.shell.text[index++];
              }
            } break;

            default:;
          }

          else // ->> remaining arguments
          switch (this -> source) {
            case vector::EMULATE_UCRT: {
              unsigned escapeCount     = 0u;
              bool     isLiteralQuoted = true;

              // ...
              while (L'\0' != this -> native.shell.text[index]) {
                // ... ->> Count consecutive backslash `\` escapes before double-quote `"` delimiters
                while (this -> native.shell.text[index] == L'\\') {
                  ++escapeCount;
                  ++index;
                }

                // ... ->> Odd number of escapes deactivate double-quote `"` delimiters
                if (this -> native.shell.text[index + 0u] == L'"') {
                  if (0u == escapeCount % 2u) {
                    if (this -> native.shell.text[index + 1u] == L'"' and isDelimiterQuoted) ++index; // ->> Skip the first double-quote `"` delimiter for literal double quote `""` sequences
                    else { isDelimiterQuoted = not isDelimiterQuoted; isLiteralQuoted = false; }
                  }

                  escapeCount /= 2u; // ->> Backslash `\` pairs preceding double-quotes `"` collapse into single literal backslashes e.g. `\"` becomes `"` and `\\"` becomes `\`
                }

                // ... ->> Consecutive backslash `\` pairs contribute half as many literal backslashes
                for (unsigned escapeIndex = 0u; escapeCount / 1u != escapeIndex; ++escapeIndex) {
                  if (COMMAND_LINE_MAXIMUM - 1u <= argumentLength)
                  return vector::ERROR_ARGUMENT;

                  commandLineArgument.buffer[argumentLength++] = L'\\';
                }

                // ... ->> Outside double-quote `"` delimited —
                if ((L'\0' == this -> native.shell.text[index]))                                                                       break; // — ended by NUL
                if ((this -> native.shell.text[index] == L' ' or this -> native.shell.text[index] == L'\t') and not isDelimiterQuoted) break; // — ended by whitespace

                // ...
                if (isLiteralQuoted) {
                  if (COMMAND_LINE_MAXIMUM - 1u <= argumentLength)
                  return vector::ERROR_ARGUMENT;

                  commandLineArgument.buffer[argumentLength++] = this -> native.shell.text[index++];
                } else index++;
              }
            } break;

            case vector::EMULATE_WINSHELL: {
              while (L'\0' != this -> native.shell.text[index]) {
                bool     isLiteralQuoted = false;
                unsigned escapeCount     = 0u;

                // ...
                if ((this -> native.shell.text[index] == L' ' or this -> native.shell.text[index] == L'\t') and 0u == quoteCount)
                break; // ->> Ended by non-delimited whitespace for future `.next(…)`

                // ... ->> Backslash `\` escapes do nothing unless followed by double-quote `"` delimiters
                if (this -> native.shell.text[index] == L'\\') {
                  // ... ->> Count consecutive backslash `\` escapes before double-quote `"` delimiters
                  while (this -> native.shell.text[index] == L'\\') {
                    ++escapeCount;
                    ++index;
                  }

                  // ... ->> “— followed by double-quote `"` delimiters”
                  if (this -> native.shell.text[index] == L'"') {
                    // ... ->> Consecutive backslash `\` pairs contribute half as many literal backslashes
                    for (unsigned escapeIndex = 0u; escapeCount / 2u != escapeIndex; ++escapeIndex) {
                      if (COMMAND_LINE_MAXIMUM - 1u <= argumentLength)
                      return vector::ERROR_ARGUMENT;

                      commandLineArgument.buffer[argumentLength++] = L'\\';
                    }

                    // ... ->> Odd number of escapes deactivate double-quote `"` delimiters
                    if (0u == escapeCount % 2u)
                      ++quoteCount;

                    else {
                      if (COMMAND_LINE_MAXIMUM - 1u <= argumentLength)
                      return vector::ERROR_ARGUMENT;

                      commandLineArgument.buffer[argumentLength++] = L'"';
                    }

                    ++index;
                  }

                  else {
                    for (unsigned escapeIndex = 0u; escapeCount / 1u != escapeIndex; ++escapeIndex) {
                      if (COMMAND_LINE_MAXIMUM - 1u <= argumentLength)
                      return vector::ERROR_ARGUMENT;

                      commandLineArgument.buffer[argumentLength++] = L'\\';
                    }

                    isLiteralQuoted = true;
                  }
                }

                else if (this -> native.shell.text[index] == L'"') {
                  ++index;
                  ++quoteCount;
                }

                else {
                  if (COMMAND_LINE_MAXIMUM - 1u <= argumentLength)
                  return vector::ERROR_ARGUMENT;

                  commandLineArgument.buffer[argumentLength++] = this -> native.shell.text[index++];
                  isLiteralQuoted                              = true;
                }

                // ... ->> Pairs and triples of consecutive double-quote `"` delimiters affect quote state
                if (not isLiteralQuoted) {
                  for (; this -> native.shell.text[index] == L'"'; ++index)
                  if (++quoteCount == 3u) {
                    if (COMMAND_LINE_MAXIMUM - 1u <= argumentLength)
                    return vector::ERROR_ARGUMENT;

                    commandLineArgument.buffer[argumentLength++] = L'"';
                    quoteCount                                   = 0u;
                  }

                  // ... ->> A completed pair returns to an unquoted state
                  if (quoteCount == 2u)
                  quoteCount = 0u;
                }
              }
            } break;

            default:;
          }

          // ->> Complete the UTF-16 token, then encode it as UTF-8 for the caller.
          // ->> With no output buffer, still advance as though the token was returned.
          commandLineArgument.buffer[argumentLength] = L'\0';

          if (NULL != argument) {
            if (0u == capacity or static_cast< ::std::size_t>(INT_MAX) < capacity) return vector::ERROR_ARGUMENT;
            if (0 == ::WideCharToMultiByte(CP_UTF8, WC_ERR_INVALID_CHARS, commandLineArgument.buffer, -1, argument, static_cast<int>(capacity), static_cast< ::LPCCH>(NULL), static_cast< ::LPBOOL>(NULL))) return vector::ERROR_ARGUMENT;
          }

          // ->> Commit the remaining command-line cursor only after conversion succeeds.
          this -> index++;
          this -> native.shell.text += index;
        } return vector::NEXT_ARGUMENT;

        case vector::UCRT:
        case vector::WINSHELL: {
          switch (this -> source) {
            case vector::UCRT:     if (this -> index >= static_cast< ::std::size_t>(__argc))                     return vector::NO_ARGUMENT; break;
            case vector::WINSHELL: if (this -> index >= static_cast< ::std::size_t>(this -> native.shell.count)) return vector::NO_ARGUMENT; break;
            default:;
          }

          // ...
          if (vector::WINSHELL == this -> source or /* --> vector::UCRT */ NULL != __wargv) {
            wchar_t const *const value = vector::WINSHELL == this -> source ? this -> native.shell.value[this -> index] : this -> native.runtime.wide[this -> index];

            // ...
            if (NULL == value or (NULL != argument and (INT_MAX < capacity or 0u == capacity or 0 == ::WideCharToMultiByte(CP_UTF8, WC_ERR_INVALID_CHARS, value, -1, argument, static_cast<int>(capacity), static_cast< ::LPCCH>(NULL), static_cast< ::LPBOOL>(NULL)))))
            return vector::ERROR_ARGUMENT;
          }

          else /* --> vector::UCRT == __argv */ {
            char const *const value = this -> native.runtime.narrow[this -> index];

            // ...
            if (NULL == value or (NULL != argument and (capacity <= (argumentLength = ::std::strlen(value)))))
            return vector::ERROR_ARGUMENT;

            if (NULL != argument)
            (void) ::std::memcpy(argument, value, argumentLength + 1u);
          }

          // ...
          this -> index++;
        } return vector::NEXT_ARGUMENT;
      #elif defined __APPLE__
        case vector::C: {
          if (this -> index >= this -> native.count)                return vector::NO_ARGUMENT;
          if (NULL          == this -> native.value[this -> index]) return vector::ERROR_ARGUMENT;

          argumentLength = ::std::strlen(this -> native.value[this -> index]);

          if (NULL != argument) {
            if (argumentLength >= capacity)
            return vector::ERROR_ARGUMENT;

            (void) ::std::memcpy(argument, this -> native.value[this -> index], argumentLength + 1u);
          }

          // ...
          this -> index++;
        } return vector::NEXT_ARGUMENT;
      #elif defined __FreeBSD__
        case vector::FREEBSD: /* ->> Iterate NUL-separated `.native.value` command-line text */ {
          ::std::size_t const offset = this -> native.offset;

          // ...
          if (this -> native.length == this -> native.offset)
          return vector::NO_ARGUMENT;

          while (this -> native.length != this -> native.offset and '\0' != this -> native.value[this -> native.offset])
          ++this -> native.offset;

          if (this -> native.length == this -> native.offset)
          return vector::ERROR_ARGUMENT;

          argumentLength = this -> native.offset - offset;

          if (NULL != argument) {
            if (argumentLength >= capacity) {
              this -> native.offset = offset;
              return vector::ERROR_ARGUMENT;
            }

            (void) ::std::memcpy(argument, &this -> native.value[offset], argumentLength + 1u);
          }

          // ...
          this -> native.offset++;
          this -> index++;
        } return vector::NEXT_ARGUMENT;
      #elif (defined __ANDROID__ or defined __linux__ or defined __unix__) and not defined _WIN32 and not defined __APPLE__ and not defined __FreeBSD__
        case vector::POSIX: /* ->> Iterate (incrementally) NUL-separated command-line text via `.native.buffer` */ {
          while (true) {
            // ... ->> Refill only after the previous chunk is consumed
            if (this -> native.bufferLength == this -> native.offset) {
              ::ssize_t received = 0;

              do received = ::read(this -> native.descriptor, this -> native.buffer, sizeof this -> native.buffer);
              while (EINTR == errno and received == -1); // ->> Retry when interrupted

              if (received == -1) return vector::ERROR_ARGUMENT;
              if (0 == received)  return 0u == argumentLength ? vector::NO_ARGUMENT : vector::ERROR_ARGUMENT; // ->> Ended by End-of-File

              this -> native.bufferLength = static_cast< ::std::size_t>(received);
              this -> native.offset       = 0u;
            }

            // ... ->> Error goes to the next argument, preventing retries of this current argument.
            if ('\0' == this -> native.buffer[this -> native.offset++]) {
              if (NULL != argument) {
                if (argumentLength >= capacity)
                return vector::ERROR_ARGUMENT;

                argument[argumentLength] = '\0';
              }

              ++this -> index;
              return vector::NEXT_ARGUMENT;
            }

            if (capacity > 0u and NULL != argument and argumentLength < capacity - 1u)
              argument[argumentLength] = static_cast<char>(this -> native.buffer[this -> native.offset]);

            argumentLength++;
          }
        } break;
      #endif
      #if defined __APPLE__ or defined __FreeBSD__ or (defined __linux__ and not defined __ANDROID__)
        case vector::WORD_EXP: {
          if (this -> index >= this -> expansion.we_wordc)                return vector::NO_ARGUMENT;
          if (NULL          == this -> expansion.we_wordv[this -> index]) return vector::ERROR_ARGUMENT;

          argumentLength = ::std::strlen(this -> expansion.we_wordv[this -> index]);

          if (NULL != argument) {
            if (argumentLength >= capacity)
            return vector::ERROR_ARGUMENT;

            (void) ::std::memcpy(argument, this -> expansion.we_wordv[this -> index], argumentLength + 1u);
          }

          // ...
          this -> index++;
        } return vector::NEXT_ARGUMENT;
      #endif
      default:;
    }

    return vector::ERROR_ARGUMENT;
  }
  #endif

  enum vector::next next(char argument[], ::std::size_t const capacity, ::std::size_t* const length = NULL) /* noexcept */ {
    ::std::size_t &argumentLength = NULL != length ? *length : const_cast< ::std::size_t&>(static_cast< ::std::pair< ::std::size_t, bool> const&>(::std::pair< ::std::size_t, bool>()).first);

    // ...
    argumentLength = 0u;

    switch (this -> source) {
      case vector::EMULATE_POSIX: {
        bool                                                                  commandLineArgumentStarted = false;
        ::std::size_t                                                         index                      = this -> emulation.offset;
        enum /* : unsigned char */ { UNQUOTED, SINGLE_QUOTED, DOUBLE_QUOTED } state                      = UNQUOTED;

        // ... ->> Quotation state is local to each argument
        while (true) {
          bool isCharacter = true;

          // ... ->> Ended by NUL terminator; Empty quoted arguments (e.g. `""` or `''`) still counts as a started argument
          if ('\0' == this -> emulation.text[index]) {
            if      (DOUBLE_QUOTED == state or SINGLE_QUOTED == state) return vector::ERROR_ARGUMENT;
            else if (not commandLineArgumentStarted)                   return vector::NO_ARGUMENT;
            else                                                       break;
          }

          // ... ->> Ended by non-delimited whitespace
          if (commandLineArgumentStarted and UNQUOTED == state)
          if (this -> emulation.text[index] == ' ' or this -> emulation.text[index] == '\t') {
            index++; // ->> Future `.next(…)` skips remaining whitespace
            break;
          }

          // ...
          switch (state) {
            case DOUBLE_QUOTED: switch (this -> emulation.text[index + 0u]) {
              case '\\': switch (this -> emulation.text[index + 1u]) {
                case '\0':                                return vector::ERROR_ARGUMENT;
                case '\n':                                index += 2u; isCharacter = false; break;
                case '\"': case '$': case '\\': case '`': index++;                          break;
              } break;
              case '\"': index++; isCharacter = false; state = UNQUOTED;
            } break;

            case SINGLE_QUOTED: switch (this -> emulation.text[index + 0u]) {
              case '\'': ++index; isCharacter = false; state = UNQUOTED;
            } break;

            case UNQUOTED: switch (this -> emulation.text[index + 0u]) {
              case '\\': switch (this -> emulation.text[index + 1u]) {
                case '\0': return vector::ERROR_ARGUMENT;
                case '\n': index += 2u; isCharacter = false; break;
                default:   index++;
              } break;
              case ' ': case '\t':                                    index++; isCharacter = false; break;
              case '\'': case '"': commandLineArgumentStarted = true; isCharacter = false; state = '\'' == this -> emulation.text[index] ? SINGLE_QUOTED : DOUBLE_QUOTED; ++index;
            } break;
          }

          if (isCharacter) {
            if (NULL != argument and argumentLength < capacity)
              argument[argumentLength] = this -> emulation.text[index];

            argumentLength++;
            commandLineArgumentStarted = true;
            index++;
          }
        }

        if (NULL != argument and argumentLength >= capacity)
        return vector::ERROR_ARGUMENT;

        if (NULL != argument)
          argument[argumentLength] = '\0';

        // ...
        this -> emulation.offset = index;
        this -> index++;
      } return vector::NEXT_ARGUMENT;
      #if defined _WIN32
        case vector::EMULATE_UCRT:
        case vector::EMULATE_WINSHELL: /* ->> The text cursor persists, but quotation state resets per argument */ {
          union { struct /* final */ { wchar_t buffer[COMMAND_LINE_MAXIMUM]; } commandLineArgument, executablePath; };
          ::std::size_t index             = 0u;
          bool          isDelimiterQuoted = false;
          unsigned      quoteCount        = 0u;

          // ... ->> Empty command-line
          if (0u == this -> index and L'\0' == this -> native.shell.text[index]) {
            ::DWORD executablePathLength = ::GetModuleFileNameW(static_cast< ::HMODULE>(NULL), executablePath.buffer, static_cast< ::DWORD>(COMMAND_LINE_MAXIMUM));

            // ... --> executablePath = …
            if (COMMAND_LINE_MAXIMUM <= executablePathLength or 0u == executablePathLength) {
              char path[COMMAND_LINE_MAXIMUM];

              // ...
              executablePathLength = ::GetModuleFileNameA(static_cast< ::HMODULE>(NULL), path, static_cast< ::DWORD>(COMMAND_LINE_MAXIMUM));

              if (COMMAND_LINE_MAXIMUM <= executablePathLength or 0u == executablePathLength or 0 == ::MultiByteToWideChar(CP_ACP, 0u, path, -1, executablePath.buffer, static_cast<int>(COMMAND_LINE_MAXIMUM)))
              return vector::ERROR_ARGUMENT;
            }

            // ...
            switch (this -> source) {
              case vector::EMULATE_UCRT: // ->> Continue as if empty command-line is executable path
                this -> native.shell.text = static_cast<wchar_t*>(::std::memcpy(this -> native.shell.executablePath.buffer, executablePath.buffer, sizeof(wchar_t[COMMAND_LINE_MAXIMUM])));
                break;

              case vector::EMULATE_WINSHELL: /* ->> Return `argv[0]` as executable path */ {
                if (NULL != argument or NULL != length) {
                  int const executablePathLength = ::WideCharToMultiByte(CP_UTF8, WC_ERR_INVALID_CHARS, executablePath.buffer, -1, static_cast< ::LPSTR >(NULL), 0, static_cast< ::LPCCH >(NULL), static_cast< ::LPBOOL >(NULL));

                  // ...
                  if (0 == executablePathLength)
                  return vector::ERROR_ARGUMENT;

                  argumentLength = static_cast< ::std::size_t>(executablePathLength - 1);

                  if (NULL != argument) {
                    if (INT_MAX < capacity or capacity < static_cast< ::std::size_t>(executablePathLength) or 0 == ::WideCharToMultiByte(CP_UTF8, WC_ERR_INVALID_CHARS, executablePath.buffer, -1, argument, static_cast<int>(capacity), static_cast< ::LPCCH>(NULL), static_cast< ::LPBOOL>(NULL)))
                    return vector::ERROR_ARGUMENT;
                  }
                }

                this -> index++;
              } return vector::NEXT_ARGUMENT;

              default:;
            }
          }

          // ... ->> Successive arguments ignore leading whitespace
          if (this -> index) {
            while (this -> native.shell.text[index] == L' ' or this -> native.shell.text[index] == L'\t')
            ++index;

            if (L'\0' == this -> native.shell.text[index]) // ->> Ended prematurely
            return vector::NO_ARGUMENT;
          }

          // ->> First argument is the executable path
          if (0u == this -> index)
          switch (this -> source) {
            case vector::EMULATE_UCRT: {
              while (L'\0' != this -> native.shell.text[index]) {
                if       (this -> native.shell.text[index] == L'"')                                                                         { index++; isDelimiterQuoted = not isDelimiterQuoted; } // ->> Double-quote `"` delimiters are themselves not copied
                else if ((this -> native.shell.text[index] == L' ' or this -> native.shell.text[index] == L'\t') and not isDelimiterQuoted) break;                                                  // ->> Ended by unquoted whitespace
                else if (COMMAND_LINE_MAXIMUM - 1u <= argumentLength)                                                                       return vector::ERROR_ARGUMENT;
                else                                                                                                                        commandLineArgument.buffer[argumentLength++] = this -> native.shell.text[index++];
              }
            } break;

            case vector::EMULATE_WINSHELL: {
              if (this -> native.shell.text[index] == L'"') /* ->> Begun by double-quote `"` delimiter */ {
                index++; // ->> Double-quote `"` delimiters are themselves not copied

                while (L'\0' != this -> native.shell.text[index]) {
                  if      (this -> native.shell.text[index] == L'"')    break; // ->> Ended by double-quote `"` delimiter
                  else if (COMMAND_LINE_MAXIMUM - 1u <= argumentLength) return vector::ERROR_ARGUMENT;
                  else                                                  commandLineArgument.buffer[argumentLength++] = this -> native.shell.text[index++];
                }

                index += this -> native.shell.text[index] == L'"'; // ->> Double-quote `"` delimiters are themselves not copied
              }

              else while (L'\0' != this -> native.shell.text[index]) {
                if      (this -> native.shell.text[index] == L' ' or this -> native.shell.text[index] == L'\t') break; // ->> Ended by unquoted whitespace
                else if (COMMAND_LINE_MAXIMUM - 1u <= argumentLength)                                           return vector::ERROR_ARGUMENT;
                else                                                                                            commandLineArgument.buffer[argumentLength++] = this -> native.shell.text[index++];
              }
            } break;

            default:;
          }

          else // ->> remaining arguments
          switch (this -> source) {
            case vector::EMULATE_UCRT: {
              // ->> Every input character starts a fresh backslash run and copy decision.
              while (L'\0' != this -> native.shell.text[index]) {
                unsigned escapeCount     = 0u;
                bool     isLiteralQuoted = true;

                // ... ->> Count consecutive backslash `\` escapes before double-quote `"` delimiters
                while (this -> native.shell.text[index] == L'\\') {
                  ++escapeCount;
                  ++index;
                }

                // ... ->> Odd number of escapes deactivate double-quote `"` delimiters
                if (this -> native.shell.text[index + 0u] == L'"') {
                  if (0u == escapeCount % 2u) {
                    if (this -> native.shell.text[index + 1u] == L'"' and isDelimiterQuoted) ++index; // ->> Skip the first double-quote `"` delimiter for literal double quote `""` sequences
                    else { isDelimiterQuoted = not isDelimiterQuoted; isLiteralQuoted = false; }
                  }

                  escapeCount /= 2u; // ->> Backslash `\` pairs preceding double-quotes `"` collapse into single literal backslashes e.g. `\"` becomes `"` and `\\"` becomes `\`
                }

                // ... ->> Consecutive backslash `\` pairs contribute half as many literal backslashes
                for (unsigned escapeIndex = 0u; escapeCount / 1u != escapeIndex; ++escapeIndex) {
                  if (COMMAND_LINE_MAXIMUM - 1u <= argumentLength)
                  return vector::ERROR_ARGUMENT;

                  commandLineArgument.buffer[argumentLength++] = L'\\';
                }

                // ... ->> Outside double-quote `"` delimited —
                if ((L'\0' == this -> native.shell.text[index]))                                                                       break; // — ended by NUL
                if ((this -> native.shell.text[index] == L' ' or this -> native.shell.text[index] == L'\t') and not isDelimiterQuoted) break; // — ended by whitespace

                // ...
                if (isLiteralQuoted) {
                  if (COMMAND_LINE_MAXIMUM - 1u <= argumentLength)
                  return vector::ERROR_ARGUMENT;

                  commandLineArgument.buffer[argumentLength++] = this -> native.shell.text[index++];
                } else index++;
              }
            } break;

            case vector::EMULATE_WINSHELL: {
              while (L'\0' != this -> native.shell.text[index]) {
                bool     isLiteralQuoted = false;
                unsigned escapeCount     = 0u;

                // ...
                if ((this -> native.shell.text[index] == L' ' or this -> native.shell.text[index] == L'\t') and 0u == quoteCount)
                break; // ->> Ended by non-delimited whitespace for future `.next(…)`

                // ... ->> Backslash `\` escapes do nothing unless followed by double-quote `"` delimiters
                if (this -> native.shell.text[index] == L'\\') {
                  // ... ->> Count consecutive backslash `\` escapes before double-quote `"` delimiters
                  while (this -> native.shell.text[index] == L'\\') {
                    ++escapeCount;
                    ++index;
                  }

                  // ... ->> “— followed by double-quote `"` delimiters”
                  if (this -> native.shell.text[index] == L'"') {
                    // ... ->> Consecutive backslash `\` pairs contribute half as many literal backslashes
                    for (unsigned escapeIndex = 0u; escapeCount / 2u != escapeIndex; ++escapeIndex) {
                      if (COMMAND_LINE_MAXIMUM - 1u <= argumentLength)
                      return vector::ERROR_ARGUMENT;

                      commandLineArgument.buffer[argumentLength++] = L'\\';
                    }

                    // ... ->> Odd number of escapes deactivate double-quote `"` delimiters
                    if (0u == escapeCount % 2u)
                      ++quoteCount;

                    else {
                      if (COMMAND_LINE_MAXIMUM - 1u <= argumentLength)
                      return vector::ERROR_ARGUMENT;

                      commandLineArgument.buffer[argumentLength++] = L'"';
                    }

                    ++index;
                  }

                  else {
                    for (unsigned escapeIndex = 0u; escapeCount / 1u != escapeIndex; ++escapeIndex) {
                      if (COMMAND_LINE_MAXIMUM - 1u <= argumentLength)
                      return vector::ERROR_ARGUMENT;

                      commandLineArgument.buffer[argumentLength++] = L'\\';
                    }

                    isLiteralQuoted = true;
                  }
                }

                else if (this -> native.shell.text[index] == L'"') {
                  ++index;
                  ++quoteCount;
                }

                else {
                  if (COMMAND_LINE_MAXIMUM - 1u <= argumentLength)
                  return vector::ERROR_ARGUMENT;

                  commandLineArgument.buffer[argumentLength++] = this -> native.shell.text[index++];
                  isLiteralQuoted                              = true;
                }

                // ... ->> Pairs and triples of consecutive double-quote `"` delimiters affect quote state
                if (not isLiteralQuoted) {
                  for (; this -> native.shell.text[index] == L'"'; ++index)
                  if (++quoteCount == 3u) {
                    if (COMMAND_LINE_MAXIMUM - 1u <= argumentLength)
                    return vector::ERROR_ARGUMENT;

                    commandLineArgument.buffer[argumentLength++] = L'"';
                    quoteCount                                   = 0u;
                  }

                  // ... ->> A completed pair returns to an unquoted state
                  if (quoteCount == 2u)
                  quoteCount = 0u;
                }
              }
            } break;

            default:;
          }

          commandLineArgument.buffer[argumentLength] = L'\0';

          if (NULL != argument or NULL != length) {
            int const commandLineArgumentLength = ::WideCharToMultiByte(CP_UTF8, WC_ERR_INVALID_CHARS, commandLineArgument.buffer, -1, static_cast< ::LPSTR >(NULL), 0, static_cast< ::LPCCH>(NULL), static_cast< ::LPBOOL>(NULL));

            // ...
            if (0 == commandLineArgumentLength)
            return vector::ERROR_ARGUMENT;

            argumentLength = static_cast< ::std::size_t>(commandLineArgumentLength - 1);

            if (NULL != argument) {
              if (INT_MAX < capacity or capacity < static_cast< ::std::size_t>(commandLineArgumentLength) or 0 == ::WideCharToMultiByte(CP_UTF8, WC_ERR_INVALID_CHARS, commandLineArgument.buffer, -1, argument, static_cast<int>(capacity), static_cast< ::LPCCH>(NULL), static_cast< ::LPBOOL>(NULL)))
              return vector::ERROR_ARGUMENT;
            }
          }

          this -> index++;
          this -> native.shell.text += index;
        } return vector::NEXT_ARGUMENT;

        case vector::UCRT:
        case vector::WINSHELL: {
          switch (this -> source) {
            case vector::UCRT:     if (this -> index >= static_cast< ::std::size_t>(__argc))                     return vector::NO_ARGUMENT; break;
            case vector::WINSHELL: if (this -> index >= static_cast< ::std::size_t>(this -> native.shell.count)) return vector::NO_ARGUMENT; break;
            default:;
          }

          // ...
          if (vector::WINSHELL == this -> source or /* --> vector::UCRT */ NULL != __wargv) {
            wchar_t const *const value = vector::WINSHELL == this -> source ? this -> native.shell.value[this -> index] : this -> native.runtime.wide[this -> index];

            // ->> Wide CRT/Shell arguments are UTF-16; length reports UTF-8 output bytes.
            if (NULL == value)
            return vector::ERROR_ARGUMENT;

            if (NULL != argument or NULL != length) {
              int const valueLength = ::WideCharToMultiByte(CP_UTF8, WC_ERR_INVALID_CHARS, value, -1, static_cast< ::LPSTR >(NULL), 0, static_cast< ::LPCCH>(NULL), static_cast< ::LPBOOL>(NULL));

              // ...
              if (0 == valueLength)
              return vector::ERROR_ARGUMENT;

              argumentLength = static_cast< ::std::size_t>(valueLength - 1);

              if (NULL != argument) {
                if (INT_MAX < capacity or capacity < static_cast< ::std::size_t>(valueLength) or 0 == ::WideCharToMultiByte(CP_UTF8, WC_ERR_INVALID_CHARS, value, -1, argument, static_cast<int>(capacity), static_cast< ::LPCCH>(NULL), static_cast< ::LPBOOL>(NULL)))
                return vector::ERROR_ARGUMENT;
              }
            }
          }

          else /* --> vector::UCRT == __argv */ {
            char const *const value = this -> native.runtime.narrow[this -> index];

            // ...
            if (NULL == value)
            return vector::ERROR_ARGUMENT;

            argumentLength = ::std::strlen(value);

            if (NULL != argument and capacity <= argumentLength)
            return vector::ERROR_ARGUMENT;

            if (NULL != argument)
            (void) ::std::memcpy(argument, value, argumentLength + 1u);
          }

          // ...
          this -> index++;
        } return vector::NEXT_ARGUMENT;
      #elif defined __APPLE__
        case vector::C: {
          if (this -> index >= this -> native.count)                return vector::NO_ARGUMENT;
          if (NULL          == this -> native.value[this -> index]) return vector::ERROR_ARGUMENT;

          argumentLength = ::std::strlen(this -> native.value[this -> index]);

          if (NULL != argument) {
            if (argumentLength >= capacity)
            return vector::ERROR_ARGUMENT;

            (void) ::std::memcpy(argument, this -> native.value[this -> index], argumentLength + 1u);
          }

          // ...
          this -> index++;
        } return vector::NEXT_ARGUMENT;
      #elif defined __FreeBSD__
        case vector::FREEBSD: /* ->> Iterate NUL-separated `.native.value` command-line text */ {
          ::std::size_t const offset = this -> native.offset;

          // ...
          if (this -> native.length == this -> native.offset)
          return vector::NO_ARGUMENT;

          while (this -> native.length != this -> native.offset and '\0' != this -> native.value[this -> native.offset])
          ++this -> native.offset;

          if (this -> native.length == this -> native.offset)
          return vector::ERROR_ARGUMENT;

          argumentLength = this -> native.offset - offset;

          if (NULL != argument) {
            if (argumentLength >= capacity) {
              this -> native.offset = offset;
              return vector::ERROR_ARGUMENT;
            }

            (void) ::std::memcpy(argument, &this -> native.value[offset], argumentLength + 1u);
          }

          // ...
          this -> native.offset++;
          this -> index++;
        } return vector::NEXT_ARGUMENT;
      #elif (defined __ANDROID__ or defined __linux__ or defined __unix__) and not defined _WIN32 and not defined __APPLE__ and not defined __FreeBSD__
        case vector::POSIX: /* ->> Iterate (incrementally) NUL-separated command-line text via `.native.buffer` */ {
          while (true) {
            // ... ->> Refill only after the previous chunk is consumed
            if (this -> native.bufferLength == this -> native.offset) {
              ::ssize_t received = 0;

              do received = ::read(this -> native.descriptor, this -> native.buffer, sizeof this -> native.buffer);
              while (EINTR == errno and received == -1); // ->> Retry when interrupted

              if (received == -1) return vector::ERROR_ARGUMENT;
              if (0 == received)  return 0u == argumentLength ? vector::NO_ARGUMENT : vector::ERROR_ARGUMENT; // ->> Ended by End-of-File

              this -> native.bufferLength = static_cast< ::std::size_t>(received);
              this -> native.offset       = 0u;
            }

            // ... ->> Error goes to the next argument, preventing retries of this current argument.
            if ('\0' == this -> native.buffer[this -> native.offset++]) {
              if (NULL != argument) {
                if (argumentLength >= capacity)
                return vector::ERROR_ARGUMENT;

                argument[argumentLength] = '\0';
              }

              ++this -> index;
              return vector::NEXT_ARGUMENT;
            }

            // ->> The NUL test already incremented `offset`; copy the byte just consumed.
            if (NULL != argument and 0u < capacity and argumentLength < capacity - 1u)
              argument[argumentLength] = static_cast<char>(this -> native.buffer[this -> native.offset - 1u]);

            argumentLength++;
          }
        } break;
      #endif
      #if defined __APPLE__ or defined __FreeBSD__ or (defined __linux__ and not defined __ANDROID__)
        case vector::WORD_EXP: {
          if (this -> index >= this -> expansion.we_wordc)                return vector::NO_ARGUMENT;
          if (NULL          == this -> expansion.we_wordv[this -> index]) return vector::ERROR_ARGUMENT;

          argumentLength = ::std::strlen(this -> expansion.we_wordv[this -> index]);

          if (NULL != argument) {
            if (argumentLength >= capacity)
            return vector::ERROR_ARGUMENT;

            (void) ::std::memcpy(argument, this -> expansion.we_wordv[this -> index], argumentLength + 1u);
          }

          // ...
          this -> index++;
        } return vector::NEXT_ARGUMENT;
      #endif
      default:;
    }

    return vector::ERROR_ARGUMENT;
  }
};

/* Main */
int main(void) {
  #if defined _WIN32
    enum vector::source const method = vector::EMULATE_UCRT;
  #elif defined __APPLE__
    enum vector::source const method = vector::C;
  #elif defined __FreeBSD__
    enum vector::source const method = vector::FREEBSD;
  #elif defined __ANDROID__ or defined __linux__ or defined __unix__
    enum vector::source const method = vector::POSIX;
  #endif
  enum vector::next status           = vector::ERROR_ARGUMENT;
  char              executable[4096] = ".";
  unsigned const    count            = static_cast<unsigned>(vector::countof(method));
  struct vector     arguments        = {};

  // ...
  if (UINT_MAX == count or not vector::executableof(executable, sizeof executable / sizeof(char)))
  return EXIT_FAILURE;

  (void) ::std::printf("executable" " = " "\"%s\"" "\r\n", executable);
  (void) ::std::printf("argc"       " = " "%u"     "\r\n", count);

  if (arguments.begin(method)) {
    for (struct /* final */ { char value[4096]; ::std::size_t length; } argument = {"", 0u}; vector::NEXT_ARGUMENT == (status = arguments.next(argument.value, sizeof argument.value / sizeof(char), &argument.length)); )
    (void) ::std::printf("argv[%lu]" " = " "\"%.*s\"" "\r\n", static_cast<unsigned long>(arguments.index - 1u), static_cast<unsigned>(argument.length), argument.value);

    arguments.end();
  }

  return vector::NO_ARGUMENT == status ? EXIT_SUCCESS : EXIT_FAILURE;
}
