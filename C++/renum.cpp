/* POSIX:   rm -f ./renum;   clear && clang++ -ffast-math                -fno-aligned-new -fno-asynchronous-unwind-tables -fno-builtin -fno-exceptions -fno-rtti -fno-sized-deallocation -fno-threadsafe-statics -fno-unwind-tables -fno-use-cxa-atexit -fomit-frame-pointer -g0 -march=native -nostdlib++ -O3 -pedantic-errors -std=c++98 -Wall -Wextra                      -Wno-unused-label renum.cpp -lc -ldl -pthread -o renum     && ./renum   "  A " "👋" C;  rm -f ./renum */
/* Windows: del renum.exe && cls   && clang++ -ffast-math -ffreestanding -fno-aligned-new -fno-asynchronous-unwind-tables -fno-builtin -fno-exceptions -fno-rtti -fno-sized-deallocation -fno-threadsafe-statics -fno-unwind-tables -fno-use-cxa-atexit -fomit-frame-pointer -g0 -march=native -nostdlib++ -O3 -pedantic-errors -std=c++98 -Wall -Wextra -Wno-unknown-pragmas -Wno-unused-label renum.cpp -lkernel32        -o renum.exe && renum.exe "  A " "👋" C & del renum.exe */
/* renum [.] --dry-run --undo --file a.txt --file https://b.txt --file C >1 "renum.log" */
#include <ciso646> // --> and, or, not
#include <climits> // --> INT_MAX, MB_LEN_MAX, ULONG_MAX, USHRT_MAX
#include <clocale> // --> LC_CTYPE; ::std::setlocale(…)
#include <cstdarg> // --> va_arg(…), va_end(…), va_start(…); ::std::va_list
#include <cstddef> // --> ::std::max_align_t, ::std::size_t
#include <cstdlib> // --> EXIT_FAILURE, EXIT_SUCCESS, NULL; ::std::qsort(…), ::std::rand(…), ::std::srand(…)
#include <ctime>   // --> ::std::time_t; ::std::time(…)
#include <cwchar>  // --> WEOF; ::std::mbstate_t; ::std::fputwc(…), ::std::fwide(…), ::std::mbrtowc(…), ::std::mbsrtowcs(…), ::std::wcrtomb(…)
#include <new>     // --> ::delete[], ::new, ::std::nothrow
#
#include <cstdio>  // --> ::std::FILE; _IOFBF, _IOLBF, _IONBF, stdout; ::std::fflush(…), ::std::fwrite(…), ::std::setbuf(…), ::std::setvbuf(…)

#if defined _WIN32
# undef  _MBCS
# undef   NONLS
# define _CRT_RAND_S             // --> ::rand_s(…)
# define _CRT_SECURE_NO_WARNINGS // ->> Suppress “deprecated/ unsafe function” warnings e.g. C4996
# define  NOATOM
# define  NOCLIPBOARD
# define  NOCOLOR
# define  NOCOMM
# define  NOCTLMGR
# define  NODEFERWINDOWPOS
# define  NODRAWTEXT
# define  NOGDI // --> ABSOLUTE
# define  NOGDICAPMASKS
# define  NOHELP
# define  NOICONS
# define  NOKANJI
# define  NOKERNEL
# define  NOKEYSTATES
# define  NOMB
# define  NOMCX
# define  NOMEMMGR
# define  NOMENUS
# define  NOMETAFILE
# define  NOMINMAX
# define  NOMSG
# define  NOOPENFILE
# define  NOPROFILER
# define  NORASTEROPS
# define  NOSCROLL
# define  NOSERVICE
# define  NOSHOWWINDOW
# define  NOSOUND
# define  NOSYSCOMMANDS
# define  NOSYSMETRICS
# define  NOTEXTMETRIC
# define  NOUSER
# define  NOVIRTUALKEYCODES
# define  NOWH
# define  NOWINMESSAGES
# define  NOWINOFFSETS
# define  NOWINSTYLES
# define  UNICODE
# define _UNICODE
# define  WIN32_LEAN_AND_MEAN
# if not defined _WIN32_WINNT
#   define _WIN32_WINNT 0x0600 // --> _WIN32_WINNT_WINXP+
# endif
#
# include <fcntl.h>    // --> _O_BINARY, _O_U8TEXT, _O_U16TEXT, _O_WTEXT
# include <mbctype.h>  // --> _MB_CP_UTF8
# include <ntstatus.h> // --> ::NTSTATUS; STATUS_SUCCESS
# include <sal.h>      // --> _Printf_format_string_
# include <windows.h>  // --> ::BOOL, ::DWORD, ::FARPROC, ::HANDLE, ::HMODULE, ::INIT_ONCE, ::INT_PTR, ::LPCCH, ::LPCSTR, ::LPCWSTR, ::LPSECURITY_ATTRIBUTES, ::LPWSTR, ::MSG, ::PHANDLER_ROUTINE, ::PINIT_ONCE, ::PINIT_ONCE_FN, ::PUCHAR, ::PVOID, ::SIZE_T, ::UINT, ::ULONG, ::WCHAR; __cdecl, CALLBACK, CP_UTF8, CREATE_EVENT_MANUAL_RESET, EVENT_MODIFY_STATE, FALSE, FAR, GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, INFINITE, INIT_ONCE_STATIC_INIT, INVALID_HANDLE_VALUE, LOAD_LIBRARY_SEARCH_SYSTEM32, LOAD_WITH_ALTERED_SEARCH_PATH, SYNCHRONIZE, TRUE, VOID, WAIT_FAILED, WAIT_OBJECT_0, WINAPI, SecureZeroMemory(…), ZeroMemory(…); ::GetModuleHandleExW(…), ::GetProcAddress(…), ::GetSystemDirectoryW(…), ::GetWindowsDirectoryW(…)
#   include <bcrypt.h>  // --> ::BCRYPT_ALG_HANDLE; BCRYPT_USE_SYSTEM_PREFERRED_RNG
#   include <winbase.h> // --> ::SecureZeroMemory2(…)
#
# pragma comment(lib, "kernel32.lib")
# pragma comment(lib, "kernelbase.lib")

extern "C" __declspec(dllimport) ::BOOL                GetModuleHandleExW  (::DWORD, ::LPCWSTR, ::HMODULE*); // --> ::GetModuleHandleW(…), ::GetModuleHandleExA(…), ::GetModuleHandleA(…) ->> Concurrent `::HMODULE` unload (with `GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT`) produces false positive (otherwise `0x00000000u`)
extern "C" __declspec(dllimport) ::FARPROC             GetProcAddress      (::HMODULE, ::LPCSTR);            //
extern "C" __declspec(dllimport) ::UINT                GetSystemDirectoryW (::LPWSTR, ::UINT);               // --> ::GetSystemDirectoryA(…)
extern "C" __declspec(dllimport) ::UINT                GetWindowsDirectoryW(::LPWSTR, ::UINT);               // --> ::GetWindowsDirectoryA(…)
extern "C"                       void volatile* WINAPI SecureZeroMemory2   (void volatile*, ::SIZE_T);
#elif defined __ANDROID__ or defined __APPLE__ or defined __linux__ or defined __unix__
# include <csignal>     // --> ::std::sig_atomic_t; SIG_ERR, SIGINT, SIGTERM; ::std::signal(…)
# include <dirent.h>    // --> ::DIR; dirent; ::closedir(…), ::opendir(…), ::readdir(…)
# include <dlfcn.h>     // --> RTLD_DEFAULT, RTLD_LAZY, RTLD_LOCAL; ::dlerror(…), ::dlopen(…), ::dlsym(…)
# include <errno.h>     // --> EINTR, errno
# include <iconv.h>     // --> ::iconv_t
# include <locale.h>    // --> LC_CTYPE_MASK, LC_GLOBAL_LOCALE; ::locale_t
# include <pthread.h>   // --> ::pthread_mutex_t, ::pthread_mutexattr_t; PTHREAD_MUTEX_INITIALIZER
# include <signal.h>    // --> ::sigaction; SIGHUP, SIGQUIT
# include <stdlib.h>    // --> ::realpath(…)
# include <string.h>    // --> ::strlen(…)
# include <sys/stat.h>  // --> S_ISLNK(…), S_ISREG(…); stat; ::lstat(…)
# include <sys/types.h> // --> ::ssize_t
# include <unistd.h>    // --> ::readlink(…)

extern "C" char* dlerror(void);
extern "C" void* dlopen (char const[], int);
extern "C" void* dlsym  (void*, char const[]);
# if (defined __APPLE__ and defined __MACH__) or defined __ENVIRONMENT_IPHONE_OS_VERSION_MIN_REQUIRED__
#   include <mach-o/dyld.h> // --> ::_NSGetExecutablePath(…)
# elif defined __FreeBSD__ or defined __FreeBSD_version
#   include <sys/sysctl.h> // --> ::sysctl(…)
#   include <sys/types.h>  // --> u_int
# elif defined __SUNPRO_C or defined __SUNPRO_CC
#   include <stdlib.h>    // --> ::getexecname()
#   include <sys/types.h> // --> pid_t
#   include <unistd.h>    // --> ::getcwd(…), ::getpid()
# endif
#elif (defined __STDC_HOSTED__ and __STDC_HOSTED__ == 1) and (__cplusplus >= 201103L or defined _MSVC_LANG) // --> 201402L+
# include <csignal> // --> ::std::sig_atomic_t; SIG_ERR, SIGINT, SIGTERM; ::std::signal(…)
# include <mutex>   // --> ::std::once_flag; ::std::call_once(…)
#endif

/* Renumerator */
static struct program *renum = NULL;
static struct program /* final */ {
  static void UNRESOLVED(...) /* noexcept */ {}

  typedef union {
    enum flag /* : signed char:3 */ {
      BEGIN          = false, FINISH       = true, LOAD, UNLOAD,
      PERSIST_FINISH = 0,     DEFER_FINISH = -1
    };
  } policy;

  struct finish /* final */ {
    void (*handler)(void*, int*) /* noexcept */, *context;
    static int const& self() /* noexcept */ { static int const object = int(); return object; }
  };

  /* ... */
  wchar_t const *const name; // --> wchar_t const[448]
  wchar_t const       *directory;
  struct termination /* final */ {
    enum program::policy::flag    policy : 3;
    int                           status;
    struct program::finish const *finishers; // ->> Null-terminated via `.handler`
    struct /* final */ {
      #if defined _WIN32
        ::INIT_ONCE guard;
      #elif defined __ANDROID__ or defined __APPLE__ or defined __linux__ or defined __unix__
        ::pthread_mutex_t guard;
      #elif (defined __STDC_HOSTED__ and __STDC_HOSTED__ == 1) and (__cplusplus >= 201103L or defined _MSVC_LANG) // --> 201402L+
        ::std::once_flag guard;
      #else
        unsigned char guard : 1;
      #endif
      bool value;
    } once;
    #if defined _WIN32
      ::HANDLE requested, completed; // --> ::std::atomic_bool {λ ? ::SetEvent(…) : ::ResetEvent(…)}
    #else
      union { ::std::sig_atomic_t volatile requested, completed; }; // ->> Should be global `::std::sig_atomic_t volatile`
    #endif
    ::std::size_t registered;
  } termination;
  struct /* final */ {
    #if _WIN32
      ::BOOL   (WINAPI *CloseHandle)          (::HANDLE);
      ::HANDLE (WINAPI *CreateEventExW)       (::LPSECURITY_ATTRIBUTES, ::LPCWSTR, ::DWORD, ::DWORD);
      ::BOOL   (WINAPI *InitOnceExecuteOnce)  (::PINIT_ONCE, ::PINIT_ONCE_FN, ::PVOID, ::LPVOID);
      VOID     (WINAPI *InitOnceInitialize)   (::PINIT_ONCE);
      ::BOOL   (WINAPI *ResetEvent)           (::HANDLE);
      ::BOOL   (WINAPI *SetConsoleCtrlHandler)(::PHANDLER_ROUTINE, ::BOOL);
      ::BOOL   (WINAPI *SetEvent)             (::HANDLE);
      ::DWORD  (WINAPI *WaitForSingleObject)  (::HANDLE, ::DWORD);
    #elif defined __ANDROID__ or defined __APPLE__ or defined __linux__ or defined __unix__
      int (*pthread_mutex_destroy)(::pthread_mutex_t*);
      int (*pthread_mutex_init)   (::pthread_mutex_t*, ::pthread_mutexattr_t const*);
      int (*pthread_mutex_lock)   (::pthread_mutex_t*);
      int (*pthread_mutex_unlock) (::pthread_mutex_t*);
      int (*sigaction)            (int, struct ::sigaction const* /* restrict */, struct ::sigaction* /* restrict */);
      int (*sigemptyset)          (::sigset_t*);
    #endif
  } extensions;

  /* ... */
  ~program() /* noexcept */ {
    if (program::policy::FINISH == this -> termination.policy or program::policy::LOAD == this -> termination.policy)
    if (this -> termination.status == this -> finish(this -> termination.status, this -> termination.finishers, program::policy::PERSIST_FINISH)) {
      #if defined _WIN32
        this -> dispose();
        (void) this -> extensions.SetConsoleCtrlHandler(&this -> onexit, FALSE);
      #elif defined __ANDROID__ or defined __APPLE__ or defined __linux__ or defined __unix__
        this -> dispose();
      #endif
    }
  }

  /* ... */
  public:
    void dispose() /* noexcept */ {
      #if defined _WIN32
        if (reinterpret_cast< ::BOOL (WINAPI*)(::HANDLE)>(&program::UNRESOLVED) != this -> extensions.CloseHandle) {
          if (static_cast< ::HANDLE>(NULL) != this -> termination.completed) (void) this -> extensions.CloseHandle(this -> termination.completed);
          if (static_cast< ::HANDLE>(NULL) != this -> termination.requested) (void) this -> extensions.CloseHandle(this -> termination.requested);
        }

        this -> termination.completed = static_cast< ::HANDLE>(NULL);
        this -> termination.requested = static_cast< ::HANDLE>(NULL);

        (void) this -> extensions.SetConsoleCtrlHandler(&this -> onexit, FALSE);
      #else // ->> Not resetting signals like `SIGTERM`
        if (reinterpret_cast<int (*)(::pthread_mutex_t*)>(&program::UNRESOLVED) != this -> extensions.pthread_mutex_destroy and (
          reinterpret_cast<int (*)(::pthread_mutex_t*, ::pthread_mutexattr_t const*)>(&program::UNRESOLVED) != this -> extensions.pthread_mutex_init
          #if defined __FreeBSD__ or defined __OpenBSD__
            or true
          #endif
        )) (void) this -> extensions.pthread_mutex_destroy(&this -> termination.once.guard);
      #endif
    }

    inline int exit(int const); // ->> `::std::exit(…)` (or optionally `::std::_Exit(…)` otherwise `::std::abort(…)`)

    int finish(int const& status = program::finish::self(), struct program::finish const finishers[] = reinterpret_cast<struct program::finish const*>(&program::finish::self()), enum program::policy::flag const policy = program::policy::PERSIST_FINISH) /* noexcept */ {
      if (program::policy::FINISH == this -> termination.policy or program::policy::LOAD == this -> termination.policy) {
        this -> termination.finishers = &program::finish::self() == static_cast<void const*>(finishers) ? this -> termination.finishers : finishers;
        this -> termination.status    = &program::finish::self() == &status                             ? this -> termination.status    : status;
      }

      switch (this -> termination.policy) {
        case program::policy::LOAD: {
          #if defined _WIN32
            (void) this -> extensions.SetEvent(this -> termination.requested);

            if (reinterpret_cast< ::BOOL (WINAPI*)(::PINIT_ONCE, ::PINIT_ONCE_FN, ::PVOID, ::LPVOID)>(&program::UNRESOLVED) != this -> extensions.InitOnceExecuteOnce and (
              reinterpret_cast<VOID (WINAPI*)(::PINIT_ONCE)>(&program::UNRESOLVED) != this -> extensions.InitOnceInitialize
              #if _WIN32_WINNT >= 0x0600
                or true
              #endif
            )) for (union finish { static ::BOOL CALLBACK callback(::PINIT_ONCE const /* guard */, ::PVOID const parameter, ::PVOID* const /* context */) {
              (void) program::onfinish(static_cast<struct program*>(parameter), program::policy::DEFER_FINISH);
              return TRUE;
            } }; FALSE == this -> extensions.InitOnceExecuteOnce(&this -> termination.once.guard, &finish::callback, static_cast< ::PVOID>(this), static_cast< ::PVOID*>(NULL)); ) {
              if (program::policy::DEFER_FINISH == policy)
              return program::policy::DEFER_FINISH + this -> termination.status;
            } else (void) program::onfinish(this, program::policy::DEFER_FINISH);

            (void) this -> extensions.SetEvent(this -> termination.completed);
          #else
            this -> termination.requested = static_cast< ::std::sig_atomic_t>(true);
            #if defined __ANDROID__ or defined __APPLE__ or defined __linux__ or defined __unix__ // --> ::dispatch_once_f(&static ::dispatch_once_t {0}, this, f), 0 == ::pthread_once(::pthread_once_t* = PTHREAD_ONCE_INIT, void (*)())
              if (reinterpret_cast<int (*)(::pthread_mutex_t*)>(&program::UNRESOLVED) != this -> extensions.pthread_mutex_lock and reinterpret_cast<int (*)(::pthread_mutex_t*)>(&program::UNRESOLVED) != this -> extensions.pthread_mutex_unlock and (
                reinterpret_cast<int (*)(::pthread_mutex_t*, ::pthread_mutexattr_t const*)>(&program::UNRESOLVED) != this -> extensions.pthread_mutex_init
                #if defined __FreeBSD__ or defined __OpenBSD__
                  or true
                #endif
              )) {
                if (0x00 != this -> extensions.pthread_mutex_lock(&this -> termination.once.guard))
                return program::policy::DEFER_FINISH + this -> termination.status;

                (void) program::onfinish(this, program::policy::DEFER_FINISH);
                this -> termination.completed = static_cast< ::std::sig_atomic_t>(true);

                if (0x00 != this -> extensions.pthread_mutex_unlock(&this -> termination.once.guard))
                return program::policy::DEFER_FINISH + this -> termination.status;
              } else (void) program::onfinish(this, program::policy::DEFER_FINISH);
            #elif (defined __STDC_HOSTED__ and __STDC_HOSTED__ == 1) and (__cplusplus >= 201103L or defined _MSVC_LANG) // --> 201402L+
              ::std::call_once(this -> termination.once.guard, &this -> onfinish, this, program::policy::DEFER_FINISH);
            #else
              (void) program::onfinish(this, program::policy::DEFER_FINISH);
            #endif
            this -> termination.completed = static_cast< ::std::sig_atomic_t>(true);
          #endif
        } return program::policy::PERSIST_FINISH + this -> termination.status;

        case program::policy::FINISH: return program::onfinish(this, program::policy::PERSIST_FINISH);
        case program::policy::UNLOAD: return program::policy::DEFER_FINISH + this -> termination.status;
        default:                      return int(); // ->> Unintended Behaviour
      }
    }

    void load(void const* const libraries, void (*(*const resolve)(void const*, unsigned char, char const[], void (*)(...) /* noexcept */) /* noexcept */)(...) /* noexcept */) /* noexcept */ {
      renum = this;

      #if defined _WIN32
        this -> extensions.CloseHandle           = program::policy::BEGIN == this -> termination.policy or reinterpret_cast< ::BOOL   (WINAPI*)(::HANDLE)>                                            (&program::UNRESOLVED) == this -> extensions.CloseHandle           ? reinterpret_cast< ::BOOL   (WINAPI*)(::HANDLE)>                                            (resolve(libraries, /* --> library::kernelbase */ 00u, "CloseHandle",           &program::UNRESOLVED)) : this -> extensions.CloseHandle;           // --> <windows.h>
        this -> extensions.CreateEventExW        = program::policy::BEGIN == this -> termination.policy or reinterpret_cast< ::HANDLE (WINAPI*)(::LPSECURITY_ATTRIBUTES, ::LPCWSTR, ::DWORD, ::DWORD)>(&program::UNRESOLVED) == this -> extensions.CreateEventExW        ? reinterpret_cast< ::HANDLE (WINAPI*)(::LPSECURITY_ATTRIBUTES, ::LPCWSTR, ::DWORD, ::DWORD)>(resolve(libraries, /* --> library::kernelbase */ 00u, "CreateEventExW",        &program::UNRESOLVED)) : this -> extensions.CreateEventExW;        // --> <windows.h> --> ::CreateEventA(…), ::CreateEventExA(…), ::CreateEventW(…)
        this -> extensions.ResetEvent            = program::policy::BEGIN == this -> termination.policy or reinterpret_cast< ::BOOL   (WINAPI*)(::HANDLE)>                                            (&program::UNRESOLVED) == this -> extensions.ResetEvent            ? reinterpret_cast< ::BOOL   (WINAPI*)(::HANDLE)>                                            (resolve(libraries, /* --> library::kernelbase */ 00u, "ResetEvent",            &program::UNRESOLVED)) : this -> extensions.ResetEvent;            // --> <windows.h>
        this -> extensions.SetConsoleCtrlHandler = program::policy::BEGIN == this -> termination.policy or reinterpret_cast< ::BOOL   (WINAPI*)(::PHANDLER_ROUTINE, ::BOOL)>                          (&program::UNRESOLVED) == this -> extensions.SetConsoleCtrlHandler ? reinterpret_cast< ::BOOL   (WINAPI*)(::PHANDLER_ROUTINE, ::BOOL)>                          (resolve(libraries, /* --> library::kernelbase */ 00u, "SetConsoleCtrlHandler", &program::UNRESOLVED)) : this -> extensions.SetConsoleCtrlHandler; // --> <windows.h>
        this -> extensions.SetEvent              = program::policy::BEGIN == this -> termination.policy or reinterpret_cast< ::BOOL   (WINAPI*)(::HANDLE)>                                            (&program::UNRESOLVED) == this -> extensions.SetEvent              ? reinterpret_cast< ::BOOL   (WINAPI*)(::HANDLE)>                                            (resolve(libraries, /* --> library::kernelbase */ 00u, "SetEvent",              &program::UNRESOLVED)) : this -> extensions.SetEvent;              // --> <windows.h>
        this -> extensions.WaitForSingleObject   = program::policy::BEGIN == this -> termination.policy or reinterpret_cast< ::DWORD  (WINAPI*)(::HANDLE, ::DWORD)>                                   (&program::UNRESOLVED) == this -> extensions.WaitForSingleObject   ? reinterpret_cast< ::DWORD  (WINAPI*)(::HANDLE, ::DWORD)>                                   (resolve(libraries, /* --> library::kernelbase */ 00u, "WaitForSingleObject",   &program::UNRESOLVED)) : this -> extensions.WaitForSingleObject;   // --> <windows.h>
        this -> termination.registered           = static_cast< ::std::size_t>(true);

        if (program::policy::BEGIN == this -> termination.policy or program::policy::FINISH == this -> termination.policy) {
          struct /* final */ { bool requested, completed; } reset = {false, false};

          // ...
          this -> extensions.InitOnceExecuteOnce = program::policy::BEGIN == this -> termination.policy or reinterpret_cast< ::BOOL (WINAPI*)(::PINIT_ONCE, ::PINIT_ONCE_FN, ::PVOID, ::LPVOID)>(&program::UNRESOLVED) == this -> extensions.InitOnceExecuteOnce ? reinterpret_cast< ::BOOL (WINAPI*)(::PINIT_ONCE, ::PINIT_ONCE_FN, ::PVOID, ::LPVOID)>(resolve(libraries, /* --> library::kernelbase */ 00u, "InitOnceExecuteOnce", &program::UNRESOLVED)) : this -> extensions.InitOnceExecuteOnce; // --> <windows.h>
          this -> extensions.InitOnceInitialize  = program::policy::BEGIN == this -> termination.policy or reinterpret_cast<VOID    (WINAPI*)(::PINIT_ONCE)>                                    (&program::UNRESOLVED) == this -> extensions.InitOnceInitialize  ? reinterpret_cast<VOID    (WINAPI*)(::PINIT_ONCE)>                                    (resolve(libraries, /* --> library::kernelbase */ 00u, "InitOnceInitialize",  &program::UNRESOLVED)) : this -> extensions.InitOnceInitialize;  // --> <windows.h>
          this -> termination.once.value         = false;

          if (reinterpret_cast<VOID (WINAPI*)(::PINIT_ONCE)>(&program::UNRESOLVED) != this -> extensions.InitOnceInitialize) this -> extensions.InitOnceInitialize(::new (&this -> termination.once.guard) ::INIT_ONCE);
          #if _WIN32_WINNT >= 0x0600 // ->> Unlikely copy-constructible
            else { ::INIT_ONCE const guard = INIT_ONCE_STATIC_INIT; (void) ::new (&this -> termination.once.guard) ::INIT_ONCE(guard); }
          #endif

          if (reinterpret_cast< ::HANDLE (WINAPI*)(::LPSECURITY_ATTRIBUTES, ::LPCWSTR, ::DWORD, ::DWORD)>(&program::UNRESOLVED) != this -> extensions.CreateEventExW and reinterpret_cast< ::BOOL (WINAPI*)(::PHANDLER_ROUTINE, ::BOOL)>(&program::UNRESOLVED) != this -> extensions.SetConsoleCtrlHandler and reinterpret_cast< ::BOOL (WINAPI*)(::HANDLE)>(&program::UNRESOLVED) != this -> extensions.SetEvent and reinterpret_cast< ::DWORD (WINAPI*)(::HANDLE, ::DWORD)>(&program::UNRESOLVED) != this -> extensions.WaitForSingleObject) {
            if (program::policy::FINISH == this -> termination.policy) {
              if      (static_cast< ::HANDLE>(NULL) == this -> termination.completed);
              else if (reinterpret_cast< ::BOOL (WINAPI*)(::HANDLE)>(&program::UNRESOLVED) != this -> extensions.ResetEvent and FALSE != this -> extensions.ResetEvent (this -> termination.completed)) reset.completed = true;
              else if (reinterpret_cast< ::BOOL (WINAPI*)(::HANDLE)>(&program::UNRESOLVED) != this -> extensions.CloseHandle) (void)     this -> extensions.CloseHandle(this -> termination.completed);

              if      (static_cast< ::HANDLE>(NULL) == this -> termination.requested);
              else if (reinterpret_cast< ::BOOL (WINAPI*)(::HANDLE)>(&program::UNRESOLVED) != this -> extensions.ResetEvent and FALSE != this -> extensions.ResetEvent (this -> termination.requested)) reset.requested = true;
              else if (reinterpret_cast< ::BOOL (WINAPI*)(::HANDLE)>(&program::UNRESOLVED) != this -> extensions.CloseHandle) (void)     this -> extensions.CloseHandle(this -> termination.requested);
            }

            this -> termination.completed = reset.completed ? this -> termination.completed : this -> extensions.CreateEventExW(static_cast< ::LPSECURITY_ATTRIBUTES>(NULL), static_cast< ::LPCWSTR>(NULL), CREATE_EVENT_MANUAL_RESET, /* --> ::SetEvent(…) */ EVENT_MODIFY_STATE | /* --> ::WaitForSingleObject(…) */ SYNCHRONIZE); // --> ::CreateEventW(::LPSECURITY_ATTRIBUTES, ::BOOL manual = TRUE, ::BOOL initial = FALSE, ::LPCWSTR);
            this -> termination.requested = reset.requested ? this -> termination.requested : this -> extensions.CreateEventExW(static_cast< ::LPSECURITY_ATTRIBUTES>(NULL), static_cast< ::LPCWSTR>(NULL), CREATE_EVENT_MANUAL_RESET, /* --> ::SetEvent(…) */ EVENT_MODIFY_STATE | /* --> ::WaitForSingleObject(…) */ SYNCHRONIZE);

            if (static_cast< ::HANDLE>(NULL) == this -> termination.completed or static_cast< ::HANDLE>(NULL) == this -> termination.requested or FALSE == this -> extensions.SetConsoleCtrlHandler(&this -> onexit, TRUE)) {
              this -> dispose();
              this -> termination.registered = static_cast< ::std::size_t>(false);
            } else this -> termination.policy = program::policy::LOAD;
          }
        }

        // TODO: InterlockedExchange + InterlockedCompareExchange, WaitOnAddress + WakeByAddressAll
      #elif defined __ANDROID__ or defined __APPLE__ or defined __linux__ or defined __unix__
        this -> extensions.pthread_mutex_destroy = program::policy::BEGIN == this -> termination.policy or reinterpret_cast<int (*)(::pthread_mutex_t*)>                                                               (&program::UNRESOLVED) == this -> extensions.pthread_mutex_destroy ? reinterpret_cast<int (*)(::pthread_mutex_t*)>                                                               (resolve(libraries, /* --> library::pthread */ 00u, "pthread_mutex_destroy", &program::UNRESOLVED)) : this -> extensions.pthread_mutex_destroy; // --> <pthread.h>
        this -> extensions.sigaction             = program::policy::BEGIN == this -> termination.policy or reinterpret_cast<int (*)(int, struct ::sigaction const* /* restrict */, struct ::sigaction* /* restrict */)>(&program::UNRESOLVED) == this -> extensions.sigaction             ? reinterpret_cast<int (*)(int, struct ::sigaction const* /* restrict */, struct ::sigaction* /* restrict */)>(resolve(libraries, /* --> library::libc */    00u, "sigaction",             &program::UNRESOLVED)) : this -> extensions.sigaction;             // --> <signal.h>
        this -> extensions.sigemptyset           = program::policy::BEGIN == this -> termination.policy or reinterpret_cast<int (*)(::sigset_t*)>                                                                      (&program::UNRESOLVED) == this -> extensions.sigemptyset           ? reinterpret_cast<int (*)(::sigset_t*)>                                                                      (resolve(libraries, /* --> library::libc */    00u, "sigemptyset",           &program::UNRESOLVED)) : this -> extensions.sigemptyset;           // --> <signal.h>
        this -> termination.registered           = program::policy::BEGIN == this -> termination.policy ? 0u : this -> termination.registered;

        if (program::policy::BEGIN == this -> termination.policy or program::policy::FINISH == this -> termination.policy) {
          this -> extensions.pthread_mutex_lock   = program::policy::BEGIN == this -> termination.policy or reinterpret_cast<int (*)(::pthread_mutex_t*)>(&program::UNRESOLVED) == this -> extensions.pthread_mutex_lock   ? reinterpret_cast<int (*)(::pthread_mutex_t*)>(resolve(libraries, /* --> library::pthread */ 00u, "pthread_mutex_lock",   &program::UNRESOLVED)) : this -> extensions.pthread_mutex_lock;   // --> <pthread.h>
          this -> extensions.pthread_mutex_unlock = program::policy::BEGIN == this -> termination.policy or reinterpret_cast<int (*)(::pthread_mutex_t*)>(&program::UNRESOLVED) == this -> extensions.pthread_mutex_unlock ? reinterpret_cast<int (*)(::pthread_mutex_t*)>(resolve(libraries, /* --> library::pthread */ 00u, "pthread_mutex_unlock", &program::UNRESOLVED)) : this -> extensions.pthread_mutex_unlock; // --> <pthread.h>
          this -> termination.once.value          = false;

          #if not (defined __FreeBSD__ or defined __OpenBSD__)
            if (
              program::policy::BEGIN == this -> termination.policy or
              reinterpret_cast<int (*)(::pthread_mutex_t*, ::pthread_mutexattr_t const*)>(&program::UNRESOLVED) == this -> extensions.pthread_mutex_init
            ) {
              this -> extensions.pthread_mutex_init = reinterpret_cast<int (*)(::pthread_mutex_t*, ::pthread_mutexattr_t const*)>(resolve(libraries, /* --> library::pthread */ 00u, "pthread_mutex_init", &program::UNRESOLVED)); // --> <pthread.h>

              if (reinterpret_cast<int (*)(::pthread_mutex_t*, ::pthread_mutexattr_t const*)>(&program::UNRESOLVED) != this -> extensions.pthread_mutex_init)
              (void) this -> extensions.pthread_mutex_init(::new (&this -> termination.once.guard) ::pthread_mutex_t, static_cast< ::pthread_mutexattr_t const*>(NULL)); // ->> Always successfully `0x00`
            }
          #else // ->> Otherwise not copy-constructible
            else { ::pthread_mutex_t const guard = PTHREAD_MUTEX_INITIALIZER; (void) ::new (&this -> termination.once.guard) ::pthread_mutex_t(guard); }
          #endif
        }

        {
          if (program::policy::BEGIN == this -> termination.policy or program::policy::FINISH == this -> termination.policy) {
            this -> termination.completed = static_cast< ::std::sig_atomic_t>(false);
            this -> termination.requested = static_cast< ::std::sig_atomic_t>(false);
          }

          this -> termination.policy = program::policy::LOAD;

          if (reinterpret_cast<int (*)(int, struct ::sigaction const* /* restrict */, struct ::sigaction* /* restrict */)>(&program::UNRESOLVED) != this -> extensions.sigaction and reinterpret_cast<int (*)(::sigset_t*)>(&program::UNRESOLVED) != this -> extensions.sigemptyset) {
            struct ::sigaction action = {};

            // ...
            action.sa_flags   = 0x00;
            action.sa_handler = &this -> onexit;

            if (0 == this -> extensions.sigemptyset(&action.sa_mask))
            for (int const signals[] = {SIGHUP, SIGINT, SIGQUIT, SIGTERM}; this -> termination.registered != sizeof signals / sizeof(int); ++this -> termination.registered) {
              if (0 != this -> extensions.sigaction(signals[this -> termination.registered], &action, static_cast<struct ::sigaction*>(NULL)))
              break;
            }
          } else; // --> ::std::signal(…)
        }
      #else
        (void) libraries, (void) resolve;
        this -> termination.registered = program::policy::BEGIN == this -> termination.policy ? 0u : this -> termination.registered;

        // ...
        if (program::policy::BEGIN == this -> termination.policy or program::policy::FINISH == this -> termination.policy) {
          this -> termination.once.value = false;

          #if (defined __STDC_HOSTED__ and __STDC_HOSTED__ == 1) and (__cplusplus >= 201103L or defined _MSVC_LANG) // --> 201402L+
            (void) ::new (&this -> termination.once.guard) ::std::once_flag;
          #endif

          this -> termination.completed = static_cast< ::std::sig_atomic_t>(false);
          this -> termination.requested = static_cast< ::std::sig_atomic_t>(false);
        }

        this -> termination.policy = program::policy::LOAD; // TODO (Lapys) -> Figure out lifetime

        for (int const signals[] = {SIGINT, SIGTERM}; this -> termination.registered != sizeof signals / sizeof(int); ++this -> termination.registered) {
          if (SIG_ERR == ::std::signal(signals[this -> termination.registered], &this -> onexit))
          break;
        }
      #endif
    }

  private:
    #if defined _WIN32
      static ::BOOL WINAPI onexit(::DWORD const reason) {
        switch (reason) {
          case CTRL_BREAK_EVENT: case CTRL_CLOSE_EVENT: case CTRL_C_EVENT: case CTRL_LOGOFF_EVENT: case CTRL_SHUTDOWN_EVENT:
          return FALSE != renum -> extensions.SetEvent(renum -> termination.requested) and WAIT_FAILED != renum -> extensions.WaitForSingleObject(renum -> termination.completed, INFINITE) ? TRUE : FALSE;
        }

        return FALSE;
      }
    #else
      static void onexit(int const reason) {
        switch (reason) {
          #if defined __ANDROID__ or defined __APPLE__ or defined __linux__ or defined __unix__
            case SIGHUP: case SIGQUIT:
          #endif
          case SIGINT: case SIGTERM:
          renum -> termination.requested = static_cast< ::std::sig_atomic_t>(true);
        }
      }
    #endif

    static int onfinish(struct program* const program, enum program::policy::flag const policy = program::policy::DEFER_FINISH) /* noexcept */ {
      if (not program -> termination.once.value or program::policy::PERSIST_FINISH == policy)
      switch (program -> termination.policy) {
        case program::policy::FINISH:
        case program::policy::LOAD: {
          program -> termination.policy = program::policy::UNLOAD;

          if (NULL != program -> termination.finishers)
          while (NULL != program -> termination.finishers -> handler) {
            struct program::finish const *const finish = program -> termination.finishers++;
            finish -> handler(finish -> context, &program -> termination.status);
          }

          program -> termination.finishers  = NULL;
          program -> termination.once.value = true;
          program -> termination.policy     = program::policy::FINISH;
        } break;
        default:;
      }

      return program -> termination.status;
    }
} program = {L"renum", L"./", {program::policy::BEGIN}, {}}; // ->> Singleton instance (across threads)

/* Main */
int main(int count, char* arguments[] /* , char* environment[] */) /* noexcept */ {
  struct library /* final */ {
    static void UNRESOLVED(...) /* noexcept */ {}

    #if defined _WIN32
      struct descriptor /* final */ { union { ::HMODULE handle; ::HMODULE const address; }; ::BOOL (WINAPI *unloader)(::HMODULE); };
      enum    /* : ::std::size_t:3 */ { COUNT = 5u };
      enum id /* : unsigned char:4 */ { kernel32, kernelbase = kernel32, advapi32, bcrypt, cng = bcrypt, shell32, ucrtbase, /* , … */ credui, ole32, oleaut32, taskschd };

      enum library::id const id : 4;
      ::WCHAR          const name[12u + /* --> NUL */ 1u]; // ->> Case-insensitive --> ::LPCWSTR
      union { struct descriptor module; struct descriptor const value; };
    #else // --> defined __ANDROID__ or defined __APPLE__ or defined __linux__ or defined __unix__
      struct descriptor /* final */ { union { void *address, *const handle; }; int (*unloader)(void*); };
      enum    /* : ::std::size_t:1 */ { COUNT = 1u };
      enum id /* : unsigned char:1 */ { _, libc = _, libdl = _, libpthread = _, libsystem_pthread = _, libthr = libpthread, pthread = libpthread };

      enum library::id const id : 1;
      wchar_t          const name[1];
      union { struct descriptor value; struct descriptor const module; };
    #endif

    /* ... */
    ~library() /* noexcept */ {
      if (NULL != this -> value.address and &library::UNRESOLVED != reinterpret_cast<void (*)(...) /* noexcept */>(this -> value.unloader)) // ->> `.address` is non-conforming on Windows
      (void) this -> value.unloader(this -> value.address);                                                                                 // --> dlclose(…) | FreeLibrary(…) | …
    }

    /* ... */
    static void load(struct library libraries[]) /* noexcept */ {
      #if defined _WIN32 // ->> Load the kernel base library first
        libraries[library::kernelbase].module.unloader = reinterpret_cast< ::BOOL (WINAPI*)(::HMODULE)>(&library::UNRESOLVED);

        if (FALSE != ::GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, libraries[library::kernelbase].name, &libraries[library::kernelbase].module.handle)) {
          ::BOOL    (WINAPI *const FreeLibrary)             (::HMODULE)                    = reinterpret_cast< ::BOOL    (WINAPI*)(::HMODULE)>                   (resolve(libraries, library::kernelbase, "FreeLibrary",              &library::UNRESOLVED)); // --> <windows.h>
          ::HMODULE (WINAPI *const LoadLibraryExW)          (::LPCWSTR, ::HANDLE, ::DWORD) = reinterpret_cast< ::HMODULE (WINAPI*)(::LPCWSTR, ::HANDLE, ::DWORD)>(resolve(libraries, library::kernelbase, "LoadLibraryExW",           &library::UNRESOLVED)); // --> <windows.h> --> ::LoadLibraryW(…), ::LoadLibraryExA(…), ::LoadLibraryA(…)
          void             (*const SetDefaultDllDirectories)(...) /* noexcept */           = reinterpret_cast<void       (*)      (...) /* noexcept */>          (resolve(libraries, library::kernelbase, "SetDefaultDllDirectories", &library::UNRESOLVED)); // --> <windows.h>
          ::BOOL    (WINAPI       *SetDllDirectoryW)        (::LPCWSTR)                    = reinterpret_cast< ::BOOL    (WINAPI*)(::LPCWSTR)>                   (resolve(libraries, library::kernelbase, "SetDllDirectoryW",         &library::UNRESOLVED)); // --> <windows.h> --> ::SetDllDirectoryA(…)
          struct path /* final */ {
            union directory { enum /* : ::std::size_t */ { MAXIMUM = /* --> max(…) */ MAX_PATH | /* --> ::UNICODE_STRING::MaximumLength ÷ … */ (static_cast< ::USHORT>(USHRT_MAX) / sizeof(::WCHAR)) }; };
            union folders   { enum /* : ::std::size_t */ { MAXIMUM = 8u + /* --> NUL */ 1u, COUNT = 3u }; };

            enum /* : unsigned char:3 */ {
              ABSOLUTE, // --> "shell:System" "\"                     + .name
              NONE,     // --> "C:\Windows\"  "\" + .folders[…] + '\' + .name
              ROOT,     // --> "%WinDir%"     "\" + .folders[…] + '\' + .name
              UNDEFINED // ->> Insufficient Memory, …
            }             kind : 3;
            ::WCHAR       value[path::directory::MAXIMUM + (sizeof libraries -> name / sizeof(::WCHAR))];
            ::UINT        length;
            ::WCHAR const folders[path::folders::COUNT][path::folders::MAXIMUM];
          } path = {path::NONE, L"", 0u, {L"SYSTEM", L"SYSTEM32", L"SysWOW64"}};

          // ... ->> Microsoft Developer Network (MSDN) documentation uses `::TCHAR` as a shorthand
          if (path::NONE == path.kind) /* --> ::GetSystemDirectoryW(…) */ {
            path.length = ::GetSystemDirectoryW(path.value, sizeof path.value / sizeof(::WCHAR));
            path.kind   = path::directory::MAXIMUM - 1u < path.length ? path::UNDEFINED : 0u != path.length ? path::ABSOLUTE : path::NONE;
          }

          if (path::NONE == path.kind) /* --> ::GetWindowsDirectoryW(…) */ {
            path.length = ::GetWindowsDirectoryW(path.value, sizeof path.value / sizeof(::WCHAR));
            path.kind   = path::directory::MAXIMUM > path::folders::MAXIMUM and path::directory::MAXIMUM - path::folders::MAXIMUM - 1u < path.length ? path::UNDEFINED : 0u != path.length ? path::ROOT : path::NONE;
          }

          if (path::NONE == path.kind) /* --> PresumeWindowsDirectoryW(::LPWSTR, ::UINT) */ {
            ::WCHAR const directory[] = L"C:\\Windows";
            ::UINT  const length      = (sizeof directory / sizeof(::WCHAR)) - 1u;

            if (path::directory::MAXIMUM > path::folders::MAXIMUM and path::directory::MAXIMUM - path::folders::MAXIMUM - 1u < length)
              path.kind = path::UNDEFINED;
            else for (; length != path.length; ++path.length)
              path.value[path.length] = directory[path.length];
          }

          path.value[path::UNDEFINED != path.kind ? path.length++ : 0] = L'\\';

          // ... ->> Load remaining Windows API libraries
          for (struct library *library = libraries; L'\0' != library -> name[0]; ++library)
          if (library != &libraries[library::kernelbase]) // ->> — except the already loaded userland kernel base library
            for (struct /* final */ { ::WCHAR const (*const list)[path::folders::MAXIMUM]; ::std::size_t index; } folders = {
              path::NONE == path.kind or path::ROOT == path.kind ? path.folders         : NULL,
              path::NONE == path.kind or path::ROOT == path.kind ? path::folders::COUNT : 1u
            }; folders.index--; ) {
              ::WCHAR const *const folder = NULL != folders.list ? folders.list[folders.index] : NULL;
              ::UINT               offset                          = 0u;

              // ...
              if (NULL != folder) /* --> ::std::wcscat(::std::wcscat(&path.value[path.length], folder), L"\\") */ {
                for (; L'\0' != folder[offset]; ++offset)
                  path.value[offset + path.length] = folder[offset];

                path.value[offset++ + path.length] = L'\\';
              }

              for (::UINT index = 0u; ; ++index) /* --> ::std::wcscat(&path.value[offset + path.length], library -> name) */ {
                path.value[index + offset + path.length] = library -> name[index];
                if (L'\0' == library -> name[index]) break;
              }

              library -> module.handle = NULL;

              if (path::UNDEFINED != path.kind and FALSE != ::GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, path.value, &library -> module.handle))
              if (NULL != library -> module.handle) {
                library -> module.unloader = reinterpret_cast< ::BOOL (WINAPI*)(::HMODULE)>(&library::UNRESOLVED);
                break;
              }

              if (reinterpret_cast< ::BOOL (WINAPI*)(::HMODULE)>(&library::UNRESOLVED) != FreeLibrary and reinterpret_cast< ::HMODULE (WINAPI*)(::LPCWSTR, ::HANDLE, ::DWORD)>(&library::UNRESOLVED) != LoadLibraryExW) {
                if (&library::UNRESOLVED != SetDefaultDllDirectories)                                                                                                                // --> … or &library::UNRESOLVED != &::AddDllDirectory or &library::UNRESOLVED != &::RemoveDllDirectory
                  library -> module.handle = LoadLibraryExW(path::ABSOLUTE == path.kind ? path.value : library -> name, static_cast< ::HANDLE>(NULL), LOAD_LIBRARY_SEARCH_SYSTEM32); // ->> Supports `LOAD_LIBRARY_SEARCH_*` macro flags

                else if (path::ABSOLUTE == path.kind or path::ROOT == path.kind) {
                  if (reinterpret_cast< ::BOOL (WINAPI*)(::LPCWSTR)>(&library::UNRESOLVED) != SetDllDirectoryW) {
                    if (FALSE != SetDllDirectoryW(L""))                                                      // ->> Process-wide (optional)
                    SetDllDirectoryW = reinterpret_cast< ::BOOL (WINAPI*)(::LPCWSTR)>(&library::UNRESOLVED); // ->> — just once is fine
                  }

                  library -> module.handle = LoadLibraryExW(path.value, static_cast< ::HANDLE>(NULL), LOAD_WITH_ALTERED_SEARCH_PATH | 0x00000000u); // ->> Supports nil macro flags too
                }

                // ...
                if (NULL != library -> module.handle)
                library -> module.unloader = FreeLibrary;
              }
            }
        }
      #elif defined __ANDROID__ or defined __APPLE__ or defined __linux__ or defined __unix__
        #if defined RTLD_DEFAULT // --> defined _GNU_SOURCE
          libraries -> value.address  = RTLD_DEFAULT;
          libraries -> value.unloader = library::UNRESOLVED;
        #else
          libraries -> value.address  = ::dlopen(static_cast<char const*>(NULL), RTLD_LAZY | RTLD_LOCAL); // ->> otherwise `RTLD_NOW | …`
          libraries -> value.unloader = reinterpret_cast<int (*)(void*)>(NULL != libraries -> value.address ? resolve(libraries, library::libdl, "dlclose", &library::UNRESOLVED) : &library::UNRESOLVED); // --> <dlfcn.h>
        #endif
      #else
        (void) libraries;
      #endif
    }

    static void (*resolve(void const* const libraries, unsigned char const id, char const name[], void (*const unresolved)(...) /* noexcept */) /* noexcept */)(...) /* noexcept */ {
      for (struct library const* library = static_cast<struct library const*>(libraries), *const end = library + library::COUNT; end != library and L'\0' != library -> name[0]; ++library)
      if (id == library -> id) /* --> library ≈ libraries[id] */ {
        #if defined _WIN32
          /* extern "C" */ ::INT_PTR FAR CALLBACK UNRESOLVED(void); // --> ::FARPROC

          if (NULL != library -> module.handle) {
            ::FARPROC const procedure = ::GetProcAddress(library -> module.handle, name);
            if (NULL != procedure) return reinterpret_cast<void (*)(...) /* noexcept */>(procedure);
          }
        #elif defined __ANDROID__ or defined __APPLE__ or defined __linux__ or defined __unix__
          void UNRESOLVED(void);

          if (NULL != library -> value.address) {
            void *const symbol = (void) ::dlerror(), ::dlsym(library -> value.address, name);                           // ->> Clear prior linker error diagnostics, then runtime linkage
            if (static_cast<char*>(NULL) == ::dlerror()) return reinterpret_cast<void (*)(...) /* noexcept */>(symbol); // ->> `::std::uintptr_t` indirect unneeded
          }
        #endif

        break;
      }

      return unresolved;
    }
  } libraries[] = {
    #if defined _WIN32
      {library::kernelbase,                  L"kernel32" L".dll", {{{NULL}, NULL}}},
      {library::advapi32,                    L"advapi32" L".dll", {{{NULL}, NULL}}},
      {library::bcrypt,                      L"bcrypt"   L".dll", {{{NULL}, NULL}}},
      {library::shell32,                     L"shell32"  L".dll", {{{NULL}, NULL}}},
      {library::ucrtbase,                    L"ucrtbase" L".dll", {{{NULL}, NULL}}},
      {static_cast<enum library::id>(0x00u), L"",                 {{{NULL}, NULL}}}
    #else // --> defined __ANDROID__ or defined __APPLE__ or defined __linux__ or defined __unix__
      {static_cast<enum library::id>(0x00u), L"", {{{NULL}, NULL}}}
    #endif
  };

  struct console /* final */ {
    static void UNRESOLVED(...) /* noexcept */ {}

    typedef union {
      enum flag /* : signed char:2 */ {
        FLUSH_ON_NEWLINE,                  FLUSH_ON_OVERFLOW,
        NO_ORIENTATION = FLUSH_ON_NEWLINE, MULTIBYTE_ORIENTATION = -1, WIDE_ORIENTATION = 1
      };
    } policy;

    typedef union orientation {
      static enum console::policy::flag get(::std::FILE* const stream) /* noexcept */ {
        int const streamOrientation = ::std::fwide(stream, 0);
        return streamOrientation > 0 ? console::policy::WIDE_ORIENTATION : streamOrientation < 0 ? console::policy::MULTIBYTE_ORIENTATION : console::policy::NO_ORIENTATION;
      }

      static enum console::policy::flag set(::std::FILE* const stream, enum console::policy::flag const orientation) /* noexcept */ {
        switch (orientation) {
          case console::policy::MULTIBYTE_ORIENTATION: if (int const streamOrientation = ::std::fwide(stream, -1)) { return streamOrientation < 0 ? console::policy::MULTIBYTE_ORIENTATION : console::policy::WIDE_ORIENTATION; } break;
          case console::policy::WIDE_ORIENTATION:      if (int const streamOrientation = ::std::fwide(stream, +1)) { return streamOrientation > 0 ? console::policy::WIDE_ORIENTATION : console::policy::MULTIBYTE_ORIENTATION; } break;
          default:;
        }

        return console::policy::NO_ORIENTATION;
      }
    } orientation;

    /* ... */
    struct locale /* final */ {
      struct quotes /* final */ {
        inline static wchar_t const* nounicode() /* noexcept */ { return reinterpret_cast<wchar_t const (&)[/*2*/]>(L"\""     L"\""); } // ->> Risks undefined behaviour pre-C++20
        inline static wchar_t const* unicode  () /* noexcept */ { return reinterpret_cast<wchar_t const (&)[/*2*/]>(L"\u201C" L"\u201D"); }
      };

      wchar_t const *quotes;
      #if defined __ANDROID__ or defined __APPLE__ or defined __linux__ or defined __unix__
        ::locale_t value, prior; // ->> Mutually-exclusive ownership
      #endif
    } locale;

    struct /* final */ {
      #if _WIN32
        int    (__cdecl *_fileno)           (::std::FILE*);
        int    (__cdecl *_setmbcp)          (int);
        int    (__cdecl *_setmode)          (int, int);
        ::BOOL (WINAPI  *SetConsoleOutputCP)(::UINT);
      #elif defined __ANDROID__ or defined __APPLE__ or defined __linux__ or defined __unix__
        void       (*freelocale)(::locale_t);
        ::locale_t (*newlocale) (int, char const[], ::locale_t)
        ::locale_t (*uselocale) (::locale_t);
      #endif
    } extensions;

    /* ... */
    ~console() /* noexcept */ {
      #if defined __ANDROID__ or defined __APPLE__ or defined __linux__ or defined __unix__
      if (reinterpret_cast<void (*)(::locale_t)>(&console::UNRESOLVED) != this -> extensions.freelocale and reinterpret_cast< ::locale_t (*)(::locale_t)>(&console::UNRESOLVED) != this -> extensions.uselocale) {
        if (static_cast< ::locale_t>(0) != this -> locale.prior and this -> locale.prior != this -> locale.value ? static_cast< ::locale_t>(0) != this -> extensions.uselocale(this -> locale.prior) : false) {
          if (static_cast< ::locale_t>(0) != this -> locale.value and LC_GLOBAL_LOCALE != this -> locale.value)
            this -> extensions.freelocale(this -> locale.value);

          this -> locale.value = this -> locale.prior;
          this -> locale.prior = static_cast< ::locale_t>(0); // ->> or `LC_GLOBAL_LOCALE` logically
        }

        else if (this -> locale.value == this -> extensions.uselocale(static_cast< ::locale_t>(0)) ? static_cast< ::locale_t>(0) != this -> extensions.uselocale(LC_GLOBAL_LOCALE) : true) {
          if (static_cast< ::locale_t>(0) != this -> locale.value and LC_GLOBAL_LOCALE != this -> locale.value)
            this -> extensions.freelocale(this -> locale.value);

          this -> locale.value = static_cast< ::locale_t>(0);
        }
      }
      #endif
    }

    /* ... */
    inline static bool buffer(::std::FILE* const stream, char buffer[], ::std::size_t const size, enum console::policy::flag const policy = console::policy::FLUSH_ON_OVERFLOW) /* noexcept */ {
      if (NULL == buffer) {
        ::std::setbuf(stream, static_cast<char*>(NULL)); // --> ::std::setvbuf(stream, static_cast<char*>(NULL), _IONBF, 0u)
        return true;
      }

      switch (policy) {
        case console::policy::FLUSH_ON_NEWLINE:  return 0 == ::std::setvbuf(stream, buffer, _IOLBF, size);
        case console::policy::FLUSH_ON_OVERFLOW: return 0 == ::std::setvbuf(stream, buffer, _IOFBF, size);
        default:                                 return 0 == ::std::setvbuf(stream, buffer, _IONBF, size);
      }
    }

    inline static bool flush(::std::FILE* const stream) /* noexcept */ {
      return 0 == ::std::fflush(stream);
    }

    #if defined _WIN32
      static int (format)(::std::FILE* const stream, _Printf_format_string_ wchar_t const* format, ...) /* noexcept */
    #else
      /* [[gnu::format(wprintf, 2, 3)]] */
      static int (format)(::std::FILE* const stream, wchar_t const* format, ...) /* noexcept */
    #endif
    {
      ::std::va_list   arguments;
      int              count = 0; // ->> Logically, `INT_MAX < count` is Undefined Behaviour
      ::std::mbstate_t state = ::std::mbstate_t();

      // ... ->> Pessimizes multibyte orientation
      va_start(arguments, format);

      if (console::policy::MULTIBYTE_ORIENTATION != console::orientation::get(stream)) {
        count = ::std::vfwprintf(stream, format, arguments);
        return va_end(arguments), count;
      }

      for (::std::size_t index = 0u; ; )
      switch (format[index]) {
        case L'\0': {
          if (index > static_cast< ::std::size_t>(INT_MAX - count))                                      return va_end(arguments), -1; // --> EOVERFLOW
          if (not console::text(stream, format, &format[index], console::policy::MULTIBYTE_ORIENTATION)) return va_end(arguments), -1; // --> EILSEQ

          return count + index;
        }

        case L'%': switch (format[++index]) {
          case L'%': {
            if (index > static_cast< ::std::size_t>(INT_MAX - count))                                      return va_end(arguments), -1; // --> EOVERFLOW
            if (not console::text(stream, format, &format[index], console::policy::MULTIBYTE_ORIENTATION)) return va_end(arguments), -1; // --> EILSEQ

            count  += index;
            format += index + 1u;
            index   = 0u;
          } break;

          default: {
            struct modifier /* final */ {
              enum /* : unsigned char */ {
                h,  l,  L,           // ->> C++98       --> short,      long,            long double
                hh, j,  ll, t,   z,  // ->> C++11       --> […] char,   ::std::intmax_t, long long,  ::std::ptrdiff_t,   ::std::size_t
                D,  DD, H,  wfN, wN, // ->> C++26 (C23) --> _Decimal64, _Decimal128,     _Decimal32, ::std::int_fastN_t, ::std::intN_t
              }              id : 4;
              wchar_t const *value; // --> wchar_t const[4]
            } const        modifiers[] = {{modifier::hh, L"hh"}, {modifier::h, L"h"}, {modifier::j, L"j"}, {modifier::L, L"L"}, {modifier::ll, L"ll"}, {modifier::l, L"l"}, {modifier::t, L"t"}, {modifier::z, L"z"}};
            char           specifier[/* --> max(…) */ (MB_LEN_MAX | 11u) + 1u]; // ->> Maximum length sans flags, precision, and width (e.g. `"%0- +*.*lld"`, `"%#0- +*.*Lf"`, …)
            wchar_t const *terminator;
            wchar_t const  terminators[] = L"\0" L"cdEefGginopsuXx" L"AaF" L"Bb"; // ->> C++98; C++11; C++26

            // ...
            if (index - 1u > static_cast< ::std::size_t>(INT_MAX - count))                                      return va_end(arguments), -1; // --> EOVERFLOW
            if (not console::text(stream, format, &format[index - 1u], console::policy::MULTIBYTE_ORIENTATION)) return va_end(arguments), -1; // --> EILSEQ

            count  += index - 1u;
            format += index - 1u;
            index   = 1u;

            // ...
            do for (terminator = terminators; terminator != &terminators[sizeof terminators / sizeof(wchar_t)]; ++terminator) {
              if (format[index] == *terminator)
              break;
            } while (++index, terminator == &terminators[sizeof terminators / sizeof(wchar_t)]);

            if (L'\0' == *terminator) {
              --index;
              continue;
            }

            #if true
              if (index > sizeof specifier / sizeof(wchar_t))
              return va_end(arguments), -1; // --> ENOMEM
              // ::std::fprintf(stream, format[0:index], va_arg(arguments, …));
            #else
              for (char *bytes = specifier; ; ) {
                ::std::size_t const subcount = ::std::wcrtomb(bytes, *format, &state);

                // ...
                if (subcount == static_cast< ::std::size_t>(-1) or subcount > &specifier[sizeof specifier / sizeof(char)] - bytes)
                return va_end(arguments), -1; // --> ENOMEM

                bytes += subcount;

                if (*(format++) == *terminator) {
                  *bytes = '\0';
                  break;
                }
              }

              int subcount; // --> ::std::vfprintf(…)
              subcount = ::std::vfprintf(stream, specifier, arguments); // NO, arguments is indeterminate and subcount is byte-based rather than wide-based
                                                                        // if windows, %c and %s are wide by default
                                                                        // consider supporting extended/ vendor specifiers
                                                                        // let console::text() reuse mbstate_t

              if (subcount < 0)               return va_end(arguments), subcount; // ->> ERROR
              if (subcount > INT_MAX - count) return va_end(arguments), -1;       // --> EOVERFLOW

              count  += subcount;
              format += 1;
              index   = 0u;
            #endif
          }
        } break;
      }
    }

    void load(void const* const libraries, void (*(*const resolve)(void const*, unsigned char, char const[], void (*)(...) /* noexcept */) /* noexcept */)(...) /* noexcept */) /* noexcept */ {
      #if _WIN32
        this -> extensions._fileno            = reinterpret_cast<int     (__cdecl*)(::std::FILE*)>(resolve(libraries, library::ucrtbase,   "_fileno",            &console::UNRESOLVED)); // --> <stdio.h>
        this -> extensions._setmbcp           = reinterpret_cast<int     (__cdecl*)(int)>         (resolve(libraries, library::ucrtbase,   "_setmbcp",           &console::UNRESOLVED)); // --> <mbctype.h>
        this -> extensions._setmode           = reinterpret_cast<int     (__cdecl*)(int, int)>    (resolve(libraries, library::ucrtbase,   "_setmode",           &console::UNRESOLVED)); // --> <io.h>
        this -> extensions.SetConsoleOutputCP = reinterpret_cast< ::BOOL (WINAPI*) (::UINT)>      (resolve(libraries, library::kernelbase, "SetConsoleOutputCP", &console::UNRESOLVED)); // --> <windows.h>
      #elif defined __ANDROID__ or defined __APPLE__ or defined __linux__ or defined __unix__
        this -> extensions.freelocale = reinterpret_cast<void        (*)(::locale_t)>                   (resolve(libraries, library::libc, "freelocale", &console::UNRESOLVED)); // --> <locale.h>
        this -> extensions.newlocale  = reinterpret_cast< ::locale_t (*)(int, char const[], ::locale_t)>(resolve(libraries, library::libc, "newlocale",  &console::UNRESOLVED)); // --> <locale.h>
        this -> extensions.uselocale  = reinterpret_cast< ::locale_t (*)(::locale_t)>                   (resolve(libraries, library::libc, "uselocale",  &console::UNRESOLVED)); // --> <locale.h>

        this -> locale.prior = static_cast< ::locale_t>(0);
        this -> locale.value = static_cast< ::locale_t>(0);
      #else
        (void) libraries, (void) resolve;
      #endif
    }

    private:
      static bool text(::std::FILE* const stream, wchar_t const begin[], wchar_t const end[], enum console::policy::flag const) /* noexcept */ {
        if (begin != end) {
          char             bytes[MB_LEN_MAX]; // --> char[MB_CUR_MAX]
          ::std::mbstate_t state;

          // ...
          state = ::std::mbstate_t();

          for (wchar_t const *text = begin; text != end; ++text) {
            if (::std::wcrtomb(bytes, *text, &state) == static_cast< ::std::size_t>(-1))
            return false;
          }

          state = ::std::mbstate_t();

          for (wchar_t const *text = begin; text != end; ++text) {
            ::std::size_t const count = ::std::wcrtomb(bytes, *text, &state);

            if (count != ::std::fwrite(bytes, sizeof(char), count, stream))
            return false;
          }
        }

        return true;
      }

    public:
      static unsigned char text(::std::FILE* const stream, char const character, wchar_t const escape[] = L"", wchar_t const delimiters[2] = L"\0", enum console::policy::flag const orientation = console::policy::NO_ORIENTATION) /* noexcept [[nonnull]] */ {
        ::std::mbstate_t state = ::std::mbstate_t();
        wchar_t          wideCharacter;

        // ...
        switch (::std::mbrtowc(&wideCharacter, &character, 1u, &state)) {
          case static_cast< ::std::size_t>(-2):            // ->> Incomplete
          case static_cast< ::std::size_t>(-1): return 0u; // ->> Invalid
        }

        return console::text(stream, wideCharacter, escape, delimiters, console::policy::NO_ORIENTATION == orientation ? console::orientation::get(stream) : orientation);
      }

      static ::std::size_t text(::std::FILE* const stream, char const* text, wchar_t const escape[] = L"", wchar_t const delimiters[2] = L"\0", enum console::policy::flag orientation = console::policy::NO_ORIENTATION) /* noexcept [[nonnull]] */ {
        ::std::size_t    length = 0u;
        ::std::mbstate_t state  = ::std::mbstate_t();

        // ... ->> Handles indeterminately-terminated text
        orientation = console::policy::NO_ORIENTATION == orientation ? console::orientation::get(stream) : orientation;

        if (L'\0' != delimiters[0]) {
          if (not console::text(stream, delimiters[0], L"", L"\0", orientation))
          return 0u;

          ++length;
        }

        while ('\0' != *text) {
          wchar_t       character;
          ::std::size_t sublength = 0u;

          // ...
          while (static_cast< ::std::size_t>(MB_LEN_MAX) != ++sublength) {
            if ('\0' == text[sublength])
            break;
          }

          switch (sublength = ::std::mbrtowc(&character, text, sublength, &state)) {
            case static_cast< ::std::size_t>(-2):                // ->> Incomplete
            case static_cast< ::std::size_t>(-1): return 0u;     // ->> Invalid
            case 0x00u:                           return length; // ->> NUL-terminated
          }

          if (not console::text(stream, character, escape, L"\0", orientation))
          return 0u;

          length++;
          text += sublength;
        }

        if (L'\0' != delimiters[0] and L'\0' != delimiters[1]) {
          if (not console::text(stream, delimiters[1], L"", L"\0", orientation))
          return 0u;

          ++length;
        }

        return length;
      }

      static unsigned char text(::std::FILE* const stream, wchar_t const character, wchar_t const* escape = L"", wchar_t const delimiters[2] = L"\0", enum console::policy::flag orientation = console::policy::NO_ORIENTATION) /* noexcept [[nonnull]] */ {
        unsigned char length /* : 3 */ = 0u;

        // ... ->> Pessimizes multibyte orientation
        if (console::policy::MULTIBYTE_ORIENTATION != orientation) {
          if    (L'\0' != delimiters[0])                                               { length += WEOF != ::std::fputwc(delimiters[0], stream); }
          while (L'\0' != *escape) if (character == L'\\' or character == *(escape++)) { length += WEOF != ::std::fputwc(L'\\',         stream); break; }

          if (WEOF == ::std::fputwc(character, stream)) return 0u; length += 1u;
          if (L'\0' != delimiters[0] and L'\0' != delimiters[1]) { length += WEOF != ::std::fputwc(delimiters[1], stream); }
        }

        else {
          char                                                          bytes[MB_LEN_MAX]; // --> char[MB_CUR_MAX]
          ::std::size_t                                                 count;
          struct /* final */ { ::std::mbstate_t character, delimiter; } states = {::std::mbstate_t(), ::std::mbstate_t()};

          // ...
          if (L'\0' != delimiters[0]) { count = ::std::wcrtomb(bytes, delimiters[0], &states.delimiter); length += count != static_cast< ::std::size_t>(-1) ? count == ::std::fwrite(bytes, sizeof(char), count, stream) : 0u; }
          while (L'\0' != *escape) if (character == L'\\' or character == *(escape++)) { length += ::std::fwrite(&static_cast<char const&>('\\'), sizeof(char), 1u, stream) == 1u; break; }

          count = ::std::wcrtomb(bytes, character, &states.character);

          if (count == static_cast< ::std::size_t>(-1) or count != ::std::fwrite(bytes, sizeof(char), count, stream)) return 0u;    length += 1u;
          if (L'\0' != delimiters[0] and L'\0' != delimiters[1]) { count = ::std::wcrtomb(bytes, delimiters[1], &states.delimiter); length += count != static_cast< ::std::size_t>(-1) ? count == ::std::fwrite(bytes, sizeof(char), count, stream) : 0u; }
        }

        return length;
      }

      static ::std::size_t text(::std::FILE* const stream, wchar_t const* text, wchar_t const escape[] = L"", wchar_t const delimiters[2] = L"\0", enum console::policy::flag orientation = console::policy::NO_ORIENTATION) /* noexcept [[nonnull]] */ {
        ::std::size_t length = 0u;

        // ... ->> Handles indeterminately-terminated text
        orientation = console::policy::NO_ORIENTATION == orientation ? console::orientation::get(stream) : orientation;

        if    (L'\0' != delimiters[0])                           { if (not console::text(stream, delimiters[0], L"",    L"\0", orientation)) return 0u; ++length; }
        while (L'\0' != *text)                                   { if (not console::text(stream, *(text++),     escape, L"\0", orientation)) return 0u; ++length; }
        if    (L'\0' != delimiters[0] and '\0' != delimiters[1]) { if (not console::text(stream, delimiters[1], L"",    L"\0", orientation)) return 0u; ++length; }

        return length;
      }
  } console = {{console::locale::quotes::nounicode()}, {}};

  struct memory /* final */ {
    static void UNRESOLVED(...) /* noexcept */ {}

    typedef union {
      enum flag /* : unsigned char */ {
        PRESERVE_MEMORY  = 0x1u, // ->> Destroys objects contained in `.value` prior
        RANDOMIZE_MEMORY = 0x2u, // ->> Needn’t be Cryptographically Secure (PRNG)
        RAW_MEMORY       = 0x4u,
        ZERO_MEMORY      = 0x8u
      };

      enum { BUFFERED };
    } policy;

    /* ... */
    unsigned char  buffer[4096]; // ->> Arbitrarily-sized
    unsigned char *value;        // ->> Unique ownership
    ::std::size_t  capacity;
    struct /* final */ {
      #if defined _WIN32
        ::NTSTATUS (WINAPI *BCryptGenRandom)(::BCRYPT_ALG_HANDLE, ::PUCHAR, ::ULONG, ::ULONG);
        ::BOOLEAN  (WINAPI *RtlGenRandom)   (::PVOID, ::ULONG);
      #elif defined __ANDROID__ or defined __APPLE__ or defined __linux__ or defined __unix__
        void      (*bzero)         (void*, ::std::size_t);
        void      (*explicit_bzero)(void*, ::std::size_t);
        int       (*getentropy)    (void*, ::std::size_t);
        ::ssize_t (*getrandom)     (void*, ::std::size_t, unsigned);
      #endif
    } extensions;

    /* ... */
    ~memory() /* noexcept */ {
      ::delete[] this -> value;
      this -> value = NULL;
    }

    /* ... */
    void load(void const* const libraries, void (*(*const resolve)(void const*, unsigned char, char const[], void (*)(...) /* noexcept */) /* noexcept */)(...) /* noexcept */) /* noexcept */ {
      #if defined _WIN32
        this -> extensions.BCryptGenRandom = reinterpret_cast< ::NTSTATUS (WINAPI*) (::BCRYPT_ALG_HANDLE, ::PUCHAR, ::ULONG, ::ULONG)>(resolve(libraries, library::bcrypt,   "BCryptGenRandom",   &memory::UNRESOLVED)); // --> <bcrypt.h>
        this -> extensions.RtlGenRandom    = reinterpret_cast< ::BOOLEAN  (WINAPI*) (::PVOID, ::ULONG)>                               (resolve(libraries, library::advapi32, "SystemFunction036", &memory::UNRESOLVED)); // --> <ntsecapi.h>
      #elif defined __ANDROID__ or defined __APPLE__ or defined __linux__ or defined __unix__
        this -> extensions.bzero          = reinterpret_cast<void       (*)(void*, ::std::size_t)>          (resolve(libraries, library::libc, "bzero",          &memory::UNRESOLVED)); // --> <strings.h>
        this -> extensions.explicit_bzero = reinterpret_cast<void       (*)(void*, ::std::size_t)>          (resolve(libraries, library::libc, "explicit_bzero", &memory::UNRESOLVED)); // --> <string.h>
        this -> extensions.getentropy     = reinterpret_cast<int        (*)(void*, ::std::size_t)>          (resolve(libraries, library::libc, "getentropy",     &memory::UNRESOLVED)); // --> <sys/random.h>
        this -> extensions.getrandom      = reinterpret_cast< ::ssize_t (*)(void*, ::std::size_t, unsigned)>(resolve(libraries, library::libc, "getrandom",      &memory::UNRESOLVED)); // --> <sys/random.h>
      #else
        (void) libraries, (void) resolve;
      #endif
    }

    void randomize(unsigned char* bytes, ::std::size_t size) const /* noexcept */ {
      #if defined _WIN32
        if (reinterpret_cast< ::NTSTATUS (WINAPI*)(::BCRYPT_ALG_HANDLE, ::PUCHAR, ::ULONG, ::ULONG)>(&memory::UNRESOLVED) != this -> extensions.BCryptGenRandom)
        for (::ULONG count; size; (bytes += count), (size -= count)) {
          count = ULONG_MAX < size ? ULONG_MAX : size; // --> min(…)
          if (STATUS_SUCCESS != this -> extensions.BCryptGenRandom(static_cast< ::BCRYPT_ALG_HANDLE>(NULL), bytes, count, BCRYPT_USE_SYSTEM_PREFERRED_RNG)) break;
        } // ->> CTR_DRBG portion of NIST SP800-90 standard (previously used the FIPS 186-2 standard)

        if (reinterpret_cast< ::BOOLEAN (WINAPI*)(::PVOID, ::ULONG)>(&memory::UNRESOLVED) != this -> extensions.RtlGenRandom)
        for (::ULONG count; size; (bytes += count), (size -= count)) {
          count = ULONG_MAX < size ? ULONG_MAX : size; // --> min(…)
          if (FALSE == this -> extensions.RtlGenRandom(bytes, count)) break;
        }
      #elif defined __ANDROID__ or defined __APPLE__ or defined __linux__ or defined __unix__
        if (reinterpret_cast<int (*)(void*, ::std::size_t)>(&memory::UNRESOLVED) != this -> extensions.getentropy)
        for (::std::size_t count; size; (bytes += count), (size -= count)) {
          count = size < 256u ? size : 256u; // --> min(…)
          if (this -> extensions.getentropy(bytes, count) == -1) break;
        }

        if (reinterpret_cast< ::ssize_t (*)(void*, ::std::size_t, unsigned)>(&memory::UNRESOLVED) != this -> extensions.getrandom)
        for (::ssize_t count; size; (bytes += count), (size -= count)) {
          count = this -> extensions.getrandom(bytes, size, 0x00u /* | GRND_NONBLOCK | GRND_RANDOM */);

          if      (count == -1 and EINTR == errno) count = 0;
          else if (count <= 0)                     break;
        }
      #endif
      unsigned seed = 0u;

      // ... ->> Seed with `bytes` —
      for (unsigned char const volatile *byte = &reinterpret_cast<unsigned char const volatile*>(&bytes)[sizeof(unsigned char*)]; byte != reinterpret_cast<unsigned char const*>(&bytes); )
      seed = *--byte | (seed << 8u); // --> min(CHAR_BIT)

      #if __STDC_HOSTED__
        for (::std::srand(seed); size--; ) // ->> — process-wide
        *const_cast<unsigned char volatile*>(bytes++) = ::std::rand(); // --> Windows’ `::rand_s(…)` defers to `::RtlGenRandom(…)`
      #else
        for (; size--; seed = (seed * 25173u) + 13849u)       // ->> 16-bit full-period mixed (affine) Linear Congruential Generator
        *const_cast<unsigned char volatile*>(bytes++) = seed; // ->> The high-end (`seed >> ((CHAR_BIT * sizeof(unsigned)) - CHAR_BIT)`) has better statistical properties
      #endif
    }

    unsigned char* reserve(::std::size_t const capacity, enum memory::policy::flag const policy = static_cast<enum memory::policy::flag>(memory::policy::PRESERVE_MEMORY | memory::policy::ZERO_MEMORY)) /* ->> Aligned to `__STDCPP_DEFAULT_NEW_ALIGNMENT__` (since C++17) or `alignof(::std::max_align_t)` (since C++11) */ {
      if (capacity > this -> capacity) {
        if (unsigned char *const allocation = ::new (::std::nothrow) unsigned char[capacity]) /* --> not NULL */ {
          if (not (static_cast<unsigned char>(policy) & static_cast<unsigned char>(memory::policy::RAW_MEMORY))) {
            if      (static_cast<unsigned char>(policy) & static_cast<unsigned char>(memory::policy::ZERO_MEMORY))      this -> zero     (allocation, capacity);
            else if (static_cast<unsigned char>(policy) & static_cast<unsigned char>(memory::policy::RANDOMIZE_MEMORY)) this -> randomize(allocation, capacity);
          }

          if (NULL != this -> value) {
            // ... --> ::std::memcpy(allocation, this -> value, this -> capacity)
            if (static_cast<unsigned char>(policy) & static_cast<unsigned char>(memory::policy::PRESERVE_MEMORY)) {
              for (unsigned char volatile *destination = &allocation[this -> capacity], *source = &this -> value[this -> capacity]; source != this -> value; )
              *--destination = *--source;
            }

            // ... ->> In case `.value` can be inspected after deletion/ release
            if (not (static_cast<unsigned char>(policy) & static_cast<unsigned char>(memory::policy::RAW_MEMORY))) {
              if      (static_cast<unsigned char>(policy) & static_cast<unsigned char>(memory::policy::ZERO_MEMORY))      this -> zero     (this -> value, this -> capacity);
              else if (static_cast<unsigned char>(policy) & static_cast<unsigned char>(memory::policy::RANDOMIZE_MEMORY)) this -> randomize(this -> value, this -> capacity);
            }
          }

          ::delete[] this -> value;

          this -> capacity = capacity;
          this -> value    = allocation;

          return this -> value;
        }

        return NULL;
      }

      return this -> value;
    }

    void zero(unsigned char* bytes, ::std::size_t size) const /* noexcept */ {
      #if defined _WIN32
        #if defined _MSC_VER and defined NTDDI_VERSION ? NTDDI_VERSION+0 >= 0x0A000010 : false
          #pragma comment(lib, "volatileaccessu.lib")
          return (void) SecureZeroMemory2(static_cast<void volatile*>(bytes), size); // --> RtlSecureZeroMemory2(…)
        #elif defined SecureZeroMemory
          return (void) SecureZeroMemory(bytes, size); // --> RtlSecureZeroMemory(…)
        #elif defined ZeroMemory
          ZeroMemory(static_cast<void*>(bytes), size); // --> RtlZeroMemory(…)
        #endif
      #elif defined __ANDROID__ or defined __APPLE__ or defined __linux__ or defined __unix__
        if (reinterpret_cast<void (*)(void*, ::std::size_t)>(&memory::UNRESOLVED) != this -> extensions.explicit_bzero)
        return this -> extensions.explicit_bzero(bytes, size);

        if (reinterpret_cast<void (*)(void*, ::std::size_t)>(&memory::UNRESOLVED) != this -> extensions.bzero)
        return this -> extensions.bzero(bytes, size);
      #endif

      while (size--)                                         // -|> Consider environment-dependent wider strides (e.g. `unsigned char[8]`/ `unsigned long` zeroing) where all bits participate in value representation
      *const_cast<unsigned char volatile*>(bytes++) = 0x00u; // --> ::std::memset_explicit(allocation, 0x00, capacity)
    }
  } memory = {{}, memory.buffer, sizeof memory.buffer, {}};

  struct option /* final */ {
    enum flag /* : unsigned char */ {
      DIGITS,       // ->> Indexing characters e.g. `10.png`, `11.jpg`, and so on from arabic numerals --> "0123456789"
      HELP,         // ->> Script information                                                          --> true
      HIDDEN_FILES, // ->> Renumerate hidden files                                                     --> false
      INDEX,        // ->> Index start                                                                 --> "1"
      INPUT,        // ->> `printf(…)`-formatted filter for indexed files                              --> "%s"
      OUTPUT,       // ->> `printf(…)`-formatted filter for renamed files                              --> "%u"
      PADDING,      // ->> Padding character to format indexes to the same length (NUL does not pad)   --> '0'
      REVERSE,      // ->> Reversed indexing                                                           --> false
      SYSTEM_FILES, // ->> Renumerate system files                                                     --> false

      HISTORY_FILES
    };

    struct namelist /* final */ { char const *pre, *values; };
    struct nameset  /* final */ {
      union { struct namelist full,  longname,  verbose; };     // --> "--"
      union { struct namelist alias, shortname, abbreviated; }; // --> "-"
      struct namelist extended;                                 // --> "/", …
    };

    enum option::flag const flag;                           // ->> There can be multiple switches per flag rather than overriding prior switches
    union { struct nameset name; struct namelist *names; }; // ->> Exclusively initialize either pre-/ user-allocated names (explicit tagging required)
    union /* --> alignas(std::max_align_t) */ {
      unsigned char address[/* --> max(…) */ sizeof(long double) | sizeof(std::size_t) | sizeof(void*) | sizeof(void (*)(...)) | sizeof(void (option::*)(...))];
      #if __cplusplus >= 201103L or defined _MSVC_LANG // --> 201402L+
        ::std::max_align_t const _0;
      #endif
      long double   const _1;
      ::std::size_t const _2;
      void         *const _3, (*const _4)(...), (option:: *const _5)(...);
    }     memory;
    void *value; // ->> “Blessed” versatile representation of `memory`
  } options[] = {
    {option::DIGITS,       {{{{"/" "\0" "--" "\0", "digits"       "\0"}},               {{"/" "\0" "-" "\0", "d"  "\0"}},          {}}}, {{}}, ::new (options[0].memory.address) char const*("0123456789")},
    {option::HELP,         {{{{"/" "\0" "--" "\0", "help"         "\0"}},               {{"/" "\0",          "?"  "\0"}},          {}}}, {{}}, ::new (options[1].memory.address) bool       (true)},
    {option::HIDDEN_FILES, {{{{"/" "\0" "--" "\0", "hidden-files" "\0"}},               {{"/" "\0" "-" "\0", "hf" "\0"}},          {}}}, {{}}, ::new (options[2].memory.address) bool       (false)},
    {option::INDEX,        {{{{"/" "\0" "--" "\0", "index"        "\0"}},               {{"/" "\0" "-" "\0", "s"  "\0"}},          {}}}, {{}}, ::new (options[3].memory.address) char const*("1")},
    {option::INPUT,        {{{{"/" "\0" "--" "\0", "input"        "\0" "filter" "\0"}}, {{"/" "\0" "-" "\0", "i"  "\0" "f" "\0"}}, {}}}, {{}}, ::new (options[4].memory.address) char const*("%s")},
    {option::OUTPUT,       {{{{"/" "\0" "--" "\0", "output"       "\0" "rename" "\0"}}, {{"/" "\0" "-" "\0", "o"  "\0"}},          {}}}, {{}}, ::new (options[5].memory.address) char const*("%u")},
    {option::PADDING,      {{{{"/" "\0" "--" "\0", "padding"      "\0"}},               {{"/" "\0" "-" "\0", "p"  "\0"}},          {}}}, {{}}, ::new (options[6].memory.address) char       ('0')},
    {option::REVERSE,      {{{{"/" "\0" "--" "\0", "reverse"      "\0"}},               {{"/" "\0" "-" "\0", "r"  "\0"}},          {}}}, {{}}, ::new (options[7].memory.address) bool       (false)},
    {option::SYSTEM_FILES, {{{{"/" "\0" "--" "\0", "system-files" "\0"}},               {{"/" "\0" "-" "\0", "sf" "\0"}},          {}}}, {{}}, ::new (options[8].memory.address) bool       (false)}
  };

  /* ... */
  (void) console.buffer(stderr, static_cast<char*>(NULL), ::std::size_t());
  library::load(libraries);
    console.load(libraries, &library::resolve);
    memory .load(libraries, &library::resolve);
    program.load(libraries, &library::resolve); // --> renum = &program;

  // ... ->> Assume (robustly) standard (input/)output as Unicode (UTF-8) --> console.locale.set(…)
  #if defined _WIN32 // ->> Can’t assume locale code page with `::SetThreadLocale(…)` from `CP_THREAD_ACP` to Unicode
    enum /* : ::UINT */ { CP_UTF32BE = 12001u, CP_UTF32LE = 12000u, CP_UTF16BE = 1201u, CP_UTF16LE = 1200u }; // ->> Wide character representation --> wchar_t

    // ... ->> Assume standard console output as Unicode (analogous to `::SetConsoleCP(…)` for standard console input)
    if (reinterpret_cast< ::BOOL (WINAPI*)(::UINT)>(&console::UNRESOLVED) != console.extensions.SetConsoleOutputCP)
    for (::UINT const pages[] = {CP_UTF8, CP_UTF16LE /* , CP_UTF32LE, CP_UTF7 */}, *page = pages; page != &pages[sizeof pages / sizeof(::UINT)]; ++page) {
      if (FALSE != console.extensions.SetConsoleOutputCP(*page)) // ->> Process-wide (for attached consoles)
      break;
    }

    // ... ->> Assume multibyte code page from `::std::setlocale(…)`’s `_MB_CP_LOCALE` to Unicode
    if (reinterpret_cast<int (__cdecl*)(int)>(&console::UNRESOLVED) != console.extensions._setmbcp)
    for (int const pages[] = {/* --> static_cast<int>(CP_UTF8) */ _MB_CP_UTF8 /* , … */}, *page = pages; page != &pages[sizeof pages / sizeof(int)]; ++page) {
      if (0 == console.extensions._setmbcp(*page)) // ->> Process-wide
      break;
    }

    // ... ->> Assume standard file stream modes as Unicode character conversion (with CRLF translations)
    if (reinterpret_cast<int (__cdecl*)(::std::FILE*)>(&console::UNRESOLVED) != console.extensions._fileno and reinterpret_cast<int (__cdecl*)(int, int)>(&console::UNRESOLVED) != console.extensions._setmode)
    for (::std::FILE *const streams[] = {stdout, stderr}, *const *stream = streams; stream != &streams[sizeof streams / sizeof(::std::FILE*)]; ++stream) {
      if (0 == ::std::fflush(*stream))
      for (int const descriptor = console.extensions._fileno(*stream), translations[] = {_O_U8TEXT, _O_WTEXT, _O_U16TEXT, _O_BINARY /* | _O_RAW */}, *translation = translations; descriptor != -1 and translation != &translations[sizeof translations / sizeof(int)]; ++translation) {
        if (console.extensions._setmode(descriptor, *translation) != -1)
        break;
      }
    }
  #endif

  for (char const *const locales[] /* --> char const[][23] */ = {
    "C.UTF-8", // ->> GNU C Library: Language-neutral Unicode              --> __GLIBC__
    "UTF-8",   // ->> Macintosh                                            --> __APPLE__
    ".UTF-8",  // ->> Windows: User’s default locale that supports Unicode --> _WIN32
    #if false
      "aa_DJ.UTF-8",  "aa_ER.UTF-8",  "aa_ET.UTF-8",                                                                                                                                                                                                                                                 // ->> Afar (Djibouti, Eritrea, Ethiopia)
      "af_ZA.UTF-8",  "agr_PE.UTF-8", "ak_GH.UTF-8", "am_ET.UTF-8", "an_ES.UTF-8", "anp_IN.UTF-8",                                                                                                                                                                                                   // ->> Afrikaans (South Africa), Aguaruna (Peru), Akan (Ghana), Amharic (Ethiopia), Aragonese (Spain), Angika (India)
      "ar_AE.UTF-8",  "ar_BH.UTF-8",  "ar_DZ.UTF-8", "ar_EG.UTF-8", "ar_IN.UTF-8", "ar_IQ.UTF-8", "ar_JO.UTF-8", "ar_KW.UTF-8", "ar_LB.UTF-8", "ar_LY.UTF-8", "ar_MA.UTF-8", "ar_OM.UTF-8", "ar_QA.UTF-8", "ar_SA.UTF-8", "ar_SD.UTF-8", "ar_SS.UTF-8", "ar_SY.UTF-8", "ar_TN.UTF-8", "ar_YE.UTF-8", // ->> Arabic (United Arab Emirates, Bahrain, Algeria, Egypt, India, Iraq, Jordan, Kuwait, Lebanon, Libya, Morocco, Oman, Qatar, Saudi Arabia, Sudan, South Sudan, Syria, Tunisia, Yemen)
      "as_IN.UTF-8",  "ast_ES.UTF-8", "ayc_PE.UTF-8",                                                                                                                                                                                                                                                // ->> Assamese (India), Asturian (Spain), Southern Aymara (Peru)
      "az_AZ.UTF-8",  "az_IR.UTF-8",                                                                                                                                                                                                                                                                 // ->> Azerbaijani (Azerbaijan, Iran)
      "be_BY.UTF-8",  "be_BY.UTF-8@latin",                                                                                                                                                                                                                                                           // ->> Belarusian (Belarus)
      "bem_ZM.UTF-8", "ber_DZ.UTF-8", "ber_MA.UTF-8", "bg_BG.UTF-8", "bhb_IN.UTF-8", "bho_IN.UTF-8", "bho_NP.UTF-8", "bi_VU.UTF-8",                                                                                                                                                                  // ->> Bemba (Zambia), Amazigh (Algeria), Berber (Morocco), Bulgarian (Bulgaria), Bhili (India), Bhojpuri (India), Bhojpuri (Nepal), Bislama (Vanuatu)
      "bn_BD.UTF-8",  "bn_IN.UTF-8",                                                                                                                                                                                                                                                                 // ->> Bengali (Bangladesh, India)
      "bo_CN.UTF-8",  "bo_IN.UTF-8",                                                                                                                                                                                                                                                                 // ->> Tibetan (China, India)
      "br_FR.UTF-8",  "brx_IN.UTF-8", "bs_BA.UTF-8",          "byn_ER.UTF-8",                                                                                                                                                                                                                        // ->> Breton (France), Bodo (India), Bosnian (Bosnia and Herzegovina), Blin (Eritrea)
      "ca_AD.UTF-8",  "ca_ES.UTF-8",  "ca_ES.UTF-8@valencia", "ca_FR.UTF-8", "ca_IT.UTF-8",                                                                                                                                                                                                          // ->> Catalan (Andorra, Spain, France, Italy)
      "ce_RU.UTF-8",  "chr_US.UTF-8", "ckb_IQ.UTF-8",         "cmn_TW.UTF-8",                                                                                                                                                                                                                        // ->> Chechen (Russia), Cherokee (United States), Central Kurdish (Iraq), Mandarin Chinese (Taiwan)
      "crh_RU.UTF-8", "crh_UA.UTF-8",                                                                                                                                                                                                                                                                // ->> Crimean Tatar (Russia, Ukraine)
      "cs_CZ.UTF-8",  "csb_PL.UTF-8", "cv_RU.UTF-8", "cy_GB.UTF-8", "da_DK.UTF-8",                                                                                                                                                                                                                   // ->> Czech (Czechia), Kashubian (Poland), Chuvash (Russia), Welsh (United Kingdom), Danish (Denmark)
      "de_AT.UTF-8",  "de_BE.UTF-8",  "de_CH.UTF-8", "de_DE.UTF-8", "de_IT.UTF-8", "de_LI.UTF-8", "de_LU.UTF-8",                                                                                                                                                                                     // ->> German (Austria, Belgium, Switzerland, Germany, Italy, Liechtenstein, Luxembourg)
      "doi_IN.UTF-8", "dsb_DE.UTF-8", "dv_MV.UTF-8", "dz_BT.UTF-8",                                                                                                                                                                                                                                  // ->> Dogri (India), Lower Sorbian (Germany), Divehi (Maldives), Dzongkha (Bhutan)
      "el_CY.UTF-8",  "el_GR.UTF-8",                                                                                                                                                                                                                                                                 // ->> Greek (Cyprus, Greece)
    #endif
    "en_US.UTF-8", "en_GB.UTF-8", "en_AG.UTF-8", "en_AU.UTF-8", "en_BW.UTF-8", "en_CA.UTF-8", "en_DK.UTF-8", "en_HK.UTF-8", "en_IE.UTF-8", "en_IL.UTF-8", "en_IN.UTF-8", "en_NG.UTF-8", "en_NZ.UTF-8", "en_PH.UTF-8", "en_SC.UTF-8", "en_SE.UTF-8", "en_SG.UTF-8", "en_ZA.UTF-8", "en_ZM.UTF-8", "en_ZW.UTF-8", // ->> English (United States, United Kingdom, Antigua and Barbuda, Australia, Botswana, Canada, Denmark, Hong Kong, Ireland, Israel, India, Nigeria, New Zealand, Philippines, Seychelles, Sweden, Singapore, South Africa, Zambia, Zimbabwe)
    #if false
      "eo.UTF-8",                                                                                                                                                                                                                                                                                                                 // ->> Esperanto
      "es_AR.UTF-8", "es_BO.UTF-8", "es_CL.UTF-8", "es_CO.UTF-8", "es_CR.UTF-8", "es_CU.UTF-8", "es_DO.UTF-8", "es_EC.UTF-8", "es_ES.UTF-8", "es_GT.UTF-8", "es_HN.UTF-8", "es_MX.UTF-8", "es_NI.UTF-8", "es_PA.UTF-8", "es_PE.UTF-8", "es_PR.UTF-8", "es_PY.UTF-8", "es_SV.UTF-8", "es_US.UTF-8", "es_UY.UTF-8", "es_VE.UTF-8",  // ->> Spanish (Argentina, Bolivia, Chile, Colombia, Costa Rica, Cuba, Dominican Republic, Ecuador, Spain, Guatemala, Honduras, Mexico, Nicaragua, Panama, Peru, Puerto Rico, Paraguay, El Salvador, United States, Uruguay, Venezuela)
      "et_EE.UTF-8", "eu_ES.UTF-8", "fa_IR.UTF-8", "ff_SN.UTF-8", "fi_FI.UTF-8", "fil_PH.UTF-8", "fo_FO.UTF-8",                                                                                                                                                                                                                   // ->> Estonian (Estonia), Basque (Spain), Persian (Iran), Fulah (Senegal), Finnish (Finland), Filipino (Philippines), Faroese (Faroe Islands)
      "fr_BE.UTF-8", "fr_CA.UTF-8", "fr_CH.UTF-8", "fr_FR.UTF-8", "fr_LU.UTF-8",                                                                                                                                                                                                                                                  // ->> French (Belgium, Canada, Switzerland, France, Luxembourg)
      "fur_IT.UTF-8",                                                                                                                                                                                                                                                                                                             // ->> Friulian (Italy)
      "fy_DE.UTF-8",  "fy_NL.UTF-8",                                                                                                                                                                                                                                                                                              // ->> Western Frisian (Germany, Netherlands)
      "ga_IE.UTF-8",  "gbm_IN.UTF-8",         "gd_GB.UTF-8",                                                                                                                                                                                                                                                                      // ->> Irish (Ireland), Garhwali (India), Scottish Gaelic (United Kingdom)
      "gez_ER.UTF-8", "gez_ER.UTF-8@abegede", "gez_ET.UTF-8", "gez_ET.UTF-8@abegede",                                                                                                                                                                                                                                             // ->> Ge’ez (Eritrea, Ethiopia)
      "gl_ES.UTF-8",  "gu_IN.UTF-8",          "gv_GB.UTF-8",  "ha_NG.UTF-8", "hak_TW.UTF-8", "he_IL.UTF-8", "hi_IN.UTF-8", "hif_FJ.UTF-8", "hne_IN.UTF-8", "hr_HR.UTF-8", "hrx_BR.UTF-8", "hsb_DE.UTF-8", "ht_HT.UTF-8", "hu_HU.UTF-8", "hy_AM.UTF-8", "ia_FR.UTF-8", "id_ID.UTF-8", "ig_NG.UTF-8", "ik_CA.UTF-8", "is_IS.UTF-8", // ->> Galician (Spain), Gujarati (India), Manx (United Kingdom), Hausa (Nigeria), Hakka Chinese (Taiwan), Hebrew (Israel), Hindi (India), Fiji Hindi (Fiji), Chhattisgarhi (India), Croatian (Croatia), Hunsrik (Brazil), Upper Sorbian (Germany), Haitian Creole (Haiti), Hungarian (Hungary), Armenian (Armenia), Interlingua (France), Indonesian (Indonesia), Igbo (Nigeria), Inupiaq (Canada), Icelandic (Iceland)
      "it_CH.UTF-8",  "it_IT.UTF-8",                                                                                                                                                                                                                                                                                              // ->> Italian (Switzerland, Italy)
      "iu_CA.UTF-8",  "ja_JP.UTF-8", "ka_GE.UTF-8", "kab_DZ.UTF-8", "kk_KZ.UTF-8", "kl_GL.UTF-8", "km_KH.UTF-8", "kn_IN.UTF-8", "ko_KR.UTF-8", "kok_IN.UTF-8",                                                                                                                                                                    // ->> Inuktitut (Canada), Japanese (Japan), Georgian (Georgia), Kabyle (Algeria), Kazakh (Kazakhstan), Kalaallisut (Greenland), Khmer (Cambodia), Kannada (India), Korean (South Korea), Konkani (India)
      "ks_IN.UTF-8",  "ks_IN.UTF-8@devanagari",                                                                                                                                                                                                                                                                                   // ->> Kashmiri (India)
      "ku_TR.UTF-8",  "kv_RU.UTF-8", "kw_GB.UTF-8", "ky_KG.UTF-8", "lb_LU.UTF-8", "lg_UG.UTF-8",                                                                                                                                                                                                                                  // ->> Kurdish (Turkey), Komi (Russia), Cornish (United Kingdom), Kyrgyz (Kyrgyzstan), Luxembourgish (Luxembourg), Ganda (Uganda)
      "li_BE.UTF-8",  "li_NL.UTF-8",                                                                                                                                                                                                                                                                                              // ->> Limburgish (Belgium, Netherlands)
      "lij_IT.UTF-8", "ln_CD.UTF-8", "lo_LA.UTF-8", "lt_LT.UTF-8", "ltg_LV.UTF-8", "lv_LV.UTF-8", "lzh_TW.UTF-8", "mag_IN.UTF-8",                                                                                                                                                                                                 // ->> Ligurian (Italy), Lingala (Democratic Republic of the Congo), Lao (Laos), Lithuanian (Lithuania), Latgalian (Latvia), Latvian (Latvia), Literary Chinese (Taiwan), Magahi (India)
      "mai_IN.UTF-8", "mai_NP.UTF-8",                                                                                                                                                                                                                                                                                             // ->> Maithili (India, Nepal)
      "mdf_RU.UTF-8", "mfe_MU.UTF-8", "mg_MG.UTF-8", "mhr_RU.UTF-8", "mi_NZ.UTF-8", "miq_NI.UTF-8", "mjw_IN.UTF-8", "mk_MK.UTF-8", "ml_IN.UTF-8", "mn_MN.UTF-8", "mni_IN.UTF-8", "mnw_MM.UTF-8", "mr_IN.UTF-8", "ms_MY.UTF-8", "mt_MT.UTF-8", "my_MM.UTF-8",                                                                      // ->> Moksha (Russia), Morisyen (Mauritius), Malagasy (Madagascar), Eastern Mari (Russia), Māori (New Zealand), Miskito (Nicaragua), Karbi (India), Macedonian (North Macedonia), Malayalam (India), Mongolian (Mongolia), Manipuri (India), Mon (Myanmar), Marathi (India), Malay (Malaysia), Maltese (Malta), Burmese (Myanmar)
      "nan_TW.UTF-8", "nan_TW.UTF-8@latin",                                                                                                                                                                                                                                                                                       // ->> Min Nan Chinese (Taiwan)
      "nb_NO.UTF-8",                                                                                                                                                                                                                                                                                                              // ->> Norwegian Bokmål (Norway)
      "nds_DE.UTF-8", "nds_NL.UTF-8",                                                                                                                                                                                                                                                                                             // ->> Low German (Germany, Netherlands)
      "ne_NP.UTF-8",  "nhn_MX.UTF-8",                                                                                                                                                                                                                                                                                             // ->> Nepali (Nepal), Central Nahuatl (Mexico)
      "niu_NU.UTF-8", "niu_NZ.UTF-8",                                                                                                                                                                                                                                                                                             // ->> Niuean (Niue, New Zealand)
      "nl_AW.UTF-8",  "nl_BE.UTF-8", "nl_NL.UTF-8",                                                                                                                                                                                                                                                                               // ->> Dutch (Aruba, Belgium, Netherlands)
      "nn_NO.UTF-8",  "nr_ZA.UTF-8", "nso_ZA.UTF-8", "oc_FR.UTF-8",                                                                                                                                                                                                                                                               // ->> Norwegian Nynorsk (Norway), South Ndebele (South Africa), Northern Sotho (South Africa), Occitan (France)
      "om_ET.UTF-8",  "om_KE.UTF-8",                                                                                                                                                                                                                                                                                              // ->> Oromo (Ethiopia, Kenya)
      "or_IN.UTF-8",  "os_RU.UTF-8",                                                                                                                                                                                                                                                                                              // ->> Odia (India), Ossetian (Russia)
      "pa_IN.UTF-8",  "pa_PK.UTF-8",                                                                                                                                                                                                                                                                                              // ->> Punjabi (India, Pakistan)
      "pap_AW.UTF-8", "pap_CW.UTF-8",                                                                                                                                                                                                                                                                                             // ->> Papiamento (Aruba, Curaçao)
      "pl_PL.UTF-8",  "ps_AF.UTF-8",                                                                                                                                                                                                                                                                                              // ->> Polish (Poland), Pashto (Afghanistan)
      "pt_BR.UTF-8",  "pt_PT.UTF-8",                                                                                                                                                                                                                                                                                              // ->> Portuguese (Brazil, Portugal)
      "quz_PE.UTF-8", "raj_IN.UTF-8", "rif_MA.UTF-8", "ro_RO.UTF-8",                                                                                                                                                                                                                                                              // ->> Cusco Quechua (Peru), Rajasthani (India), Tarifit (Morocco), Romanian (Romania)
      "ru_RU.UTF-8",  "ru_UA.UTF-8",                                                                                                                                                                                                                                                                                              // ->> Russian (Russia, Ukraine)
      "rw_RW.UTF-8",  "sa_IN.UTF-8", "sah_RU.UTF-8", "sat_IN.UTF-8", "sc_IT.UTF-8", "scn_IT.UTF-8",                                                                                                                                                                                                                               // ->> Kinyarwanda (Rwanda), Sanskrit (India), Sakha (Russia), Santali (India), Sardinian (Italy), Sicilian (Italy)
      "sd_IN.UTF-8",  "sd_IN.UTF-8@devanagari",                                                                                                                                                                                                                                                                                   // ->> Sindhi (India)
      "se_NO.UTF-8",  "sgs_LT.UTF-8", "shn_MM.UTF-8", "shs_CA.UTF-8", "si_LK.UTF-8", "sid_ET.UTF-8", "sk_SK.UTF-8", "sl_SI.UTF-8", "sm_WS.UTF-8",                                                                                                                                                                                 // ->> Northern Sami (Norway), Samogitian (Lithuania), Shan (Myanmar), Shuswap (Canada), Sinhala (Sri Lanka), Sidamo (Ethiopia), Slovak (Slovakia), Slovenian (Slovenia), Samoan (Samoa)
      "so_DJ.UTF-8",  "so_ET.UTF-8",  "so_KE.UTF-8",  "so_SO.UTF-8",                                                                                                                                                                                                                                                              // ->> Somali (Djibouti, Ethiopia, Kenya, Somalia)
      "sq_AL.UTF-8",  "sq_MK.UTF-8",                                                                                                                                                                                                                                                                                              // ->> Albanian (Albania, North Macedonia)
      "sr_ME.UTF-8",  "sr_RS.UTF-8",  "sr_RS.UTF-8@latin",                                                                                                                                                                                                                                                                        // ->> Serbian (Montenegro, Serbia)
      "ss_ZA.UTF-8",  "ssy_ER.UTF-8", "st_ZA.UTF-8", "su_ID.UTF-8",                                                                                                                                                                                                                                                               // ->> Swati (South Africa), Saho (Eritrea), Southern Sotho (South Africa), Sundanese (Indonesia)
      "sv_FI.UTF-8",  "sv_SE.UTF-8",                                                                                                                                                                                                                                                                                              // ->> Swedish (Finland, Sweden)
      "sw_KE.UTF-8",  "sw_TZ.UTF-8",                                                                                                                                                                                                                                                                                              // ->> Swahili (Kenya, Tanzania)
      "syr.UTF-8",    "szl_PL.UTF-8",                                                                                                                                                                                                                                                                                             // ->> Syriac, Silesian (Poland)
      "ta_IN.UTF-8",  "ta_LK.UTF-8",                                                                                                                                                                                                                                                                                              // ->> Tamil (India, Sri Lanka)
      "tcy_IN.UTF-8", "te_IN.UTF-8", "tg_TJ.UTF-8", "th_TH.UTF-8", "the_NP.UTF-8",                                                                                                                                                                                                                                                // ->> Tulu (India), Telugu (India), Tajik (Tajikistan), Thai (Thailand), Chitwania Tharu (Nepal)
      "ti_ER.UTF-8",  "ti_ET.UTF-8",                                                                                                                                                                                                                                                                                              // ->> Tigrinya (Eritrea, Ethiopia)
      "tig_ER.UTF-8", "tk_TM.UTF-8", "tl_PH.UTF-8", "tn_ZA.UTF-8", "to_TO.UTF-8", "tok.UTF-8", "tpi_PG.UTF-8",                                                                                                                                                                                                                    // ->> Tigre (Eritrea), Turkmen (Turkmenistan), Tagalog (Philippines), Tswana (South Africa), Tongan (Tonga), Toki Pona, Tok Pisin (Papua New Guinea)
      "tr_CY.UTF-8",  "tr_TR.UTF-8",                                                                                                                                                                                                                                                                                              // ->> Turkish (Cyprus, Turkey)
      "ts_ZA.UTF-8",                                                                                                                                                                                                                                                                                                              // ->> Tsonga (South Africa)
      "tt_RU.UTF-8", "tt_RU.UTF-8@iqtelif",                                                                                                                                                                                                                                                                                       // ->> Tatar (Russia)
      "ug_CN.UTF-8", "uk_UA.UTF-8", "unm_US.UTF-8",                                                                                                                                                                                                                                                                               // ->> Uyghur (China), Ukrainian (Ukraine), Unami (United States)
      "ur_IN.UTF-8", "ur_PK.UTF-8",                                                                                                                                                                                                                                                                                               // ->> Urdu (India, Pakistan)
      "uz_UZ.UTF-8", "uz_UZ.UTF-8@cyrillic",                                                                                                                                                                                                                                                                                      // ->> Uzbek (Uzbekistan)
      "ve_ZA.UTF-8", "vi_VN.UTF-8", "wa_BE.UTF-8", "wae_CH.UTF-8", "wal_ET.UTF-8", "wo_SN.UTF-8", "xh_ZA.UTF-8", "yi_US.UTF-8", "yo_NG.UTF-8", "yue_HK.UTF-8", "yuw_PG.UTF-8", "zgh_MA.UTF-8",                                                                                                                                    // ->> Venda (South Africa), Vietnamese (Vietnam), Walloon (Belgium), Walser (Switzerland), Wolaytta (Ethiopia), Wolof (Senegal), Xhosa (South Africa), Yiddish (United States), Yoruba (Nigeria), Cantonese (Hong Kong), Yau (Papua New Guinea), Standard Moroccan Tamazight (Morocco)
      "zh_CN.UTF-8", "zh_HK.UTF-8", "zh_SG.UTF-8", "zh_TW.UTF-8",                                                                                                                                                                                                                                                                 // ->> Chinese (China, Hong Kong, Singapore, Taiwan)
      "zu_ZA.UTF-8",                                                                                                                                                                                                                                                                                                              // ->> Zulu (South Africa)
    #endif
    "" // ->> User-preferred (ideally Unicode)
  }, *const *locale = locales; locale != &locales[sizeof locales / sizeof(char const*)]; ++locale) {
    #if defined __ANDROID__ or defined __APPLE__ or defined __linux__ or defined __unix__
      if (reinterpret_cast< ::locale_t (*)(int, char const[], ::locale_t)>(&console::UNRESOLVED) != console.extensions.newlocale and reinterpret_cast< ::locale_t (*)(::locale_t)>(&console::UNRESOLVED) != console.extensions.uselocale) {
        console.locale.value = console.extensions.newlocale(LC_CTYPE_MASK, *locale, static_cast< ::locale_t>(0));

        if (static_cast< ::locale_t>(0) != console.locale.value) {
          console.locale.prior = console.extensions.uselocale(console.locale.value); // ->> Thread-local

          if (static_cast< ::locale_t>(0) != console.locale.prior) {
            if (static_cast<char*>(NULL) != ::std::setlocale(LC_CTYPE, *locale))
            goto anyway;
          }
          if (reinterpret_cast<void (*)(::locale_t)>(&console::UNRESOLVED) != console.extensions.freelocale) console.extensions.freelocale(console.locale.value); // ->> Leaks `::newlocale(…)` if otherwise `&::UNRESOLVED`
        }
      }
    #endif

    if (static_cast<char*>(NULL) != ::std::setlocale(LC_CTYPE, *locale)) // ->> Process-wide
    break;
  }

  // ...
  // console.orientation.set(stderr, ) = console.widen(stderr) or console.orientation.get(stderr);
  // console.orientation.stdout = console.widen(stdout);
  (void) ::std::fwide(stderr, +1);
  (void) ::std::fwide(stdout, +1);

  // ... ->> Diagnose (eagerly) standard (input/)output Unicode (UTF-8) status --> console.locale.get()
  #if defined _WIN32
    switch (::_getmbcp()) {
      case CP_UTF7:
      case CP_UTF8: {
        // 1200/1201 UTF-16 LE?
        // 12000/12001 UTF-32 LE?
      } break;
      default: break; /* UTF-8 - don’t forget the others */
    }
  #elif defined __ANDROID__ or defined __APPLE__ or defined __linux__ or defined __unix__
    static_cast< ::locale_t>(0) != console.locale.prior ? console.locale.value == console.extensions.uselocale(0) or ::nl_langinfo(CODESET) : ::std::setlocale(LC_CTYPE, static_cast<char const*>(NULL))
    // char const *const codeset = ;
    //   // test for UTF-7
    //   // UTF-8
    //   // UTF-16
    //   // UTF-16BE
    //   // UTF-16LE
    //   // UTF-32
    //   // UTF-32BE
    //   // UTF-32LE
    // /* Test codeset for UTF-8 here. */
  #endif

  for (struct locale /* final */ {
    char       *const current;
    char const *const target;
  } locales[] = {
    {::std::setlocale(LC_CTYPE, static_cast<char const*>(NULL)), NULL},
    {locales -> current,                                         "UTF"},
    {locales -> current,                                         "Unicode"}
  }, *locale = locales; ; ++locale) {
    if (locale == &locales[sizeof locales / sizeof(struct locale)])
    locale: {
      (void) console.format(stderr, L"%lc%ls%lc%.2ls%.4ls%.26ls", L'[', renum -> name, L']', L": ", console.locale.quotes == console::locale::quotes::unicode() ? L"" : L"Non-", L"Unicode locale detected \u2014 ");
      (void) console.text  (stderr, locales -> current, console.locale.quotes, console.locale.quotes);
      (void) console.format(stderr, L"%.2ls", L"\r\n");

      break;
    }

    // ... ->> Case-insensitive `::std::strstr(.current, .target)` e.g. `::strcasestr(…)` (except empty `.current` never matches)
    if (static_cast<char const*>(NULL) == locale -> target)
    continue;

    for (::std::size_t index    = 0u; '\0' != locale -> current[index]; ++index)
    for (::std::size_t subindex = 0u; ; ++subindex) {
      char  characters[] = {locale -> current[index + subindex], locale -> target[subindex]};
      char &current      = characters[0], &target = characters[1]; // ->> In lieu of `union { char characters[]; struct { char current, target; }; };`

      // ...
      if ('\0' == target) { console.locale.quotes = console::locale::quotes::unicode(); goto locale; }
      if ('\0' == current) break;

      for (char *character = characters; character != &characters[sizeof characters / sizeof(char)]; ++character)
      switch (*character) {
        case 'C': *character = 'c'; break;
        case 'D': *character = 'd'; break;
        case 'E': *character = 'e'; break;
        case 'F': *character = 'f'; break;
        case 'I': *character = 'i'; break;
        case 'N': *character = 'n'; break;
        case 'O': *character = 'o'; break;
        case 'T': *character = 't'; break;
        case 'U': *character = 'u'; break;
        default:; // --> `::std::tolower(…)` (as per default `"C"` locale)
      }

      if (current != target)
      break;
    }
  }

  // ... ->> Parse arguments
  for (unsigned index = 1u; index < static_cast<unsigned>(count > 0 ? count : 0); ++index) {
    struct /* final */ { char const *multibyte; wchar_t *wide; } argument = {arguments[index], NULL};

    // ...
    #if defined _WIN32
      if (NULL != libraries[library::kernelbase].module.handle)
      if (int (*const MultiByteToWideChar)(::UINT, ::DWORD, ::LPCCH, int, ::LPWSTR, int) = reinterpret_cast<int (*)(::UINT, ::DWORD, ::LPCCH, int, ::LPWSTR, int)>(::GetProcAddress(libraries[library::kernelbase].module.handle, "MultiByteToWideChar"))) /* --> <windows.h> not NULL */ {
        int const length = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, argument.multibyte, -1, static_cast< ::LPWSTR>(NULL), 0);

        argument.wide = length > 0 ? reinterpret_cast<wchar_t*>(memory.reserve(length + sizeof(wchar_t), memory::policy::RAW_MEMORY)) : NULL;
        argument.wide = NULL != argument.wide and MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, argument.multibyte, -1, static_cast< ::LPWSTR>(argument.wide), length) > 0 ? argument.wide : NULL;
      }
    #elif defined __ANDROID__ or defined __APPLE__ or defined __linux__ or defined __unix__
      //   ::iconv_t const converter = ::iconv_open("WCHAR_T", "UTF-8");
      //
      //   if (static_cast< ::iconv_t>(-1) == converter)
      //     return NULL;
      //
      //   ::std::size_t const inputLength = ::std::strlen(source);
      //   ::std::size_t const capacity    = (inputLength + 1u) * sizeof(wchar_t);
      //
      //   wchar_t *wide = reinterpret_cast<wchar_t*>(
      //     memory.reserve(capacity, memory::policy::RAW_MEMORY)
      //   );
      //
      //   if (NULL == wide) {
      //     (void) ::iconv_close(converter);
      //     return NULL;
      //   }
      //
      //   wide = ::new (wide) wchar_t[inputLength + 1u];
      //
      //   char       *input     = const_cast<char*>(source);
      //   char       *output    = reinterpret_cast<char*>(wide);
      //   ::std::size_t inputLeft  = inputLength;
      //   ::std::size_t outputLeft = capacity - sizeof(wchar_t);
      //
      //   if (
      //     static_cast< ::std::size_t>(-1) ==
      //     ::iconv(
      //       converter,
      //       &input,
      //       &inputLeft,
      //       &output,
      //       &outputLeft
      //     )
      //   ) {
      //     (void) ::iconv_close(converter);
      //     return NULL;
      //   }
      //
      //   wchar_t *terminator = reinterpret_cast<wchar_t*>(output);
      //   *terminator = L'\0';
      //
      //   (void) ::iconv_close(converter);
      //   return wide;
    #endif

    // if (NULL == argument.wide) {
    //   ::std::mbstate_t    state  = ::std::mbstate_t();
    //   ::std::size_t const length = ::std::mbsrtowcs(static_cast<wchar_t*>(NULL), &argument.multibyte, 0u, &state);

    //   // ...
    //   argument.multibyte = arguments[index];
    //   state              = ::std::mbstate_t();

    //   argument.wide = length != static_cast< ::std::size_t>(-1) ? reinterpret_cast<wchar_t*>(memory.reserve((length + 1u) * sizeof(wchar_t), memory::policy::RAW_MEMORY)) : NULL; // ->> Placement-new unneeded for implicit lifetime `wchar_t`
    //   argument.wide = NULL != argument.wide and ::std::mbsrtowcs(argument.wide, &argument.multibyte, length + 1u, &state) != static_cast< ::std::size_t>(-1) ? argument.wide : NULL;
    // }

    if (NULL == argument.wide) {
      (void) console.format(stderr, L"%lc%ls%lc%.2ls%.50ls", L'[', renum -> name, L']', L": ", L"Aborting; Unable to parse command-line option \u2014 " L"\r\n");
      (void) console.text  (stderr, argument.multibyte);

      return EXIT_FAILURE;
    }

    // ...
    (void) ::std::fwprintf(stdout, L"[%u] \"%hs\" \"%ls\"" L"\r\n", index, arguments[index], argument.wide);
  }

  // while (true)
  // switch (*argument.wide) /* --> ::std::isspace(…) */ {
  //   case L' ': case L'\f': case L'\n': case L'\r': case L'\t': case L'\v': ++argument.wide; break;
  //   default:                                                               goto trimmed;
  // } trimmed:;
  (void) arguments;
  (void) count;
  (void) options;
  (void) renum;
}

#if false
  int main(int count, char* arguments[]) /* noexcept */ {
    for (unsigned index = 0u; NULL != *arguments and index != static_cast<unsigned>(count > 0 ? count : 0); ++arguments) /* ->> US-ASCII encoding */ {
      char const *commandLineError = NULL;

      // ... ->> Parse command-line options
      if (not commandLineError and **arguments == '-') {
        enum /* : bool */ { LONG_OPTION, SHORT_OPTION } const commandLineOptionType  = (*arguments)[1] == '-'               ? LONG_OPTION                              : SHORT_OPTION;
        char const* renum::switchoption_t::     *const commandLineOptionNames = LONG_OPTION == commandLineOptionType ? &renum::switchoption_t::longNames : &renum::switchoption_t::shortNames;

        // ...
        commandLineError = "Unrecognized command-line option";

        for (struct renum::switches *iterator = commandLineSwitches; iterator != commandLineSwitches + (sizeof commandLineSwitches / sizeof(struct renum::switches)); ++iterator)
        for (char const *argument = (*arguments) + (LONG_OPTION == commandLineOptionType) + 1, *names = NULL != iterator -> option.*commandLineOptionNames ? iterator -> option.*commandLineOptionNames : "\0"; ; ++argument, ++names) {
          if ('\0' == *names) { // ->> Delimited `name` prefixes `argument`
            commandLineError   = NULL;
            iterator -> active = true;

            // ... ->> Parse command-line option value
            for (bool trim = true; trim; ++argument)
            switch (*argument) { case ' ': case '\f': case '\n': case '\r': case '\t': case '\v': break; default: trim = false; }

            if (*argument == (NULL != iterator -> value ? '=' : '\0')) {
              if (NULL != iterator -> value) {
                ++argument;

                for (bool trim = true; trim; ++argument) // Do not repeat yourself…
                switch (*argument) { case ' ': case '\f': case '\n': case '\r': case '\t': case '\v': break; default: trim = false; }

                // ...
                if (iterator == commandLineSwitches + renum::MEMORY) {
                  switch (*argument) // [0-9]+
                  commandLineError = "Invalid command-line option value";
                }

                else { // ["'].*["']
                  commandLineError = "Invalid command-line option value";
                }
              }

              break;
            }
          }

          if (*argument != *names) { // ->> Iterate the next delimited `name`
            while ('\0' != names[0]) ++names;
            if    ('\0' == names[1]) break;

            argument = *arguments + (LONG_OPTION == commandLineOptionType);
          }
        }

        if (not commandLineError)
        continue;
      }

      // ... ->> Parse other command-line arguments e.g.: renumeration directory
      if (not commandLineError and index == 1u) {
        continue;
      }

      // ... ->> Invalid command-line argument
      commandLineError = NULL == commandLineError ? "Invalid command-line argument" : commandLineError;

      for (char *argument = *arguments; '\0' != *argument; ++argument)
      switch (*argument) { case '\f': case '\n': case '\r': case '\t': case '\v': *argument = ' '; }

      (void) std::fflush (stderr);
      (void) std::fprintf(stderr, "%s%1.3s%s%1.3s", commandLineError, ": `", *arguments, "`" "\r\n");
      (void) std::fflush (stderr);

      return EXIT_FAILURE;
    }

    (void) programName;
    (void) renumerationDirectory;
  }
#endif

#if false
  int main(int count, char* arguments[]) /* noexcept */ {
    static struct renumerator_arena /* final */ {
      struct /* final */ {
        unsigned char      chunk[128u * 1024u]; // ->> 128 kilobytes
        renumerator_arena *chunks;              // ->> Collection of linked fixed-size storage buffers
        std::size_t        chunksCapacity;      //
        std::size_t        chunksLength;        //
      } storage;

      unsigned char *buffer;         // ->> Defaults to fixed-size `renumerator_arena::...::chunk`
      std::size_t    bufferCapacity; // ->> Defaults to     `sizeof(renumerator_arena::...::chunk)`
      bool           invalidated;    // ->> Storage allocated prior from `renumerator_arena::...::chunks` is invalid
      unsigned char *pointer;        // ->> Next un-allocated region within `renumerator_arena::buffer`

      /* ... ->> Not intended to be re-initialized after destruction */
      inline ~renumerator_arena() /* noexcept */ {
        if (NULL != this -> storage.chunks) {
          this -> storage.chunks += this -> storage.chunksCapacity;

          while (this -> storage.chunksCapacity--)
          (--(this -> storage.chunks)) -> ~renumerator_arena();

          std::free(this -> storage.chunks);
        }

        if (this -> buffer != this -> storage.chunk)
        ::delete[] this -> buffer;
      }

      /* ... */
      /* [[nodiscard]] */ inline unsigned char* allocate(std::size_t const size, std::size_t const alignment, bool const growable = true) /* noexcept */ {
        unsigned char *allocated = this -> pointer;

        // ... ->> Cannot `renumerator_arena::allocate(…)` more than one `renumerator_arena::...::chunk` (or `renumerator_arena::bufferCapacity`) at a time
        if (size > this -> bufferCapacity)
        return NULL;

        // ...
        if (0u == this -> storage.chunksLength) {
          // ... ->> Align `allocated` region
          for (; 0u != (allocated - this -> buffer) % alignment; ++allocated)
          if (this -> bufferCapacity == static_cast<std::size_t>(allocated - this -> buffer)) break;

          // ... ->> Out of memory
          if (size > static_cast<std::size_t>((this -> buffer + this -> bufferCapacity) - allocated)) {
            if (false == growable)
            return NULL;

            // ... ->> Allocate `size` on `alignment` via dynamically managed `renumerator_arena::...::chunks`
            if (0u == this -> storage.chunksCapacity) {
              void *const allocation =
                #if __cplusplus < 201703L
                  std::malloc(sizeof(renumerator_arena) * 2u) // ->> Ideally `alignof renumerator_arena` (could be aligned by offset-ing)
                #else
                  std::aligned_alloc(sizeof(renumerator_arena), sizeof(renumerator_arena) * 2u)
                #endif
              ;

              // ...
              if (NULL == allocation)
              return NULL;

              this -> storage.chunksCapacity = 2u;
              this -> storage.chunks         = ::new (allocation) renumerator_arena[this -> storage.chunksCapacity];

              for (renumerator_arena *allocator = this -> storage.chunks; this -> storage.chunksCapacity != static_cast<std::size_t>(allocator - this -> storage.chunks); ++allocator) {
                allocator -> buffer         = allocator -> storage.chunk;
                allocator -> bufferCapacity = sizeof(allocator -> storage.chunk);
                allocator -> pointer        = allocator -> buffer;
              }
            }

            this -> storage.chunksLength = 1u;

            // ...
            return this -> allocate(size, alignment, true);
          }

          // ... ->> Prepare for next `renumerator_arena::allocate(…)`
          this -> pointer = allocated + size;
        }

        else {
          renumerator_arena *chunks    = this -> storage.chunks;
          renumerator_arena *allocator = chunks + (this -> storage.chunksLength - 1u);

          // ... ->> Attempt allocating from a `renumerator_arena::...::chunk` within `this -> storage.chunks`
          allocated = allocator -> allocate(size, alignment, false);

          if (NULL == allocated and allocator -> pointer != allocator -> storage.chunk)
          if (growable) {
            uintptr_t const value = reinterpret_cast<uintptr_t>(chunks);

            // ... ->> Unable to track additional `renumerator_arena::...::chunk`s
            if (SIZE_MAX == this -> storage.chunksLength)
            return NULL;

            if (this -> storage.chunksCapacity == this -> storage.chunksLength) {
              std::size_t capacity = this -> storage.chunksCapacity;

              // ... ->> Unable to allocate additional `renumerator_arena::...::chunk`s
              for (; this -> storage.chunksCapacity > SIZE_MAX - capacity; capacity /= 2u)
              if (capacity == 1u) return NULL;

              chunks = static_cast<renumerator_arena*>(std::realloc(chunks, (this -> storage.chunksCapacity + capacity) * sizeof(renumerator_arena))); // --> std::launder(static_cast<renumerator_arena*>(std::realloc(…)) + ...);

              if (NULL == chunks)
              return NULL;

              this -> invalidated = (
                value  != reinterpret_cast<uintptr_t>(chunks) or // ->> `std::realloc(…)` probably moved storage, can't guarantee using pointer inequality due to `chunks` possibly being invalidated
                chunks != this -> storage.chunks                 // ->> Then risk undefined behavior from accessing the possibly invalid `this -> storage.chunks` pointer to guarantee `std::realloc(…)` didn't move storage
              );

              // ... ->> Construct newly allocated `renumerator_arena`s
              this -> storage.chunksCapacity += capacity;
              this -> storage.chunks          = chunks;
              chunks                         += this -> storage.chunksCapacity;

              while (true) {
                allocator                   = ::new (--chunks) renumerator_arena();
                allocator -> buffer         = allocator -> storage.chunk;
                allocator -> bufferCapacity = sizeof(allocator -> storage.chunk);
                allocator -> pointer        = allocator -> buffer;

                if (this -> storage.chunksLength == static_cast<std::size_t>(chunks - this -> storage.chunks))
                break;
              }
            }

            // ... ->> Attempt allocating from a newly reserved `renumerator_arena::...::chunk`
            allocator                     = this -> storage.chunksLength++ + this -> storage.chunks;
            allocated                     = allocator -> allocate(size, alignment, false);
            this -> storage.chunksLength -= NULL == allocated;

            if (this -> invalidated)
            return NULL;
          }
        }

        // ...
        return allocated;
      }

      /* [[nodiscard]] */ inline unsigned char* reallocate(std::size_t const releaseSize, std::size_t const releaseAlignment, std::size_t const allocationSize, std::size_t const allocationAlignment, bool const growable = true) /* noexcept(noexcept(this -> release(releaseSize, releaseAlignment)) and noexcept(this -> allocate(allocationSize, allocationAlignment, growable))) */ {
        unsigned char       *reallocated  = NULL;
        std::size_t    const chunksLength = this -> storage.chunksLength;
        renumerator_arena   &allocator    = 0u != chunksLength ? this -> storage.chunks[chunksLength - 1u] : *this;
        unsigned char *const released     = allocator.pointer;

        // ... ->> Attempt a straight-forward `release(…)`-then-`allocate(…)` routine
        if (this -> release(releaseSize, releaseAlignment))
          reallocated = this -> allocate(allocationSize, allocationAlignment, growable);

        // ... ->> Otherwise reset the `renumerator_arena` state
        if (NULL == reallocated) {
          allocator.pointer            = released;
          this -> storage.chunksLength = chunksLength;
        }

        // ...
        return reallocated;
      }

      /* [[nodiscard]] */ inline static char const (&size(long double amount) /* noexcept */)[30] {
        static char                                   measurement[30] = {'\0'}; // --> char[(log10(SIZE_MAX) + strlen(".00")) + strlen(" ") + max(...(B, ..., YB)) + 1u]
        enum unit_t { B, KB, MB, TB, PB, EB, ZB, YB } unit            = B;
        char const                                   *unitString      = "bytes";

        // ... ->> Derive the correct unit
        for (; amount >= 1024.0L; amount /= 1024.0L) {
          unit = static_cast<unit_t>(static_cast<int>(unit) + 1);
          if (YB == unit) break;
        }

        // ... ->> Shift by `2` ranks --> std::sprintf(measurement, "%0.2Lf%c%2.5s", amount, ' ', unitString) >= 0
        amount *= 100.0L; {
          unsigned char place  = 6u;
          long double   rank   = 100000.0L;
          char         *string = measurement;

          // ...
          for (; 0u != place-- and LDBL_EPSILON < amount; rank /= 10.0L) {
            if (false) {}
            else if (amount >= rank * 9.0L) { amount -= rank * 9.0L; *(string++) = '9'; }
            else if (amount >= rank * 8.0L) { amount -= rank * 8.0L; *(string++) = '8'; }
            else if (amount >= rank * 7.0L) { amount -= rank * 7.0L; *(string++) = '7'; }
            else if (amount >= rank * 6.0L) { amount -= rank * 6.0L; *(string++) = '6'; }
            else if (amount >= rank * 5.0L) { amount -= rank * 5.0L; *(string++) = '5'; }
            else if (amount >= rank * 4.0L) { amount -= rank * 4.0L; *(string++) = '4'; }
            else if (amount >= rank * 3.0L) { amount -= rank * 3.0L; *(string++) = '3'; }
            else if (amount >= rank * 2.0L) { amount -= rank * 2.0L; *(string++) = '2'; }
            else if (amount >= rank * 1.0L) { amount -= rank * 1.0L; *(string++) = '1'; }
            else if (measurement != string) *(string++) = '0';

            if (place == 2u and LDBL_EPSILON < amount) {
              if (measurement == string)
                *(string++) = '0';

              *(string++) = '.';
            }
          }

          if (measurement == string)
            *(string++) = '0';

          *(string++) = ' ';

          switch (unit) {
            case EB: unitString = "EB"; break;
            case KB: unitString = "KB"; break;
            case MB: unitString = "MB"; break;
            case PB: unitString = "PB"; break;
            case TB: unitString = "TB"; break;
            case YB: unitString = "YB"; break;
            case ZB: unitString = "ZB"; break;
            default: {}
          }

          while ('\0' != *unitString)
            *(string++) = *(unitString++);

          *string = '\0';
        }

        return measurement;
      }

      /* [[nodiscard]] */ inline char const (&size() const /* noexcept */)[30] {
        std::size_t amount = this -> pointer - this -> buffer;

        // ...
        if (0u != this -> storage.chunksLength) {
          amount  = this -> bufferCapacity + ((this -> storage.chunksLength - 1u) * sizeof(this -> storage.chunk));
          amount += this -> storage.chunks[this -> storage.chunksLength - 1u].pointer - this -> storage.chunks[this -> storage.chunksLength - 1u].buffer;
        }

        return renumerator_arena::size(static_cast<long double>(amount));
      }

      inline bool release(std::size_t const size, std::size_t const alignment) /* noexcept */ {
        renumerator_arena &allocator = 0u != this -> storage.chunksLength ? this -> storage.chunks[this -> storage.chunksLength - 1u] : *this;
        unsigned char     *released  = allocator.pointer;

        // ... ->> Prevent `renumerator_arena::release(…)`s larger than prior `renumerator_arena::allocate(…)`s
        if (size > static_cast<std::size_t>(released - allocator.buffer))
        return false;

        // ...
        for (released -= size; ; --released) {
          if (0u == (released - allocator.buffer) % alignment) break;
          if (released == allocator.buffer) return false;
        }

        allocator.pointer             = released;
        this -> storage.chunksLength -= released == allocator.buffer and this != &allocator;

        // ...
        return true;
      }
    } allocator = {
      // ->> Linear allocator which releases/ reserves contiguous storage in order only
      {{}, NULL, 0u, 0u}, allocator.storage.chunk, sizeof(allocator.storage.chunk), false, allocator.storage.chunk
    };

    struct renum; // ->> `renum::sort(…)` function for `filePaths`
    struct renumerator_convert /* final */ {
      // ... ->> Convert command-line option to `renameFormat`
      inline static wchar_t* formatof(char const commandLineOption[], std::size_t* const size) /* noexcept */ {
        std::mbstate_t     state       = std::mbstate_t();
        char const        *option      = commandLineOption;
        std::mbstate_t     lengthState = state;
        std::size_t const  length      = std::mbsrtowcs(static_cast<wchar_t*>(NULL), &option, 0u, &lengthState);
        wchar_t           *format;

        // ...
        *size = 0u;

        if (length == static_cast<std::size_t>(-1)) return NULL;
        format = reinterpret_cast<wchar_t*>(allocator.allocate((length + 1u) * sizeof(wchar_t), sizeof(char), false));

        if (NULL == format) return NULL;
        format = ::new (format) wchar_t[length + 1u];
        option = commandLineOption;
        *size  = length;

        // ...
        return length == std::mbsrtowcs(format, &option, length + 1u, &state) ? format : NULL;
      }

      inline static wchar_t* formatof(wchar_t const commandLineOption[], std::size_t* const size) /* noexcept */ {
        *size = std::wcslen(commandLineOption);
        return const_cast<wchar_t*>(commandLineOption);
      }

      // ... ->> Convert NUL-terminated paths in `filePaths` to usable values for some file renaming function
      #if defined _WIN32
        inline static wchar_t const* renamableof(wchar_t const filePath[], std::size_t* const size) /* noexcept */ {
          *size = std::wcslen(filePath);
          return filePath;
        }
      #else
        inline static char const* renamableof(wchar_t const filePath[], std::size_t* const size) /* noexcept */ {
          std::mbstate_t     state             = {};
          char              *renamableFilePath = NULL;
          wchar_t     const *path              = filePath;
          std::mbstate_t     lengthState       = state;
          std::size_t const  length            = std::wcsrtombs(static_cast<char*>(NULL), &path, 0u, &lengthState);

          // ...
          *size = 0u;

          if (length == static_cast<std::size_t>(-1)) return NULL;
          renamableFilePath = reinterpret_cast<char*>(allocator.allocate(length + sizeof(char), sizeof(char), false));

          if (NULL == renamableFilePath) return NULL;
          path  = filePath;
          *size = length / sizeof(char);

          // ...
          return length == std::wcsrtombs(renamableFilePath, &path, length + sizeof(char), &state) ? renamableFilePath : NULL;
        }
      #endif
    };

    /* ... */
    bool             allocatorExhausted                = false;                        // ->> Indicator out-of-memory state for `allocator`
    bool             enumerateHiddenFiles              = false;                        // ->> Switch denoting `--hidden` command-line option
    bool             enumerateSystemFiles              = false;                        // ->> Switch denoting `--system` command-line option
    int              executableExitCode                = EXIT_SUCCESS;                 //
    bool             executableFilePathAllocated       = false;                        //
    wchar_t        **filePaths                         = NULL;                         // ->> Array                of NUL-terminated file paths
    wchar_t         *filePathsBuffer                   = NULL;                         // ->> NUL-delimited string of NUL-terminated file paths
    std::size_t      filePathsBufferSize               = 0u;                           // ->> With NUL terminator; Measured in `sizeof wchar_t`
    std::size_t      filePathsLength                   = 0u;                           // ->> Number of `filePaths`
    bool             memoryRequested                   = false;                        // ->> Switch denoting `--memory` (or `-m`) command-line option
    std::size_t      memorySize                        = 0u;                           // ->> Number of bytes allowed to be pre-allocated by the user
    bool /* const */ promptBuffersNewline              = true;                         // ->> Denotes if `stdin` reads cause the stream to additionally buffer with a `\n` character
    int              promptToken                       = EOF;                          // ->> User input
    static bool      quietRequested                    = false;                        // ->> Switch denoting `--quiet` (or `-q`) command-line option; Toggles most diagnostic logs
    wchar_t const   *renameFormat                      = L"??";                        // ->> See `--help` `message` for more information
    bool             renameFormatAllocated             = false;                        //
    bool             renameFormatIncludesRenameIndex   = false;                        // ->> `renameFormat` includes `?` or `??` character sequences
    std::size_t      renameFormatIndex                 = static_cast<std::size_t>(-1); // ->> Position within `arguments` array; Used for Windows-specific Unicode (`wchar_t`) re-interpretation of `arguments`
    std::size_t      renameFormatLength                = 0u;                           //
    std::size_t      renameIndex                       = 1u;                           //
    bool             renameIndexRequested              = false;                        // ->> Switch denoting `--index` (or `-i`) or `--zero` (or `-z`) command-line options
    bool             renumerationAbsolutePathAllocated = false;                        //
    bool             renumerationDirectoryAllocated    = false;                        //
    bool             renumerationDirectoryRecognized   = true;                         // ->> User specified empty directory or there was not enough memory to store it

    // ... ->> Parse command-line arguments for possible command-line options
    if (count > 2) {
      struct renumerator_options /* final */ {
        // ... ->> Trim (leading whitespace) from `commandLineArgument`
        inline static char* trim(char* commandLineArgument) /* noexcept */ {
          for (bool trimmed = false; false == trimmed; ) {
            char const character = *commandLineArgument;

            // ... --> std::isspace(character);
            switch (character) {
              case ' ': case '\f': case '\n': case '\r': case '\t': case '\v': ++commandLineArgument; break;
              default: trimmed = true; break;
            }
          }

          return commandLineArgument;
        }
      };

      /* ... */
      enum /* : int */ { FORMAT, HELP, HIDDEN, INDEX, MEMORY, QUIET, SYSTEM, ZERO };
      bool commandLineOptionDuplicated = false;
      bool commandLineOptionRecognized = false;
      bool helpRequested               = false;

      // ... ->> Iterate over `arguments`, sub-iterate over `commandLineOptions`
      for (char **commandLineArguments = arguments + 2; NULL != *commandLineArguments; ++commandLineArguments)
      for (struct { signed type; char value[9]; } commandLineOptions[] = {
        {FORMAT, "--format"}, {FORMAT, "-f"},
        {HELP,   "--help"  }, {HELP,   "-h"},
        {HIDDEN, "--hidden"},
        {INDEX,  "--index" }, {INDEX,  "-i"},
        {MEMORY, "--memory"}, {MEMORY, "-m"},
        {QUIET,  "--quiet" }, {QUIET,  "-q"},
        {SYSTEM, "--system"},
        {ZERO,   "--zero"  }, {ZERO,   "-z"}
      }, *commandLineOption = commandLineOptions; NULL != commandLineOption and commandLineOption != commandLineOptions + (sizeof(commandLineOptions) / sizeof(*commandLineOption)); commandLineOption += NULL != commandLineOption) {
        // ... ->> String-match iterate over `commandLineArgument` and `option`
        for (char *commandLineArgument = renumerator_options::trim(*commandLineArguments), *option = commandLineOption -> value; ; ++commandLineArgument, ++option) {
          commandLineOptionRecognized = false;

          // ... ->> `commandLineArgument` begins with `option`
          if ('\0' == *option) {
            char *const trimmedCommandLineArgument = renumerator_options::trim(commandLineArgument);

            // ... ->> Recognized command-line option
            if (
              FORMAT == commandLineOption -> type ||
              INDEX  == commandLineOption -> type ||
              MEMORY == commandLineOption -> type
            ) {
              // ... ->> No value found for command-line option
              if ('\0' == *trimmedCommandLineArgument) {
                if (false == quietRequested)
                (void) std::fprintf(stderr, "%1.71s%s%c", "renum: Expected corresponding command-line option value using `=` for `", commandLineOption -> value, '`');

                return EXIT_FAILURE;
              }

              // ... ->> No value found for command-line option
              if (*trimmedCommandLineArgument != '=') {
                if (commandLineArgument != trimmedCommandLineArgument) {
                  if (false == quietRequested)
                  (void) std::fprintf(stderr, "%1.61s%s%1.43s", "renum: Expected corresponding command-line option value for `", commandLineOption -> value, "`; consider using `=` instead of whitespace");

                  return EXIT_FAILURE;
                }

                commandLineOptionRecognized = false;
              }

              // ... ->> Value found for command-line option
              else {
                commandLineOptionRecognized = true;

                // ...
                if (FORMAT == commandLineOption -> type) {
                  commandLineArgument   = trimmedCommandLineArgument + 1;
                  renameFormat          = renumerator_convert::formatof(commandLineArgument, &renameFormatLength);
                  renameFormatAllocated = NULL != renameFormat;
                  renameFormatIndex     = commandLineArguments - arguments;

                  for (; '\0' != *commandLineArgument; ++commandLineArgument)
                    renameFormatIncludesRenameIndex = renameFormatIncludesRenameIndex or *commandLineArgument == '?';

                  // ...
                  if (false == renameFormatIncludesRenameIndex) {
                    if (false == quietRequested)
                    (void) std::fprintf(stderr, "%1.75s%s%c", "renum: Expected `?`, `??`, or `???` character sequences in rename format: \"", trimmedCommandLineArgument + 1, '"');

                    return EXIT_FAILURE;
                  }
                }

                else /* if (commandLineOption -> type & (INDEX | MEMORY)) */ {
                  bool         calculable = true; // ->> Command-line option is representable using `value` or not `NaT` (Not-a-Thing)
                  char const  *names   [(INDEX > MEMORY ? INDEX : MEMORY) + 1u];
                  bool        *switches[(INDEX > MEMORY ? INDEX : MEMORY) + 1u];
                  std::size_t &value =
                    INDEX  == commandLineOption -> type ? renameIndex :
                    MEMORY == commandLineOption -> type ? memorySize  :
                  /* --> std::unreachable() */ const_cast<std::size_t&>(static_cast<std::size_t const&>(0u));

                  // ...
                  names   [INDEX]  = "`--index` (`-i`)"  " " "option";
                  names   [MEMORY] = "`--memory` (`-m`)" " " "option";
                  switches[INDEX]  = &renameIndexRequested;
                  switches[MEMORY] = &memoryRequested;

                  if (*switches[commandLineOption -> type]) {
                    commandLineOptionDuplicated = true;

                    (void) std::fprintf(stdout, "%1.7s%23.24s%1.27s", "renum: ", names[commandLineOption -> type], " specified more than once" "\r\n");
                    (void) std::fflush(stdout);
                  }

                  commandLineArgument                  = trimmedCommandLineArgument + 1;
                  *switches[commandLineOption -> type] = true;
                  value                                = 0u;

                  // ... ->> Account for leading zeroes
                  if (*commandLineArgument == '0')
                  switch (*renumerator_options::trim(commandLineArgument + 1)) {
                    // ... ->> Single digit zero
                    case '\0': break;

                    // ... ->> Redundant leading zero(es)
                    case '0': case '1': case '2': case '3': case '4': case '5': case '6': case '7': case '8': case '9': /* --> 0 != std::isdigit(static_cast<unsigned char>(…)) */ {
                      commandLineArgument = NULL;

                      if (false == quietRequested)
                      (void) std::fputs("renum: Expected integer value (with no leading zeroes) for `", stderr);
                    } break;

                    // ... ->> Invalid character
                    default: {
                      commandLineArgument = NULL;

                      if (false == quietRequested)
                      (void) std::fputs("renum: Expected integer value for `", stderr);
                    } break;
                  }

                  // ... ->> Parse command-line option as non-signed integer less than `static_cast<unsigned long>(SIZE_MAX)`
                  if (NULL != commandLineArgument) {
                    for (std::size_t rank = 1u; ; ++commandLineArgument, rank *= 10u) {
                      char const          character = *commandLineArgument;
                      unsigned char const digit     = static_cast<unsigned char>(character - '0');
                      char const   *const token     = renumerator_options::trim(commandLineArgument);

                      // ... ->> End of significant command-line option value
                      if ('\0' == *token)
                      break;

                      // ... ->> Invalid "digit" encountered or command-line option broken up with whitespace
                      if (commandLineArgument != token or (/* --> 0 == std::isdigit(static_cast<unsigned char>(character)) */ character != '0' and character != '1' and character != '2' and character != '3' and character != '4' and character != '5' and character != '6' and character != '7' and character != '8' and character != '9')) {
                        commandLineArgument = NULL;

                        if (false == quietRequested)
                        (void) std::fputs("renum: Expected integer value for `", stderr);

                        break;
                      }

                      // ...
                      calculable = calculable and value <= static_cast<unsigned long>(SIZE_MAX / rank) - digit;
                      if (calculable) value = (value * 10u) + digit;
                    }

                    // ...
                    if (false == calculable) {
                      if (false == quietRequested)
                      (void) std::fprintf(stderr, "%1.22s%s%1.17s%2.8s%1.33s%lu%1.55s", "renum: Integer value `", trimmedCommandLineArgument + 1, "` specified for `", commandLineOption -> value, "` too large; maximum allowed is `", static_cast<unsigned long>(SIZE_MAX), "` minus the number of files in the enumerated directory");

                      return EXIT_FAILURE;
                    }
                  }

                  // ... ->> Error parsing command-line option value as non-signed integer
                  if (NULL == commandLineArgument) {
                    if (false == quietRequested)
                    (void) std::fprintf(stderr, "%2.8s%1.28s%s%1.9s", commandLineOption -> value, "` command-line option; got `", renumerator_options::trim(trimmedCommandLineArgument + 1), "` instead");

                    return EXIT_FAILURE;
                  }
                }
              }
            }

            else if ('\0' == *trimmedCommandLineArgument) {
              char const *names   [(/* --> max(…) */ HELP | HIDDEN | QUIET | SYSTEM | ZERO) + 1u];
              bool       *switches[(/* --> max(…) */ HELP | HIDDEN | QUIET | SYSTEM | ZERO) + 1u];

              // ...
              names   [HELP]   = "`--help` (`-h`)"                     " " "option";
              names   [HIDDEN] = "`--hidden`"                          " " "option";
              names   [QUIET]  = "`--quiet` (`-q`)"                    " " "option";
              names   [SYSTEM] = "`--system`"                          " " "option";
              names   [ZERO]   = "`--index` (`-i`) or `--zero` (`-z`)" " " "options";
              switches[HELP]   = &helpRequested;
              switches[HIDDEN] = &enumerateHiddenFiles;
              switches[QUIET]  = &quietRequested;
              switches[SYSTEM] = &enumerateSystemFiles;
              switches[ZERO]   = &renameIndexRequested;

              // ...
              if (*switches[commandLineOption -> type]) {
                (void) std::fprintf(stdout, "%1.7s%17.43s%1.27s", "renum: ", names[commandLineOption -> type], " specified more than once" "\r\n");
                (void) std::fflush(stdout);

                commandLineOptionDuplicated = true;
              }

              commandLineOptionRecognized          = true;
              *switches[commandLineOption -> type] = true;

              if (ZERO == commandLineOption -> type)
              renameIndex = 0u;
            }

            // ... ->> Unrecognized command-line option
            if (false == commandLineOptionRecognized) {
              if (false == quietRequested) {
                (void) std::fputs("renum: `", stderr);

                for (commandLineArgument = renumerator_options::trim(*commandLineArguments); ; ++commandLineArgument) {
                  char const token = *renumerator_options::trim(commandLineArgument);

                  // ...
                  if ('\0' == token or token == '=') break;
                  (void) std::fputc(*commandLineArgument, stderr);
                }

                (void) std::fprintf(stderr, "%1.57s%2.8s%1.11s", "` is not a recognized command-line option; did you mean `", commandLineOption -> value, "`, instead?");
              }

              return EXIT_FAILURE;
            }

            // ...
            commandLineOption = NULL; // ->> Next `commandLineArguments`
            break;                    // ->> Next `commandLineOptions`
          }

          // ... ->> `commandLineArgument` doesn't match with `option`
          if (*commandLineArgument != *option) {
            if (commandLineOption != commandLineOptions + ((sizeof(commandLineOptions) / sizeof(*commandLineOption)) - 1u))
            break; // ->> Next `commandLineOptions`

            // ... ->> Unrecognized command-line option, instead
            if ('-' == *renumerator_options::trim(*commandLineArguments)) {
              if (false == quietRequested) {
                (void) std::fputc('`', stderr);

                for (commandLineArgument = renumerator_options::trim(*commandLineArguments); ; ++commandLineArgument) {
                  char const token = *renumerator_options::trim(commandLineArgument);

                  // ...
                  if ('\0' == token or token == '=') break;
                  (void) std::fputc(*commandLineArgument, stderr);
                }

                (void) std::fputs("` is not a recognized command-line option", stderr);
              }

              // ...
              return EXIT_FAILURE;
            }

            // ... ->> Assume `commandLineArgument` is the `--format` command-line option
            if (commandLineArguments - arguments < 2) {
              std::size_t       length  = 0u;
              std::size_t const maximum = 18u; // ->> Maximum number of "characters" (less than `INT_MAX`) in `commandLineArgument` to log

              // ...
              for (commandLineArgument = *commandLineArguments; '\0' != *commandLineArgument; ++commandLineArgument)
              if (++length == maximum + 1u) break;

              if (false == quietRequested)
              (void) std::fprintf(stderr, "%1.41s%1.*s%1.3s%1.13s", "renum: Unrecognized command-line option `", static_cast<int>(maximum), '\0' == **commandLineArguments ? "\0" : *commandLineArguments, length == maximum + 1u ? "..." : "\0", "` encountered");

              // ...
              return EXIT_FAILURE;
            }

            commandLineArgument   = *commandLineArguments;
            renameFormat          = renumerator_convert::formatof(commandLineArgument, &renameFormatLength);
            renameFormatAllocated = NULL != renameFormat;
            renameFormatIndex     = commandLineArguments - arguments;

            for (; '\0' != *commandLineArgument; ++commandLineArgument)
              renameFormatIncludesRenameIndex = renameFormatIncludesRenameIndex or *commandLineArgument == '?';

            if (false == renameFormatIncludesRenameIndex) {
              if (false == quietRequested)
              (void) std::fprintf(stderr, "%1.75s%s%c", "renum: Expected `?`, `??`, or `???` character sequences in rename format: \"", *commandLineArguments, '"');

              return EXIT_FAILURE;
            }

            break; // ->> Next `commandLineOptions`
          }
        }
      }

      // ...
      if (helpRequested) {
        char const message[] =
          "renum [current_working_directory] [options] [rename_format]"                                                                                                                             "\r\n"
          "  Renames files by their indexes"                                                                                                                                                        "\r\n"
          ""                                                                                                                                                                                        "\r\n"
          "  current_working_directory = Location containing files to be renamed"                                                                                                                   "\r\n"
          "  rename_format             = New (multi-byte) name to rename files as (should be ideally valid for its filesystem);"                                                                    "\r\n"
          "                                must include either `?` or `??` character sequences (at least once) to proceed renaming files"                                                           "\r\n"
          "                                ?   = Index of a file"                                                                                                                                   "\r\n"
          "                                ??  = Evenly padded index of a file with leading zeroes"                                                                                                 "\r\n"
          "                                ??? = Name of a file"                                                                                                                                    "\r\n"
          ""                                                                                                                                                                                        "\r\n"
          "                                example(s): "                                                                                                                                            "\r\n"
          "                                - \"? - file\"  denotes \"69 - file.bmp\"       for the 69th file (with extension \"bmp\") to be renamed"                                                "\r\n"
          "                                - \"?? - file\" denotes \"069 - file.jpeg\"     for the 69th file (with extension \"jpeg\") to be renamed in a directory of a hundred (100-999) files"   "\r\n"
          "                                - \"??? file\"  denotes \"sixty-nine file.png\" for the file named \"sixty-nine\" (with extension \"png\") to be renamed; must be used with `?` or `??`" "\r\n"
          "  options                   = Command-line options to configure how files are renamed"                                                                                                   "\r\n"
          "                                --format | -f = Specifies the `rename_format`"                                                                                                           "\r\n"
          "                                --help   | -h = Logs this help message"                                                                                                                  "\r\n"
          "                                --hidden      = Renames hidden files, as well (ignored by default)"                                                                                      "\r\n"
          "                                --index  | -i = Specifies the starting offset for the file index;"                                                                                       "\r\n"
          "                                  example: \"file-?\" would denote \"file-420\" instead of \"file-69\" with an offset of 351 (420 minus 69)"                                             "\r\n"
          "                                --memory | -m = Specifies the number of bytes allowed to pre-allocate for ideally more available memory"                                                 "\r\n"
          "                                --quiet  | -q = Silences (most) output diagnostic to the standard error or output devices"                                                               "\r\n"
          "                                --system      = Renames system files, as well (ignored by default)"                                                                                      "\r\n"
          "                                --zero   | -z = Sets the starting offset for the file index to 0"                                                                                        "\0"
        ;

        return std::fprintf(stdout, "%s%1.*s", commandLineOptionDuplicated ? "\n" : "", static_cast<int>((sizeof(message) / sizeof(char)) - 2u), message) < 0 ? EXIT_FAILURE : EXIT_SUCCESS;
      }
    }

    // ... ->> Allocate user-requested memory size
    if (memorySize > sizeof(allocator.storage.chunk)) {
      allocator.buffer = ::new (std::nothrow) unsigned char[memorySize];

      // ...
      if (NULL == allocator.buffer) {
        allocator.buffer = allocator.storage.chunk;
        (void) std::fprintf(stdout, "%1.30s%s%1.15s", "renum: Failed to pre-allocate ", renumerator_arena::size(static_cast<long double>(memorySize)), " as requested" "\r\n");
      }

      else {
        allocator.bufferCapacity = memorySize;
        allocator.pointer        = allocator.buffer;
      }
    }

    // ... ->> Must declare `executableFilePath`, `executableFilePathLength`, `renumerationAbsolutePath`, `renumerationAbsolutePathLength`, `renumerationDirectory`, and `renumerationDirectoryLength` variables; See `else` case
    #if defined _WIN32
      struct renum /* final */ {
        inline static int sort(void const* const filePathA, void const* const filePathB) /* noexcept */ {
          switch (::CompareStringEx(LOCALE_NAME_USER_DEFAULT /* --> L"en-US" */, SORT_DIGITSASNUMBERS | SORT_STRINGSORT, *static_cast<wchar_t* const*>(filePathA), -1, *static_cast<wchar_t* const*>(filePathB), -1, static_cast<LPNLSVERSIONINFO>(NULL), static_cast<LPVOID>(NULL), static_cast<LPARAM>(0x00))) {
            case 0: // ->> Silently fails `filePathA <=> filePathB`
            case CSTR_EQUAL:        return 0;
            case CSTR_GREATER_THAN: return +1;
            case CSTR_LESS_THAN:    return -1;
          }

          return 0;
        }
      };

      /* ... */
      HMODULE const normaliz = ::LoadLibraryExW(L"normaliz" ".dll", static_cast<HANDLE>(NULL), 0x00u);
      HMODULE const shell32  = ::LoadLibraryExW(L"shell32"  ".dll", static_cast<HANDLE>(NULL), 0x00u);
        LPWSTR* (*const CommandLineToArgvW)(LPCWSTR, int[])                       = reinterpret_cast<LPWSTR* (*)(LPCWSTR, int[])>                      (reinterpret_cast<void*>(NULL != shell32  ? ::GetProcAddress(shell32,  "CommandLineToArgvW") : NULL));
        int     (*const NormalizeString)   (NORM_FORM, LPCWSTR, int, LPWSTR, int) = reinterpret_cast<int     (*)(NORM_FORM, LPCWSTR, int, LPWSTR, int)>(reinterpret_cast<void*>(NULL != normaliz ? ::GetProcAddress(normaliz, "NormalizeString")    : NULL));

      std::size_t       renumerationDirectoryLength     = 0u;                                                                                                                          //
      HANDLE            renumerationDirectoryFindHandle = INVALID_HANDLE_VALUE;                                                                                                        //
      WIN32_FIND_DATAW  renumerationDirectoryFindData   = {};                                                                                                                          //
      LPTSTR            renumerationDirectory           = NULL;                                                                                                                        // ->> Directory to enumerate files to be renamed
      std::size_t       renumerationAbsolutePathLength  = 0u;                                                                                                                          //
      LPWSTR            renumerationAbsolutePath        = NULL;                                                                                                                        //
      std::size_t const subdirectorySuffixLength        = 2u;                                                                                                                          //
      LPCTSTR     const subdirectorySuffix              = L"\\*";                                                                                                                      // ->> Windows-specific character sequence which instructs its filesystem APIs to access sub-directories of a specified path
      BOOL              filesystemRedirectionDisabled   = FALSE;                                                                                                                       // ->> Indicated by `::Wow64DisableWow64FsRedirection(…)`
      PVOID             filesystemRedirection           = NULL;                                                                                                                        // ->> Used      by `::Wow64DisableWow64FsRedirection(…)`
      std::size_t       executableFilePathLength        = MAX_PATH;                                                                                                                    // ->> With NUL terminator(s)
      LPWSTR            executableFilePath              = reinterpret_cast<LPWSTR>(allocator.allocate(executableFilePathLength * sizeof(WCHAR), sizeof(WCHAR), false));                // ->> Avoid renaming executable
      TCHAR       const defaultDirectory[]              = L"." "\\*";                                                                                                                  //
      int               commandLineArgumentsLength      = 0;                                                                                                                           //
      LPWSTR     *const commandLineArguments            = NULL != shell32 and NULL != CommandLineToArgvW ? CommandLineToArgvW(::GetCommandLineW(), &commandLineArgumentsLength) : NULL; // ->> UTF-16 (endian-dependent) encoded version of `arguments`

      // ... ->> Inquire `executableFilePath`
      for (executableFilePath = NULL != executableFilePath ? ::new (executableFilePath) WCHAR[executableFilePathLength] : NULL; NULL != executableFilePath; ) {
        DWORD const fileNameLength = (static_cast<void>(::SetLastError(ERROR_SUCCESS)), ::GetModuleFileNameW(static_cast<HMODULE>(NULL), executableFilePath, static_cast<DWORD>(executableFilePathLength)));

        // ...
        if (FALSE == fileNameLength) {
          // ... ->> Retry `::GetModuleFileName(…)` with ideally no truncation
          if (
            ERROR_INSUFFICIENT_BUFFER == ::GetLastError() ||
            ERROR_SUCCESS             == ::GetLastError() // ->> See previous `::SetLastError(…)` call
          ) {
            bool fileNameInquirable = false;

            // ...
            for (std::size_t length = executableFilePathLength; 0u != length and executableFilePathLength > SIZE_MAX - length; length /= 2u) {
              unsigned char *const reallocation = allocator.reallocate(executableFilePathLength * sizeof(WCHAR), sizeof(WCHAR), (executableFilePathLength + length) * sizeof(WCHAR), sizeof(WCHAR), false);

              // ...
              if (NULL != reallocation) {
                fileNameInquirable        = true;
                executableFilePathLength += length;
                executableFilePath        = ::new (reallocation) WCHAR[executableFilePathLength];

                break;
              }
            }

            if (fileNameInquirable) {
              executableFilePathAllocated = true;
              break;
            }

            (void) allocator.release(executableFilePathLength * sizeof(WCHAR), sizeof(WCHAR)); // --> executableFilePath
            executableFilePath       = NULL;
            executableFilePathLength = 0u;
          }

          // ... ->> Get `executableFilePath` via `extern char *::_pgmptr`, instead
          #ifndef _MSC_VER
            static_cast<void>(NormalizeString);
          #else
            char       *programPointer;
            std::size_t programPointerSize = 0u; // ->> With NUL terminator

            // ...
            if (NULL == executableFilePath) {
              bool fileNameConvertible = (
                0x00 == ::_get_pgmptr(&programPointer) &&
                SUCCEEDED(::StringCbLengthA(static_cast<STRSAFE_PCNZCH>(programPointer), STRSAFE_MAX_CCH * sizeof(char), &programPointerSize)) // ->> Cannot retrieve length alternatively
              );

              // ... ->> Convert `::_pgmptr` to an appropriate `wchar_t[]` string via the `::MultiByteToWideChar(…)` (and `NormalizeString(…)`) function(s)
              if (fileNameConvertible) {
                DWORD flag = MB_ERR_INVALID_CHARS | MB_PRECOMPOSED;
                int   length;

                // ...
                programPointerSize += sizeof(char);

                while (true) {
                  length = ::MultiByteToWideChar(CP_THREAD_ACP, flag, programPointer, static_cast<DWORD>(programPointerSize), static_cast<LPWSTR>(NULL), 0);

                  // ... ->> `programPointer` can be successfully converted
                  if (0 /* --> ERROR_NO_UNICODE_TRANSLATION */ != length) {
                    fileNameConvertible = true;
                    break;
                  }

                  // ... ->> Retry with no conversion flags set
                  if (0x00u != flag and ERROR_INVALID_FLAGS == ::GetLastError()) {
                    flag = 0x00u;
                    continue;
                  }

                  // ...
                  fileNameConvertible = false;
                  break;
                }

                do if (fileNameConvertible) {
                  if (length < 0) { fileNameConvertible = false; break; } // ->> While not explicitly a `::MultiByteToWideChar(…)` fail state, a positive `length` is required regardless
                  executableFilePath = reinterpret_cast<LPWSTR>(allocator.allocate((length + 1) * sizeof(WCHAR), sizeof(WCHAR), false));

                  if (NULL == executableFilePath) { fileNameConvertible = false; break; }
                  executableFilePath       = ::new (executableFilePath) WCHAR[length + 1];
                  executableFilePathLength = length + 1;
                  length                   = ::MultiByteToWideChar(CP_THREAD_ACP, flag, programPointer, static_cast<DWORD>(programPointerSize), executableFilePath, length + 1);

                  if (0 == length) { fileNameConvertible = false; break; }
                  if (NULL != normaliz and NULL != NormalizeString) {
                    LPWSTR denormalized;
                    int    normalizedLength = NormalizeString(::NormalizationC, executableFilePath, length, static_cast<LPWSTR>(NULL), 0);

                    // ...
                    if (0 == normalizedLength) { fileNameConvertible = false; break; }
                    if (normalizedLength < 0) {
                      if (ERROR_INSUFFICIENT_BUFFER == ::GetLastError()) { fileNameConvertible = false; break; }
                      normalizedLength = -normalizedLength; // --> ERROR_NO_UNICODE_TRANSLATION ->> Truncate `executableFilePath` to only contain valid Unicode characters
                    }

                    denormalized = reinterpret_cast<LPWSTR>(allocator.allocate((length + 1u) * sizeof(WCHAR), sizeof(WCHAR), false)); // ->> Unspecified if `NormalizeString(…)` accepts overlapping strings, so we allocate for additional storage instead
                    if (NULL == denormalized) { fileNameConvertible = false; break; }

                    denormalized = ::new (denormalized) WCHAR[length];
                    denormalized = FAILED(::StringCchCopyNExW(static_cast<STRSAFE_LPWSTR>(denormalized), length + 1, executableFilePath, length, static_cast<LPTSTR*>(NULL), static_cast<std::size_t*>(NULL), STRSAFE_FILL_BEHIND_NULL | STRSAFE_FILL_ON_FAILURE)) ? std::wcsncpy(denormalized, executableFilePath, length) : denormalized;

                    if (length != normalizedLength) {
                      executableFilePath = reinterpret_cast<LPWSTR>(allocator.reallocate(length * sizeof(WCHAR), sizeof(WCHAR), (normalizedLength + 1) * sizeof(WCHAR), sizeof(WCHAR), false));
                      if (NULL == executableFilePath) { fileNameConvertible = false; break; }

                      executableFilePath       = ::new (executableFilePath) WCHAR[normalizedLength + 1];
                      executableFilePath       = FAILED(::StringCchCopyNExW(static_cast<STRSAFE_LPWSTR>(executableFilePath), normalizedLength + 1, denormalized, length, static_cast<LPTSTR*>(NULL), static_cast<std::size_t*>(NULL), STRSAFE_FILL_BEHIND_NULL | STRSAFE_FILL_ON_FAILURE)) ? std::wcsncpy(executableFilePath, denormalized, length) : executableFilePath;
                      executableFilePathLength = normalizedLength + 1;
                    }

                    normalizedLength = NormalizeString(::NormalizationC, denormalized, length, executableFilePath, normalizedLength + 1);
                    (void) allocator.release((length + 1) * sizeof(WCHAR), sizeof(WCHAR)); // --> denormalized ->> Possibly overwritten by storage for `executableFilePath` on failure
                    if (normalizedLength <= 0) { fileNameConvertible = false; break; }
                  }

                  executableFilePath[executableFilePathLength - 1u] = L'\0';
                } while (false);
              }

              // ...
              if (fileNameConvertible) {
                executableFilePathAllocated = true;
                break;
              }

              (void) allocator.release(executableFilePathLength * sizeof(WCHAR), sizeof(WCHAR)); // --> executableFilePath
              executableFilePath       = NULL;
              executableFilePathLength = 0u;
            }
          #endif

          // ... ->> Get `executableFilePath` via `::CommandLineToArgvW(L"", ...)`, instead
          if (NULL == executableFilePath) {
            int           executableCommandLineArgumentsLength = 0u;
            LPWSTR *const executableCommandLineArguments       = NULL != shell32 and NULL != CommandLineToArgvW ? CommandLineToArgvW(L"", &executableCommandLineArgumentsLength) : NULL;

            // ...
            if (NULL != executableCommandLineArguments) {
              executableFilePath       = *executableCommandLineArguments;
              executableFilePathLength = FAILED(::StringCchLengthW(executableFilePath, STRSAFE_MAX_CCH, &executableFilePathLength)) ? std::wcslen(executableFilePath) : executableFilePathLength;

              ++executableFilePathLength;
              (void) ::LocalFree(executableCommandLineArguments); // ->> Ideally successfully evaluates to `NULL`
            }

            break;
          }

          executableFilePath       = NULL;
          executableFilePathLength = 0u;
        }

        if (executableFilePathLength > fileNameLength) {
          unsigned char *const reallocation = allocator.reallocate(executableFilePathLength * sizeof(WCHAR), sizeof(WCHAR), (fileNameLength + 1u) * sizeof(WCHAR), sizeof(WCHAR), false);

          // ...
          executableFilePathAllocated = true;

          if (NULL == reallocation) {
            for (LPWSTR path = executableFilePath + fileNameLength; executableFilePathLength != static_cast<std::size_t>(path - executableFilePath); ++path)
            *path = L'\0'; // ->> Zero out trailing storage with NUL terminators
          }

          else {
            executableFilePath       = reinterpret_cast<LPWSTR>(reallocation); // --> std::launder(reinterpret_cast<LPWSTR>(reallocation) + ...);
            executableFilePathLength = fileNameLength + 1u;
          }

          // ...
          break;
        }
      }

      // ... ->> Update `renameFormat`
      if (NULL != commandLineArguments and static_cast<std::size_t>(commandLineArgumentsLength) > renameFormatIndex and renameFormatIndex != static_cast<std::size_t>(-1)) {
        if (renameFormatAllocated)
          (void) allocator.release((renameFormatLength + 1u) * sizeof(wchar_t), sizeof(wchar_t)); // --> renameFormat

        renameFormat          = commandLineArguments[renameFormatIndex];
        renameFormatAllocated = false;
        renameFormatLength    = FAILED(::StringCchLengthW(renameFormat, STRSAFE_MAX_CCH, &renameFormatLength)) ? std::wcslen(renameFormat) : renameFormatLength;
      }

      // ... ->> Set `renumerationDirectory` to a user-specified command-line argument
      if (NULL != commandLineArguments and commandLineArgumentsLength > 1) {
        std::size_t commandLineArgumentLength = 0u;

        // ...
        commandLineArgumentLength   = FAILED(::StringCchLengthW(commandLineArguments[1], STRSAFE_MAX_CCH, &commandLineArgumentLength)) ? std::wcslen(commandLineArguments[1]) : commandLineArgumentLength;
        renumerationDirectoryLength = commandLineArgumentLength + subdirectorySuffixLength;
        renumerationDirectory       = reinterpret_cast<LPTSTR>(allocator.allocate((renumerationDirectoryLength + 1u) * sizeof(TCHAR), sizeof(TCHAR), false));

        // ...
        if (NULL == renumerationDirectory)
          renumerationDirectoryRecognized = false;

        else {
          renumerationDirectory          = ::new (renumerationDirectory) TCHAR[renumerationDirectoryLength + 1u];
          renumerationDirectory          = FAILED(::StringCchCopyNExW(static_cast<STRSAFE_LPWSTR>(renumerationDirectory), renumerationDirectoryLength, commandLineArguments[1], commandLineArgumentLength + 1u, static_cast<LPTSTR*>(NULL), static_cast<std::size_t*>(NULL), STRSAFE_FILL_BEHIND_NULL | STRSAFE_FILL_ON_FAILURE)) ? std::wcsncpy(renumerationDirectory, commandLineArguments[1], commandLineArgumentLength + 1u) : renumerationDirectory;
          renumerationDirectoryAllocated = true;

          (void) ::LocalFree(commandLineArguments); // ->> Ideally successfully evaluates to `NULL`

          // ... ->> Modify `renumerationDirectory` to be a more Windows-compatible directory path
          for (LPTSTR directory = renumerationDirectory; ; ++directory) {
            if (L'\0' == *directory) {
              do {
                if (*--directory != L'\\') {
                  ++directory;

                  if (FAILED(::StringCchCatNExW(directory, (renumerationDirectoryLength + 1u) - (directory - renumerationDirectory), subdirectorySuffix, subdirectorySuffixLength, static_cast<LPTSTR*>(NULL), static_cast<std::size_t*>(NULL), STRSAFE_FILL_BEHIND_NULL | STRSAFE_FILL_ON_FAILURE)))
                  (void) std::wcsncat(directory, subdirectorySuffix, subdirectorySuffixLength);

                  // ...
                  break;
                }

                // ... ->> Remove trailing backslashes
                *directory = L'\0';
              } while (directory != renumerationDirectory);

              if (NULL != renumerationDirectory and L'\0' == *renumerationDirectory) {
                (void) allocator.release((renumerationDirectoryLength + 1u) * sizeof(WCHAR), sizeof(WCHAR)); // --> renumerationDirectory

                renumerationDirectory           = NULL;
                renumerationDirectoryRecognized = false;
              }

              break;
            }

            // ... ->> Replace (forward) slashes with backslashes
            if (*directory == L'/')
            *directory = L'\\';
          }
        }
      }

      // ... ->> Set `renumerationDirectory` otherwise to the current working directory
      if (NULL == renumerationDirectory) {
        DWORD const currentDirectoryLength = ::GetCurrentDirectory(0u, static_cast<LPTSTR>(NULL)); // ->> With NUL terminator

        // ...
        if (0u != currentDirectoryLength) {
          renumerationDirectoryLength = (currentDirectoryLength - 1u) + subdirectorySuffixLength;
          renumerationDirectory       = reinterpret_cast<LPTSTR>(allocator.allocate((renumerationDirectoryLength + 1u) * sizeof(WCHAR), sizeof(WCHAR), false));

          // ...
          if (NULL != renumerationDirectory) {
            renumerationDirectory          = ::new (renumerationDirectory) TCHAR[renumerationDirectoryLength + 1u];
            renumerationDirectoryAllocated = true;

            if (0u != ::GetCurrentDirectory(currentDirectoryLength, renumerationDirectory)) {
              if (FAILED(::StringCchCatNExW(renumerationDirectory + (currentDirectoryLength - 1u), renumerationDirectoryLength - (currentDirectoryLength - 1u), subdirectorySuffix, subdirectorySuffixLength, static_cast<LPTSTR*>(NULL), static_cast<std::size_t*>(NULL), STRSAFE_FILL_BEHIND_NULL | STRSAFE_FILL_ON_FAILURE)))
              (void) std::wcsncat(renumerationDirectory + (currentDirectoryLength - 1u), subdirectorySuffix, subdirectorySuffixLength);
            }
          }
        }
      }

      // ... ->> Set `renumerationDirectory` otherwise to `defaultDirectory`
      if (NULL == renumerationDirectory) {
        renumerationDirectory          = const_cast<LPTSTR>(defaultDirectory);
        renumerationDirectoryAllocated = false;

        if (FAILED(::StringCchLengthW(renumerationDirectory, STRSAFE_MAX_CCH, &renumerationDirectoryLength)))
        renumerationDirectoryLength = (sizeof(defaultDirectory) / sizeof(TCHAR)) - 1u;
      }

      // ... ->> Canonize `renumerationDirectory` to its absolute path
      renumerationAbsolutePathLength = renumerationDirectoryLength;
      renumerationAbsolutePath       = reinterpret_cast<LPWSTR>(allocator.allocate((renumerationAbsolutePathLength + 1u) * sizeof(WCHAR), sizeof(WCHAR), false));

      if (NULL != renumerationAbsolutePath) {
        DWORD length;

        // ...
        renumerationAbsolutePathAllocated = true;
        renumerationAbsolutePath          = ::new (renumerationAbsolutePath) WCHAR[renumerationAbsolutePathLength + 1u];
        length                            = ::GetFullPathNameW(static_cast<LPCWSTR>(renumerationDirectory), static_cast<DWORD>(((renumerationAbsolutePathLength + 1u) * sizeof(WCHAR)) / sizeof(TCHAR)), renumerationAbsolutePath, static_cast<LPWSTR*>(NULL));

        if (0u != length and length > renumerationAbsolutePathLength * sizeof(WCHAR)) {
          unsigned char *reallocation = allocator.reallocate((renumerationAbsolutePathLength + 1u) * sizeof(WCHAR), sizeof(WCHAR), ((length + 1u) / sizeof(TCHAR)) * sizeof(WCHAR), sizeof(WCHAR), false);

          // ...
          if (NULL != reallocation) {
            DWORD sublength;

            // ...
            renumerationAbsolutePathLength = ((length + 1u) / sizeof(TCHAR)) - 1u;
            renumerationAbsolutePath       = ::new (renumerationAbsolutePath) WCHAR[renumerationAbsolutePathLength + 1u];
            sublength                      = ::GetFullPathNameW(static_cast<LPCWSTR>(renumerationDirectory), static_cast<DWORD>((renumerationAbsolutePathLength + 1u) * sizeof(WCHAR)), renumerationAbsolutePath, static_cast<LPWSTR*>(NULL));

            // ...
            if (0u != sublength and length >= sublength) {
              reallocation = allocator.reallocate((renumerationAbsolutePathLength + 1u) * sizeof(WCHAR), sizeof(WCHAR), (sublength + 1u) * sizeof(WCHAR), sizeof(WCHAR), false);

              if (NULL != reallocation) {
                renumerationAbsolutePath       = renumerationDirectory;
                renumerationAbsolutePathLength = renumerationDirectoryLength;
                renumerationDirectory          = reinterpret_cast<LPWSTR>(reallocation); // --> std::launder(reinterpret_cast<LPWSTR>(reallocation));
                renumerationDirectoryLength    = sublength;
              }
            }
          }
        }
      }

      // ... ->> Enumerate files in `renumerationDirectory`
      filesystemRedirectionDisabled                      = FALSE != ::Wow64DisableWow64FsRedirection(&filesystemRedirection);
      renumerationDirectoryFindHandle                    = ::FindFirstFileExW(renumerationDirectory, ::FindExInfoBasic, static_cast<LPVOID>(&renumerationDirectoryFindData), ::FindExSearchNameMatch, static_cast<LPVOID>(NULL), 0x00u);
      renumerationDirectoryLength                       -= subdirectorySuffixLength; // ->> Memory leak
      renumerationDirectory[renumerationDirectoryLength] = L'\0'; // ->> Truncate appended `subdirectorySuffix`

      // ...
      if (INVALID_HANDLE_VALUE == renumerationDirectoryFindHandle) {
        executableExitCode = EXIT_FAILURE;

        switch (::GetLastError()) {
          case ERROR_DIRECTORY: {
            if (false == quietRequested)
            (void) std::fprintf(stderr, "%1.17s%ls%1.36s", "renum: Expected \"", renumerationDirectory, "\" to be a valid (absolute) directory");
          } break;

          case ERROR_NOT_SUPPORTED: {
            if (false == quietRequested)
            (void) std::fprintf(stderr, renumerationDirectoryAllocated ? "%1.32s%1.21s%ls%c" : "%1.32s%1.25s", "renum: Unable to filter through ", false == renumerationDirectoryAllocated ? "current working directory" : "specified directory \"", renumerationDirectory, '"');
          } break;

          case ERROR_PATH_NOT_FOUND: {
            if (false == quietRequested)
            (void) std::fprintf(stderr, "%1.43s%ls%c", "renum: Could not find specified directory \"", renumerationDirectory, '"');
          } break;

          default:
            goto filePathsNonEnumerable;
        }
      }

      else {
        std::size_t filePathsBufferLength = 0u;

        // ...
        if (false == quietRequested) {
          (void) std::fprintf(stdout, "%1.29s%ls%1.6s", "renum: Enumerating files in \"", renumerationDirectory, "\"..." "\r\n");
          (void) std::fflush(stdout);
        }

        while (true) {
          // ... ->> Stop enumerating
          if (FALSE == ::FindNextFileW(renumerationDirectoryFindHandle, &renumerationDirectoryFindData)) {
            if (ERROR_NO_MORE_FILES == ::GetLastError()) {
              filePaths = reinterpret_cast<wchar_t**>(allocator.allocate(filePathsLength * sizeof(wchar_t*), sizeof(wchar_t*)));

              // ...
              if (NULL == filePaths) allocatorExhausted = true;
              else { filePaths = ::new (filePaths) wchar_t*[filePathsLength]; break; }
            }

            goto filePathsNonEnumerable;
          }

          // ... ->> Enumerate acceptable file
          if (FILE_ATTRIBUTE_NORMAL == renumerationDirectoryFindData.dwFileAttributes or false == (renumerationDirectoryFindData.dwFileAttributes & (
            FILE_ATTRIBUTE_DIRECTORY |
            FILE_ATTRIBUTE_TEMPORARY |
            (enumerateHiddenFiles ? 0x00u : FILE_ATTRIBUTE_HIDDEN) |
            (enumerateSystemFiles ? 0x00u : FILE_ATTRIBUTE_SYSTEM)
          ))) {
            std::size_t fileNameLength       = MAX_PATH;                                                                 // ->> With NUL terminator
            wchar_t    *filePathBuffer       = NULL != filePathsBuffer ? filePathsBuffer + filePathsBufferLength : NULL; //
            std::size_t filePathBufferLength = renumerationDirectoryLength + 1u;                                         // ->> With NUL terminator

            // ...
            ++filePathsLength;

            // ... --> fileNameLength = ...; filePathsBufferLength = ...;
            if (SUCCEEDED(::StringCchLengthW(renumerationDirectoryFindData.cFileName, MAX_PATH, &fileNameLength)))
              ++fileNameLength;

            else { // --> ::wcsnlen(renumerationDirectoryFindData.cFileName, MAX_PATH) + 1u;
              fileNameLength = 0u;

              for (WCHAR *fileName = renumerationDirectoryFindData.cFileName; MAX_PATH != fileNameLength; ++fileName) {
                ++fileNameLength;
                if (L'\0' == *fileName) break;
              }
            }

            filePathBufferLength  += fileNameLength       - 1u;
            filePathsBufferLength += filePathBufferLength + 1u; // ->> With NUL delimiter

            // ... --> filePathsBuffer = ...; filePathsBufferSize = ...;
            if (NULL == filePathsBuffer) {
              filePathsBufferSize = filePathsBufferLength;
              filePathsBuffer     = reinterpret_cast<wchar_t*>(allocator.allocate(filePathsBufferSize * sizeof(wchar_t), sizeof(wchar_t)));

              if (NULL == filePathsBuffer) {
                allocatorExhausted = true;
                goto filePathsNonEnumerable;
              }

              filePathsBuffer = ::new (filePathsBuffer) wchar_t[filePathsBufferSize];
              filePathBuffer  = filePathsBuffer;
            }

            else if (filePathsBufferLength > filePathsBufferSize) {
              unsigned char *reallocation = NULL;
              std::size_t    size         = 1u;

              // ...
              for (; size < filePathsBufferLength; size *= 2u)
              if (size >= SIZE_MAX / 2u) {
                allocatorExhausted = true;
                goto filePathsNonEnumerable;
              }

              while (true) {
                reallocation = allocator.reallocate(filePathsBufferSize * sizeof(wchar_t), sizeof(wchar_t), size * sizeof(wchar_t), sizeof(wchar_t));
                if (NULL != reallocation) break;

                // ...
                std::size_t const delta = (size - filePathsBufferLength) / 2u;

                // ...
                if (allocator.invalidated or 0u == delta) {
                  allocatorExhausted = true;
                  goto filePathsNonEnumerable;
                }

                size -= delta;
              }

              filePathsBuffer = reinterpret_cast<wchar_t*>(reallocation); // --> std::launder(reinterpret_cast<wchar_t*>(reallocation) + ...);

              for (wchar_t *buffer = filePathsBuffer + filePathsBufferSize; filePathsBufferSize != size; ++buffer, ++filePathsBufferSize)
              (void) ::new (buffer) wchar_t;
            }

            // ... --> filePathBuffer = ...;
            filePathBuffer                                   = FAILED(::StringCchCopyNExW(static_cast<STRSAFE_LPWSTR>(filePathBuffer), filePathBufferLength, renumerationDirectory, renumerationDirectoryLength, static_cast<LPTSTR*>(NULL), static_cast<std::size_t*>(NULL), STRSAFE_FILL_BEHIND_NULL | STRSAFE_FILL_ON_FAILURE)) ? std::wcsncpy(filePathBuffer, renumerationDirectory, renumerationDirectoryLength) : filePathBuffer;
            filePathBuffer[renumerationDirectoryLength + 0u] = L'\\';
            filePathBuffer[renumerationDirectoryLength + 1u] = L'\0';

            if (FAILED(::StringCchCatNExW(filePathBuffer + renumerationDirectoryLength + 1, fileNameLength, renumerationDirectoryFindData.cFileName, fileNameLength - 1u, static_cast<LPTSTR*>(NULL), static_cast<std::size_t*>(NULL), STRSAFE_FILL_BEHIND_NULL | STRSAFE_FILL_ON_FAILURE)))
              (void) std::wcsncat(filePathBuffer + renumerationDirectoryLength + 1, renumerationDirectoryFindData.cFileName, fileNameLength - 1u);

            filePathBuffer[(renumerationDirectoryLength + fileNameLength) + 0u] = L'\0'; // ->> Terminate `filePathBuffer`  with NUL
            filePathBuffer[(renumerationDirectoryLength + fileNameLength) + 1u] = L'\0'; // ->> Delimit   `filePathsBuffer` with NUL
          }
        }
      }

      // ...
      if (false) filePathsNonEnumerable: {
        executableExitCode = EXIT_FAILURE;

        if (false == quietRequested) {
          (void) (renumerationDirectoryAllocated
            ? std::fprintf(stderr, "%1.51s%ls%c", "renum: Unable to enumerate through (all) files in \"", renumerationDirectory, '"')
            : std::fprintf(stderr, "%1.79s",      "renum: Unable to enumerate through (all) files in the current working directory")
          );

          if (allocatorExhausted)
            (void) std::fprintf(stderr, "%1.17s%s%1.6s", " (out of memory: ", allocator.size(), " used)");

          (void) std::fflush(stderr);
        }
      }

      // ... ->> Ideally successfully evaluates not to `FALSE` (for both function calls)
      if (filesystemRedirectionDisabled)                           (void) ::Wow64RevertWow64FsRedirection(filesystemRedirection);
      if (INVALID_HANDLE_VALUE != renumerationDirectoryFindHandle) (void) ::FindClose(renumerationDirectoryFindHandle);
    #elif defined __ANDROID__ or defined __APPLE__ or defined __linux__ or defined __unix__
      struct renum /* final */ {
        inline static int sort(void const* const filePathA, void const* const filePathB) /* noexcept */ {
          int const comparison = std::wcscoll(*static_cast<wchar_t* const*>(filePathA), *static_cast<wchar_t* const*>(filePathB));

          // ...
          if (comparison < 0) return -1;
          if (comparison > 0) return +1;

          return 0;
        }
      };

      /* ... */
      char        const defaultDirectory[]                 = "./";     //
      char             *executableFilePath                 = NULL;     //
      uint32_t          executableFilePathLength           = 0u;       // ->> With NUL terminator(s)
      char              renumerationAbsolutePath[PATH_MAX] = {};       //
      std::size_t const renumerationAbsolutePathLength     = PATH_MAX; //
      char             *renumerationDirectory              = NULL;     //
      std::size_t       renumerationDirectoryLength        = 0u;       //

      // ... ->> Inquire `executableFilePath`
      #if defined __APPLE__ or defined __ENVIRONMENT_IPHONE_OS_VERSION_MIN_REQUIRED__ or defined __MACH__
        executableFilePath = reinterpret_cast<char*>(allocator.allocate(PATH_MAX * sizeof(char), sizeof(char), false));

        if (NULL != executableFilePath) {
          executableFilePath[PATH_MAX] = '\0';
          executableFilePathLength     = PATH_MAX;

          if (::_NSGetExecutablePath(executableFilePath, &executableFilePathLength) == -1) {
            unsigned char *const reallocation = allocator.reallocate(PATH_MAX * sizeof(char), sizeof(char), executableFilePathLength * sizeof(char), sizeof(char), false);

            // ...
            if (NULL == reallocation) {
              (void) allocator.release(PATH_MAX * sizeof(char), sizeof(char)); // --> executableFilePath
              executableFilePath       = NULL;
              executableFilePathLength = 0u;
            }

            else {
              uint_fast32_t const length = executableFilePathLength;

              // ...
              executableFilePath = reinterpret_cast<char*>(reallocation);

              if (::_NSGetExecutablePath(executableFilePath, &executableFilePathLength) != -1)
                executableFilePathAllocated = true;

              else {
                (void) allocator.release(length * sizeof(char), sizeof(char)); // --> executableFilePath
                executableFilePath       = NULL;
                executableFilePathLength = 0u;
              }
            }
          }
        }
      #elif defined __SUNPRO_C or defined __SUNPRO_CC
        executableFilePath = ::getexecname(); // ->> Absolute executable path would have the current working directory prepended (see `::getcwd(…)`) or begin with `/`

        while ('\0' != *executableFilePath) {
          ++executableFilePath;
          ++executableFilePathLength;
        }

        executableFilePath -= executableFilePathLength;
      #endif

      #if defined __FreeBSD__ or defined __FreeBSD_version or defined __gnu_linux__ or defined linux or defined __linux or defined __linux__ or defined __SUNPRO_C or defined __SUNPRO_CC // --> RIP Open BSD
        #if _BSD_SOURCE or _POSIX_C_SOURCE >= 200112L or _XOPEN_SOURCE >= 500 or (_XOPEN_SOURCE and _XOPEN_SOURCE_EXTENDED)
          if (NULL == executableFilePath)
          do {
            std::time_t const readlinkTimestamp      = std::time(static_cast<std::time_t*>(NULL));
            std::time_t const readlinkRetryTimestamp = static_cast<std::time_t>(3); // ->> Possibly 3 calendar seconds
            char const        directory[]            = "/proc/"
              #if defined __DragonFly__ or defined __FreeBSD__ or defined __FreeBSD_version
                "curproc/file"
              #elif defined __NETBSD__ or defined __NETBSD_version or defined NetBSD0_8 or defined NetBSD0_9 or defined NetBSD1_0
                "curproc/exe"
              #elif defined __SUNPRO_C or defined __SUNPRO_CC
                "self/path/a.out"
              #else
                "self/exe"
              #endif
            ;

            // ...
            executableFilePath = reinterpret_cast<char*>(allocator.allocate(PATH_MAX * sizeof(char), sizeof(char), false));

            if (NULL != executableFilePath) {
              executableFilePathLength = PATH_MAX;

              // ...
              #if defined __SUNPRO_C or defined __SUNPRO_CC
                // ... --> std::sprintf(executableFilePath, "/proc/%li/path/a.out", static_cast<long>(::getpid())) >= 0
                for (char *destination = executableFilePath, *source = const_cast<char*>("/proc/"); ; ++destination, ++source) {
                  if ('\0' == *source) {
                    pid_t const id = ::getpid();

                    // ...
                    for (pid_t value = id; ; value /= 10) {
                      ++destination;
                      if (value < 10) {
                        value = id;

                        for (char *subdestination = destination; ; value /= 10) {
                          *--subdestination = "0123456789"[value % 10];
                          if (value < 10) break;
                        }

                        break;
                      }
                    }

                    for (source = const_cast<char*>("/path/a.out"); ; ++destination, ++source) {
                      *destination = *source;
                      if ('\0' == *source) break;
                    }

                    break;
                  }

                  *destination = *source;
                }

                // ...
                if (::readlink(executableFilePath, executableFilePath, executableFilePathLength) != -1) {
                  executableFilePathAllocated = true;
                  break;
                }
              #endif

              while (NULL != executableFilePath) {
                ssize_t        length       = ::readlink(directory, executableFilePath, executableFilePathLength);
                unsigned char *reallocation = NULL;

                // ...
                if (length == -1)
                switch (errno) {
                  case EACCES: case EIO: case ENOMEM: {
                    std::time_t const timestamp = std::time(static_cast<std::time_t*>(NULL));

                    // ...
                    if (false == (
                      readlinkTimestamp == static_cast<std::time_t>(-1) ||
                      timestamp         == static_cast<std::time_t>(-1) ||
                      readlinkRetryTimestamp < timestamp - readlinkTimestamp
                    )) continue;
                  } // ->> leak into `default` case

                  default: {
                    (void) allocator.release(executableFilePathLength * sizeof(char), sizeof(char)); // --> executableFilePath
                    executableFilePath       = NULL;                                                 // --> break
                    executableFilePathLength = 0u;
                  } continue;
                }

                if (length < executableFilePathLength) {
                  executableFilePathAllocated = true;
                  break;
                }

                for (length = executableFilePathLength; executableFilePathLength <= SIZE_MAX - length and 0 != length; length /= 2) {
                  reallocation = allocator.reallocate(executableFilePathLength * sizeof(char), sizeof(char), (executableFilePathLength + length) * sizeof(char), sizeof(char), false);
                  if (NULL != reallocation) break;
                }

                if (NULL != reallocation) {
                  executableFilePath        = reinterpret_cast<char*>(reallocation);
                  executableFilePathLength += length;
                }

                else {
                  (void) allocator.release(executableFilePathLength * sizeof(char), sizeof(char)); // --> executableFilePath
                  executableFilePath       = NULL;                                                 // --> break
                  executableFilePathLength = 0u;
                }
              }
            }
          } while (false);
        #endif

        #if defined __FreeBSD__ or defined __FreeBSD_version
          if (NULL == executableFilePath) {
            int const managementInformationBaseName[4] = {CTL_KERN, KERN_PROC, KERN_PROC_PATHNAME, -1};

            // ... ->> Ideally `PATH_MAX` is large enough
            executableFilePath       = reinterpret_cast<char*>(allocator.allocate(PATH_MAX * sizeof(char), sizeof(char), false));
            executableFilePathLength = PATH_MAX;

            if (::sysctl(managementInformationBaseName, sizeof(managementInformationBaseName) / sizeof(int), executableFilePath, &executableFilePathLength, static_cast<void const*>(NULL), 0u) != -1) {
              executableFilePath[executableFilePathLength - 1u] = '\0';
              executableFilePathAllocated                       = true;
            }

            else {
              (void) allocator.release(PATH_MAX * sizeof(char), sizeof(char)); // --> executableFilePath
              executableFilePath       = NULL;
              executableFilePathLength = 0u;
            }
          }
        #endif
      #endif

      // ... ->> Canonize `executableFilePath` to its absolute file path
      if (NULL != executableFilePath and *executableFilePath != '/') {
        char executableFileAbsolutePath[PATH_MAX];

        // ...
        if (executableFileAbsolutePath == ::realpath(executableFilePath, executableFileAbsolutePath)) {
          if (false == executableFilePathAllocated or PATH_MAX + 1u > executableFilePathLength) {
            char *path;

            // ...
            path = false == executableFilePathAllocated                ? reinterpret_cast<char*>(allocator.allocate  (executableFilePathLength * sizeof(char), sizeof(char),                                        false)) : executableFilePath;
            path = NULL != path and PATH_MAX > executableFilePathLength ? reinterpret_cast<char*>(allocator.reallocate(executableFilePathLength * sizeof(char), sizeof(char), PATH_MAX * sizeof(char), sizeof(char), false)) : path;

            if (NULL != path) {
              for (char *destination = path, *source = executableFilePath; executableFilePathLength != static_cast<std::size_t>(source - executableFilePath); ++destination, ++source)
                *destination = *source;

              executableFilePath          = path;
              executableFilePathAllocated = true;
              executableFilePathLength    = PATH_MAX > executableFilePathLength ? PATH_MAX : executableFilePathLength;
            }
          }

          if (executableFilePathAllocated)
          for (char *destination = executableFilePath, *source = executableFileAbsolutePath; ; ++destination, ++source) {
            if (PATH_MAX == static_cast<std::size_t>(source - executableFileAbsolutePath)) {
              *destination = '\0';
              break;
            }

            *destination = *source;
            if ('\0' == *source) break;
          }
        }
      }

      // ... ->> Set `renumerationDirectory` to a user-specified command-line argument
      if (count > 1) {
        renumerationDirectory = arguments[1];

        for (char *directory = renumerationDirectory; ; ++directory)
        if ('\0' == *directory) {
          renumerationDirectoryLength = directory - renumerationDirectory;
          break;
        }
      }

      // ... ->> Set `renumerationDirectory` otherwise to the current working directory
      #if _BSD_SOURCE or _DEFAULT_SOURCE or (_XOPEN_SOURCE >= 500 and _POSIX_C_SOURCE < 200809L)
        if (NULL == renumerationDirectory) {
          renumerationDirectoryLength = PATH_MAX - 1u;
          renumerationDirectory       = reinterpret_cast<char*>(allocator.allocate((renumerationDirectoryLength + 1u) * sizeof(char), sizeof(char), false));

          // ...
          if (NULL != renumerationDirectory)
          while (NULL == ::getcwd(renumerationDirectory, renumerationDirectoryLength + 1u)) {
            if (ERANGE == errno) {
              std::size_t    length       = renumerationDirectoryLength + 1u;
              unsigned char *reallocation = NULL;

              // ...
              for (; renumerationDirectoryLength < SIZE_MAX - length and 0u != length; length /= 2u) {
                reallocation = allocator.reallocate((renumerationDirectoryLength + 1u) * sizeof(char), sizeof(char), (length + renumerationDirectoryLength + 1u) * sizeof(char), sizeof(char), false);
                if (NULL != reallocation) break;
              }

              if (NULL != reallocation) {
                renumerationDirectory          = reinterpret_cast<char*>(reallocation);
                renumerationDirectoryAllocated = true;
                renumerationDirectoryLength   += length;

                continue;
              }
            }

            (void) allocator.release((renumerationDirectoryLength + 1u) * sizeof(char), sizeof(char)); // --> renumerationDirectory
            renumerationDirectory          = NULL;
            renumerationDirectoryAllocated = false;
            renumerationDirectoryLength    = 0u;

            break;
          }
        }
      #endif

      // ... ->> Set `renumerationDirectory` otherwise to `defaultDirectory`
      if (NULL == renumerationDirectory) {
        renumerationDirectory       = const_cast<char*>(defaultDirectory);
        renumerationDirectoryLength = (sizeof(defaultDirectory) / sizeof(char)) - 1u;
      }

      // ... ->> Canonize `renumerationDirectory` to its absolute file path
      if (*renumerationDirectory != '/')
      if (renumerationAbsolutePath == ::realpath(renumerationDirectory, renumerationAbsolutePath)) {
        std::size_t length = 0u;
        char       *path   = NULL;

        if (false == renumerationDirectoryAllocated or PATH_MAX + 1u > renumerationDirectoryLength) {
          path = false == renumerationDirectoryAllocated                     ? reinterpret_cast<char*>(allocator.allocate  (renumerationDirectoryLength * sizeof(char), sizeof(char),                                               false)) : renumerationDirectory;
          path = NULL != path and PATH_MAX + 1u > renumerationDirectoryLength ? reinterpret_cast<char*>(allocator.reallocate(renumerationDirectoryLength * sizeof(char), sizeof(char), (PATH_MAX + 1u) * sizeof(char), sizeof(char), false)) : path;

          if (NULL != path) {
            for (char *destination = path, *source = renumerationDirectory; renumerationDirectoryLength != static_cast<std::size_t>(source - renumerationDirectory); ++destination, ++source)
              *destination = *source;

            renumerationDirectory          = path;
            renumerationDirectoryAllocated = true;
            renumerationDirectoryLength    = PATH_MAX + 1u > renumerationDirectoryLength ? PATH_MAX + 1u : renumerationDirectoryLength;
          }
        }

        if (renumerationDirectoryAllocated) {
          for (char *destination = renumerationDirectory, *source = renumerationAbsolutePath; ; ++destination, ++source) {
            if (PATH_MAX == static_cast<std::size_t>(source - renumerationAbsolutePath) or '\0' == *source) {
              *destination = '\0';
              length       = destination - renumerationDirectory;

              break;
            }

            *destination = *source;
          }

          path = reinterpret_cast<char*>(allocator.reallocate(renumerationDirectoryLength * sizeof(char), sizeof(char), length * sizeof(char), sizeof(char), false));
          if (NULL != path) {
            renumerationDirectory       = path;
            renumerationDirectoryLength = length;
          }
        }
      }

      // ... ->> Enumerate files in `renumerationDirectory`
      std::time_t const opendirRetryTimestamp = static_cast<std::time_t>(3); // ->> Possibly 3 calendar seconds
      std::time_t const opendirTimestamp      = std::time(static_cast<std::time_t*>(NULL));

      while (true) {
        DIR        *const renumerationDirectoryAddress = ::opendir(renumerationDirectory);
        std::time_t const timestamp                    = std::time(static_cast<std::time_t*>(NULL));

        // ...
        if (NULL != renumerationDirectoryAddress) {
          std::size_t filePathsBufferLength = 0u;
          struct stat fileStatus;

          // ...
          while (true) {
            std::size_t   fileNameLength;                                                                                          // ->> With NUL terminator
            char          filePath[NAME_MAX + PATH_MAX];                                                                           //
            wchar_t      *filePathBuffer             = NULL != filePathsBuffer ? filePathsBuffer + filePathsBufferLength : NULL;   //
            std::size_t   filePathBufferLength       = renumerationDirectoryLength + 1u;                                           // ->> With NUL terminator
            dirent *const renumerationDirectoryEntry = (static_cast<void>(errno = 0x00), ::readdir(renumerationDirectoryAddress)); //

            // ... ->> No more entries to read
            if (NULL == renumerationDirectoryEntry) {
              if (0x00 == errno) {
                filePaths = reinterpret_cast<wchar_t**>(allocator.allocate(filePathsLength * sizeof(wchar_t*), sizeof(wchar_t*)));

                // ...
                if (NULL == filePaths) allocatorExhausted = true;
                else { filePaths = ::new (filePaths) wchar_t*[filePathsLength]; break; }
              }

              goto filePathsNonEnumerable;
            }

            // ...
            ++filePathsLength;

            // ... --> fileNameLength = ...; filePathsBufferLength = ...;
            fileNameLength         = ::strlen(renumerationDirectoryEntry -> d_name) + 1u;
            filePathBufferLength  += fileNameLength                                 - 1u;
            filePathsBufferLength += filePathBufferLength                           + 1u; // ->> With NUL delimiter

            // ... --> filePathsBuffer = ...; filePathsBufferSize = ...;
            if (NULL == filePathsBuffer) {
              filePathsBufferSize = filePathsBufferLength;
              filePathsBuffer     = reinterpret_cast<wchar_t*>(allocator.allocate(filePathsBufferSize * sizeof(wchar_t), sizeof(wchar_t)));

              if (NULL == filePathsBuffer) {
                allocatorExhausted = true;
                goto filePathsNonEnumerable;
              }

              filePathsBuffer = ::new (filePathsBuffer) wchar_t[filePathsBufferSize];
              filePathBuffer  = filePathsBuffer;
            }

            else if (filePathsBufferLength > filePathsBufferSize) {
              unsigned char *reallocation = NULL;
              std::size_t    size         = 1u;

              // ...
              for (; size < filePathsBufferLength; size *= 2u)
              if (size >= SIZE_MAX / 2u) {
                allocatorExhausted = true;
                goto filePathsNonEnumerable;
              }

              while (true) {
                reallocation = allocator.reallocate(filePathsBufferSize * sizeof(wchar_t), sizeof(wchar_t), size * sizeof(wchar_t), sizeof(wchar_t));
                if (NULL != reallocation) break;

                // ...
                std::size_t const delta = (size - filePathsBufferLength) / 2u;

                // ...
                if (allocator.invalidated or 0u == delta) {
                  allocatorExhausted = true;
                  goto filePathsNonEnumerable;
                }

                size -= delta;
              }

              filePathsBuffer = reinterpret_cast<wchar_t*>(reallocation); // --> std::launder(reinterpret_cast<wchar_t*>(reallocation) + ...);

              for (wchar_t *buffer = filePathsBuffer + filePathsBufferSize; filePathsBufferSize != size; ++buffer, ++filePathsBufferSize)
              (void) ::new (buffer) wchar_t;
            }

            // ... --> filePathBuffer = ...;
            for (std::size_t index = 0u; index != renumerationDirectoryLength; ++index)
              filePathBuffer[index] = renumerationDirectory[index];

            filePathBuffer[renumerationDirectoryLength + 0u] = L'/';
            filePathBuffer[renumerationDirectoryLength + 1u] = L'\0';

            for (std::size_t index = 0u; index != fileNameLength; ++index)
              filePathBuffer[index + renumerationDirectoryLength + 1u] = renumerationDirectoryEntry -> d_name[index];

            filePathBuffer[(renumerationDirectoryLength + fileNameLength) + 0u] = L'\0'; // ->> Terminate `filePathBuffer`  with NUL
            filePathBuffer[(renumerationDirectoryLength + fileNameLength) + 1u] = L'\0'; // ->> Delimit   `filePathsBuffer` with NUL

            // ... --> filePath = std::wcsrtombs(…);
            for (std::size_t index = 0u; index != filePathBufferLength + 1u; ++index)
              filePath[index] = filePathBuffer[index];

            // ... ->> Enumerate acceptable file
            if (0 == ::lstat(filePath, &fileStatus)) {
              if (0 != ((S_ISLNK(fileStatus.st_mode)) | (S_ISREG(fileStatus.st_mode))))
              continue;
            }

            filePathsBufferLength -= filePathBufferLength + 1u;
            --filePathsLength;
          }

          if (false) filePathsNonEnumerable: {
            executableExitCode = EXIT_FAILURE;

            if (false == quietRequested) {
              (void) (renumerationDirectoryAllocated
                ? std::fprintf(stderr, "%1.51s%s%c", "renum: Unable to enumerate through (all) files in \"", renumerationDirectory, '"')
                : std::fprintf(stderr, "%1.79s",     "renum: Unable to enumerate through (all) files in the current working directory")
              );

              if (allocatorExhausted)
                (void) std::fprintf(stderr, "%1.17s%s%1.6s", " (out of memory: ", allocator.size(), " used)");

              (void) std::fflush(stderr);
            }
          }

          (void) ::closedir(renumerationDirectoryAddress);
        }

        else switch (errno) {
          case EACCES: case EMFILE: case ENFILE: case ENOMEM: {
            if (
              opendirTimestamp != static_cast<std::time_t>(-1) &&
              timestamp        != static_cast<std::time_t>(-1) &&
              opendirRetryTimestamp >= timestamp - opendirTimestamp
            ) continue;

            executableExitCode = EXIT_FAILURE;
            (void) (renumerationDirectoryAllocated
              ? std::fprintf(stderr, "%1.51s%1.*s%c", "renum: Unable to enumerate through (all) files in \"", static_cast<int>(renumerationDirectoryLength), renumerationDirectory, '"')
              : std::fprintf(stderr, "%1.79s",        "renum: Unable to enumerate through (all) files in the current working directory")
            );
          } break;

          case ENOENT: {
            executableExitCode = EXIT_FAILURE;

            if (false == quietRequested)
            (void) std::fprintf(stderr, "%1.43s%s%c", "renum: Could not find specified directory \"", renumerationDirectory, '"');
          } break;

          case ENOTDIR: {
            executableExitCode = EXIT_FAILURE;

            if (false == quietRequested)
            (void) std::fprintf(stderr, "%1.17s%s%1.36s", "renum: Expected \"", renumerationDirectory, "\" to be a valid (absolute) directory");
          } break;
        }

        break;
      }

      // ... ->> Alphabetically sort the directory entries (using `::malloc(…)`)
      // --> for (filePathsLength = ::scandir(renumerationDirectory, &dirent{}, reinterpret_cast<int (*)(dirent const*)>(NULL), &::alphasort); static_cast<int>(--filePathsLength) != -1; )
    #else
      struct renum /* final */ {
        inline static int sort(void const* const, void const* const) /* noexcept = delete */;
      };

      /* ... */
      wchar_t const *const executableFilePath             = NULL; // ->> With NUL terminator(s)
      std::size_t    const executableFilePathLength       = 0u;   //
      wchar_t const *const renumerationDirectory          = NULL; //
      std::size_t    const renumerationDirectoryLength    = 0u;   //
      wchar_t const *const renumerationAbsolutePath       = NULL; //
      std::size_t          renumerationAbsolutePathLength = 0u;   //

      // ...
      if (false == quietRequested)
      (void) std::fputs("renum: Unable to enumerate files", stderr);

      // ...
      return EXIT_FAILURE;
    #endif

    // ... ->> Ensure `renameFormat` uses valid character sequences
    if (NULL == renameFormat) {
      executableExitCode = EXIT_FAILURE;
      (void) (renameFormatIndex != static_cast<std::size_t>(-1)
        ? std::fprintf(stderr, "%1.31s%s%1.11s", "renum: Unusable rename format \"", arguments[renameFormatIndex - 2u], "\" specified")
        : std::fputs("renum: Unusable rename format specified", stderr)
      );
    }

    else for (wchar_t const *format = renameFormat, *renumerationSequence = NULL; ; ++format) {
      if (L'\0' == *format) {
        if (NULL == renumerationSequence) {
          executableExitCode = EXIT_FAILURE;

          if (false == quietRequested)
          (void) std::fprintf(stderr, "%1.22s%1.*ls%1.55s", "renum: Rename format \"", static_cast<int>(renameFormatLength), renameFormat, "\" must include either `?` or `??` character sequences" "\r\n");
        }

        break;
      }

      if (*(format + 0) != L'?') continue;
      if (*(format + 1) != L'?') { renumerationSequence = format;   continue; }
      if (*(format + 2) != L'?') { renumerationSequence = format++; continue; }

      format += 2;
    }

    // ... ->> Ensure `renameIndex` does not overflow past its maximum
    if (renameIndex > SIZE_MAX - filePathsLength) {
      executableExitCode = EXIT_FAILURE;

      if (false == quietRequested)
      (void) std::fprintf(stderr, "%1.19s%lu%1.68s%lu%1.34s%lu", "renum: File index (", static_cast<unsigned long>(renameIndex), ") would erroneously overflow given the number of encountered files (", static_cast<unsigned long>(filePathsLength), "); exceeding the maximum index of ", static_cast<unsigned long>(SIZE_MAX));
    }

    // ...
    if (EXIT_FAILURE != executableExitCode) {
      // ... ->> Ensure there are files to enumerate or rename
      if (0u == filePathsLength) {
        if (false == quietRequested)
        (void) std::fputs("\r\n" "renum: No files encountered.", stdout);
      }

      else {
        // ... ->> Conditionally ascertain if the files enumerated from `renumerationDirectory` are intended to be renamed
        if (false == renumerationDirectoryRecognized) {
          (void) (typeid(*renumerationDirectory) == typeid(wchar_t)
            ? std::fprintf(stdout, "%1.28s%ls%1.17s", "       " "Rename the files in \"", reinterpret_cast<wchar_t*>(renumerationDirectory), "\"? [Y]es / [N]o:" " ")
            : std::fprintf(stdout, "%1.28s%s%1.17s",  "       " "Rename the files in \"", reinterpret_cast<char*>   (renumerationDirectory), "\"? [Y]es / [N]o:" " ")
          ), std::fflush(stdout);
        }

        for (unsigned char reprompted = 0u; ; ++reprompted) {
          if (false == renumerationDirectoryRecognized) {
            // ... ->> Re-ascertain ...
            if (0u != reprompted) {
              // ... ->> Stop trying to ascertain ...
              if (reprompted > 10u) {
                (void) std::fputs("renum: Prompt received unrecognized replies. Terminating...", stdout);
                (void) std::fflush(stdout);

                break;
              }

              (void) std::fputs("       " "  please reply 'Y' (for \"Yes\") or 'N' (for \"No\") to rename files or not:" " ", stdout);
              (void) std::fflush(stdout);
            }

            // ... ->> Request prompt
            if (false == promptBuffersNewline)
              promptToken = std::fgetc(stdin);

            else for (bool promptReplied = false; ; promptReplied = true) {
              promptToken = std::fgetc(stdin);

              if (0u == reprompted or promptReplied) break;
              if ('\n' == static_cast<char>(promptToken)) continue;
            }
          }

          // ...
          if ((false == renumerationDirectoryRecognized and EOF == promptToken) or static_cast<char>(promptToken) == 'N' or static_cast<char>(promptToken) == 'n') {
            executableExitCode = EXIT_FAILURE;
            break;
          }

          // ... ->> Prepare to rename all files
          if (renumerationDirectoryRecognized or static_cast<char>(promptToken) == 'Y' or static_cast<char>(promptToken) == 'y' or static_cast<char>(promptToken) == '\n') {
            std::size_t fileExtensionMaximumLength = 0u;
            std::size_t fileNameMaximumLength      = 0u;
            bool        renamable                  = true;
            std::size_t renameIndexLength          = 0u;
            long double renameIndexThreshold       = static_cast<long double>(filePathsLength) / 10.0L;
            bool        renameLogged               = false;
            wchar_t    *renamePath                 = NULL;
            std::size_t renamePathLength           = 1u;
            std::time_t renameTimestamp            = std::time(static_cast<std::time_t*>(NULL));

            // ... --> fileNameMaximumLength = ...; filePaths[] = ...;
            for (wchar_t *buffer = filePathsBuffer, **paths = filePaths; L'\0' != *buffer; ++buffer, ++paths) {
              std::size_t    fileExtensionLength = 0u;
              std::size_t    fileNameLength      = 0u;
              wchar_t *const filePath            = buffer;

              // ... ->> Assume `filePath` is formatted as `renumerationDirectory\fileName.[fileExtension]`
              buffer += std::wcslen(buffer);
              *paths  = filePath;

              // ... --> fileExtensionLength = ...; fileNameLength = ...;
              for (wchar_t *subbuffer = buffer - 1; ; --subbuffer)
              if (filePath == subbuffer or *subbuffer == L'\\') {
                for (subbuffer += filePath != subbuffer; buffer != subbuffer; ++subbuffer) {
                  if (*subbuffer == L'.') {
                    while (buffer != ++subbuffer)
                    ++fileExtensionLength;

                    break;
                  }

                  ++fileNameLength;
                }

                break;
              }

              // ... --> fileExtensionMaximumLength = ...; fileNameMaximumLength = ...;
              if (fileExtensionMaximumLength < fileExtensionLength) fileExtensionMaximumLength = fileExtensionLength;
              if (fileNameMaximumLength      < fileNameLength)      fileNameMaximumLength      = fileNameLength;
            }

            // ... --> renameIndexLength = ...; renamePathLength = ...;
            for (std::size_t length = filePathsLength + renameIndex; 0u != length; length /= 10u)
              ++renameIndexLength;

            for (wchar_t const *format = renameFormat; L'\0' != *format; ++format) {
              if      (*(format + 0) != L'?') { renamePathLength += 1u;                                 }
              else if (*(format + 1) != L'?') { renamePathLength += renameIndexLength;                  }
              else if (*(format + 2) != L'?') { renamePathLength += renameIndexLength;     format += 1; }
              else                            { renamePathLength += fileNameMaximumLength; format += 2; }
            }

            renamePathLength += fileExtensionMaximumLength + renumerationDirectoryLength + 1u;
            renamePath        = reinterpret_cast<wchar_t*>(allocator.allocate((renamePathLength + 1u) * sizeof(wchar_t), sizeof(wchar_t)));

            if (NULL == renamePath) {
              allocatorExhausted = true;
              executableExitCode = EXIT_FAILURE;

              if (false == quietRequested)
              (void) std::fprintf(stderr, "%1.46s%s%1.6s", "renum: Unable to rename files (out of memory: ", allocator.size(), " used)");

              break;
            }

            renamePath = ::new (renamePath) wchar_t[renamePathLength + 1u];

            // ... ->> Lexicographically sort which enumerated files get renamed in order
            if (false == quietRequested) {
              (void) std::fputs("renum: Indexing files..." "\r\n", stdout);
              (void) std::fflush(stdout);
            }

            std::qsort(filePaths, filePathsLength, sizeof(wchar_t*), &renum::sort);

            // ... ->> Ensure that all enumerated files are renamable
            for (wchar_t **paths = filePaths; filePathsLength != static_cast<std::size_t>(paths - filePaths); ++paths) {
              #if defined _WIN32
                // --> break
              #else
                std::size_t renamableFilePathLength = 0u;
                char const *renamableFilePath       = renumerator_convert::renamableof(*paths, &renamableFilePathLength);

                // ...
                if (NULL == renamableFilePath) {
                  if (false == quietRequested) {
                    (void) std::fprintf(stderr, "%1.30s%ls%1.3s", "renum: Unable to rename file \"", *paths, "\"" "\r\n");
                    (void) std::fflush(stderr);
                  }

                  renamable = false;
                }

                else if (0u != renamableFilePathLength)
                  (void) allocator.release(renamableFilePathLength, sizeof(char)); // --> renamableFilePath
              #endif
            }

            if (false == renamable) {
              executableExitCode = EXIT_FAILURE;
              (void) std::fputs("\r\n" "renum: Unable to rename all files.", stderr);

              break;
            }

            // ... ->> Produce faster error diagnostics ideally
            if (false == quietRequested) {
              std::size_t const stderrBufferSize = filePathsLength * (94u + fileExtensionMaximumLength + fileNameMaximumLength + renamePathLength + 1u);
              char       *const stderrBuffer     = reinterpret_cast<char*>(allocator.allocate(stderrBufferSize * sizeof(char), sizeof(char), false));

              // ...
              if (NULL != stderrBuffer) {
                if (0 != std::setvbuf(stderr, stderrBuffer, _IOFBF, BUFSIZ))
                (void) allocator.release(stderrBufferSize * sizeof(char), sizeof(char)); // --> stderrBuffer
              }
            }

            // ... ->> Rename all enumerated files; Errors can not be undone until the loop is completed
            if (false == quietRequested) {
              (void) std::fputs("renum: Renaming files..." "\r\n\n", stdout);
              (void) std::fflush(stdout);
            }

            for (wchar_t **paths = filePaths; filePathsLength != static_cast<std::size_t>(paths - filePaths); ++paths, ++renameIndex) {
              wchar_t const filePathDelimiter =
                #if defined _WIN32
                  L'\\'
                #else
                  L'/'
                #endif
              ;
              wchar_t    *const filePath      = *paths;
              std::size_t const filePathIndex = static_cast<std::size_t>(paths - filePaths) + 1u;
              std::time_t const logTimestamp  = static_cast<std::time_t>(3); // ->> Possibly 3 calendar seconds
              std::time_t const timestamp     = std::time(static_cast<std::time_t*>(NULL));

              // ... ->> Non-IO attempt to not rename executable
              if (NULL != executableFilePath) {
                bool match = false;

                // ...
                for (std::size_t index = 0u; index != executableFilePathLength; ++index) {
                  if (static_cast<std::wint_t>(executableFilePath[index]) != static_cast<std::wint_t>(filePath[index])) break;
                  if (L'\0' == filePath[index] and (index == executableFilePathLength or '\0' == executableFilePath[index])) { match = true; break; }
                }

                if (match) {
                  --renameIndex;
                  continue;
                }
              }

              // ... ->> Format `renamePath`
              for (std::size_t index = 0u; index != renumerationDirectoryLength; ++index)
                renamePath[index] = renumerationDirectory[index]; // --> std::wcsncpy(renamePath, renumerationDirectory, renumerationDirectoryLength);

              renamePath[renumerationDirectoryLength] = filePathDelimiter;
              renamable                               = true;

              for (wchar_t *format = const_cast<wchar_t*>(renameFormat), *path = renamePath + renumerationDirectoryLength + 1; ; ++format) {
                // ... ->> File extension
                if (L'\0' == *format) {
                  wchar_t *subpath = filePath;

                  // ...
                  while (L'\0' != *subpath)
                    ++subpath;

                  while (filePath != --subpath)
                  if (*subpath == L'.') {
                    while (L'\0' != *subpath)
                    *(path++) = *(subpath++);

                    break;
                  }

                  *path = L'\0';
                  break;
                }

                // ... ->> File path
                if (*format != L'?')
                  *(path++) = *format;

                else if (*(format + 1) != L'?') {
                  std::size_t indexLength = 0u;

                  // ...
                  if (0u == renameIndex) indexLength = 1u;
                  else for (std::size_t index = renameIndex; 0u != index; index /= 10u) ++indexLength;

                  for (std::size_t index = renameIndex, length = indexLength; 0u != length; index /= 10u)
                    path[--length] = L"0123456789"[index % 10u];

                  path += indexLength;
                }

                else if (*(format + 2) != L'?') {
                  for (std::size_t index = renameIndex, length = renameIndexLength; 0u != length; index /= 10u)
                    path[--length] = L"0123456789"[index % 10u];

                  ++format;
                  path += renameIndexLength;
                }

                else {
                  wchar_t *subpath = filePath;

                  // ...
                  while (L'\0' != *subpath)
                    ++subpath;

                  while (filePath != --subpath)
                  if (*subpath == filePathDelimiter) break;

                  for (subpath += filePath != subpath; ; ++subpath) {
                    if (L'\0' == *subpath or *subpath == L'.') break;
                    *(path++) = *subpath;
                  }

                  format += 2;
                }
              }

              // ... ->> Rename file
              #if defined _WIN32
                struct renumerator_rename /* final */ {
                  wchar_t const *filePath;
                  wchar_t const *renamePath;
                  std::size_t    filePathIndex;
                  std::size_t    filePathsLength;
                  std::time_t    logTimestamp;
                  std::time_t    renameTimestamp;

                  /* ... */
                  inline static DWORD CALLBACK onprogress(LARGE_INTEGER const fileSize, LARGE_INTEGER const transferSize, LARGE_INTEGER const, LARGE_INTEGER const, DWORD const, DWORD const, HANDLE const, HANDLE const, LPVOID const data) /* noexcept */ {
                    if (false == quietRequested) {
                      renumerator_rename &renameData = *static_cast<renumerator_rename*>(data);
                      std::time_t  const  timestamp  = std::time(static_cast<std::time_t*>(NULL));

                      // ...
                      if (timestamp != static_cast<std::time_t>(-1)) {
                        if (renameData.renameTimestamp == static_cast<std::time_t>(-1))
                          renameData.renameTimestamp = timestamp;

                        else if (renameData.logTimestamp < timestamp - renameData.renameTimestamp) {
                          std::size_t    ratio = 0u;
                          ULARGE_INTEGER size  = {0u, 0u};

                          // ...
                          if (fileSize.HighPart >= 0L and transferSize.HighPart >= 0L)
                          while (SIZE_MAX != ratio) {
                            unsigned char carry                  = 0u;
                            DWORD         sizeSegments        [] = {size.HighPart, size.LowPart};
                            DWORD const   transferSizeSegments[] = {static_cast<DWORD>(transferSize.HighPart), transferSize.LowPart};

                            // ... --> size += transferSize
                            for (unsigned char index = 2u; index--; )
                            for (unsigned char rank = 0u; rank != CHAR_BIT * sizeof(DWORD); ++rank) {
                              unsigned char const sizeDigit         = (sizeSegments        [index] >> rank) & 1u;
                              unsigned char const transferSizeDigit = (transferSizeSegments[index] >> rank) & 1u;

                              // ...
                              if (0u != carry or 0u != sizeDigit or 0u != transferSizeDigit) {
                                carry                = 0u != sizeDigit and 0u != transferSizeDigit;
                                sizeSegments[index] |= (0u == carry) << rank;
                              }
                            }

                            ++ratio;
                            size.HighPart = sizeSegments[0];
                            size.LowPart  = sizeSegments[1];

                            // ...
                            if (0u == size.HighPart and 0u == size.LowPart) {
                              ratio = 0u != transferSize.HighPart or 0u != transferSize.LowPart;
                              break;
                            }

                            if (static_cast<DWORD>(fileSize.HighPart) <= size.HighPart or fileSize.LowPart <= size.LowPart)
                            break;
                          }

                          renameData.renameTimestamp = timestamp;

                          // ...
                          (void) (fileSize.HighPart < 0L or transferSize.HighPart < 0L
                            ? std::fprintf(stdout, "%1.7s%s%1.9s" "%0.2Lf" "%1.3s%lu%1.3s%lu%1.8s%1.*ls%1.6s%1.*ls%c", "renum: ", renameData.filePathIndex == 1u ? "" : "  ", "Renaming ", (0u != ratio ? 1.00L / static_cast<long double>(ratio) : 0.00L) * 100.0L, "% (", static_cast<unsigned long>(renameData.filePathIndex), " / ", static_cast<unsigned long>(renameData.filePathsLength), ") done \"", static_cast<int>(std::wcslen(renameData.filePath) - 2u), renameData.filePath, "\" to \"", static_cast<int>(std::wcslen(renameData.renamePath) - 2u), renameData.renamePath, '"')
                            : std::fprintf(stdout, "%1.7s%s%1.9s" "%1.3s"  "%1.3s%lu%1.3s%lu%1.8s%1.*ls%1.6s%1.*ls%c", "renum: ", renameData.filePathIndex == 1u ? "" : "  ", "Renaming ", "???",                                                                    "% (", static_cast<unsigned long>(renameData.filePathIndex), " / ", static_cast<unsigned long>(renameData.filePathsLength), ") done \"", static_cast<int>(std::wcslen(renameData.filePath) - 2u), renameData.filePath, "\" to \"", static_cast<int>(std::wcslen(renameData.renamePath) - 2u), renameData.renamePath, '"')
                          ), std::fflush(stdout);
                        }
                      }
                    }

                    return PROGRESS_CONTINUE;
                  }
                };

                /* ... */
                std::size_t        filePathLength = 0u;
                renumerator_rename renameData     = {filePath, renamePath, filePathIndex, filePathsLength, renameTimestamp, logTimestamp};

                // .. ->> Does not rename files of equal path
                renamable = FALSE != ::MoveFileWithProgressW(renumerator_convert::renamableof(filePath, &filePathLength), renumerator_convert::renamableof(renamePath, &renamePathLength), static_cast<LPPROGRESS_ROUTINE>(&renumerator_rename::onprogress), static_cast<LPVOID>(&renameData), MOVEFILE_WRITE_THROUGH);
              #else
                std::size_t       renamableFilePathLength   = 0u;
                char const *const renamableFilePath         = renumerator_convert::renamableof(filePath, &renamableFilePathLength);
                std::size_t       renamableRenamePathLength = 0u;
                char const *const renamableRenamePath       = renumerator_convert::renamableof(renamePath, &renamableRenamePathLength);

                // ...
                renamable = NULL != renamableFilePath and NULL != renamableRenamePath;
                renamable = renamable and 0 == std::rename(renamableFilePath, renamableRenamePath);

                if (0u != renamableFilePathLength)   (void) allocator.release((renamableFilePathLength   + 1u) * sizeof(char), sizeof(char)); // --> renamableFilePath
                if (0u != renamableRenamePathLength) (void) allocator.release((renamableRenamePathLength + 1u) * sizeof(char), sizeof(char)); // --> renamableRenamePath
              #endif

              // ... ->> Log progress
              if (
                // ->> Error
                false == renamable ||

                // ->> Progress
                filePathIndex > renameIndexThreshold                    or // ->> Enough files renamed to be logged
                (renameLogged and filePathIndex == filePathsLength - 1u) or // ->> Last file renamed to be logged
                static_cast<std::size_t>(renameIndexThreshold) == 1u    or // ->> Likely to log first file, anyway
                (                                                          // ->> Enough time elapsed to log
                  renameTimestamp != static_cast<std::time_t>(-1) &&
                  timestamp       != static_cast<std::time_t>(-1) &&
                  logTimestamp < timestamp - renameTimestamp
                )
              ) {
                long double const renameCompletionRate = (static_cast<long double>(filePathIndex) / static_cast<long double>(filePathsLength)) * 100.0L;

                // ...
                if (false == quietRequested) (void) (renamable
                  ? std::fflush(stderr), std::fprintf(stdout, "%1.7s%0.2Lf%1.3s%lu%1.3s%lu%1.17s%ls%1.6s%ls%1.3s", "renum: ", renameCompletionRate, "% (", static_cast<unsigned long>(filePathIndex), " / ", static_cast<unsigned long>(filePathsLength), ") done. Renamed \"", filePath, "\" to \"", renamePath, "\"" "\r\n"), std::fflush(stdout)
                  : std::fprintf(stderr, "%1.7s%0.2Lf%1.3s%lu%1.3s%lu%1.26s%ls%1.6s%ls%1.3s", "renum: ", renameCompletionRate, "% (", static_cast<unsigned long>(filePathIndex), " / ", static_cast<unsigned long>(filePathsLength), ") done. Unable to rename \"", filePath, "\" to \"", renamePath, "\"" "\r\n")
                );

                renameIndexThreshold += static_cast<long double>(filePathsLength) / 10.0L;
                renameLogged          = true;
                renameTimestamp       = timestamp;
              }

              // ... ->> Update log timer
              if (renameTimestamp == static_cast<std::time_t>(-1) and timestamp != static_cast<std::time_t>(-1))
              renameTimestamp = timestamp;
            }

            // ...
            if (false == quietRequested) (void) std::fflush(stderr), std::fputs("\r\n" "renum: Files renamed.", stdout);
            if (NULL  != renamePath)     (void) allocator.release((renamePathLength + 1u) * sizeof(char), sizeof(char)); // --> renamePath

            break;
          }
        }
      }
    }

    // ... ->> Release allocated memory
    if (NULL != filePaths)                 (void) allocator.release(filePathsLength                       * sizeof(wchar_t*),                  sizeof(wchar_t*));                  // --> filePaths
    if (NULL != filePathsBuffer)           (void) allocator.release(filePathsBufferSize                   * sizeof(wchar_t),                   sizeof(wchar_t));                   // --> filePathsBuffer
    if (renumerationAbsolutePathAllocated) (void) allocator.release((renumerationAbsolutePathLength + 1u) * sizeof(*renumerationAbsolutePath), sizeof(*renumerationAbsolutePath)); // --> renumerationAbsolutePath
    if (renumerationDirectoryAllocated)    (void) allocator.release((renumerationDirectoryLength + 1u)    * sizeof(*renumerationDirectory),    sizeof(*renumerationDirectory));    // --> renumerationDirectory
    if (executableFilePathAllocated)       (void) allocator.release((executableFilePathLength + 0u)       * sizeof(*executableFilePath),       sizeof(*executableFilePath));       // --> executableFilePath
    if (renameFormatAllocated)             (void) allocator.release((renameFormatLength + 1u)             * sizeof(wchar_t),                   sizeof(wchar_t));                   // --> renameFormat

    // ...
    return executableExitCode;
  }
#endif
