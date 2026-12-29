#include <cassert>  // --> assert(…)
#include <climits>  // --> CHAR_BIT
#include <cstddef>  // --> NULL; ::std::size_t
#include <cstring>  // --> ::std::memcmp(…), ::std::memcpy(…), ::std::memmove(…), ::std::memset(…)
#include <iso646.h> // --> and, not, or
#include <stdint.h> // --> ::uint_least16_t, ::uint_least32_t

/* ... */
enum policy {
  ENCODE_FINISH  = 0x08u, // ->> Finalise a stateful encoding stream without consuming the scalar argument
  ENDIAN_BIG     = 0x01u, ENDIAN_LITTLE     = 0x02u, ENDIAN_MIXED = 0x04u,
  INVALID_IGNORE = 0x20u, INVALID_TERMINATE = 0x40u,

  // ->> Strategies denote character boundaries
  STRATEGY_ACCENT_PREFIX = 0x80u,  // ->> Byte code unit plus accent sequence
  STRATEGY_BYTE,                   // ->> Native byte (typically an octet)
  STRATEGY_BYTE_SEPTET,            // ->> 7-bit byte
  STRATEGY_DOUBLE_94,              // ->> Two bytes between 0x21–0x7E for 94×94 graphics
  STRATEGY_FORMAT_BIG5,            // ->> Lead/ trail rules
  STRATEGY_FORMAT_BOCU_1,          // ->> Delta prefix length without code-point mapping
  STRATEGY_FORMAT_CESU_8,          // ->> Code units represented by UTF-8 triplets
  STRATEGY_FORMAT_EUC_JP,          // ->> EUC-JP including SS2 and SS3 prefixes
  STRATEGY_FORMAT_EUC_KR,          // ->> EUC-KR ASCII or double-byte column/ row
  STRATEGY_FORMAT_EUC_TW,          // ->> EUC-TW ASCII, CNS plane 1, and SS2 plane selectors
  STRATEGY_FORMAT_GB2312,          // ->> GB2312 EUC’s byte pair
  STRATEGY_FORMAT_GB18030_2005,    // ->> GB18030:2005 one-/ two-/ four-byte syntax and mapping
  STRATEGY_FORMAT_GB18030_2022,    // ->> GB18030:2022 one-/ two-/ four-byte syntax and mapping
  STRATEGY_FORMAT_GBK,             // ->> One-/ two-byte syntax
  STRATEGY_FORMAT_HZ_GB_2312,      // ->> Tilde-switch escape grammar
  STRATEGY_FORMAT_ISO_2022_CN,     // ->> G1/ G2 designations and shift controls
  STRATEGY_FORMAT_ISO_2022_CN_EXT, // ->> ISO-2022-CN-EXT including G3
  STRATEGY_FORMAT_ISO_2022_JP,     // ->> G0 escape-designated sets
  STRATEGY_FORMAT_ISO_2022_JP_2,   // ->> ISO-2022-JP-2 with extended G0/ SS2
  STRATEGY_FORMAT_ISO_2022_KR,     // ->> ISO-2022-KR designation and SI/ SO
  STRATEGY_FORMAT_JOHAB,           // ->> Two-byte Hangul and Hanja/ symbol sequences
  STRATEGY_FORMAT_KOI7_SWITCHED,   // ->> 7-bit code unit SI/ SO switching
  STRATEGY_FORMAT_SCSU,            // ->> Single-byte and Unicode modes
  STRATEGY_FORMAT_SJIS,            // ->> Single-/ double-byte syntax
  STRATEGY_FORMAT_UCS_2,           // ->> Fixed two-octet scalar without surrogates
  STRATEGY_FORMAT_UCS_4,           // ->> Fixed four-octet scalar
  STRATEGY_FORMAT_UTF_7,           // ->> Modified Base64 shifted runs
  STRATEGY_FORMAT_UTF_7_IMAP,      // ->> IMAP-modified UTF-7 with `&-` shift, `,` Base64, and explicit `-`
  STRATEGY_FORMAT_UTF_8,           // ->> UTF-8 scalars
  STRATEGY_FORMAT_UTF_16,          // ->> UTF-16 BOM-selectable endian
  STRATEGY_FORMAT_UTF_16BE,        // ->> UTF-16 big            endian
  STRATEGY_FORMAT_UTF_16LE,        // ->> UTF-16 little         endian
  STRATEGY_FORMAT_UTF_32,          // ->> UTF-32 BOM-selectable endian
  STRATEGY_FORMAT_UTF_32BE,        // ->> UTF-32 big            endian
  STRATEGY_FORMAT_UTF_32LE,        // ->> UTF-32 little         endian
  STRATEGY_FORMAT_WINDOWS_949      // ->> Unified Hangul Code (UHC) extended two-byte rows
};

struct format /* final */ {
  enum encoding /* : unsigned char:8 */ {
    ADOBE_STANDARD_ENCODING,        // ->> Adobe-Standard-Encoding;        8 bits             per 1                                                (8-bit or greater) byte(s)
    ADOBE_SYMBOL_ENCODING,          // ->> Adobe-Symbol-Encoding;          8 bits             per 1                                                (8-bit or greater) byte(s)
    AMIGA_1251,                     // ->> Amiga-1251;                     8 bits             per 1                                                (8-bit or greater) byte(s)
    ANSI_X3_110_1983,               // ->> ANSI_X3.110-1983;               8 bits             per 1–2                                              (8-bit or greater) byte(s)
    ASMO_449,                       // ->> ASMO_449;                       7 bits             per 1                                                (8-bit or greater) byte(s)
    BIG5,                           // ->> Big5;                           8 bits             per 1–2                                              (8-bit or greater) byte(s)
    BIG5_HKSCS,                     // ->> Big5-HKSCS;                     8 bits             per 1–2                                              (8-bit or greater) byte(s)
    BOCU_1,                         // ->> BOCU-1;                         8 bits             per 1–4                                              (8-bit exactly)    byte(s)
    BRF,                            // ->> BRF;                            8 bits             per 1                                                (8-bit or greater) byte(s)
    BS_4730,                        // ->> BS_4730;                        7 bits             per 1                                                (8-bit or greater) byte(s)
    BS_VIEWDATA,                    // ->> BS_viewdata;                    7 bits             per 1                                                (8-bit or greater) byte(s)
    CESU_8,                         // ->> CESU-8;                         8 bits             per 1–3 or 6                                         (8-bit or greater) byte(s)
    CP50220,                        // ->> CP50220;                        7 bits (in 8 bits) per variable (1–2 per character + escapes)           (8-bit exactly)    byte(s)
    CP51932,                        // ->> CP51932;                        8 bits             per 1–3                                              (8-bit or greater) byte(s)
    CSA_Z243_4_1985_1,              // ->> CSA_Z243.4-1985-1;              7 bits             per 1                                                (8-bit or greater) byte(s)
    CSA_Z243_4_1985_2,              // ->> CSA_Z243.4-1985-2;              7 bits             per 1                                                (8-bit or greater) byte(s)
    CSA_Z243_4_1985_GR,             // ->> CSA_Z243.4-1985-gr;             8 bits             per 1                                                (8-bit or greater) byte(s)
    CSN_369103,                     // ->> CSN_369103;                     7 bits             per 1                                                (8-bit or greater) byte(s)
    DEC_MCS,                        // ->> DEC-MCS;                        8 bits             per 1                                                (8-bit or greater) byte(s)
    DIN_66003,                      // ->> DIN_66003;                      7 bits             per 1                                                (8-bit or greater) byte(s)
    DK_US,                          // ->> dk-us;                          7 bits             per 1                                                (8-bit or greater) byte(s)
    DS_2089,                        // ->> DS_2089;                        7 bits             per 1                                                (8-bit or greater) byte(s)
    EBCDIC_AT_DE,                   // ->> EBCDIC-AT-DE;                   8 bits             per 1                                                (8-bit or greater) byte(s)
    EBCDIC_AT_DE_A,                 // ->> EBCDIC-AT-DE-A;                 8 bits             per 1                                                (8-bit or greater) byte(s)
    EBCDIC_CA_FR,                   // ->> EBCDIC-CA-FR;                   8 bits             per 1                                                (8-bit or greater) byte(s)
    EBCDIC_DK_NO,                   // ->> EBCDIC-DK-NO;                   8 bits             per 1                                                (8-bit or greater) byte(s)
    EBCDIC_DK_NO_A,                 // ->> EBCDIC-DK-NO-A;                 8 bits             per 1                                                (8-bit or greater) byte(s)
    EBCDIC_ES,                      // ->> EBCDIC-ES;                      8 bits             per 1                                                (8-bit or greater) byte(s)
    EBCDIC_ES_A,                    // ->> EBCDIC-ES-A;                    8 bits             per 1                                                (8-bit or greater) byte(s)
    EBCDIC_ES_S,                    // ->> EBCDIC-ES-S;                    8 bits             per 1                                                (8-bit or greater) byte(s)
    EBCDIC_FI_SE,                   // ->> EBCDIC-FI-SE;                   8 bits             per 1                                                (8-bit or greater) byte(s)
    EBCDIC_FI_SE_A,                 // ->> EBCDIC-FI-SE-A;                 8 bits             per 1                                                (8-bit or greater) byte(s)
    EBCDIC_FR,                      // ->> EBCDIC-FR;                      8 bits             per 1                                                (8-bit or greater) byte(s)
    EBCDIC_IT,                      // ->> EBCDIC-IT;                      8 bits             per 1                                                (8-bit or greater) byte(s)
    EBCDIC_PT,                      // ->> EBCDIC-PT;                      8 bits             per 1                                                (8-bit or greater) byte(s)
    EBCDIC_UK,                      // ->> EBCDIC-UK;                      8 bits             per 1                                                (8-bit or greater) byte(s)
    EBCDIC_US,                      // ->> EBCDIC-US;                      8 bits             per 1                                                (8-bit or greater) byte(s)
    ECMA_CYRILLIC,                  // ->> ECMA-cyrillic;                  8 bits             per 1                                                (8-bit or greater) byte(s)
    ES,                             // ->> ES;                             7 bits             per 1                                                (8-bit or greater) byte(s)
    ES2,                            // ->> ES2;                            7 bits             per 1                                                (8-bit or greater) byte(s)
    EUC_JP,                         // ->> EUC-JP;                         8 bits             per 1–3                                              (8-bit or greater) byte(s)
    EUC_KR,                         // ->> EUC-KR;                         8 bits             per 1–2                                              (8-bit or greater) byte(s)
    EUC_TW,                         // ->> EUC-TW;                         8 bits             per 1, 2 or 4                                        (8-bit or greater) byte(s)
    GB2312,                         // ->> GB2312;                         8 bits             per 1–2                                              (8-bit or greater) byte(s)
    GB18030,                        // ->> GB18030;                        8 bits             per 1–2 or 4                                         (8-bit or greater) byte(s)
    GB_1988_80,                     // ->> GB_1988-80;                     7 bits             per 1                                                (8-bit or greater) byte(s)
    GB_2312_80,                     // ->> GB_2312-80;                     7 bits             per 2                                                (8-bit or greater) byte(s)
    GBK,                            // ->> GBK;                            8 bits             per 1–2                                              (8-bit or greater) byte(s)
    GOST_19768_74,                  // ->> GOST_19768-74;                  8 bits             per 1                                                (8-bit or greater) byte(s)
    GREEK7,                         // ->> greek7;                         7 bits             per 1                                                (8-bit or greater) byte(s)
    GREEK7_OLD,                     // ->> greek7-old;                     7 bits             per 1                                                (8-bit or greater) byte(s)
    GREEK_CCITT,                    // ->> greek-ccitt;                    7 bits             per 1                                                (8-bit or greater) byte(s)
    HP_DESKTOP,                     // ->> HP-DeskTop;                     8 bits             per 1                                                (8-bit or greater) byte(s)
    HP_LEGAL,                       // ->> HP-Legal;                       8 bits             per 1                                                (8-bit or greater) byte(s)
    HP_MATH8,                       // ->> HP-Math8;                       8 bits             per 1                                                (8-bit or greater) byte(s)
    HP_PI_FONT,                     // ->> HP-Pi-font;                     8 bits             per 1                                                (8-bit or greater) byte(s)
    HP_ROMAN8,                      // ->> hp-roman8;                      8 bits             per 1                                                (8-bit or greater) byte(s)
    HZ_GB_2312,                     // ->> HZ-GB-2312;                     7 bits (in 8 bits) per variable (1–2 per graphic + shifts)              (8-bit exactly)    byte(s)
    IBM037,                         // ->> IBM037;                         8 bits             per 1                                                (8-bit or greater) byte(s)
    IBM038,                         // ->> IBM038;                         8 bits             per 1                                                (8-bit or greater) byte(s)
    IBM273,                         // ->> IBM273;                         8 bits             per 1                                                (8-bit or greater) byte(s)
    IBM274,                         // ->> IBM274;                         8 bits             per 1                                                (8-bit or greater) byte(s)
    IBM275,                         // ->> IBM275;                         8 bits             per 1                                                (8-bit or greater) byte(s)
    IBM277,                         // ->> IBM277;                         8 bits             per 1                                                (8-bit or greater) byte(s)
    IBM278,                         // ->> IBM278;                         8 bits             per 1                                                (8-bit or greater) byte(s)
    IBM280,                         // ->> IBM280;                         8 bits             per 1                                                (8-bit or greater) byte(s)
    IBM281,                         // ->> IBM281;                         8 bits             per 1                                                (8-bit or greater) byte(s)
    IBM284,                         // ->> IBM284;                         8 bits             per 1                                                (8-bit or greater) byte(s)
    IBM285,                         // ->> IBM285;                         8 bits             per 1                                                (8-bit or greater) byte(s)
    IBM290,                         // ->> IBM290;                         8 bits             per 1                                                (8-bit or greater) byte(s)
    IBM297,                         // ->> IBM297;                         8 bits             per 1                                                (8-bit or greater) byte(s)
    IBM420,                         // ->> IBM420;                         8 bits             per 1                                                (8-bit or greater) byte(s)
    IBM423,                         // ->> IBM423;                         8 bits             per 1                                                (8-bit or greater) byte(s)
    IBM424,                         // ->> IBM424;                         8 bits             per 1                                                (8-bit or greater) byte(s)
    IBM437,                         // ->> IBM437;                         8 bits             per 1                                                (8-bit or greater) byte(s)
    IBM500,                         // ->> IBM500;                         8 bits             per 1                                                (8-bit or greater) byte(s)
    IBM775,                         // ->> IBM775;                         8 bits             per 1                                                (8-bit or greater) byte(s)
    IBM850,                         // ->> IBM850;                         8 bits             per 1                                                (8-bit or greater) byte(s)
    IBM851,                         // ->> IBM851;                         8 bits             per 1                                                (8-bit or greater) byte(s)
    IBM852,                         // ->> IBM852;                         8 bits             per 1                                                (8-bit or greater) byte(s)
    IBM855,                         // ->> IBM855;                         8 bits             per 1                                                (8-bit or greater) byte(s)
    IBM857,                         // ->> IBM857;                         8 bits             per 1                                                (8-bit or greater) byte(s)
    IBM00858,                       // ->> IBM00858;                       8 bits             per 1                                                (8-bit or greater) byte(s)
    IBM860,                         // ->> IBM860;                         8 bits             per 1                                                (8-bit or greater) byte(s)
    IBM861,                         // ->> IBM861;                         8 bits             per 1                                                (8-bit or greater) byte(s)
    IBM862,                         // ->> IBM862;                         8 bits             per 1                                                (8-bit or greater) byte(s)
    IBM863,                         // ->> IBM863;                         8 bits             per 1                                                (8-bit or greater) byte(s)
    IBM864,                         // ->> IBM864;                         8 bits             per 1                                                (8-bit or greater) byte(s)
    IBM865,                         // ->> IBM865;                         8 bits             per 1                                                (8-bit or greater) byte(s)
    IBM866,                         // ->> IBM866;                         8 bits             per 1                                                (8-bit or greater) byte(s)
    IBM868,                         // ->> IBM868;                         8 bits             per 1                                                (8-bit or greater) byte(s)
    IBM869,                         // ->> IBM869;                         8 bits             per 1                                                (8-bit or greater) byte(s)
    IBM870,                         // ->> IBM870;                         8 bits             per 1                                                (8-bit or greater) byte(s)
    IBM871,                         // ->> IBM871;                         8 bits             per 1                                                (8-bit or greater) byte(s)
    IBM880,                         // ->> IBM880;                         8 bits             per 1                                                (8-bit or greater) byte(s)
    IBM891,                         // ->> IBM891;                         8 bits             per 1                                                (8-bit or greater) byte(s)
    IBM903,                         // ->> IBM903;                         8 bits             per 1                                                (8-bit or greater) byte(s)
    IBM904,                         // ->> IBM904;                         8 bits             per 1                                                (8-bit or greater) byte(s)
    IBM905,                         // ->> IBM905;                         8 bits             per 1                                                (8-bit or greater) byte(s)
    IBM918,                         // ->> IBM918;                         8 bits             per 1                                                (8-bit or greater) byte(s)
    IBM00924,                       // ->> IBM00924;                       8 bits             per 1                                                (8-bit or greater) byte(s)
    IBM1026,                        // ->> IBM1026;                        8 bits             per 1                                                (8-bit or greater) byte(s)
    IBM1047,                        // ->> IBM1047;                        8 bits             per 1                                                (8-bit or greater) byte(s)
    IBM01140,                       // ->> IBM01140;                       8 bits             per 1                                                (8-bit or greater) byte(s)
    IBM01141,                       // ->> IBM01141;                       8 bits             per 1                                                (8-bit or greater) byte(s)
    IBM01142,                       // ->> IBM01142;                       8 bits             per 1                                                (8-bit or greater) byte(s)
    IBM01143,                       // ->> IBM01143;                       8 bits             per 1                                                (8-bit or greater) byte(s)
    IBM01144,                       // ->> IBM01144;                       8 bits             per 1                                                (8-bit or greater) byte(s)
    IBM01145,                       // ->> IBM01145;                       8 bits             per 1                                                (8-bit or greater) byte(s)
    IBM01146,                       // ->> IBM01146;                       8 bits             per 1                                                (8-bit or greater) byte(s)
    IBM01147,                       // ->> IBM01147;                       8 bits             per 1                                                (8-bit or greater) byte(s)
    IBM01148,                       // ->> IBM01148;                       8 bits             per 1                                                (8-bit or greater) byte(s)
    IBM01149,                       // ->> IBM01149;                       8 bits             per 1                                                (8-bit or greater) byte(s)
    IBM_SYMBOLS,                    // ->> IBM-Symbols;                    8 bits             per 1                                                (8-bit or greater) byte(s)
    IBM_THAI,                       // ->> IBM-Thai;                       8 bits             per 1                                                (8-bit or greater) byte(s)
    IEC_P27_1,                      // ->> IEC_P27-1;                      7 bits             per 1                                                (8-bit or greater) byte(s)
    INIS,                           // ->> INIS;                           7 bits             per 1                                                (8-bit or greater) byte(s)
    INIS_8,                         // ->> INIS-8;                         8 bits             per 1                                                (8-bit or greater) byte(s)
    INIS_CYRILLIC,                  // ->> INIS-cyrillic;                  7 bits             per 1                                                (8-bit or greater) byte(s)
    ISO_646_BASIC_1983,             // ->> ISO_646.basic:1983;             7 bits             per 1                                                (8-bit or greater) byte(s)
    ISO_646_IRV_1983,               // ->> ISO_646.irv:1983;               7 bits             per 1                                                (8-bit or greater) byte(s)
    ISO_2022_CN,                    // ->> ISO-2022-CN;                    7 bits (in 8 bits) per variable (1–2 per character + escapes)           (8-bit exactly)    byte(s)
    ISO_2022_CN_EXT,                // ->> ISO-2022-CN-EXT;                7 bits (in 8 bits) per variable (1–2 per character + escapes)           (8-bit exactly)    byte(s)
    ISO_2022_JP,                    // ->> ISO-2022-JP;                    7 bits (in 8 bits) per variable (1–2 per character + escapes)           (8-bit exactly)    byte(s)
    ISO_2022_JP_2,                  // ->> ISO-2022-JP-2;                  7 bits (in 8 bits) per variable (1–2 per character + escapes)           (8-bit exactly)    byte(s)
    ISO_2022_KR,                    // ->> ISO-2022-KR;                    7 bits (in 8 bits) per variable (1–2 per character + escapes)           (8-bit exactly)    byte(s)
    ISO_2033_1983,                  // ->> ISO_2033-1983;                  7 bits             per 1                                                (8-bit or greater) byte(s)
    ISO_5427,                       // ->> ISO_5427;                       7 bits             per 1                                                (8-bit or greater) byte(s)
    ISO_5427_1981,                  // ->> ISO_5427:1981;                  7 bits             per 1                                                (8-bit or greater) byte(s)
    ISO_5428_1980,                  // ->> ISO_5428:1980;                  7 bits             per 1                                                (8-bit or greater) byte(s)
    ISO_8859_1_1987,                // ->> ISO_8859-1:1987;                8 bits             per 1                                                (8-bit or greater) byte(s)
    ISO_8859_1_WINDOWS_3_0_LATIN_1, // ->> ISO-8859-1-Windows-3.0-Latin-1; 8 bits             per 1                                                (8-bit or greater) byte(s)
    ISO_8859_1_WINDOWS_3_1_LATIN_1, // ->> ISO-8859-1-Windows-3.1-Latin-1; 8 bits             per 1                                                (8-bit or greater) byte(s)
    ISO_8859_2_1987,                // ->> ISO_8859-2:1987;                8 bits             per 1                                                (8-bit or greater) byte(s)
    ISO_8859_2_WINDOWS_LATIN_2,     // ->> ISO-8859-2-Windows-Latin-2;     8 bits             per 1                                                (8-bit or greater) byte(s)
    ISO_8859_3_1988,                // ->> ISO_8859-3:1988;                8 bits             per 1                                                (8-bit or greater) byte(s)
    ISO_8859_4_1988,                // ->> ISO_8859-4:1988;                8 bits             per 1                                                (8-bit or greater) byte(s)
    ISO_8859_5_1988,                // ->> ISO_8859-5:1988;                8 bits             per 1                                                (8-bit or greater) byte(s)
    ISO_8859_6_1987,                // ->> ISO_8859-6:1987;                8 bits             per 1                                                (8-bit or greater) byte(s)
    ISO_8859_6_E,                   // ->> ISO_8859-6-E;                   8 bits             per 1                                                (8-bit or greater) byte(s)
    ISO_8859_6_I,                   // ->> ISO_8859-6-I;                   8 bits             per 1                                                (8-bit or greater) byte(s)
    ISO_8859_7_1987,                // ->> ISO_8859-7:1987;                8 bits             per 1                                                (8-bit or greater) byte(s)
    ISO_8859_8_1988,                // ->> ISO_8859-8:1988;                8 bits             per 1                                                (8-bit or greater) byte(s)
    ISO_8859_8_E,                   // ->> ISO_8859-8-E;                   8 bits             per 1                                                (8-bit or greater) byte(s)
    ISO_8859_8_I,                   // ->> ISO_8859-8-I;                   8 bits             per 1                                                (8-bit or greater) byte(s)
    ISO_8859_9_1989,                // ->> ISO_8859-9:1989;                8 bits             per 1                                                (8-bit or greater) byte(s)
    ISO_8859_9_WINDOWS_LATIN_5,     // ->> ISO-8859-9-Windows-Latin-5;     8 bits             per 1                                                (8-bit or greater) byte(s)
    ISO_8859_10,                    // ->> ISO-8859-10;                    8 bits             per 1                                                (8-bit or greater) byte(s)
    ISO_8859_11,                    // ->> ISO-8859-11 (Thai);             8 bits             per 1                                                (8-bit or greater) byte(s)
    ISO_8859_13,                    // ->> ISO-8859-13;                    8 bits             per 1                                                (8-bit or greater) byte(s)
    ISO_8859_14,                    // ->> ISO-8859-14;                    8 bits             per 1                                                (8-bit or greater) byte(s)
    ISO_8859_15,                    // ->> ISO-8859-15;                    8 bits             per 1                                                (8-bit or greater) byte(s)
    ISO_8859_16,                    // ->> ISO-8859-16;                    8 bits             per 1                                                (8-bit or greater) byte(s)
    ISO_8859_SUPP,                  // ->> ISO_8859-supp;                  8 bits             per 1                                                (8-bit or greater) byte(s)
    ISO_10367_BOX,                  // ->> ISO_10367-box;                  8 bits             per 1                                                (8-bit or greater) byte(s)
    ISO_10646_J_1,                  // ->> ISO-10646-J-1;                  16-bit code units  per 2                                                (8-bit or greater) byte(s)
    ISO_10646_UCS_2,                // ->> ISO-10646-UCS-2;                16-bit code units  per 2                                                (8-bit or greater) byte(s)
    ISO_10646_UCS_4,                // ->> ISO-10646-UCS-4;                32-bit code units  per 4                                                (8-bit or greater) byte(s)
    ISO_10646_UCS_BASIC,            // ->> ISO-10646-UCS-Basic;            16-bit code units  per 2                                                (8-bit or greater) byte(s)
    ISO_10646_UNICODE_LATIN1,       // ->> ISO-10646-Unicode-Latin1;       16-bit code units  per 2                                                (8-bit or greater) byte(s)
    ISO_11548_1,                    // ->> ISO-11548-1;                    8 bits             per 1                                                (8-bit or greater) byte(s)
    ISO_IR_90,                      // ->> iso-ir-90;                      7 bits             per 1                                                (8-bit or greater) byte(s)
    ISO_UNICODE_IBM_1261,           // ->> ISO-Unicode-IBM-1261;           16-bit code units  per 2                                                (8-bit or greater) byte(s)
    ISO_UNICODE_IBM_1264,           // ->> ISO-Unicode-IBM-1264;           16-bit code units  per 2                                                (8-bit or greater) byte(s)
    ISO_UNICODE_IBM_1265,           // ->> ISO-Unicode-IBM-1265;           16-bit code units  per 2                                                (8-bit or greater) byte(s)
    ISO_UNICODE_IBM_1268,           // ->> ISO-Unicode-IBM-1268;           16-bit code units  per 2                                                (8-bit or greater) byte(s)
    ISO_UNICODE_IBM_1276,           // ->> ISO-Unicode-IBM-1276;           16-bit code units  per 2                                                (8-bit or greater) byte(s)
    IT,                             // ->> IT;                             7 bits             per 1                                                (8-bit or greater) byte(s)
    JIS_C6220_1969_JP,              // ->> JIS_C6220-1969-jp;              7 bits             per 1                                                (8-bit or greater) byte(s)
    JIS_C6220_1969_RO,              // ->> JIS_C6220-1969-ro;              7 bits             per 1                                                (8-bit or greater) byte(s)
    JIS_C6226_1978,                 // ->> JIS_C6226-1978;                 7 bits             per 2                                                (8-bit or greater) byte(s)
    JIS_C6226_1983,                 // ->> JIS_C6226-1983;                 7 bits             per 2                                                (8-bit or greater) byte(s)
    JIS_C6229_1984_A,               // ->> JIS_C6229-1984-a;               7 bits             per 1                                                (8-bit or greater) byte(s)
    JIS_C6229_1984_B,               // ->> JIS_C6229-1984-b;               7 bits             per 1                                                (8-bit or greater) byte(s)
    JIS_C6229_1984_B_ADD,           // ->> JIS_C6229-1984-b-add;           7 bits             per 1                                                (8-bit or greater) byte(s)
    JIS_C6229_1984_HAND,            // ->> JIS_C6229-1984-hand;            7 bits             per 1                                                (8-bit or greater) byte(s)
    JIS_C6229_1984_HAND_ADD,        // ->> JIS_C6229-1984-hand-add;        7 bits             per 1                                                (8-bit or greater) byte(s)
    JIS_C6229_1984_KANA,            // ->> JIS_C6229-1984-kana;            7 bits             per 1                                                (8-bit or greater) byte(s)
    JIS_ENCODING,                   // ->> JIS_Encoding;                   7 bits (in 8 bits) per variable (1–2 per character + escapes)           (8-bit exactly)    byte(s)
    JIS_X0201,                      // ->> JIS_X0201;                      8 bits             per 1                                                (8-bit or greater) byte(s)
    JIS_X0212_1990,                 // ->> JIS_X0212-1990;                 7 bits             per 2                                                (8-bit or greater) byte(s)
    JOHAB,                          // ->> Johab (CP1361);                 8 bits             per 1–2                                              (8-bit or greater) byte(s)
    JUS_I_B1_002,                   // ->> JUS_I.B1.002;                   7 bits             per 1                                                (8-bit or greater) byte(s)
    JUS_I_B1_003_MAC,               // ->> JUS_I.B1.003-mac;               7 bits             per 1                                                (8-bit or greater) byte(s)
    JUS_I_B1_003_SERB,              // ->> JUS_I.B1.003-serb;              7 bits             per 1                                                (8-bit or greater) byte(s)
    KOI7_SWITCHED,                  // ->> KOI7-switched;                  7 bits (in 8 bits) per 1                                                (8-bit exactly)    byte(s)
    KOI8_R,                         // ->> KOI8-R;                         8 bits             per 1                                                (8-bit or greater) byte(s)
    KOI8_U,                         // ->> KOI8-U;                         8 bits             per 1                                                (8-bit or greater) byte(s)
    KS_C_5601_1987,                 // ->> KS_C_5601-1987;                 7 bits             per 2                                                (8-bit or greater) byte(s)
    KSC5636,                        // ->> KSC5636;                        7 bits             per 1                                                (8-bit or greater) byte(s)
    KZ_1048,                        // ->> KZ-1048;                        8 bits             per 1                                                (8-bit or greater) byte(s)
    LATIN_GREEK,                    // ->> latin-greek;                    8 bits             per 1                                                (8-bit or greater) byte(s)
    LATIN_GREEK_1,                  // ->> Latin-greek-1;                  8 bits             per 1                                                (8-bit or greater) byte(s)
    LATIN_LAP,                      // ->> latin-lap;                      8 bits             per 1                                                (8-bit or greater) byte(s)
    MACINTOSH,                      // ->> macintosh;                      8 bits             per 1                                                (8-bit or greater) byte(s)
    MICROSOFT_PUBLISHING,           // ->> Microsoft-Publishing;           8 bits             per 1                                                (8-bit or greater) byte(s)
    MSZ_7795_3,                     // ->> MSZ_7795.3;                     7 bits             per 1                                                (8-bit or greater) byte(s)
    NATS_DANO,                      // ->> NATS-DANO;                      7 bits             per 1                                                (8-bit or greater) byte(s)
    NATS_DANO_ADD,                  // ->> NATS-DANO-ADD;                  7 bits             per 1                                                (8-bit or greater) byte(s)
    NATS_SEFI,                      // ->> NATS-SEFI;                      7 bits             per 1                                                (8-bit or greater) byte(s)
    NATS_SEFI_ADD,                  // ->> NATS-SEFI-ADD;                  7 bits             per 1                                                (8-bit or greater) byte(s)
    NC_NC00_10_81,                  // ->> NC_NC00-10:81;                  7 bits             per 1                                                (8-bit or greater) byte(s)
    NF_Z_62_010,                    // ->> NF_Z_62-010;                    7 bits             per 1                                                (8-bit or greater) byte(s)
    NF_Z_62_010__1973,              // ->> NF_Z_62-010_(1973);             8 bits             per 1                                                (8-bit or greater) byte(s)
    NS_4551_1,                      // ->> NS_4551-1;                      7 bits             per 1                                                (8-bit or greater) byte(s)
    NS_4551_2,                      // ->> NS_4551-2;                      7 bits             per 1                                                (8-bit or greater) byte(s)
    OSD_EBCDIC_DF03_IRV,            // ->> OSD_EBCDIC_DF03_IRV;            8 bits             per 1                                                (8-bit or greater) byte(s)
    OSD_EBCDIC_DF04_1,              // ->> OSD_EBCDIC_DF04_1;              8 bits             per 1                                                (8-bit or greater) byte(s)
    OSD_EBCDIC_DF04_15,             // ->> OSD_EBCDIC_DF04_15;             8 bits             per 1                                                (8-bit or greater) byte(s)
    PC8_DANISH_NORWEGIAN,           // ->> PC8-Danish-Norwegian;           8 bits             per 1                                                (8-bit or greater) byte(s)
    PC8_TURKISH,                    // ->> PC8-Turkish;                    8 bits             per 1                                                (8-bit or greater) byte(s)
    PT2,                            // ->> PT2;                            7 bits             per 1                                                (8-bit or greater) byte(s)
    PT,                             // ->> PT;                             7 bits             per 1                                                (8-bit or greater) byte(s)
    PTCP154,                        // ->> PTCP154;                        8 bits             per 1                                                (8-bit or greater) byte(s)
    SCSU,                           // ->> SCSU;                           8 bits             per variable (commonly 1–4 + commands)               (8-bit exactly)    byte(s)
    SEN_850200_B,                   // ->> SEN_850200_B;                   7 bits             per 1                                                (8-bit or greater) byte(s)
    SEN_850200_C,                   // ->> SEN_850200_C;                   7 bits             per 1                                                (8-bit or greater) byte(s)
    SHIFT_JIS,                      // ->> Shift_JIS;                      8 bits             per 1–2                                              (8-bit or greater) byte(s)
    T_61_7BIT,                      // ->> T.61-7bit;                      7 bits             per 1                                                (8-bit or greater) byte(s)
    T_61_8BIT,                      // ->> T.61-8bit;                      8 bits             per 1–2                                              (8-bit or greater) byte(s)
    T_101_G2,                       // ->> T.101-G2;                       8 bits             per 1                                                (8-bit or greater) byte(s)
    TIS_620,                        // ->> TIS-620;                        8 bits             per 1                                                (8-bit or greater) byte(s)
    TSCII,                          // ->> TSCII;                          8 bits             per 1                                                (8-bit or greater) byte(s)
    UNICODE_1_1,                    // ->> UNICODE-1-1;                    16-bit code units  per 2                                                (8-bit or greater) byte(s)
    US_ASCII,                       // ->> US-ASCII;                       7 bits             per 1                                                (8-bit or greater) byte(s)
    US_DK,                          // ->> us-dk;                          7 bits             per 1                                                (8-bit or greater) byte(s)
    UTF_7,                          // ->> UTF-7;                          7 bits (in 8 bits) per variable (1 ASCII or multiple Base64 characters) (8-bit exactly)    byte(s)
    UTF_7_IMAP,                     // ->> IMAP modified UTF-7;            7 bits (in 8 bits) per variable (&- or &Base64- or printable ASCII)     (8-bit exactly)    byte(s)
    UTF_8,                          // ->> UTF-8;                          8 bits             per 1–4                                              (8-bit or greater) byte(s)
    UTF_16,                         // ->> UTF-16;                         16-bit code units  per 2 or 4 (+ optional 2 BOM)                        (8-bit or greater) byte(s)
    UTF_16BE,                       // ->> UTF-16BE;                       16-bit code units  per 2 or 4                                           (8-bit or greater) byte(s)
    UTF_16LE,                       // ->> UTF-16LE;                       16-bit code units  per 2 or 4                                           (8-bit or greater) byte(s)
    UTF_32,                         // ->> UTF-32;                         32-bit code units  per 4 (+ optional 4 BOM)                             (8-bit or greater) byte(s)
    UTF_32BE,                       // ->> UTF-32BE;                       32-bit code units  per 4                                                (8-bit or greater) byte(s)
    UTF_32LE,                       // ->> UTF-32LE;                       32-bit code units  per 4                                                (8-bit or greater) byte(s)
    VENTURA_INTERNATIONAL,          // ->> Ventura-International;          8 bits             per 1                                                (8-bit or greater) byte(s)
    VENTURA_MATH,                   // ->> Ventura-Math;                   8 bits             per 1                                                (8-bit or greater) byte(s)
    VENTURA_US,                     // ->> Ventura-US;                     8 bits             per 1                                                (8-bit or greater) byte(s)
    VIDEOTEX_SUPPL,                 // ->> videotex-suppl;                 8 bits             per 1                                                (8-bit or greater) byte(s)
    VISCII,                         // ->> VISCII;                         8 bits             per 1                                                (8-bit or greater) byte(s)
    WINDOWS_31J,                    // ->> Windows-31J;                    8 bits             per 1–2                                              (8-bit or greater) byte(s)
    WINDOWS_874,                    // ->> windows-874;                    8 bits             per 1                                                (8-bit or greater) byte(s)
    WINDOWS_949,                    // ->> Windows-949 (UHC);              8 bits             per 1–2                                              (8-bit or greater) byte(s)
    WINDOWS_1250,                   // ->> windows-1250;                   8 bits             per 1                                                (8-bit or greater) byte(s)
    WINDOWS_1251,                   // ->> windows-1251;                   8 bits             per 1                                                (8-bit or greater) byte(s)
    WINDOWS_1252,                   // ->> windows-1252;                   8 bits             per 1                                                (8-bit or greater) byte(s)
    WINDOWS_1253,                   // ->> windows-1253;                   8 bits             per 1                                                (8-bit or greater) byte(s)
    WINDOWS_1254,                   // ->> windows-1254;                   8 bits             per 1                                                (8-bit or greater) byte(s)
    WINDOWS_1255,                   // ->> windows-1255;                   8 bits             per 1                                                (8-bit or greater) byte(s)
    WINDOWS_1256,                   // ->> windows-1256;                   8 bits             per 1                                                (8-bit or greater) byte(s)
    WINDOWS_1257,                   // ->> windows-1257;                   8 bits             per 1                                                (8-bit or greater) byte(s)
    WINDOWS_1258,                   // ->> windows-1258;                   8 bits             per 1                                                (8-bit or greater) byte(s)
    X_ADOBE_ZAPF_DINGBATS_ENCODING, // ->> x-Adobe-Zapf-Dingbats-Encoding; 8 bits             per 1                                                (8-bit or greater) byte(s)
    X_DIN_66303,                    // ->> x-DIN_66303;                    7 bits             per 1                                                (8-bit or greater) byte(s)
    GB18030_2005,                   // ->> GB18030:2005 (historical mapping profile)
    GB18030_2022                    // ->> GB18030:2022 (current mapping profile)
  };

  template <enum format::encoding format>
  struct maximum /* final */ {
    enum /* : ::std::size_t */ { value = (
      format::CESU_8           == format                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                         ? 6u :
      format::BOCU_1           == format or format::EUC_TW     == format or format::GB18030 == format or format::GB18030_2005 == format or format::GB18030_2022 == format or format::ISO_10646_UCS_4 == format or format::SCSU == format or format::UTF_8 == format or format::UTF_16 == format or format::UTF_16BE == format or format::UTF_16LE == format or format::UTF_32 == format or format::UTF_32BE == format or format::UTF_32LE == format                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                              ? 4u :
      format::CP51932          == format or format::EUC_JP     == format                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                         ? 3u :
      format::ANSI_X3_110_1983 == format or format::BIG5       == format or format::BIG5_HKSCS  == format or format::EUC_KR          == format or format::GB2312      == format or format::GB_2312_80    == format or format::GBK         == format or format::ISO_10646_J_1 == format or format::ISO_10646_UCS_2 == format or format::ISO_10646_UCS_BASIC == format or format::ISO_10646_UNICODE_LATIN1 == format or format::ISO_UNICODE_IBM_1261 == format or format::ISO_UNICODE_IBM_1264 == format or format::ISO_UNICODE_IBM_1265 == format or format::ISO_UNICODE_IBM_1268 == format or format::ISO_UNICODE_IBM_1276 == format or format::JIS_C6226_1978 == format or format::JIS_C6226_1983 == format or format::JOHAB == format or format::JIS_X0212_1990 == format or format::KS_C_5601_1987 == format or format::SHIFT_JIS == format or format::T_61_8BIT == format or format::UNICODE_1_1 == format or format::WINDOWS_31J == format or format::WINDOWS_949 == format ? 2u :
      format::CP50220          == format or format::HZ_GB_2312 == format or format::ISO_2022_CN == format or format::ISO_2022_CN_EXT == format or format::ISO_2022_JP == format or format::ISO_2022_JP_2 == format or format::ISO_2022_KR == format or format::JIS_ENCODING  == format or format::KOI7_SWITCHED   == format or format::UTF_7               == format or format::UTF_7_IMAP               == format                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                               ? 0u :
      1u
    ) };
  };

  static enum policy strategy(enum format::encoding const format) /* noexcept */ {
    switch (format) {
      case format::ASMO_449:
      case format::BS_4730:           case format::BS_VIEWDATA:
      case format::CSA_Z243_4_1985_1: case format::CSA_Z243_4_1985_2: case format::CSN_369103:
      case format::DIN_66003:         case format::DK_US:             case format::DS_2089:
      case format::ES:                case format::ES2:
      case format::GB_1988_80:        case format::GREEK7:            case format::GREEK7_OLD:       case format::GREEK_CCITT:
      case format::IEC_P27_1:         case format::INIS:              case format::INIS_CYRILLIC:    case format::ISO_646_BASIC_1983: case format::ISO_646_IRV_1983:     case format::ISO_2033_1983:       case format::ISO_5427:                case format::ISO_5427_1981:       case format::ISO_5428_1980: case format::ISO_IR_90:        case format::IT:
      case format::JIS_C6220_1969_JP: case format::JIS_C6220_1969_RO: case format::JIS_C6229_1984_A: case format::JIS_C6229_1984_B:   case format::JIS_C6229_1984_B_ADD: case format::JIS_C6229_1984_HAND: case format::JIS_C6229_1984_HAND_ADD: case format::JIS_C6229_1984_KANA: case format::JUS_I_B1_002:  case format::JUS_I_B1_003_MAC: case format::JUS_I_B1_003_SERB:
      case format::KSC5636:
      case format::MSZ_7795_3:
      case format::NATS_DANO:    case format::NATS_DANO_ADD: case format::NATS_SEFI: case format::NATS_SEFI_ADD: case format::NC_NC00_10_81: case format::NF_Z_62_010: case format::NS_4551_1: case format::NS_4551_2:
      case format::PT2:          case format::PT:
      case format::SEN_850200_B: case format::SEN_850200_C:
      case format::T_61_7BIT:
      case format::US_ASCII: case format::US_DK:
      case format::X_DIN_66303:
        return STRATEGY_BYTE_SEPTET;

      case format::BIG5: case format::BIG5_HKSCS: return STRATEGY_FORMAT_BIG5;
      case format::CESU_8:                        return STRATEGY_FORMAT_CESU_8;
      case format::CP51932: case format::EUC_JP:  return STRATEGY_FORMAT_EUC_JP;
      case format::EUC_TW:                        return STRATEGY_FORMAT_EUC_TW;
      case format::EUC_KR:                        return STRATEGY_FORMAT_EUC_KR;

      case format::GB_2312_80:
      case format::JIS_C6226_1978: case format::JIS_C6226_1983: case format::JIS_X0212_1990:
      case format::KS_C_5601_1987:
        return STRATEGY_DOUBLE_94;

      case format::GB18030_2005: return STRATEGY_FORMAT_GB18030_2005;
      case format::GB18030: case format::GB18030_2022: return STRATEGY_FORMAT_GB18030_2022;
      case format::GB2312:  return STRATEGY_FORMAT_GB2312;
      case format::GBK:     return STRATEGY_FORMAT_GBK;

      case format::ISO_10646_J_1:        case format::ISO_10646_UCS_2:      case format::ISO_10646_UCS_BASIC:  case format::ISO_10646_UNICODE_LATIN1: case format::ISO_UNICODE_IBM_1261: case format::ISO_UNICODE_IBM_1264:
      case format::ISO_UNICODE_IBM_1265: case format::ISO_UNICODE_IBM_1268: case format::ISO_UNICODE_IBM_1276: case format::UNICODE_1_1:
        return STRATEGY_FORMAT_UCS_2;

      case format::ISO_10646_UCS_4:                     return STRATEGY_FORMAT_UCS_4;
      case format::ISO_8859_11:                         return STRATEGY_BYTE; // Thai 8-bit code positions; no mapping table
      case format::JOHAB:                               return STRATEGY_FORMAT_JOHAB;
      case format::SHIFT_JIS: case format::WINDOWS_31J: return STRATEGY_FORMAT_SJIS;
      case format::UTF_16:                              return STRATEGY_FORMAT_UTF_16;
      case format::UTF_16BE:                            return STRATEGY_FORMAT_UTF_16BE;
      case format::UTF_16LE:                            return STRATEGY_FORMAT_UTF_16LE;
      case format::UTF_32:                              return STRATEGY_FORMAT_UTF_32;
      case format::UTF_32BE:                            return STRATEGY_FORMAT_UTF_32BE;
      case format::UTF_32LE:                            return STRATEGY_FORMAT_UTF_32LE;
      case format::UTF_8:                               return STRATEGY_FORMAT_UTF_8;
      case format::WINDOWS_949:                         return STRATEGY_FORMAT_WINDOWS_949;

      #if CHAR_BIT == 8 // ->> Native ICU-agnostic
        case format::ANSI_X3_110_1983: return STRATEGY_ACCENT_PREFIX;
        case format::BOCU_1:           return STRATEGY_FORMAT_BOCU_1;
        case format::CP50220:          return STRATEGY_FORMAT_ISO_2022_JP;
        case format::HZ_GB_2312:       return STRATEGY_FORMAT_HZ_GB_2312;
        case format::ISO_2022_CN:      return STRATEGY_FORMAT_ISO_2022_CN;
        case format::ISO_2022_CN_EXT:  return STRATEGY_FORMAT_ISO_2022_CN_EXT;
        case format::ISO_2022_JP:      return STRATEGY_FORMAT_ISO_2022_JP;
        case format::ISO_2022_JP_2:    return STRATEGY_FORMAT_ISO_2022_JP_2;
        case format::ISO_2022_KR:      return STRATEGY_FORMAT_ISO_2022_KR;
        case format::JIS_ENCODING:     return STRATEGY_FORMAT_ISO_2022_JP_2;
        case format::KOI7_SWITCHED:    return STRATEGY_FORMAT_KOI7_SWITCHED;
        case format::SCSU:             return STRATEGY_FORMAT_SCSU;
        case format::T_61_8BIT:        return STRATEGY_ACCENT_PREFIX;
        case format::UTF_7:            return STRATEGY_FORMAT_UTF_7;
        case format::UTF_7_IMAP:       return STRATEGY_FORMAT_UTF_7_IMAP;
      #endif

      default:;
    }

    return STRATEGY_BYTE; // ->> Either genuine single-byte or unsupported strategy
  }
};

struct state /* final */ {
  struct bocu1   /* final */ { ::uint_least32_t previous : 21; };                       // ->> Scalar-derived predictor with 0x10FFFF Unicode maximum
  struct iso2022 /* final */ { unsigned char designations[4]; };                        // ->> Active G0–G3 designated graphic sets
  struct unicode /* final */ { ::uint_least32_t pending[3]; unsigned char count : 2; }; // ->> Extra Unicode scalars produced by multibyte encoding sequences --> ::uint_least21_t
  struct scsu    /* final */ { ::uint_least32_t windows[8]; unsigned char index : 3; }; // ->> Dynamic window bases and their active window index
  union  utf16   /* final */ { struct /* final */ { ::uint_least16_t high, low; } surrogate; ::uint_least16_t surrogates[2]; };
  struct utf7    /* final */ {
    ::std::size_t    offset, byteCount, pendingCount; // ->> Decoder: Byte offset, byte total, and number of unicode scalars within current `.shifted` run
    ::uint_least32_t bitBuffer : 21;                  // ->> Decoder: Un-consumed bits from Base64 sextets; Encoder: Un-emitted bits from UTF-16 code units
    unsigned char    bitCount  : 5;                   // ->> Pending bit count (at most 21)
    bool             shifted;                         // ->> Base64-shifted run or otherwise
  };

  struct codec_state /* final */ {
    ::std::size_t    characterCount; // ->> Decoder: Characters produced (zero for shift commands and (usually) several for UTF-7 runs)
    ::std::size_t    invalidCount;   // ->> Decoder: Source bytes to skip when recovering from an error
    ::std::size_t    offset;         // ->> Decoder: Byte offset
    ::uint_least32_t unicode : 21;   // ->> Decoder: Stateful `next(…)` scalar
    bool             stateful;       // --> Decoder: Stateful decoding state initialized or otherwise
    union {
      struct state::bocu1    bocu1;   // ->> Decoder; Encoder
      struct state::iso2022  iso2022; // ->> Decoder; Encoder
      struct state::unicode  scalars; // ->> Decoder
      struct state::scsu     scsu;    // ->> Decoder; Encoder
      struct state::utf7     utf7;    // ->> Decoder; Encoder
      union  state::utf16    utf16;   // ->> Decoder
    };
  };

  /* ... */
  enum /* : unsigned char:5 */ { ISO_2022_G1_DESIGNATED = 0x01u, ISO_2022_G2_DESIGNATED = 0x02u, ISO_2022_G3_DESIGNATED = 0x04u, ISO_2022_SHIFTED = 0x08u, SCSU_UNICODE = 0x10u };
  static ::std::size_t const COMMANDED, INSUFFICIENT, MALFORMED, OVERENCODED, UNSUPPORTED;

  enum policy   endianness : 3;
  unsigned char status     : 5; // ->> Format designation/ shift flags
  union { struct state::codec_state decoder, encoder; };

  /* ... */
  inline state() /* noexcept */ : endianness(static_cast<enum policy>(0x00u)), status(0x00u)
  {}

  /* ... */
  void reset(struct state::codec_state state::* const codec, enum format::encoding const encoding) /* noexcept */ {
    this ->* codec      = state::codec_state();
    this ->  endianness = static_cast<enum policy>(0x00u);
    this ->  status     = 0x00u;

    if (codec == &state::decoder) {
      this -> decoder.characterCount = 0u;
      this -> decoder.invalidCount   = 0u;
      this -> decoder.offset         = 0u;
      this -> decoder.unicode        = 0u;
      this -> decoder.stateful       = false;

      switch (format::strategy(encoding)) {
        case STRATEGY_FORMAT_BOCU_1: {
          this -> decoder.bocu1          = state::bocu1();
          this -> decoder.bocu1.previous = 0x40u;
          this -> decoder.stateful       = true;
        } break;

        case STRATEGY_FORMAT_HZ_GB_2312: case STRATEGY_FORMAT_KOI7_SWITCHED:
          this -> decoder.stateful = true;
          break;

        case STRATEGY_FORMAT_ISO_2022_CN: case STRATEGY_FORMAT_ISO_2022_CN_EXT:
        case STRATEGY_FORMAT_ISO_2022_JP: case STRATEGY_FORMAT_ISO_2022_JP_2:
        case STRATEGY_FORMAT_ISO_2022_KR: {
          this -> decoder.iso2022  = state::iso2022();
          this -> decoder.stateful = true;
        } break;

        case STRATEGY_FORMAT_SCSU: {
          ::uint_least32_t const windows[] = {0x0080u, 0x00C0u, 0x0400u, 0x0600u, 0x0900u, 0x3040u, 0x30A0u, 0xFF00u};

          // ...
          this -> decoder.scsu       = state::scsu();
          this -> decoder.scsu.index = 0u;
          this -> decoder.stateful   = true;

          (void) ::std::memcpy(this -> decoder.scsu.windows, windows, sizeof windows);
        } break;

        case STRATEGY_FORMAT_UCS_2: case STRATEGY_FORMAT_UTF_16: case STRATEGY_FORMAT_UTF_16BE: case STRATEGY_FORMAT_UTF_16LE: {
          this -> decoder.utf16                = state::utf16();
          this -> decoder.utf16.surrogate.high = 0x0000u;
          this -> decoder.utf16.surrogate.low  = 0x0000u;
        } break;

        case STRATEGY_FORMAT_UTF_7: case STRATEGY_FORMAT_UTF_7_IMAP: {
          this -> decoder.utf7              = state::utf7();
          this -> decoder.utf7.bitCount     = 0u;
          this -> decoder.utf7.bitBuffer    = 0u;
          this -> decoder.utf7.byteCount    = 0u;
          this -> decoder.utf7.offset       = 0u;
          this -> decoder.utf7.pendingCount = 0u;
        } break;

        default: /* --> .decoder.scalars */ {
          for (this -> decoder.scalars.count = sizeof this -> decoder.scalars.pending / sizeof(::uint_least32_t); this -> decoder.scalars.count; )
          this -> decoder.scalars.pending[--this -> decoder.scalars.count] = 0x000000u;
        } break;
      }
    }

    else if (codec == &state::encoder) {
      switch (format::strategy(encoding)) {
        case STRATEGY_FORMAT_BOCU_1: {
          this -> encoder.bocu1          = state::bocu1();
          this -> encoder.bocu1.previous = 0x40u;
        } break;

        case STRATEGY_FORMAT_SCSU: {
          ::uint_least32_t const windows[] = {0x0080u, 0x00C0u, 0x0400u, 0x0600u, 0x0900u, 0x3040u, 0x30A0u, 0xFF00u};

          // ...
          this -> encoder.scsu       = state::scsu();
          this -> encoder.scsu.index = 0u;

          (void) ::std::memcpy(this -> encoder.scsu.windows, windows, sizeof windows);
        } break;

        case STRATEGY_FORMAT_HZ_GB_2312: case STRATEGY_FORMAT_KOI7_SWITCHED:
        case STRATEGY_FORMAT_ISO_2022_CN: case STRATEGY_FORMAT_ISO_2022_CN_EXT:
        case STRATEGY_FORMAT_ISO_2022_JP: case STRATEGY_FORMAT_ISO_2022_JP_2:
        case STRATEGY_FORMAT_ISO_2022_KR:
          this -> encoder.iso2022 = state::iso2022();
          break;

        case STRATEGY_FORMAT_UTF_7: case STRATEGY_FORMAT_UTF_7_IMAP:
          this -> encoder.utf7 = state::utf7();
          break;

        default:;
      }
    }
  }
};
  ::std::size_t const state::COMMANDED    = static_cast< ::std::size_t>(-1),
                      state::INSUFFICIENT = static_cast< ::std::size_t>(-2), // ->> OOM (Out-of-Memory)
                      state::MALFORMED    = static_cast< ::std::size_t>(-3),
                      state::OVERENCODED  = static_cast< ::std::size_t>(-4), // ->> Overlong
                      state::UNSUPPORTED  = static_cast< ::std::size_t>(-5);

struct unicode /* final */ {
  struct byte /* final */ /* ->> 0xFFFF for undefined byte positions */ {
    /* constexpr */ static ::uint_least16_t const ADOBE_STANDARD_ENCODING       [], ADOBE_SYMBOL_ENCODING[], ANSI_X3_110_1983[], ASMO_449[],
                                                  BRF                           [], BS_4730              [], BS_VIEWDATA     [],
                                                  CSA_Z243_4_1985_1             [], CSA_Z243_4_1985_2    [], CSN_369103      [],
                                                  DEC_MCS                       [], DIN_66003            [], DK_US           [], DS_2089     [],
                                                  EBCDIC_AT_DE                  [], EBCDIC_AT_DE_A       [], EBCDIC_CA_FR    [], EBCDIC_DK_NO[], EBCDIC_DK_NO_A  [], EBCDIC_ES[], EBCDIC_ES_A[], EBCDIC_ES_S[], EBCDIC_FI_SE[], EBCDIC_FI_SE_A[], EBCDIC_FR[], EBCDIC_IT[], EBCDIC_PT[], EBCDIC_UK[], EBCDIC_US[], ECMA_CYRILLIC[], ES2[], ES[],
                                                  GB_1988_80                    [], GOST_19768_74        [], GREEK7          [], GREEK7_OLD  [], GREEK_CCITT     [],
                                                  HP_DESKTOP                    [], HP_LEGAL             [], HP_MATH8        [], HP_PI_FONT  [], HP_ROMAN8       [],
                                                  IBM037                        [], IBM038               [], IBM273          [], IBM274      [], IBM275          [], IBM277           [], IBM278[], IBM280[], IBM281[], IBM284[], IBM285[], IBM290[], IBM297[], IBM420[], IBM423[], IBM424[], IBM437[], IBM500[], IBM775[], IBM850[], IBM851[], IBM852[], IBM855[], IBM857[], IBM00858[], IBM860[], IBM861[], IBM862[], IBM863[], IBM864[], IBM865[], IBM866[], IBM868[], IBM869[], IBM870[], IBM871[], IBM880[], IBM891[], IBM903[], IBM904[], IBM905[], IBM918[], IBM00924[], IBM1026[], IBM1047[], IBM01140[], IBM01141[], IBM01142[], IBM01143[], IBM01144[], IBM01145[], IBM01146[], IBM01147[], IBM01148[], IBM01149[], IBM_THAI[], IEC_P27_1[], INIS[], INIS_8[], INIS_CYRILLIC[], ISO_646_BASIC_1983[], ISO_646_IRV_1983[], ISO_2033_1983[], ISO_5427[], ISO_5427_1981[], ISO_5428_1980[], ISO_8859_1_1987[], ISO_8859_2_1987[], ISO_8859_3_1988[], ISO_8859_4_1988[], ISO_8859_5_1988[], ISO_8859_6_1987[], ISO_8859_7_1987[], ISO_8859_8_1988[], ISO_8859_9_1989[], ISO_8859_10[], ISO_8859_11[], ISO_8859_13[], ISO_8859_14[], ISO_8859_15[], ISO_8859_16[], ISO_10367_BOX[], ISO_11548_1[], IT[],
                                                  JIS_C6220_1969_JP             [], JIS_C6229_1984_B     [], JIS_X0201       [], JUS_I_B1_002[], JUS_I_B1_003_MAC[], JUS_I_B1_003_SERB[],
                                                  KOI8_R                        [], KOI8_U               [], KSC5636         [], KZ_1048     [],
                                                  LATIN_GREEK                   [], LATIN_GREEK_1        [],
                                                  MACINTOSH                     [], MICROSOFT_PUBLISHING [], MSZ_7795_3[],
                                                  NATS_DANO                     [], NATS_DANO_ADD        [], NATS_SEFI [], NATS_SEFI_ADD[], NC_NC00_10_81[], NF_Z_62_010[], NF_Z_62_010__1973[], NS_4551_1[], NS_4551_2[],
                                                  PC8_DANISH_NORWEGIAN          [], PC8_TURKISH          [], PT2       [], PT           [], PTCP154      [],
                                                  SEN_850200_B                  [], SEN_850200_C         [],
                                                  T_61_8BIT                     [], TIS_620              [], TSCII[][4],
                                                  US_DK                         [],
                                                  VENTURA_INTERNATIONAL         [], VENTURA_MATH[], VENTURA_US  [], VISCII      [],
                                                  WINDOWS_874                   [], WINDOWS_1250[], WINDOWS_1251[], WINDOWS_1252[], WINDOWS_1253[], WINDOWS_1254[], WINDOWS_1255[], WINDOWS_1256[], WINDOWS_1257[], WINDOWS_1258[],
                                                  X_ADOBE_ZAPF_DINGBATS_ENCODING[];
  };

  struct gb18030 /* final */ {
    /* constexpr */ static struct unicode::gb18030 const FOUR_BYTE[],
                                                         GB18030  [],
                                                         TWO_BYTE [];

    union { ::uint_least32_t begin,  key; };      // ->> Range start  or revision sequence pointer
    union { ::uint_least32_t end,    previous; }; // ->> Range end    or GB18030:2005      scalar
    union { ::uint_least32_t scalar, current; };  // ->> Range scalar or GB18030:2022      scalar
  };

  struct multibyte /* final */ {
    /* constexpr */ static struct unicode::multibyte const BIG5       [], BIG5_HKSCS[],
                                                           CP51932    [],
                                                           EUC_JP     [], EUC_KR     [], EUC_TW[],
                                                           GB18030    [], GB2312     [], GBK   [],
                                                           JOHAB      [], SHIFT_JIS  [],
                                                           WINDOWS_31J[], WINDOWS_949[], JIS_C6226_1978[], ISO_2022_CN_E[], ANSI_X3_110_1983[], T_61_8BIT[];
    ::uint_least32_t sequence, scalar;
  };
};
  #include "charset.hpp"

/* ... ->> Characters are either Unicode scalars or multibyte code units */
extern "C" {
  static ::std::size_t bom   (enum format::encoding, unsigned char[], ::std::size_t,                                          enum policy)                /* noexcept */,
                       encode(enum format::encoding, unsigned char[], ::uint_least32_t const[], ::std::size_t, ::std::size_t, enum policy, struct state*) /* noexcept */,
                       nul   (enum format::encoding, unsigned char[], ::std::size_t)                                                                      /* noexcept */;

  static ::std::size_t bytelength(enum format::encoding, unsigned char const[],                                    struct state*) /* noexcept */,
                       decode    (enum format::encoding, unsigned char const[], ::std::size_t, ::uint_least32_t[], struct state*) /* noexcept */,
                       length    (enum format::encoding, unsigned char const[], enum policy,                       struct state*) /* noexcept */,
                       next      (enum format::encoding, unsigned char const[], ::std::size_t,                     struct state*) /* noexcept */;
}

extern "C" ::std::size_t nul(enum format::encoding const encoding, unsigned char nul[], ::std::size_t const capacity = 0u) /* noexcept */ {
  switch (format::strategy(encoding)) {
    case STRATEGY_DOUBLE_94:                                                                                               return state::UNSUPPORTED;
    case STRATEGY_FORMAT_UCS_2: case STRATEGY_FORMAT_UTF_16: case STRATEGY_FORMAT_UTF_16BE: case STRATEGY_FORMAT_UTF_16LE: return not capacity or capacity >= 2u           ? (void) (NULL != nul ? ::std::memset(nul, 0x00u, 2u)           : NULL), 2u           : state::INSUFFICIENT;
    case STRATEGY_FORMAT_UCS_4: case STRATEGY_FORMAT_UTF_32: case STRATEGY_FORMAT_UTF_32BE: case STRATEGY_FORMAT_UTF_32LE: return not capacity or capacity >= 4u           ? (void) (NULL != nul ? ::std::memset(nul, 0x00u, 4u)           : NULL), 4u           : state::INSUFFICIENT;
    case STRATEGY_FORMAT_UTF_7:      { unsigned char const shift[] = {'+', 'A', 'A', 'A', '-'};                            return not capacity or capacity >= sizeof shift ? (void) (NULL != nul ? ::std::memcpy(nul, shift, sizeof shift) : NULL), sizeof shift : state::INSUFFICIENT; } break;
    case STRATEGY_FORMAT_UTF_7_IMAP: { unsigned char const shift[] = {'&', 'A', 'A', 'A', '-'};                            return not capacity or capacity >= sizeof shift ? (void) (NULL != nul ? ::std::memcpy(nul, shift, sizeof shift) : NULL), sizeof shift : state::INSUFFICIENT; } break;
    default:                                                                                                               return                                            (void) (NULL != nul ? ::std::memset(nul, 0x00u, 1u)           : NULL), 1u;
  }
}

extern "C" ::std::size_t next(enum format::encoding const encoding, unsigned char const text[], ::std::size_t const textLength = 0u, struct state* const nextState = NULL) /* noexcept */ {
  typedef struct state nostate;

  ::std::size_t     width    = 0u; // ->> Character length (not text length)
  struct state     &state    = NULL == nextState ? const_cast<struct state&>(static_cast<struct state const&>(nostate())) : *nextState;
  enum policy const strategy = format::strategy(encoding);
  struct /* final */ {
    struct /* final */ { bool g1Designated, g2Designated, g3Designated; bool shifted; } iso2022;
    struct /* final */ { bool unicoded; }                                               scsu;
  }                   status     = {{0 != (state.status & state::ISO_2022_G1_DESIGNATED), 0 != (state.status & state::ISO_2022_G2_DESIGNATED), 0 != (state.status & state::ISO_2022_G3_DESIGNATED), 0 != (state.status & state::ISO_2022_SHIFTED)}, {0 != (state.status & state::SCSU_UNICODE)}};
  ::std::size_t const length     = not textLength ? bytelength(encoding, text, &state) : textLength;
  ::std::size_t       invalid    = static_cast< ::std::size_t>(-0);
  enum policy const   endianness = (
    STRATEGY_FORMAT_UTF_16BE == strategy or STRATEGY_FORMAT_UTF_32BE == strategy ? ENDIAN_BIG    :
    STRATEGY_FORMAT_UTF_16LE == strategy or STRATEGY_FORMAT_UTF_32LE == strategy ? ENDIAN_LITTLE :
    ENDIAN_BIG != state.endianness and ENDIAN_LITTLE != state.endianness         ? ENDIAN_LITTLE : state.endianness
  );

  // ...
  if (length >= state::UNSUPPORTED - 0u)
  return length;

  #if CHAR_BIT != 8
    if (
      STRATEGY_FORMAT_BOCU_1        == strategy or STRATEGY_FORMAT_HZ_GB_2312      == strategy                                                                                                                                    or
      STRATEGY_FORMAT_ISO_2022_CN   == strategy or STRATEGY_FORMAT_ISO_2022_CN_EXT == strategy or STRATEGY_FORMAT_ISO_2022_JP == strategy or STRATEGY_FORMAT_ISO_2022_JP_2 == strategy or STRATEGY_FORMAT_ISO_2022_KR == strategy or
      STRATEGY_FORMAT_KOI7_SWITCHED == strategy or STRATEGY_FORMAT_SCSU            == strategy                                                                                                                                    or
      STRATEGY_FORMAT_UTF_7         == strategy or STRATEGY_FORMAT_UTF_7_IMAP      == strategy
    ) return state::UNSUPPORTED; // ->> Native code units carry one wire octet each
  #endif

  if (
    // UPDATE (Lapys) -> Check full stateful repertoire coverage through decoder and encoder separately; a format strategy alone does not establish a reversible mapping
    STRATEGY_FORMAT_BOCU_1      == strategy or STRATEGY_FORMAT_HZ_GB_2312      == strategy or
    STRATEGY_FORMAT_ISO_2022_CN == strategy or STRATEGY_FORMAT_ISO_2022_CN_EXT == strategy or
    STRATEGY_FORMAT_ISO_2022_JP == strategy or STRATEGY_FORMAT_ISO_2022_JP_2   == strategy or
    STRATEGY_FORMAT_ISO_2022_KR == strategy or STRATEGY_FORMAT_KOI7_SWITCHED   == strategy or
    STRATEGY_FORMAT_SCSU        == strategy
  ) {
    /* CONTINUE */
    if (NULL == nextState or not state.decoder.stateful)
    state.reset(&state::decoder, encoding);

    ::std::size_t result = 0u;
    {
      // struct state::codec_state /* final */ {
      //   union {
      //     struct state::bocu1    bocu1;   // ->> Decoder; Encoder
      //     struct state::iso2022  iso2022; // ->> Decoder; Encoder
      //     struct state::unicode  scalars; // ->> Decoder
      //     struct state::scsu     scsu;    // ->> Decoder; Encoder
      //     struct state::utf7     utf7;    // ->> Decoder; Encoder
      //     union  state::utf16    utf16;   // ->> Decoder
      //   };
      // };
      struct state::bocu1   bocu1      = {};
      struct state::iso2022 iso2022    = {};
      struct state::scsu    scsu       = {};
      unsigned char         nextStatus = state.status;

      if (STRATEGY_FORMAT_BOCU_1 == strategy) bocu1 = state.decoder.bocu1;
      else if (STRATEGY_FORMAT_SCSU == strategy) scsu = state.decoder.scsu;
      else if (STRATEGY_FORMAT_ISO_2022_CN == strategy or STRATEGY_FORMAT_ISO_2022_CN_EXT == strategy or
               STRATEGY_FORMAT_ISO_2022_JP == strategy or STRATEGY_FORMAT_ISO_2022_JP_2 == strategy or
               STRATEGY_FORMAT_ISO_2022_KR == strategy) iso2022 = state.decoder.iso2022;
      ::uint_least32_t unicode = 0u;
      ::std::size_t width = 1u;
      bool producesCharacter = true;
      struct unicode::multibyte const* entries = NULL;
      ::std::size_t entryCount = 0u;
      ::uint_least32_t key = 0u;

      do {
        // UPDATE (Lapys) -> If decoding is extended to arbitrary stream chunking, retain incomplete escape/lead sequences for the next chunk instead of classifying every partial sequence as malformed.
        if (0u == length) { result = state::MALFORMED; break; }

        if (STRATEGY_FORMAT_BOCU_1 == strategy) {
          enum { TRAILS = 243, POSITIVE_2 = 63 + 43 * TRAILS, NEGATIVE_2 = -64 - 43 * TRAILS,
                 POSITIVE_3 = POSITIVE_2 + 3 * TRAILS * TRAILS, NEGATIVE_3 = NEGATIVE_2 - 3 * TRAILS * TRAILS };
          static unsigned char const special[] = {0x01u, 0x02u, 0x03u, 0x04u, 0x05u, 0x06u, 0x10u, 0x11u, 0x12u, 0x13u, 0x14u, 0x15u, 0x16u, 0x17u, 0x18u, 0x19u, 0x1Cu, 0x1Du, 0x1Eu, 0x1Fu};
          ::int_least32_t difference = 0;
          unsigned char const lead = text[0];
          unsigned trails = 0u;

          if (lead <= 0x20u) {
            unicode = lead;
            if (0x20u != lead) bocu1.previous = 0x40u;
          } else if (0xFFu == lead) {
            bocu1.previous = 0x40u;
            producesCharacter = false;
          } else {
            if (lead >= 0x50u and lead <= 0xCFu) difference = static_cast< ::int_least32_t>(lead) - 0x90;
            else if (lead >= 0xD0u and lead <= 0xFAu) { trails = 1u; difference = (lead - 0xD0) * TRAILS + 64; }
            else if (lead >= 0xFBu and lead <= 0xFDu) { trails = 2u; difference = (lead - 0xFB) * TRAILS * TRAILS + POSITIVE_2 + 1; }
            else if (0xFEu == lead) { trails = 3u; difference = POSITIVE_3 + 1; }
            else if (lead >= 0x25u and lead <= 0x4Fu) { trails = 1u; difference = (lead - 0x50) * TRAILS - 64; }
            else if (lead >= 0x22u and lead <= 0x24u) { trails = 2u; difference = (lead - 0x25) * TRAILS * TRAILS + NEGATIVE_2; }
            else if (0x21u == lead) { trails = 3u; difference = NEGATIVE_3 - TRAILS * TRAILS * TRAILS; }
            else { result = state::MALFORMED; break; }

            if (length < 1u + trails) { result = state::MALFORMED; break; }
            for (unsigned index = 0u; index != trails; ++index) {
              ::int_least32_t trail = -1;
              unsigned char const byte = text[index + 1u];
              if (byte >= 0x21u) trail = byte - 0x0Du;
              else for (unsigned position = 0u; position != sizeof special; ++position)
                if (special[position] == byte) { trail = static_cast< ::int_least32_t>(position); break; }
              if (trail < 0 or trail >= TRAILS) { result = state::MALFORMED; break; }
              difference += trail * (index + 1u == trails ? 1 : index + 2u == trails ? TRAILS : TRAILS * TRAILS);
            }
            if (result >= state::UNSUPPORTED) break;
            width += trails;
            ::int_least32_t const candidate = static_cast< ::int_least32_t>(bocu1.previous) + difference;
            if (candidate < 0 or candidate > 0x10FFFF or (candidate >= 0xD800 and candidate <= 0xDFFF)) { result = state::MALFORMED; break; }
            unicode = static_cast< ::uint_least32_t>(candidate);
            if (unicode >= 0x3040u and unicode <= 0x309Fu) bocu1.previous = 0x3070u;
            else if (unicode >= 0x4E00u and unicode <= 0x9FA5u) bocu1.previous = 0x4E00u + static_cast< ::uint_least32_t>(-NEGATIVE_2);
            else if (unicode >= 0xAC00u and unicode <= 0xD7A3u) bocu1.previous = (0xAC00u + 0xD7A3u) / 2u;
            else bocu1.previous = (unicode & ~static_cast< ::uint_least32_t>(0x7Fu)) + 0x40u;
          }
        }
        // UPDATE (Lapys) -> Complete an SCSU command-by-command repertoire audit (quoted characters, dynamic-window definitions, Unicode mode, supplementary planes) including every valid window index.
        else if (STRATEGY_FORMAT_SCSU == strategy) {
          static ::uint_least32_t const staticWindows[] = {0x0000u, 0x0080u, 0x0100u, 0x0300u, 0x2000u, 0x2080u, 0x2100u, 0x3000u};
          unsigned char const command = text[0];
          bool const unicodeMode = 0u != (nextStatus & state::SCSU_UNICODE);
          bool defineWindow = false;
          bool extended = false;
          unsigned window = 0u;

          if (unicodeMode) {
            if (command >= 0xE0u and command <= 0xE7u) {
              window = command - 0xE0u;
              scsu.index = static_cast<unsigned char>(window);
              nextStatus &= static_cast<unsigned char>((state::ISO_2022_G1_DESIGNATED | state::ISO_2022_G2_DESIGNATED | state::ISO_2022_G3_DESIGNATED | state::ISO_2022_SHIFTED | state::SCSU_UNICODE) ^ state::SCSU_UNICODE);
              producesCharacter = false;
            } else if (command >= 0xE8u and command <= 0xEFu) {
              window = command - 0xE8u; width = 2u; defineWindow = true;
            } else if (0xF1u == command) { width = 3u; extended = true; }
            else if (0xF0u == command) { width = 3u; if (length >= width) unicode = (static_cast< ::uint_least32_t>(text[1]) << 8u) | text[2]; }
            else if (0xF2u == command) { result = state::MALFORMED; break; }
            else {
              width = 2u;
              if (length >= width) unicode = (static_cast< ::uint_least32_t>(command) << 8u) | text[1];
              if (unicode >= 0xD800u and unicode <= 0xDBFFu) {
                width = 4u;
                if (length >= width) {
                  ::uint_least32_t const low = (static_cast< ::uint_least32_t>(text[2]) << 8u) | text[3];
                  if (low < 0xDC00u or low > 0xDFFFu) { result = state::MALFORMED; break; }
                  unicode = 0x10000u + ((unicode - 0xD800u) << 10u) + (low - 0xDC00u);
                }
              }
            }
          } else {
            if (command == 0u or command == 0x09u or command == 0x0Au or command == 0x0Du or (command >= 0x20u and command <= 0x7Fu)) unicode = command;
            else if (command >= 0x80u) unicode = scsu.windows[scsu.index] + command - 0x80u;
            else if (command >= 0x01u and command <= 0x08u) {
              width = 2u;
              if (length >= width) unicode = text[1] >= 0x80u ? scsu.windows[command - 1u] + text[1] - 0x80u : staticWindows[command - 1u] + text[1];
            } else if (command == 0x0Bu) { width = 3u; extended = true; }
            else if (command == 0x0Eu) { width = 3u; if (length >= width) unicode = (static_cast< ::uint_least32_t>(text[1]) << 8u) | text[2]; }
            else if (command == 0x0Fu) { producesCharacter = false; nextStatus |= state::SCSU_UNICODE; }
            else if (command >= 0x10u and command <= 0x17u) {
              producesCharacter = false; scsu.index = static_cast<unsigned char>(command - 0x10u);
            } else if (command >= 0x18u and command <= 0x1Fu) {
              width = 2u; defineWindow = true; window = command - 0x18u;
            } else { result = state::MALFORMED; break; }
          }

          if (length < width) { result = state::MALFORMED; break; }
          if (defineWindow) {
            unsigned char const index = text[1];
            ::uint_least32_t offset = 0u;
            if (index >= 0x01u and index <= 0x67u) offset = static_cast< ::uint_least32_t>(index) * 0x80u;
            else if (index >= 0x68u and index <= 0xA7u) offset = static_cast< ::uint_least32_t>(index) * 0x80u + 0xAC00u;
            else if (index >= 0xF9u) {
              static ::uint_least32_t const special[] = {0x00C0u, 0x0250u, 0x0370u, 0x0530u, 0x3040u, 0x30A0u, 0xFF60u};
              offset = special[index - 0xF9u];
            } else { result = state::MALFORMED; break; }
            scsu.windows[window] = offset;
            scsu.index = static_cast<unsigned char>(window);
            nextStatus &= static_cast<unsigned char>((state::ISO_2022_G1_DESIGNATED | state::ISO_2022_G2_DESIGNATED | state::ISO_2022_G3_DESIGNATED | state::ISO_2022_SHIFTED | state::SCSU_UNICODE) ^ state::SCSU_UNICODE);
            producesCharacter = false;
          }
          if (extended) {
            unsigned const header = text[1];
            window = header >> 5u;
            scsu.windows[window] = 0x10000u + (((header & 0x1Fu) << 8u) | text[2]) * 0x80u;
            scsu.index = static_cast<unsigned char>(window);
            nextStatus &= static_cast<unsigned char>((state::ISO_2022_G1_DESIGNATED | state::ISO_2022_G2_DESIGNATED | state::ISO_2022_G3_DESIGNATED | state::ISO_2022_SHIFTED | state::SCSU_UNICODE) ^ state::SCSU_UNICODE);
            producesCharacter = false;
          }
          if (producesCharacter and unicode >= 0xD800u and unicode <= 0xDFFFu) { result = state::MALFORMED; break; }
        }
        else {
          unsigned char const lead = text[0];
          bool const shifted = 0u != (nextStatus & state::ISO_2022_SHIFTED);
          unsigned char designation = 0u;
          bool pair = false;

          if (STRATEGY_FORMAT_ISO_2022_CN == strategy or STRATEGY_FORMAT_ISO_2022_CN_EXT == strategy or
              STRATEGY_FORMAT_ISO_2022_JP == strategy or STRATEGY_FORMAT_ISO_2022_JP_2 == strategy or
              STRATEGY_FORMAT_ISO_2022_KR == strategy) designation = iso2022.designations[0];

          if (STRATEGY_FORMAT_HZ_GB_2312 == strategy) {
            if ('~' == lead) {
              if (length < 2u) { result = state::MALFORMED; break; }
              width = 2u;
              if ('{' == text[1]) { nextStatus |= state::ISO_2022_SHIFTED; producesCharacter = false; }
              else if ('}' == text[1]) { nextStatus &= static_cast<unsigned char>((state::ISO_2022_G1_DESIGNATED | state::ISO_2022_G2_DESIGNATED | state::ISO_2022_G3_DESIGNATED | state::ISO_2022_SHIFTED | state::SCSU_UNICODE) ^ state::ISO_2022_SHIFTED); producesCharacter = false; }
              else if ('~' == text[1]) unicode = '~';
              else if ('\n' == text[1]) producesCharacter = false;
              else if ('\r' == text[1] and length >= 3u and '\n' == text[2]) { width = 3u; producesCharacter = false; }
              else { result = state::MALFORMED; break; }
            } else if (shifted) { pair = true; entries = unicode::multibyte::GB2312; entryCount = sizeof unicode::multibyte::GB2312 / sizeof(struct unicode::multibyte); }
            else if (lead < 0x80u) unicode = lead;
            else { result = state::MALFORMED; break; }
          }
          else if (STRATEGY_FORMAT_KOI7_SWITCHED == strategy) {
            if (0x0Eu == lead or 0x0Fu == lead) {
              nextStatus = 0x0Eu == lead ? nextStatus | state::ISO_2022_SHIFTED : nextStatus & static_cast<unsigned char>((state::ISO_2022_G1_DESIGNATED | state::ISO_2022_G2_DESIGNATED | state::ISO_2022_G3_DESIGNATED | state::ISO_2022_SHIFTED | state::SCSU_UNICODE) ^ state::ISO_2022_SHIFTED);
              producesCharacter = false;
            } else if (lead >= 0x80u) { result = state::MALFORMED; break; }
            else if (shifted and lead >= 0x20u) {
              ::uint_least16_t const candidate = unicode::byte::KOI8_R[lead];
              if (candidate == 0xFFFFu) { result = state::MALFORMED; break; }
              unicode = candidate;
            } else unicode = lead;
          }
          // UPDATE (Lapys) -> Extend ISO-2022 variant-specific escape designations and graphic sets (notably CP50220/JIS_ENCODING/CN-EXT), validating each against its registered repertoire.
          else if (0x1Bu == lead) {
            if (length < 3u) { result = state::MALFORMED; break; }
            producesCharacter = false;
            width = 3u;
            if (STRATEGY_FORMAT_ISO_2022_JP == strategy or STRATEGY_FORMAT_ISO_2022_JP_2 == strategy) {
              if ('(' == text[1]) {
                if ('B' == text[2]) designation = 0u;
                else if ('J' == text[2]) designation = 6u;
                else if ('I' == text[2] and format::CP50220 == encoding) designation = 5u;
                else { result = state::MALFORMED; break; }
                iso2022.designations[0] = designation;
              } else if ('$' == text[1]) {
                if ('@' == text[2]) designation = 7u; // ->> JIS C 6226:1978
                else if ('B' == text[2]) designation = 1u; // ->> JIS X 0208:1983
                else if ('A' == text[2] and STRATEGY_FORMAT_ISO_2022_JP_2 == strategy) designation = 3u;
                else if ('(' == text[2] and length >= 4u and STRATEGY_FORMAT_ISO_2022_JP_2 == strategy) {
                  width = 4u;
                  if ('D' == text[3]) designation = 2u;
                  else if ('C' == text[3]) designation = 4u;
                  else { result = state::MALFORMED; break; }
                } else { result = state::MALFORMED; break; }
                iso2022.designations[0] = designation;
              } else if ('.' == text[1] and STRATEGY_FORMAT_ISO_2022_JP_2 == strategy) {
                if ('A' != text[2] and 'F' != text[2]) { result = state::MALFORMED; break; }
                iso2022.designations[2] = text[2];
              } else if ('N' == text[1] and STRATEGY_FORMAT_ISO_2022_JP_2 == strategy and 0u != iso2022.designations[2]) {
                if (text[2] < 0x20u or text[2] > 0x7Fu) { result = state::MALFORMED; break; }
                producesCharacter = true;
                if ('A' == iso2022.designations[2]) unicode = 0x80u + text[2];
                else unicode = unicode::byte::ISO_8859_7_1987[text[2]];
                if (0xFFFFu == unicode) { result = state::MALFORMED; break; }
              } else { result = state::MALFORMED; break; }
            } else if (STRATEGY_FORMAT_ISO_2022_KR == strategy) {
              if (length < 4u or '$' != text[1] or ')' != text[2] or 'C' != text[3]) { result = state::MALFORMED; break; }
              iso2022.designations[1] = 'C'; width = 4u;
            } else {
              if ('N' == text[1] or 'O' == text[1]) {
                if (length < 4u) { result = state::MALFORMED; break; }
                designation = 'N' == text[1] ? iso2022.designations[2] : iso2022.designations[3];
                if (0u == designation) { result = state::MALFORMED; break; }
                if (text[2] < 0x21u or text[2] > 0x7Eu or text[3] < 0x21u or text[3] > 0x7Eu) { result = state::MALFORMED; break; }
                pair = true; width = 4u; producesCharacter = true;
              } else {
                if (length < 4u or '$' != text[1]) { result = state::MALFORMED; break; }
                width = 4u;
                if (')' == text[2] and ('A' == text[3] or 'G' == text[3] or (STRATEGY_FORMAT_ISO_2022_CN_EXT == strategy and 'E' == text[3]))) iso2022.designations[1] = text[3];
                else if ('*' == text[2] and 'H' == text[3]) iso2022.designations[2] = text[3];
                else if ('+' == text[2] and STRATEGY_FORMAT_ISO_2022_CN_EXT == strategy and text[3] >= 'I' and text[3] <= 'M') iso2022.designations[3] = text[3];
                else { result = state::MALFORMED; break; }
              }
            }
          } else if (0x0Eu == lead or 0x0Fu == lead) {
            if (STRATEGY_FORMAT_ISO_2022_JP == strategy or STRATEGY_FORMAT_ISO_2022_JP_2 == strategy) { result = state::MALFORMED; break; }
            if (0x0Eu == lead and 0u == iso2022.designations[1]) { result = state::MALFORMED; break; }
            nextStatus = 0x0Eu == lead ? nextStatus | state::ISO_2022_SHIFTED : nextStatus & static_cast<unsigned char>((state::ISO_2022_G1_DESIGNATED | state::ISO_2022_G2_DESIGNATED | state::ISO_2022_G3_DESIGNATED | state::ISO_2022_SHIFTED | state::SCSU_UNICODE) ^ state::ISO_2022_SHIFTED);
            producesCharacter = false;
          } else if (lead >= 0x80u) { result = state::MALFORMED; break; }
          else if (lead < 0x20u or 0x7Fu == lead) unicode = lead;
          else if (STRATEGY_FORMAT_ISO_2022_JP == strategy or STRATEGY_FORMAT_ISO_2022_JP_2 == strategy) {
            if (0u == designation) unicode = lead;
            else if (6u == designation) unicode = '\\' == lead ? 0x00A5u : '~' == lead ? 0x203Eu : lead;
            else if (5u == designation) {
              if (lead < 0x21u or lead > 0x5Fu) { result = state::MALFORMED; break; }
              unicode = 0xFF61u + lead - 0x21u;
            } else pair = true;
          } else if (shifted) {
            if (0u == iso2022.designations[1]) { result = state::MALFORMED; break; }
            designation = iso2022.designations[1]; pair = true;
          } else unicode = lead;

          if (pair) {
            unsigned char const first = width == 4u ? text[2] : text[0];
            unsigned char const second = width == 4u ? text[3] : (length >= 2u ? text[1] : 0u);
            if (width != 4u) width = 2u;
            if (length < width or first < 0x21u or first > 0x7Eu or second < 0x21u or second > 0x7Eu) { result = state::MALFORMED; break; }
            key = (static_cast< ::uint_least32_t>(first + 0x80u) << 8u) | (second + 0x80u);
            if (STRATEGY_FORMAT_ISO_2022_JP == strategy or STRATEGY_FORMAT_ISO_2022_JP_2 == strategy) {
              if (1u == designation or 2u == designation or 7u == designation) {
                entries = 7u == designation ? unicode::multibyte::JIS_C6226_1978 : unicode::multibyte::EUC_JP;
                entryCount = 7u == designation ? sizeof unicode::multibyte::JIS_C6226_1978 / sizeof(struct unicode::multibyte) : sizeof unicode::multibyte::EUC_JP / sizeof(struct unicode::multibyte);
                if (2u == designation) key |= 0x8F0000u;
              } else if (3u == designation) { entries = unicode::multibyte::GB2312; entryCount = sizeof unicode::multibyte::GB2312 / sizeof(struct unicode::multibyte); }
              else if (4u == designation) { entries = unicode::multibyte::EUC_KR; entryCount = sizeof unicode::multibyte::EUC_KR / sizeof(struct unicode::multibyte); }
              else { result = state::MALFORMED; break; }
            } else if (STRATEGY_FORMAT_ISO_2022_KR == strategy) { entries = unicode::multibyte::EUC_KR; entryCount = sizeof unicode::multibyte::EUC_KR / sizeof(struct unicode::multibyte); }
            else if (STRATEGY_FORMAT_HZ_GB_2312 == strategy or 'A' == designation) { entries = unicode::multibyte::GB2312; entryCount = sizeof unicode::multibyte::GB2312 / sizeof(struct unicode::multibyte); }
            else if ('E' == designation) { entries = unicode::multibyte::ISO_2022_CN_E; entryCount = sizeof unicode::multibyte::ISO_2022_CN_E / sizeof(struct unicode::multibyte); }
            else {
              entries = unicode::multibyte::EUC_TW; entryCount = sizeof unicode::multibyte::EUC_TW / sizeof(struct unicode::multibyte);
              unsigned plane = 0u;
              if ('G' == designation) plane = 1u;
              else if ('H' == designation) plane = 2u;
              else if (designation >= 'I' and designation <= 'M') plane = 3u + designation - 'I';
              else { result = state::MALFORMED; break; }
              if (plane >= 2u) key |= 0x8E000000u | ((0xA0u + plane) << 16u);
            }
            ::std::size_t beginIndex = 0u, endIndex = entryCount;
            while (beginIndex < endIndex) {
              ::std::size_t const midpoint = beginIndex + (endIndex - beginIndex) / 2u;
              if (entries[midpoint].sequence < key) beginIndex = midpoint + 1u;
              else endIndex = midpoint;
            }
            if (beginIndex == entryCount or entries[beginIndex].sequence != key) { result = state::MALFORMED; break; }
            unicode = entries[beginIndex].scalar;
          }
        }

        // UPDATE (Lapys) -> Preserve valid stateful control sequences even when a subsequent scalar is unassigned; distinguish invalid grammar from a valid but unmapped graphic.
        if (STRATEGY_FORMAT_BOCU_1 == strategy) state.decoder.bocu1 = bocu1;
        else if (STRATEGY_FORMAT_SCSU == strategy) state.decoder.scsu = scsu;
        else if (STRATEGY_FORMAT_ISO_2022_CN == strategy or STRATEGY_FORMAT_ISO_2022_CN_EXT == strategy or
                 STRATEGY_FORMAT_ISO_2022_JP == strategy or STRATEGY_FORMAT_ISO_2022_JP_2 == strategy or
                 STRATEGY_FORMAT_ISO_2022_KR == strategy) state.decoder.iso2022 = iso2022;
        state.status = static_cast<unsigned char>(nextStatus & (state::ISO_2022_G1_DESIGNATED | state::ISO_2022_G2_DESIGNATED | state::ISO_2022_G3_DESIGNATED | state::ISO_2022_SHIFTED | state::SCSU_UNICODE));
        state.decoder.unicode = unicode;
        state.decoder.characterCount = producesCharacter ? 1u : 0u;
        state.decoder.invalidCount = 0u;
        state.decoder.offset += width;
        result = width;
      } while (false);
    }
    if (result >= state::UNSUPPORTED) {
      state.decoder.characterCount = 0u;
      state.decoder.invalidCount = 1u; // ->> Preserve subsequent bytes for resynchronisation.
    }
    return result;
  }

  if (0u == length)
  return state::MALFORMED;

  // ...
  while (width != length and width != 6u) // --> format::maximum<encoding>::value
  if (text[width++] > 0xFFu) {
    invalid = state::MALFORMED;
    goto done;
  }

  // ... ->> Byte Order Mark (optional)
  if ((STRATEGY_FORMAT_UTF_7 == strategy or STRATEGY_FORMAT_UTF_8 == strategy or STRATEGY_FORMAT_UTF_16 == strategy or STRATEGY_FORMAT_UTF_32 == strategy) and 0u == state.decoder.offset) {
    struct /* final */ {
      unsigned char                                              (all[2])[5]; // ->> UTF-7 BOM is five octets (maximum signature length)
      unsigned char                                               count : 2;
      unsigned char const                                         width : 3;
      struct /* final */ { unsigned char *big, *little, *mixed; } endian;
    } sequences = {{}, 0u, static_cast<unsigned char>(bom(encoding, NULL, 0u, endianness)), {NULL, NULL, NULL}};

    // ... --> state = {…};
    if (length >= sequences.width) {
      switch (strategy) {
        case STRATEGY_FORMAT_UTF_7: {
          unsigned char const sequence[] = {'+', '/', 'v', '8', '-'};

          sequences.count        = 1u;
          sequences.endian.mixed = static_cast<unsigned char*>(::std::memcpy(*sequences.all, sequence, sequences.width));
        } break;

        case STRATEGY_FORMAT_UTF_8: {
          unsigned char const sequence[] = {0xEFu, 0xBBu, 0xBFu};

          sequences.count        = 1u;
          sequences.endian.mixed = static_cast<unsigned char*>(::std::memcpy(*sequences.all, sequence, sequences.width));
        } break;

        case STRATEGY_FORMAT_UTF_16: {
          struct /* final */ { unsigned char big[2], little[2]; } const endian = {{0xFEu, 0xFFu}, {0xFFu, 0xFEu}};

          sequences.count         = 2u;
          sequences.endian.big    = static_cast<unsigned char*>(::std::memcpy(sequences.all[0], endian.big,    sequences.width));
          sequences.endian.little = static_cast<unsigned char*>(::std::memcpy(sequences.all[1], endian.little, sequences.width));
        } break;

        case STRATEGY_FORMAT_UTF_32: {
          struct /* final */ { unsigned char big[4], little[4]; } const endian = {{0x00u, 0x00u, 0xFEu, 0xFFu}, {0xFFu, 0xFEu, 0x00u, 0x00u}};

          sequences.count         = 2u;
          sequences.endian.big    = static_cast<unsigned char*>(::std::memcpy(sequences.all[0], endian.big,    sequences.width));
          sequences.endian.little = static_cast<unsigned char*>(::std::memcpy(sequences.all[1], endian.little, sequences.width));
        } break;

        default:;
      }

      for (::std::size_t index = 0u; index != sequences.count; ++index)
      if (0 == ::std::memcmp(sequences.all[index], text, sequences.width)) {
        state.decoder.characterCount = 0u;
        state.endianness     = NULL != sequences.endian.mixed ? state.endianness : sequences.all[index] == sequences.endian.big ? ENDIAN_BIG : ENDIAN_LITTLE;
        state.decoder.invalidCount   = 0u;
        state.decoder.offset        += sequences.width;

        return sequences.width;
      }
    }
  }

  // ...
  state.decoder.characterCount = 1u;
  width                = 1u;

  switch (strategy) {
    /* ->> Stateless strategies */
    case STRATEGY_BYTE:                               /* Do nothing… */                                    goto done;
    case STRATEGY_BYTE_SEPTET: if (text[0] < 0x80u) { /* Do nothing… */ } else invalid = state::MALFORMED; goto done;

    case STRATEGY_DOUBLE_94: /* ->> ISO 2022 94-character graphic sets use byte positions 0x21–0x7E, so only validate lookahead bytes after determining they belong to this character */ {
      if (length < 2u or (text[0] < 0x21u or text[0] > 0x7Eu) or (text[1] < 0x21u or text[1] > 0x7Eu)) invalid = state::MALFORMED;
      else                                                                                             width   = 2u;
    } goto done;

    case STRATEGY_FORMAT_BIG5: {
      if      (text[0] < 0x80u)                                                                                                                         { /* Do nothing… */ }
      else if (length  < 2u or (text[0] < 0x81u or text[0] > 0xFEu) or ((text[1] < 0x40u or text[1] > 0x7Eu) and (text[1] < 0xA1u or text[1] > 0xFEu))) invalid = state::MALFORMED;
      else                                                                                                                                              width   = 2u;
    } goto done;

    case STRATEGY_FORMAT_CESU_8: case STRATEGY_FORMAT_UTF_8: {
      if      (text[0] < 0x80u)                    { /* Do nothing… */ }
      else if (text[0] < 0xC2u or text[0] > 0xF4u) invalid = text[0] == 0xC0u or text[0] == 0xC1u ? state::OVERENCODED : state::MALFORMED;
      else {
        if      (text[0] <= 0xDFu)                  width = 2u;
        else if (text[0] <= 0xEFu)                  width = 3u;
        else if (STRATEGY_FORMAT_UTF_8 == strategy) width = 4u;
        else                                      { invalid = state::MALFORMED; goto done; }

        if      ((width >  length))                                                                                                                                     { invalid = state::MALFORMED;   width = length; }
        else if ((width >= 2u and (text[1] > 0xFFu))          or (width >= 3u and (text[2] > 0xFFu))          or (width == 4u and (text[3] > 0xFFu)))                   { invalid = state::MALFORMED;   width = width; }
        else if ((width >= 2u and (text[1] & 0xC0u) != 0x80u) or (width >= 3u and (text[2] & 0xC0u) != 0x80u) or (width == 4u and (text[3] & 0xC0u) != 0x80u))          { invalid = state::MALFORMED;   width = 1u; }
        else if ((text[0] == 0xE0u and text[1] <  0xA0u) or (text[0] == 0xF0u and text[1] < 0x90u))                                                                     { invalid = state::OVERENCODED; width = width; }
        else if ((text[0] == 0xF4u and text[1] >  0x8Fu))                                                                                                               { invalid = state::MALFORMED;   width = 4u; }
        else if ((text[0] == 0xEDu and text[1] >= 0xA0u) and STRATEGY_FORMAT_UTF_8 == strategy)                                                                         { invalid = state::MALFORMED;   width = 3u; }
        else if ((text[0] == 0xEDu and text[1] >= 0xB0u))                                                                                                               { invalid = state::MALFORMED;   width = 3u; }     // ->> Isolated low surrogate
        else if ((text[0] == 0xEDu and text[1] >= 0xA0u) and length < 6u)                                                                                               { invalid = state::MALFORMED;   width = length; } // ->> CESU-8’s surrogate pair encodes one supplementary character in 6 bytes
        else if ((text[0] == 0xEDu and text[1] >= 0xA0u) and (text[3] != 0xEDu or text[4] < 0xB0u or text[4] > 0xBFu or text[5] > 0xFFu or (text[5] & 0xC0u) != 0x80u)) { invalid = state::MALFORMED;   width = width; }
        else if ((text[0] == 0xEDu and text[1] >= 0xA0u))                                                                                                               { invalid = invalid;            width = 6u; }
      }
    } goto done;

    case STRATEGY_FORMAT_GB18030_2005: case STRATEGY_FORMAT_GB18030_2022: case STRATEGY_FORMAT_GBK: {
      if      (text[0] <= 0x80u)                                                                                                                                                                             { /* ->> ASCII or single-byte Euro */ }
      else if (length  <  2u    or  (text[0] <  0x81u or  text[0] >  0xFEu))                                                                                                                                 { invalid = state::MALFORMED; width = 1u; }
      else if (text[1] != 0x7Fu and (text[1] >= 0x40u and text[1] <= 0xFEu))                                                                                                                                 { invalid = invalid;          width = 2u; }
      else if (length  <  4u    and (text[1] >= 0x30u and text[1] <= 0x39u)                                                                                         and (STRATEGY_FORMAT_GB18030_2005 == strategy or STRATEGY_FORMAT_GB18030_2022 == strategy)) { invalid = state::MALFORMED; width = length; }
      else if (length  >= 4u    and (text[1] >= 0x30u and text[1] <= 0x39u) and (text[2] >= 0x81u and text[2] <= 0xFEu) and (text[3] >= 0x30u and text[3] <= 0x39u) and (STRATEGY_FORMAT_GB18030_2005 == strategy or STRATEGY_FORMAT_GB18030_2022 == strategy)) { invalid = invalid;          width = 4u; }
      else                                                                                                                                                                                                   { invalid = state::MALFORMED; width = width; }
    } goto done;

    case STRATEGY_FORMAT_JOHAB: /* ->> ASCII, Hangul 0x84–0xD3 with 0x41–7E or 0x81–0xFE trails, or Hanja (and symbols) 0xD9–0xDE or 0xE0–0xF9 with 0x31–0x7E or 0x91–0xFE trails */ {
      if      ((text[0] <  0x80u))                                                                 { /* Do nothing… */ }
      else if ((length  <  2u))                                                                    { invalid = state::MALFORMED;                                                                                                width = length; }
      else if ((text[0] >= 0x84u and text[0] <= 0xD3u))                                            { invalid = (text[1] >= 0x41u and text[1] <= 0x7Eu) or (text[1] >= 0x81u and text[1] <= 0xFEu) ? invalid : state::MALFORMED; width = 2u; }
      else if ((text[0] >= 0xD9u and text[0] <= 0xDEu) or (text[0] >= 0xE0u and text[0] <= 0xF9u)) { invalid = (text[1] >= 0x31u and text[1] <= 0x7Eu) or (text[1] >= 0x91u and text[1] <= 0xFEu) ? invalid : state::MALFORMED; width = 2u; }
      else                                                                                         { invalid = state::MALFORMED;                                                                                                width = 2u; }
    } goto done;

    case STRATEGY_FORMAT_EUC_JP: {
      if      (text[0] <  0x80u)                                                                                                   { /* Do nothing… */ }
      else if (text[0] == 0x8Eu and (length < 2u or (text[1] < 0xA1u or text[1] > 0xDFu)))                                         { invalid = state::MALFORMED; width = width; }
      else if (text[0] == 0x8Eu)                                                                                                   { invalid = invalid;          width = 2u; }
      else if (text[0] == 0x8Fu and (length < 3u or (text[1] < 0xA1u or text[1] > 0xFEu) or (text[2] < 0xA1u or text[2] > 0xFEu))) { invalid = state::MALFORMED; width = width; }
      else if (text[0] == 0x8Fu)                                                                                                   { invalid = invalid;          width = 3u; }
      else if (length < 2u or (text[0] < 0xA1u or text[0] > 0xFEu) or (text[1] < 0xA1u or text[1] > 0xFEu))                        { invalid = state::MALFORMED; width = width; }
      else                                                                                                                         { invalid = invalid;          width = 2u; }
    } goto done;

    case STRATEGY_FORMAT_EUC_KR: case STRATEGY_FORMAT_GB2312: /* ->> EUC 94-character columns/ rows use 0xA1–0xFE */ {
      if      (text[0] < 0x80u)                                                                              { /* Do nothing… */ }
      else if (length  < 2u or (text[0] < 0xA1u or text[0] > 0xFEu) or (text[1] < 0xA1u or text[1] > 0xFEu)) invalid = state::MALFORMED;
      else                                                                                                   width   = 2u;
    } goto done;

    case STRATEGY_FORMAT_EUC_TW: /* ->> ASCII is one byte, CNS plane 1 is two bytes, and SS2 8E with 0xA1–0xB0 (and a CNS pair) are four bytes which covers CNS planes 1–16 */ {
      if      (text[0] <  0x80u) { /* Do nothing… */ }
      else if (text[0] == 0x8Eu) { invalid = length >= 4u and (text[1] >= 0xA1u and text[1] <= 0xB0u) and (text[2] >= 0xA1u and text[2] <= 0xFEu) and (text[3] >= 0xA1u and text[3] <= 0xFEu) ? invalid : state::MALFORMED; width = length < 4u ? length : 4u; }
      else                       { invalid = length >= 2u and (text[0] >= 0xA1u and text[0] <= 0xFEu) and (text[1] >= 0xA1u and text[1] <= 0xFEu)                                             ? invalid : state::MALFORMED; width = length < 2u ? length : 2u; }
    } goto done;

    case STRATEGY_FORMAT_SJIS: {
      if      (text[0] <= 0x80u or ((text[0] >= 0xA1u and text[0] <= 0xDFu)))                                                                                                                             { /* Do nothing… */ }
      else if (length  <  2u    or ((text[0] <  0x81u or  text[0] >  0x9Fu) and (text[0] < 0xE0u or text[0] > 0xFCu)) or ((text[1] < 0x40u or text[1] > 0x7Eu) and (text[1] < 0x80u or text[1] > 0xFCu))) invalid = state::MALFORMED;
      else                                                                                                                                                                                                width   = 2u;
    } goto done;

    case STRATEGY_FORMAT_UCS_2: case STRATEGY_FORMAT_UTF_16: case STRATEGY_FORMAT_UTF_16BE: case STRATEGY_FORMAT_UTF_16LE: /* ->> A valid BMP code unit always consumes two octets */ {
      if      (length < 2u or text[1] > 0xFFu) { invalid = state::MALFORMED; width = length < 2u ? length : 2u; }
      else if (
        ::uint_least16_t const unit = ENDIAN_BIG != endianness
        ? (text[0] << (8u * 0u)) | (text[1] << (8u * 1u))
        : (text[0] << (8u * 1u)) | (text[1] << (8u * 0u))
      ) {
        if      (STRATEGY_FORMAT_UCS_2 == strategy)                                              { invalid = unit < 0xD800u or unit > 0xDFFFu ? invalid : state::MALFORMED; width = length < 2u ? length : 2u; }
        else if ((unit >= 0xDC00u and unit <= 0xDFFFu))                                          { invalid = state::MALFORMED;                                              width = length < 2u ? length : 2u; }
        else if ((unit >= 0xD800u and unit <= 0xDBFFu) and length   < 4u)                        { invalid = state::MALFORMED;                                              width = length; }
        else if ((unit >= 0xD800u and unit <= 0xDBFFu) and (text[2] > 0xFFu or text[3] > 0xFFu)) { invalid = state::MALFORMED;                                              width = length < 2u ? length : 2u; }
        else if ((unit >= 0xD800u and unit <= 0xDBFFu)) {
          ::uint_least16_t const lowSurrogate = ENDIAN_BIG != endianness ? (text[2] << 0u) | (text[3] << 8u) : (text[2] << 8u) | (text[3] << 0u);

          if (lowSurrogate < 0xDC00u or lowSurrogate > 0xDFFFu) { invalid = state::MALFORMED; width = 2u; }
          else                                                  { invalid = invalid;          width = 4u; }
        } else width = 2u;
      }   else width = 2u;
    } goto done;

    case STRATEGY_FORMAT_UCS_4: case STRATEGY_FORMAT_UTF_32: case STRATEGY_FORMAT_UTF_32BE: case STRATEGY_FORMAT_UTF_32LE: /* ->> A valid scalar always consumes four octets */ {
      if      (length < 4u or text[1] > 0xFFu or text[2] > 0xFFu or text[3] > 0xFFu) { invalid = state::MALFORMED; width = length < 4u ? length : 4u; }
      else if (
        ::uint_least32_t const value = ENDIAN_BIG != endianness
        ? (static_cast< ::uint_least32_t>(text[0]) << (8u * 0u)) | (static_cast< ::uint_least32_t>(text[1]) << (8u * 1u)) | (static_cast< ::uint_least32_t>(text[2]) << (8u * 2u)) | (static_cast< ::uint_least32_t>(text[3]) << (8u * 3u))
        : (static_cast< ::uint_least32_t>(text[0]) << (8u * 3u)) | (static_cast< ::uint_least32_t>(text[1]) << (8u * 2u)) | (static_cast< ::uint_least32_t>(text[2]) << (8u * 1u)) | (static_cast< ::uint_least32_t>(text[3]) << (8u * 0u))
      ) { if (value > 0x10FFFFu or (value >= 0xD800u and value <= 0xDFFFu)) { invalid = state::MALFORMED; width = length < 4u ? length : 4u; } else width = 4u; }
      else                                                                                                                                          width = 4u;
    } goto done;

    case STRATEGY_FORMAT_WINDOWS_949: /* ->> Unified Hangul Code extends EUC-KR: Lead 0x81–0xFE; ASCII-letter and high-byte trails (0x41–0x5A, 0x61–0x7A, and 0x81–0xFE) allow additional Hangul */ {
      if (text[0] < 0x80u) { /* Do nothing… */ }
      else                 { invalid = length >= 2u and (text[0] >= 0x81u and text[0] <= 0xFEu) and ((text[1] >= 0x41u and text[1] <= 0x5Au) or (text[1] >= 0x61u and text[1] <= 0x7Au) or (text[1] >= 0x81u and text[1] <= 0xFEu)) ? invalid : state::MALFORMED; width = length < 2u ? length : 2u; }
    } goto done;

    /* ->> Stateful strategies */
    case STRATEGY_ACCENT_PREFIX: {
      width = (
        length >= 1u and ((text[0] >= 0xC1u and text[0] <= 0xCFu)) and                                                    // ->> Non-spacing accent byte (0xC1–0xCF)
        length >= 2u and ((text[1] >= 'A'   and text[1] <= 'Z') or (text[1] >= 'a' and text[1] <= 'z') or text[1] == ' ') //       (optionally) followed by a base-letter byte
      ) ? 2u : 1u;
    } goto done;

    case STRATEGY_FORMAT_BOCU_1: {
      if (text[0] == 0xFFu) { state.decoder.characterCount = 0u; goto done; } // ->> Reset
      if (text[0] <= 0x20u) { state.decoder.characterCount = 1u; goto done; }

      width = (
        (text[0] >= 0x50u and text[0] < 0xD0u)                                            ? 1u :
        (text[0] >= 0x25u and text[0] < 0x50u) or (text[0] >= 0xD0u and text[0] <= 0xFAu) ? 2u :
        (text[0] >= 0x22u and text[0] < 0x25u) or (text[0] >= 0xFBu and text[0] <= 0xFDu) ? 3u :
        /* (text[0] == 0x21u or text[0] == 0xFEu) */                                        4u
      );

      if (length < width)                                                                    { invalid = state::MALFORMED; width = length; }
      else { for (::std::size_t index = 1u; index != width; ++index) if (0x00u == text[index]) invalid = state::MALFORMED; }
    } goto done;

    case STRATEGY_FORMAT_HZ_GB_2312: {
      if (text[0] == '~') /* ->> RFC 1843 */ {
        if (length >= 2u and text[1] <= 0x7Fu)
        switch (text[1]) {
          case '\n': state.decoder.characterCount = 0u;                                                                     width = 2u; break; // ->> Continuation: No decoded character
          case '{':  if (not status.iso2022.shifted) { state.decoder.characterCount = 0u; status.iso2022.shifted = true;  } width = 2u; break; // ->> Enter GB
          case '}':  if     (status.iso2022.shifted) { state.decoder.characterCount = 0u; status.iso2022.shifted = false; } width = 2u; break; // ->> Leave GB
          case '~':                                                                                                 width = 2u; break; // --> ~
          default: invalid = state::MALFORMED;                                                                      width = 2u;
        } else     invalid = state::MALFORMED;
      }

      else if (status.iso2022.shifted) {
        if (length < 2u or (text[0] < 0x21u or text[0] > 0x77u) or (text[1] < 0x21u or text[1] > 0x7Eu)) invalid = state::MALFORMED;
        else                                                                                             width   = 2u;
      }

      else if (text[0] > 0x7Fu)
        invalid = state::MALFORMED;
    } goto done;

    case STRATEGY_FORMAT_ISO_2022_CN: case STRATEGY_FORMAT_ISO_2022_CN_EXT:
    case STRATEGY_FORMAT_ISO_2022_JP: case STRATEGY_FORMAT_ISO_2022_JP_2:
    case STRATEGY_FORMAT_ISO_2022_KR: case STRATEGY_FORMAT_KOI7_SWITCHED: /* ->> Uses `ESC` for charset designations and SO/SI for switching */ {
      if (text[0] == 0x1Bu and STRATEGY_FORMAT_KOI7_SWITCHED != strategy) {
        state.decoder.characterCount = 0u;

        if (length < 3u) invalid = state::MALFORMED;
        else switch (strategy) {
          case STRATEGY_FORMAT_ISO_2022_CN: case STRATEGY_FORMAT_ISO_2022_CN_EXT: {
            if      (length >= 4u and text[1] == '$' and text[2] == ')'                        and (text[3] == 'A' or text[3] == 'G' or (STRATEGY_FORMAT_ISO_2022_CN_EXT == strategy and text[3] == 'E'))) { status.iso2022.g1Designated = true; width = 4u; }
            else if (length >= 4u and text[1] == '$' and text[2] == '*'                        and (text[3] == 'H'))                                                                                       { status.iso2022.g2Designated = true; width = 4u; }
            else if (length >= 4u and text[1] == '$' and text[2] == '+'                        and (text[3] >= 'I'   and text[3] <= 'M')   and STRATEGY_FORMAT_ISO_2022_CN_EXT == strategy)                { status.iso2022.g3Designated = true; width = 4u; }
            else if (length >= 4u and text[1] == 'N' and text[2] >= 0x21u and text[2] <= 0x7Eu and (text[3] >= 0x21u and text[3] <= 0x7Eu) and status.iso2022.g2Designated)                                { state.decoder.characterCount        = 1u;   width = 4u; }
            else if (length >= 4u and text[1] == 'O' and text[2] >= 0x21u and text[2] <= 0x7Eu and (text[3] >= 0x21u and text[3] <= 0x7Eu) and status.iso2022.g3Designated)                                { state.decoder.characterCount        = 1u;   width = 4u; }
            else invalid = state::MALFORMED;
          } break;

          case STRATEGY_FORMAT_ISO_2022_JP: case STRATEGY_FORMAT_ISO_2022_JP_2: {
            if      (text[1] == '(' and (text[2] == 'B' or text[2] == 'J' or (text[2] == 'I' and (STRATEGY_FORMAT_ISO_2022_JP   == strategy or format::CP50220 == encoding))))           { status.iso2022.shifted      = false; width = 3u; }
            else if (text[1] == '$' and (text[2] == '@' or text[2] == 'B' or (text[2] == 'A' and (STRATEGY_FORMAT_ISO_2022_JP_2 == strategy))))                                          { status.iso2022.shifted      = true;  width = 3u; }
            else if (text[1] == '$' and (text[2] == '(')                        and STRATEGY_FORMAT_ISO_2022_JP_2 == strategy and (length >= 4u and (text[3] == 'C' or text[3] == 'D'))) { status.iso2022.shifted      = true;  width = 4u; }
            else if (text[1] == '.' and (text[2] == 'A'   or  text[2] == 'F')   and STRATEGY_FORMAT_ISO_2022_JP_2 == strategy)                                                           { status.iso2022.g2Designated = true;  width = 3u; }
            else if (text[1] == 'N' and (text[2] >= 0x20u and text[2] <= 0x7Fu) and STRATEGY_FORMAT_ISO_2022_JP_2 == strategy and status.iso2022.g2Designated)                           { state.decoder.characterCount        = 1u;    width = 3u; }
            else invalid = state::MALFORMED;
          } break;

          case STRATEGY_FORMAT_ISO_2022_KR: {
            if (length >= 4u and text[1] == '$' and text[2] == ')' and text[3] == 'C') { status.iso2022.g1Designated = true; width = 4u; }
            else invalid = state::MALFORMED;
          } break;

          default:;
        }
      }

      else if (text[0] == 0x0Eu or text[0] == 0x0Fu) {
        if (STRATEGY_FORMAT_ISO_2022_JP != strategy and STRATEGY_FORMAT_ISO_2022_JP_2 != strategy and (STRATEGY_FORMAT_KOI7_SWITCHED == strategy or status.iso2022.g1Designated or text[0] != 0x0Eu)) {
          state.decoder.characterCount   = 0u;
          status.iso2022.shifted = text[0] == 0x0Eu;
        } else invalid = state::MALFORMED;
      }

      else if (text[0] > 0x7Fu)
        invalid = state::MALFORMED;

      else if (status.iso2022.shifted) {
        if      (length < 2u or text[0] < 0x21u or text[0] > 0x7Eu or text[1] < 0x21u or text[1] > 0x7Eu) { if (STRATEGY_FORMAT_KOI7_SWITCHED == strategy) width = 1u; else invalid = state::MALFORMED; } // ->> KOI7 still represents a single 7-bit character after a shift
        else if (STRATEGY_FORMAT_KOI7_SWITCHED != strategy)                                                                                                width = 2u;
      }
    } goto done;

    case STRATEGY_FORMAT_SCSU: /* ->> UTR #6: SCSU commands switch modes; Unicode mode carries big-endian UTF-16 code units, including surrogate pairs */ {
      if          (status.scsu.unicoded and (text[0] == 0xF2u))                                                                                                          { invalid = state::MALFORMED; width = width; }
      else if     (status.scsu.unicoded and (text[0] == 0xF0u))                                                                                                          { invalid = invalid;          width = 3u; state.decoder.characterCount = 1u; status.scsu.unicoded = true;  } // ->> UQU: Quote a character
      else if     (status.scsu.unicoded and (text[0] == 0xF1u))                                                                                                          { invalid = invalid;          width = 3u; state.decoder.characterCount = 0u; status.scsu.unicoded = false; }
      else if     (status.scsu.unicoded and (text[0] >= 0xE8u and text[0] <= 0xEFu))                                                                                     { invalid = invalid;          width = 2u; state.decoder.characterCount = 0u; status.scsu.unicoded = false; }
      else if     (status.scsu.unicoded and (text[0] >= 0xE0u and text[0] <= 0xE7u))                                                                                     { invalid = invalid;          width = 1u; state.decoder.characterCount = 0u; status.scsu.unicoded = false; }
      else if     (status.scsu.unicoded and (text[0] >= 0xD8u and text[0] <= 0xDBu) and (length >= 4u and text[1] <= 0xFFu and (text[2] >= 0xDCu and text[2] <= 0xDFu))) { invalid = invalid;          width = 4u; } // ->> A UTF-16 surrogate pair occupies two big-endian code units (four octets)
      else if     (status.scsu.unicoded and ((text[0] >= 0xDCu and text[0] <= 0xDFu) or (length >= 2u and text[0] >= 0xD8u and text[0] <= 0xDBu))) { invalid = state::MALFORMED; width = 2u; }
      else if     (status.scsu.unicoded)                                                                                                                                 { invalid = invalid;          width = 2u; }
      else if (not status.scsu.unicoded and (text[0] >= 0x01u and text[0] <= 0x08u))                                                                                     { invalid = invalid;          width = 2u; state.decoder.characterCount = 1u; status.scsu.unicoded = false; } // ->> SQ0–SQ7
      else if (not status.scsu.unicoded and (text[0] == 0x0Bu))                                                                                                          { invalid = invalid;          width = 3u; state.decoder.characterCount = 0u; status.scsu.unicoded = false; } // ->> SDX: define an extended window, without producing a character
      else if (not status.scsu.unicoded and (text[0] == 0x0Eu))                                                                                                          { invalid = invalid;          width = 3u; state.decoder.characterCount = 1u; status.scsu.unicoded = false; } // ->> SQU: Quoted character
      else if (not status.scsu.unicoded and (text[0] == 0x0Fu))                                                                                                          { invalid = invalid;          width = 1u; state.decoder.characterCount = 0u; status.scsu.unicoded = true;  } //
      else if (not status.scsu.unicoded and (text[0] >= 0x10u and text[0] <= 0x17u))                                                                                     { invalid = invalid;          width = 1u; state.decoder.characterCount = 0u; status.scsu.unicoded = false; } // ->> SC0–SC7
      else if (not status.scsu.unicoded and (text[0] >= 0x18u and text[0] <= 0x1Fu))                                                                                     { invalid = invalid;          width = 2u; state.decoder.characterCount = 0u; status.scsu.unicoded = false; } // ->> SD0–SD7
      else if (not status.scsu.unicoded and (text[0] == 0x0Cu or (text[0] != 0x09u and text[0] != 0x0Au and text[0] != 0x0Du and text[0] >= 0x01u and text[0] < 0x20u)))   invalid = state::MALFORMED;

      if (length < width) {
        invalid = state::MALFORMED;
        width   = length;
      }
    } goto done;

    case STRATEGY_FORMAT_UTF_7:
    case STRATEGY_FORMAT_UTF_7_IMAP: /* ->> RFC 2152 (UTF-7) and RFC 3501 (IMAP-modified UTF-7) pack multiple UTF-16 code units in Base64 with no byte-aligned character boundaries */ {
      unsigned accumulator = 0u;
      unsigned bits        = 0u;
      unsigned pending     = 0u;

      // ...
      if (text[0] > 0x7Fu or (STRATEGY_FORMAT_UTF_7_IMAP == strategy and (text[0] < 0x20u or text[0] == 0x7Fu))) { invalid = state::MALFORMED; goto done; }
      if (text[0] != (STRATEGY_FORMAT_UTF_7_IMAP == strategy ? '&' : '+'))                                                                   { goto done; }
      if (length >= 2u and text[1] == '-')                                                                                       { width = 2u; goto done; } // ->> Literal `+` or `&`

      state.decoder.characterCount = 0u;

      while (length != width) {
        if      (text[width] == '+')                                                  accumulator = (accumulator << 6u) | 62u;
        else if (text[width] == (STRATEGY_FORMAT_UTF_7_IMAP == strategy ? ',' : '/')) accumulator = (accumulator << 6u) | 63u;
        else if (text[width] >= 'A' and text[width] <= 'Z')                           accumulator = (accumulator << 6u) | (text[width] - 'A');
        else if (text[width] >= 'a' and text[width] <= 'z')                           accumulator = (accumulator << 6u) | (text[width] - 'a' + 26);
        else if (text[width] >= '0' and text[width] <= '9')                           accumulator = (accumulator << 6u) | (text[width] - '0' + 52);
        else break;

        bits += 6u;
        width++;

        if (bits >= 16) {
          unsigned unit;

          // ...
          bits        -= 16u;
          unit         = (accumulator >> bits) & 0xFFFFu;
          accumulator &= (1u << bits) - 1u;

          if (not pending) {
            if      (unit >= 0x0020u and unit <= 0x007Eu and STRATEGY_FORMAT_UTF_7_IMAP == strategy) { invalid = state::MALFORMED; break; } // ->> Must be direct ASCII, or `&-`
            else if (unit >= 0xDC00u and unit <= 0xDFFFu)                                            { invalid = state::MALFORMED; break; }
            else if (unit >= 0xD800u and unit <= 0xDBFFu)                                            { pending = unit; }
            else                                                                                     { state.decoder.characterCount++; }
          }
          else if (not (unit >= 0xDC00u and unit <= 0xDFFFu)) { invalid = state::MALFORMED; break; }
          else                                                { pending = 0u; state.decoder.characterCount++; }
        }
      }

      if (pending or 0u == state.decoder.characterCount or width == 1u or (0u != accumulator and 0u != bits)) invalid = state::MALFORMED;
      if (STRATEGY_FORMAT_UTF_7_IMAP == strategy and (length <= width or text[width] != '-'))         invalid = state::MALFORMED; // ->> No implicit shift termination

      width += length > width and text[width] == '-';
    } goto done;

    default:;
  }

  // ...
  invalid = state::UNSUPPORTED;
  done: {
    // --> Character counts include every Unicode scalar produced by one encoded character.
    if (0u == invalid and format::TSCII == encoding) {
      ::uint_least16_t const* const sequence = unicode::byte::TSCII[text[0]];
      if (0xFFFFu == sequence[0]) invalid = state::MALFORMED;
      else {
        state.decoder.characterCount = 1u;
        for (::std::size_t index = 1u; index != 4u; ++index)
          state.decoder.characterCount += 0u != sequence[index];
      }
    }
    if (0u == invalid and format::BIG5_HKSCS == encoding and 2u == width) {
      ::uint_least32_t const key = (static_cast< ::uint_least32_t>(text[0]) << 8u) | text[1];
      if (0x8862u == key or 0x8864u == key or 0x88A3u == key or 0x88A5u == key)
        state.decoder.characterCount = 2u;
    }
    state.decoder.characterCount = invalid ? 0u : state.decoder.characterCount;
    state.endianness     = endianness;
    state.decoder.invalidCount   = invalid ? width : 0u;

    if (invalid)
    return invalid;

    state.decoder.offset += width;
    state.status  = (
      (status.iso2022.g1Designated ? static_cast<unsigned>(state::ISO_2022_G1_DESIGNATED) : 0x00u) |
      (status.iso2022.g2Designated ? static_cast<unsigned>(state::ISO_2022_G2_DESIGNATED) : 0x00u) |
      (status.iso2022.g3Designated ? static_cast<unsigned>(state::ISO_2022_G3_DESIGNATED) : 0x00u) |
      (status.iso2022.shifted      ? static_cast<unsigned>(state::ISO_2022_SHIFTED)       : 0x00u) |
      (status.scsu.unicoded        ? static_cast<unsigned>(state::SCSU_UNICODE)           : 0x00u)
    );
  }

  return width;
}

extern "C" ::std::size_t length(enum format::encoding const encoding, unsigned char const text[], enum policy const policy = static_cast<enum policy>(ENDIAN_LITTLE | (INVALID_IGNORE ^ INVALID_TERMINATE)), struct state* const lengthState = NULL) /* noexcept */ {
  typedef struct state nostate;

  enum   policy const strategy   = format::strategy(encoding);
  struct state       &state      = NULL == lengthState ? const_cast<struct state&>(static_cast<struct state const&>(nostate())) : *lengthState;
  ::std::size_t       length     = 0u;
  ::std::size_t       invalid    = static_cast< ::std::size_t>(-0);
  ::std::size_t const byteLength = bytelength(encoding, text, NULL);

  // ...
  if (byteLength >= state::UNSUPPORTED)
  return byteLength;

  state.reset(&state::decoder, encoding);

  switch (strategy) {
    case STRATEGY_FORMAT_UTF_16BE: case STRATEGY_FORMAT_UTF_32BE: state.endianness = ENDIAN_BIG;    break;
    case STRATEGY_FORMAT_UTF_16LE: case STRATEGY_FORMAT_UTF_32LE: state.endianness = ENDIAN_LITTLE; break;
    default:                                                      state.endianness = 0x00u == (policy & ENDIAN_BIG) ? ENDIAN_LITTLE : ENDIAN_BIG;
  }

  // ... ->> Byte Order Mark (optional)
  if ((STRATEGY_FORMAT_UTF_16 == strategy or STRATEGY_FORMAT_UTF_32 == strategy)) {
    struct /* final */ {
      unsigned char                                            (all[2])[4]; // ->> UTF-32 BOM is four octets (maximum signature length)
      unsigned char                                       const count : 2;
      unsigned char                                       const width : 3;
      struct /* final */ { unsigned char *big, *little; } const endian;
    } sequences = {{}, 2u, static_cast<unsigned char>(bom(encoding, NULL, 0u, state.endianness)), {sequences.all[0], sequences.all[1]}};

    // ... --> state = {…};
    if (byteLength >= sequences.width) {
      switch (strategy) {
        case STRATEGY_FORMAT_UTF_16: {
          struct /* final */ { unsigned char big[2], little[2]; } const endian = {{0xFEu, 0xFFu}, {0xFFu, 0xFEu}};

          (void) ::std::memcpy(sequences.all[0], endian.big,    sequences.width);
          (void) ::std::memcpy(sequences.all[1], endian.little, sequences.width);
        } break;

        case STRATEGY_FORMAT_UTF_32: {
          struct /* final */ { unsigned char big[4], little[4]; } const endian = {{0x00u, 0x00u, 0xFEu, 0xFFu}, {0xFFu, 0xFEu, 0x00u, 0x00u}};

          (void) ::std::memcpy(sequences.all[0], endian.big,    sequences.width);
          (void) ::std::memcpy(sequences.all[1], endian.little, sequences.width);
        } break;

        default:;
      }

      for (::std::size_t index = 0u; index != sequences.count; ++index)
      if (0 == ::std::memcmp(sequences.all[index], text, sequences.width)) {
        state.decoder.offset += sequences.width;
        state.endianness      = sequences.all[index] == sequences.endian.big ? ENDIAN_BIG : ENDIAN_LITTLE;

        break;
      }
    }
  }

  // ... ->> Number of valid characters
  while (byteLength > state.decoder.offset) {
    ::std::size_t const status = next(encoding, &text[state.decoder.offset], byteLength - state.decoder.offset, &state);
    ::std::size_t const width  = status >= state::UNSUPPORTED ? state.decoder.invalidCount : status;

    // ...
    if (status >= state::UNSUPPORTED - 0u) {
      if (state::UNSUPPORTED == status or 0x00u == (policy & INVALID_IGNORE)) {
        invalid = status;
        break;
      }

      state.decoder.offset += width ? width : 1u;
    }

    else {
      if (0u == width or byteLength < state.decoder.offset or length > state::UNSUPPORTED - state.decoder.characterCount) {
        invalid = state::INSUFFICIENT;
        break;
      }

      length += state.decoder.characterCount;
    }
  }

  // ... ->> HZ and ISO-2022 streams must leave their shifted character sets before ending
  return not invalid and (state.status & state::ISO_2022_SHIFTED) and (
    STRATEGY_FORMAT_HZ_GB_2312  == strategy or
    STRATEGY_FORMAT_ISO_2022_CN == strategy or STRATEGY_FORMAT_ISO_2022_CN_EXT == strategy or
    STRATEGY_FORMAT_ISO_2022_JP == strategy or STRATEGY_FORMAT_ISO_2022_JP_2   == strategy or
    STRATEGY_FORMAT_ISO_2022_KR == strategy
  ) ? state::MALFORMED : invalid ? invalid : length;
}

// ->> The public encode() sequence API handles TSCII and the known multi-scalar Big5-HKSCS mappings.
// ->> Encode one Unicode scalar, or finalise a persistent stream with ENCODE_FINISH.
// ->> Encode a Unicode scalar sequence, including supported multi-scalar legacy characters.
// ->> A NULL output counts bytes without changing the caller's encoder state.
// ->> ENCODE_FINISH with zero scalars closes an outstanding stateful shift.
extern "C" ::std::size_t encode(enum format::encoding const encoding, unsigned char text[], ::uint_least32_t const scalars[], ::std::size_t const scalarLength = 1u, ::std::size_t const capacity = 0u, enum policy const policy = ENDIAN_LITTLE, struct state* const encodeState = NULL) /* noexcept */ {
  struct scalar_encoder /* final */ {
    static ::std::size_t one(enum format::encoding const encoding, unsigned char text[], ::uint_least32_t const scalar, ::std::size_t const capacity, enum policy const policy, struct state* const encodeState) /* noexcept */ {
      ::uint_least32_t       accumulator = 0u;
      unsigned char          bytes[16]   = {};
      unsigned               bitCount    = 0u;
      bool                   mappingDirectly = false;
      enum policy            endianness  = 0u == (policy & ENDIAN_BIG) ? ENDIAN_LITTLE : ENDIAN_BIG;
      struct unicode::multibyte const* entries = static_cast<struct unicode::multibyte const*>(NULL);
      ::std::size_t          entryCount  = 0u;
      ::std::size_t          mappingCount = 0u;
      ::uint_least16_t const* mapping    = static_cast< ::uint_least16_t const*>(NULL);
      enum policy const      strategy    = format::strategy(encoding);
      ::std::size_t          width       = 0u;
      struct state::utf7 utf7 = {};

      if (0u != (policy & ENCODE_FINISH)) {
        if (NULL == encodeState) return 0u;
        switch (strategy) {
          case STRATEGY_FORMAT_UTF_7: case STRATEGY_FORMAT_UTF_7_IMAP: {
            struct state::utf7 const previous = encodeState -> encoder.utf7;
            char const alphabet[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
            if (0u == previous.shifted) break;
            if (0u != previous.bitCount) {
              unsigned const index = (previous.bitBuffer << (6u - previous.bitCount)) & 0x3Fu;
              bytes[width++] = static_cast<unsigned char>(STRATEGY_FORMAT_UTF_7_IMAP == strategy and 63u == index ? ',' : alphabet[index]);
            }
            bytes[width++] = '-';
          } break;

          case STRATEGY_FORMAT_HZ_GB_2312: {
            if (0u != (encodeState -> status & state::ISO_2022_SHIFTED)) { bytes[width++] = '~'; bytes[width++] = '}'; }
          } break;

          case STRATEGY_FORMAT_ISO_2022_JP: case STRATEGY_FORMAT_ISO_2022_JP_2: {
            if (0u != encodeState -> encoder.iso2022.designations[0]) {
              bytes[width++] = 0x1Bu; bytes[width++] = '('; bytes[width++] = 'B';
            }
          } break;

          case STRATEGY_FORMAT_ISO_2022_CN: case STRATEGY_FORMAT_ISO_2022_CN_EXT:
          case STRATEGY_FORMAT_ISO_2022_KR: case STRATEGY_FORMAT_KOI7_SWITCHED: {
            if (0u != (encodeState -> status & state::ISO_2022_SHIFTED)) bytes[width++] = 0x0Fu;
          } break;

          default:;
        }
        if (0u != capacity and capacity < width) return state::INSUFFICIENT;
        if (NULL != text) {
          if (0u != width) (void) ::std::memcpy(text, bytes, width);
          switch (strategy) {
            case STRATEGY_FORMAT_UTF_7: case STRATEGY_FORMAT_UTF_7_IMAP:
              encodeState -> encoder.utf7.bitBuffer = 0u;
              encodeState -> encoder.utf7.bitCount = 0u;
              encodeState -> encoder.utf7.shifted = false;
              break;
            case STRATEGY_FORMAT_ISO_2022_JP: case STRATEGY_FORMAT_ISO_2022_JP_2:
              encodeState -> encoder.iso2022.designations[0] = 0u;
              encodeState -> status &= static_cast<unsigned char>((state::ISO_2022_G1_DESIGNATED | state::ISO_2022_G2_DESIGNATED | state::ISO_2022_G3_DESIGNATED | state::ISO_2022_SHIFTED | state::SCSU_UNICODE) ^ state::ISO_2022_SHIFTED);
              break;
            case STRATEGY_FORMAT_HZ_GB_2312:
            case STRATEGY_FORMAT_ISO_2022_CN: case STRATEGY_FORMAT_ISO_2022_CN_EXT:
            case STRATEGY_FORMAT_ISO_2022_KR: case STRATEGY_FORMAT_KOI7_SWITCHED:
              encodeState -> status &= static_cast<unsigned char>((state::ISO_2022_G1_DESIGNATED | state::ISO_2022_G2_DESIGNATED | state::ISO_2022_G3_DESIGNATED | state::ISO_2022_SHIFTED | state::SCSU_UNICODE) ^ state::ISO_2022_SHIFTED);
              break;
            default:;
          }
        }
        return width;
      }

      if (scalar > 0x10FFFFu or (scalar >= 0xD800u and scalar <= 0xDFFFu)) return state::MALFORMED;

      if (NULL != encodeState) {
        if (STRATEGY_FORMAT_UTF_7 == strategy or STRATEGY_FORMAT_UTF_7_IMAP == strategy)
        utf7 = encodeState -> encoder.utf7;

        if (ENDIAN_BIG == encodeState -> endianness or ENDIAN_LITTLE == encodeState -> endianness)
        endianness = encodeState -> endianness;
      }

      // UPDATE (Lapys) -> Extend reverse T.61/ANSI encoding to supported combining sequences and alternative byte spellings, not just one precomposed scalar.
      // ->> T.61 and ANSI X3.110: reverse-map literal bytes first, then encoded accent+base pairs.
      if (STRATEGY_ACCENT_PREFIX == strategy) {
        ::uint_least16_t const* single = format::T_61_8BIT == encoding ? unicode::byte::T_61_8BIT : unicode::byte::ANSI_X3_110_1983;
        struct unicode::multibyte const* paired = format::T_61_8BIT == encoding ? unicode::multibyte::T_61_8BIT : unicode::multibyte::ANSI_X3_110_1983;
        ::std::size_t const count = format::T_61_8BIT == encoding ? sizeof unicode::multibyte::T_61_8BIT / sizeof(struct unicode::multibyte) : sizeof unicode::multibyte::ANSI_X3_110_1983 / sizeof(struct unicode::multibyte);
        for (unsigned index = 0u; index != 256u; ++index) {
          if (0xFFFFu != single[index] and scalar == single[index]) { bytes[width++] = static_cast<unsigned char>(index); break; }
        }
        if (0u == width) {
          for (::std::size_t index = 0u; index != count; ++index) {
            if (scalar == paired[index].scalar) {
              bytes[width++] = static_cast<unsigned char>(paired[index].sequence >> 8u);
              bytes[width++] = static_cast<unsigned char>(paired[index].sequence & 0xFFu);
              break;
            }
          }
        }
        if (0u == width) return state::UNSUPPORTED;
        if (0u != capacity and capacity < width) return state::INSUFFICIENT;
        if (NULL != text) (void) ::std::memcpy(text, bytes, width);
        return width;
      }

      // ->> BOCU-1: signed differences with 243-valued trailing positions (ICU BOCU-1).
      if (STRATEGY_FORMAT_BOCU_1 == strategy) {
        ::int_least32_t difference = 0;
        ::int_least32_t quotient = 0;
        ::int_least32_t remainder = 0;
        ::uint_least32_t predictor = NULL == encodeState ? 0x40u : encodeState -> encoder.bocu1.previous;
        ::uint_least32_t nextPredictor = predictor;
        unsigned char trailing[3] = {};
        unsigned count = 0u;
        static unsigned char const specialTrails[] = {0x01u, 0x02u, 0x03u, 0x04u, 0x05u, 0x06u, 0x10u, 0x11u, 0x12u, 0x13u, 0x14u, 0x15u, 0x16u, 0x17u, 0x18u, 0x19u, 0x1Cu, 0x1Du, 0x1Eu, 0x1Fu};
        enum { TRAIL_COUNT = 243, REACH_POS_2 = 63 + 43 * TRAIL_COUNT, REACH_NEG_2 = -64 - 43 * TRAIL_COUNT, REACH_POS_3 = REACH_POS_2 + 3 * TRAIL_COUNT * TRAIL_COUNT, REACH_NEG_3 = REACH_NEG_2 - 3 * TRAIL_COUNT * TRAIL_COUNT };

        if (scalar <= 0x20u) {
          bytes[width++] = static_cast<unsigned char>(scalar);
          if (0x20u != scalar) nextPredictor = 0x40u;
        } else {
          if (NULL == encodeState) bytes[width++] = 0xFFu; // ->> Independent representation resets the BOCU-1 predictor
          difference = static_cast< ::int_least32_t>(scalar) - static_cast< ::int_least32_t>(predictor);
          if (difference >= -64 and difference <= 63) bytes[width++] = static_cast<unsigned char>(0x90 + difference);
          else {
            unsigned char lead = 0u;
            if (difference > 63) {
              if (difference <= REACH_POS_2) { quotient = difference - 64; count = 1u; lead = 0xD0u; }
              else if (difference <= REACH_POS_3) { quotient = difference - REACH_POS_2 - 1; count = 2u; lead = 0xFBu; }
              else { quotient = difference - REACH_POS_3 - 1; count = 3u; lead = 0xFEu; }
            } else {
              if (difference >= REACH_NEG_2) { quotient = difference + 64; count = 1u; lead = 0x50u; }
              else if (difference >= REACH_NEG_3) { quotient = difference - REACH_NEG_2; count = 2u; lead = 0x25u; }
              else { quotient = difference - REACH_NEG_3; count = 3u; lead = 0x21u; }
            }
            for (unsigned index = 0u; index != count; ++index) {
              remainder = quotient % TRAIL_COUNT;
              quotient /= TRAIL_COUNT;
              if (remainder < 0) { remainder += TRAIL_COUNT; --quotient; }
              trailing[count - 1u - index] = static_cast<unsigned char>(remainder < 20 ? specialTrails[remainder] : remainder + 0x0D);
            }
            bytes[width++] = static_cast<unsigned char>(lead + (count == 3u ? 0 : quotient));
            for (unsigned index = 0u; index != count; ++index) bytes[width++] = trailing[index];
          }
          if (scalar >= 0x3040u and scalar <= 0x309Fu) nextPredictor = 0x3070u;
          else if (scalar >= 0x4E00u and scalar <= 0x9FA5u) nextPredictor = 0x4E00u + static_cast< ::uint_least32_t>(-REACH_NEG_2);
          else if (scalar >= 0xAC00u and scalar <= 0xD7A3u) nextPredictor = (0xAC00u + 0xD7A3u) / 2u;
          else nextPredictor = (scalar & ~static_cast< ::uint_least32_t>(0x7Fu)) + 0x40u;
        }
        if (0u != capacity and capacity < width) return state::INSUFFICIENT;
        if (NULL != text) {
          (void) ::std::memcpy(text, bytes, width);
          if (NULL != encodeState) encodeState -> encoder.bocu1.previous = nextPredictor;
        }
        return width;
      }

      // ->> SCSU: single-byte mode, dynamic windows and quoted UTF-16 code units.
      //     Every scalar is representable without needing to enter Unicode mode.
      if (STRATEGY_FORMAT_SCSU == strategy) {
        unsigned char selected = NULL == encodeState ? 0u : encodeState -> encoder.scsu.index;
        ::uint_least32_t windows[8] = {0x0080u, 0x00C0u, 0x0400u, 0x0600u, 0x0900u, 0x3040u, 0x30A0u, 0xFF00u};
        if (NULL != encodeState) (void) ::std::memcpy(windows, encodeState -> encoder.scsu.windows, sizeof windows);
        if (0u == scalar or 0x09u == scalar or 0x0Au == scalar or 0x0Du == scalar or (scalar >= 0x20u and scalar <= 0x7Fu)) {
          bytes[width++] = static_cast<unsigned char>(scalar);
        } else if (NULL == encodeState and scalar < 0x10000u) {
          bytes[width++] = 0x0Eu; // ->> Quoted BMP scalars remain independent of earlier window changes
          bytes[width++] = static_cast<unsigned char>(scalar >> 8u);
          bytes[width++] = static_cast<unsigned char>(scalar);
        } else if (scalar >= windows[selected] and scalar < windows[selected] + 0x80u) {
          bytes[width++] = static_cast<unsigned char>(0x80u + scalar - windows[selected]);
        } else {
          unsigned index;
          for (index = 0u; index != 8u; ++index)
          if (scalar >= windows[index] and scalar < windows[index] + 0x80u) break;
          if (index != 8u) {
            bytes[width++] = static_cast<unsigned char>(0x10u + index); // ->> SCn selects an existing dynamic window
            bytes[width++] = static_cast<unsigned char>(0x80u + scalar - windows[index]);
            selected = static_cast<unsigned char>(index);
          } else if (scalar >= 0x10000u) {
            ::uint_least32_t const block = (scalar - 0x10000u) >> 7u;
            bytes[width++] = 0x0Bu; // ->> SDX: define supplementary dynamic window zero
            bytes[width++] = static_cast<unsigned char>((block >> 8u) & 0x1Fu);
            bytes[width++] = static_cast<unsigned char>(block & 0xFFu);
            bytes[width++] = static_cast<unsigned char>(0x80u | (scalar & 0x7Fu));
            selected = 0u;
            windows[0] = 0x10000u + (block << 7u);
          } else {
            bytes[width++] = 0x0Eu; // ->> SQU: quote a single BMP Unicode code unit
            bytes[width++] = static_cast<unsigned char>(scalar >> 8u);
            bytes[width++] = static_cast<unsigned char>(scalar);
          }
        }
        if (0u != capacity and capacity < width) return state::INSUFFICIENT;
        if (NULL != text) {
          (void) ::std::memcpy(text, bytes, width);
          if (NULL != encodeState) {
            encodeState -> encoder.scsu.index = selected;
            (void) ::std::memcpy(encodeState -> encoder.scsu.windows, windows, sizeof windows);
          }
        }
        return width;
      }

      // ->> Stateful legacy encodings. Build the complete sequence before committing shifts.
      if (STRATEGY_FORMAT_HZ_GB_2312 == strategy or
          STRATEGY_FORMAT_ISO_2022_CN == strategy or STRATEGY_FORMAT_ISO_2022_CN_EXT == strategy or
          STRATEGY_FORMAT_ISO_2022_JP == strategy or STRATEGY_FORMAT_ISO_2022_JP_2 == strategy or
          STRATEGY_FORMAT_ISO_2022_KR == strategy or STRATEGY_FORMAT_KOI7_SWITCHED == strategy) {
        ::uint_least32_t    sequence = 0u;
        unsigned char       destination = 0u;
        bool                iso165 = false;
        unsigned char       previous = NULL == encodeState ? 0u : encodeState -> encoder.iso2022.designations[0];
        unsigned char       initialStatus = NULL == encodeState ? 0u : encodeState -> status;
        unsigned char       nextStatus = initialStatus;
        unsigned char       nextG1 = NULL == encodeState ? 0u : encodeState -> encoder.iso2022.designations[1];
        unsigned char       nextG2 = NULL == encodeState ? 0u : encodeState -> encoder.iso2022.designations[2];
        unsigned char       nextG3 = NULL == encodeState ? 0u : encodeState -> encoder.iso2022.designations[3];
        if ((0x0Eu == scalar or 0x0Fu == scalar) and STRATEGY_FORMAT_HZ_GB_2312 != strategy) return state::UNSUPPORTED; // ->> SO/SI are shift commands
        if (0x1Bu == scalar and STRATEGY_FORMAT_HZ_GB_2312 != strategy and STRATEGY_FORMAT_KOI7_SWITCHED != strategy) return state::UNSUPPORTED; // ->> ESC begins designations

        // ->> Prefer Unicode-to-byte mappings already used by the multibyte decoder.
        if (scalar < 0x80u) {
          destination = 0u;
        } else if (STRATEGY_FORMAT_KOI7_SWITCHED == strategy) {
          if (scalar < 0x0410u or scalar > 0x042Fu) return state::UNSUPPORTED; // ->> KOI7 N1 provides upper-case Cyrillic, not KOI8-R lowercase
          for (::std::size_t index = 0u; index != sizeof unicode::byte::KOI8_R / sizeof(::uint_least16_t); ++index)
          if (unicode::byte::KOI8_R[index] == scalar) { sequence = static_cast< ::uint_least32_t>(index + 0x80u); destination = 1u; break; }
        } else if (STRATEGY_FORMAT_ISO_2022_JP == strategy or STRATEGY_FORMAT_ISO_2022_JP_2 == strategy) {
          if (0x00A5u == scalar or 0x203Eu == scalar) {
            sequence = 0x00A5u == scalar ? 0x5Cu : 0x7Eu;
            destination = 6u; // ->> JIS X 0201 Roman designation ESC ( J
          } else if (STRATEGY_FORMAT_ISO_2022_JP_2 == strategy and scalar >= 0x00A0u and scalar <= 0x00FFu) {
            sequence = scalar - 0x80u;
            destination = 7u; // ->> Prefer Latin-1 G2 over JIS compatibility substitutions
          }
          if (scalar >= 0xFF61u and scalar <= 0xFF9Fu and format::CP50220 == encoding) {
            sequence = scalar - 0xFF61u + 0x21u;
            destination = 5u; // ->> JIS X 0201 Katakana, CP50220 only
          }
          if (0u == destination) {
            for (::std::size_t index = 0u; index != sizeof unicode::multibyte::EUC_JP / sizeof(struct unicode::multibyte); ++index)
            if (unicode::multibyte::EUC_JP[index].scalar == scalar) {
              ::uint_least32_t const candidate = unicode::multibyte::EUC_JP[index].sequence;
              if (candidate >= 0xA1A1u and candidate <= 0xFEFEu and
                  ((candidate >> 8u) & 0xFFu) >= 0xA1u and (candidate & 0xFFu) >= 0xA1u) {
                sequence = candidate;
                destination = 1u; // ->> JIS X 0208
                break;
              }
              if (STRATEGY_FORMAT_ISO_2022_JP_2 == strategy and candidate >= 0x8FA1A1u and candidate <= 0x8FFEFEu and
                  ((candidate >> 8u) & 0xFFu) >= 0xA1u and (candidate & 0xFFu) >= 0xA1u) {
                sequence = candidate;
                destination = 2u; // ->> JIS X 0212
                break;
              }
            }
          }
          if (0u == destination and STRATEGY_FORMAT_ISO_2022_JP_2 == strategy) {
            for (::std::size_t index = 0u; index != sizeof unicode::multibyte::GB2312 / sizeof(struct unicode::multibyte); ++index)
            if (unicode::multibyte::GB2312[index].scalar == scalar and
                0xA1u <= (unicode::multibyte::GB2312[index].sequence >> 8u) and
                0xA1u <= (unicode::multibyte::GB2312[index].sequence & 0xFFu)) {
              sequence = unicode::multibyte::GB2312[index].sequence;
              destination = 3u; // ->> GB2312 via ISO-2022-JP-2
              break;
            }
          }
          if (0u == destination and STRATEGY_FORMAT_ISO_2022_JP_2 == strategy) {
            for (::std::size_t index = 0u; index != sizeof unicode::multibyte::EUC_KR / sizeof(struct unicode::multibyte); ++index)
            if (unicode::multibyte::EUC_KR[index].scalar == scalar and
                0xA1u <= (unicode::multibyte::EUC_KR[index].sequence >> 8u) and
                0xA1u <= (unicode::multibyte::EUC_KR[index].sequence & 0xFFu)) {
              sequence = unicode::multibyte::EUC_KR[index].sequence;
              destination = 4u; // ->> KS X 1001 via ISO-2022-JP-2
              break;
            }
          }
          if (0u == destination and STRATEGY_FORMAT_ISO_2022_JP_2 == strategy and scalar >= 0x00A0u and scalar <= 0x00FFu) {
            sequence = scalar - 0x80u;
            destination = 7u; // ->> ISO-8859-1 via G2/SS2
          }
          if (0u == destination and STRATEGY_FORMAT_ISO_2022_JP_2 == strategy) {
            for (::std::size_t index = 0x20u; index != sizeof unicode::byte::ISO_8859_7_1987 / sizeof(::uint_least16_t); ++index)
            if (unicode::byte::ISO_8859_7_1987[index] == scalar) {
              sequence = static_cast< ::uint_least32_t>(index);
              destination = 8u; // ->> ISO-8859-7 via G2/SS2
              break;
            }
          }
        } else {
          struct unicode::multibyte const* entries = STRATEGY_FORMAT_ISO_2022_KR == strategy ? unicode::multibyte::EUC_KR : unicode::multibyte::GB2312;
          ::std::size_t const count = STRATEGY_FORMAT_ISO_2022_KR == strategy
            ? sizeof unicode::multibyte::EUC_KR / sizeof(struct unicode::multibyte)
            : sizeof unicode::multibyte::GB2312 / sizeof(struct unicode::multibyte);
          for (::std::size_t index = 0u; index != count; ++index)
          if (entries[index].scalar == scalar and
              ((entries[index].sequence >> 8u) & 0xFFu) >= 0xA1u and
              ((entries[index].sequence >> 8u) & 0xFFu) <= 0xFEu and
              (entries[index].sequence & 0xFFu) >= 0xA1u and
              (entries[index].sequence & 0xFFu) <= 0xFEu) {
            sequence = entries[index].sequence;
            destination = 1u;
            break;
          }
          // ->> CNS plane 1–7 for ISO-2022-CN(-EXT), from EUC-TW four-octet table keys.
          if (0u == destination and (STRATEGY_FORMAT_ISO_2022_CN == strategy or STRATEGY_FORMAT_ISO_2022_CN_EXT == strategy)) {
            for (::std::size_t index = 0u; index != sizeof unicode::multibyte::EUC_TW / sizeof(struct unicode::multibyte); ++index)
            if (unicode::multibyte::EUC_TW[index].scalar == scalar) {
              ::uint_least32_t const candidate = unicode::multibyte::EUC_TW[index].sequence;
              if (candidate >= 0xA1A1u and candidate <= 0xFEFEu) {
                sequence = candidate;
                destination = 6u; // ->> CNS plane 1, ESC $ ) G
                break;
              }
              if (candidate > 0x8EA1A0A0u and (candidate >> 24u) == 0x8Eu and
                  ((candidate >> 16u) & 0xFFu) >= 0xA2u and ((candidate >> 16u) & 0xFFu) <= (STRATEGY_FORMAT_ISO_2022_CN_EXT == strategy ? 0xA7u : 0xA2u)) {
                sequence = candidate;
                destination = static_cast<unsigned char>(6u + ((candidate >> 16u) & 0xFFu) - 0xA1u); // ->> CNS planes 2–7
                break;
              }
            }
          }
        }

        if (0u == destination and STRATEGY_FORMAT_ISO_2022_CN_EXT == strategy) {
          for (::std::size_t index = 0u; index != sizeof unicode::multibyte::ISO_2022_CN_E / sizeof(struct unicode::multibyte); ++index)
          if (unicode::multibyte::ISO_2022_CN_E[index].scalar == scalar) {
            sequence = unicode::multibyte::ISO_2022_CN_E[index].sequence;
            destination = 1u;
            iso165 = true;
            break;
          }
        }
        if (scalar >= 0x80u and 0u == destination) return state::UNSUPPORTED;
        if (STRATEGY_FORMAT_KOI7_SWITCHED == strategy) {
          if (0u != destination and 0u == (initialStatus & state::ISO_2022_SHIFTED)) bytes[width++] = 0x0Eu;
          if (0u == destination and 0u != (initialStatus & state::ISO_2022_SHIFTED)) bytes[width++] = 0x0Fu;
          bytes[width++] = static_cast<unsigned char>(0u == destination ? scalar : sequence & 0x7Fu);
          nextStatus = 0u == destination ? initialStatus & static_cast<unsigned char>((state::ISO_2022_G1_DESIGNATED | state::ISO_2022_G2_DESIGNATED | state::ISO_2022_G3_DESIGNATED | state::ISO_2022_SHIFTED | state::SCSU_UNICODE) ^ state::ISO_2022_SHIFTED) : initialStatus | state::ISO_2022_SHIFTED;
        } else if (STRATEGY_FORMAT_HZ_GB_2312 == strategy) {
          if (0u != destination and 0u == (initialStatus & state::ISO_2022_SHIFTED)) { bytes[width++] = '~'; bytes[width++] = '{'; }
          if (0u == destination and 0u != (initialStatus & state::ISO_2022_SHIFTED)) { bytes[width++] = '~'; bytes[width++] = '}'; }
          if (0u == destination) {
            bytes[width++] = static_cast<unsigned char>(scalar);
            if ('~' == scalar) bytes[width++] = '~';
          } else {
            bytes[width++] = static_cast<unsigned char>((sequence >> 8u) - 0x80u);
            bytes[width++] = static_cast<unsigned char>((sequence & 0xFFu) - 0x80u);
          }
          nextStatus = 0u == destination ? initialStatus & static_cast<unsigned char>((state::ISO_2022_G1_DESIGNATED | state::ISO_2022_G2_DESIGNATED | state::ISO_2022_G3_DESIGNATED | state::ISO_2022_SHIFTED | state::SCSU_UNICODE) ^ state::ISO_2022_SHIFTED) : initialStatus | state::ISO_2022_SHIFTED;
        } else if (STRATEGY_FORMAT_ISO_2022_JP == strategy or STRATEGY_FORMAT_ISO_2022_JP_2 == strategy) {
          if (7u == destination or 8u == destination) {
            unsigned char const g2Designation = 7u == destination ? 'A' : 'F';
            if (nextG2 != g2Designation) {
              bytes[width++] = 0x1Bu; bytes[width++] = '.'; bytes[width++] = g2Designation;
              nextG2 = g2Designation;
            }
            bytes[width++] = 0x1Bu; bytes[width++] = 'N';
            bytes[width++] = static_cast<unsigned char>(sequence);
          } else {
            if (previous != destination) {
              bytes[width++] = 0x1Bu;
              if (1u == destination) { bytes[width++] = '$'; bytes[width++] = 'B'; }
              else if (2u == destination or 4u == destination) { bytes[width++] = '$'; bytes[width++] = '('; bytes[width++] = 2u == destination ? 'D' : 'C'; }
              else if (3u == destination) { bytes[width++] = '$'; bytes[width++] = 'A'; }
              else { bytes[width++] = '('; bytes[width++] = 5u == destination ? 'I' : 6u == destination ? 'J' : 'B'; }
            }
            if (0u == destination) bytes[width++] = static_cast<unsigned char>(scalar);
            else if (5u == destination or 6u == destination) bytes[width++] = static_cast<unsigned char>(sequence);
            else {
              bytes[width++] = static_cast<unsigned char>(((sequence >> 8u) & 0xFFu) - 0x80u);
              bytes[width++] = static_cast<unsigned char>((sequence & 0xFFu) - 0x80u);
            }
            previous = destination;
          }
          nextStatus = 0u == previous ? initialStatus & static_cast<unsigned char>((state::ISO_2022_G1_DESIGNATED | state::ISO_2022_G2_DESIGNATED | state::ISO_2022_G3_DESIGNATED | state::ISO_2022_SHIFTED | state::SCSU_UNICODE) ^ state::ISO_2022_SHIFTED) : initialStatus | state::ISO_2022_SHIFTED;
        } else {
          if (STRATEGY_FORMAT_ISO_2022_KR == strategy and 'C' != nextG1) {
            bytes[width++] = 0x1Bu; bytes[width++] = '$'; bytes[width++] = ')'; bytes[width++] = 'C';
            nextG1 = 'C';
          }
          if (0u != destination) {
            if (STRATEGY_FORMAT_ISO_2022_KR == strategy or 1u == destination or 6u == destination) {
              unsigned char const designator = STRATEGY_FORMAT_ISO_2022_KR == strategy ? 'C' : iso165 ? 'E' : 6u == destination ? 'G' : 'A';
              if (designator != nextG1) {
                bytes[width++] = 0x1Bu; bytes[width++] = '$'; bytes[width++] = ')';
                bytes[width++] = designator;
                nextG1 = designator;
              }
              if (0u == (initialStatus & state::ISO_2022_SHIFTED)) bytes[width++] = 0x0Eu;
            } else if (7u == destination) {
              if (0u == nextG2) {
                bytes[width++] = 0x1Bu; bytes[width++] = '$'; bytes[width++] = '*'; bytes[width++] = 'H';
                nextG2 = 1u;
              }
              bytes[width++] = 0x1Bu; bytes[width++] = 'N';
            } else {
              if (0u == nextG3) {
                bytes[width++] = 0x1Bu; bytes[width++] = '$'; bytes[width++] = '+'; bytes[width++] = static_cast<unsigned char>('I' + destination - 8u);
                nextG3 = 1u;
              }
              bytes[width++] = 0x1Bu; bytes[width++] = 'O';
            }
          } else if (0u != (initialStatus & state::ISO_2022_SHIFTED)) bytes[width++] = 0x0Fu;
          if (0u == destination) bytes[width++] = static_cast<unsigned char>(scalar);
          else {
            bytes[width++] = static_cast<unsigned char>(((sequence >> 8u) & 0xFFu) - 0x80u);
            bytes[width++] = static_cast<unsigned char>((sequence & 0xFFu) - 0x80u);
          }
          if (0u == destination) nextStatus = initialStatus & static_cast<unsigned char>((state::ISO_2022_G1_DESIGNATED | state::ISO_2022_G2_DESIGNATED | state::ISO_2022_G3_DESIGNATED | state::ISO_2022_SHIFTED | state::SCSU_UNICODE) ^ state::ISO_2022_SHIFTED);
          else if (1u == destination or 6u == destination) nextStatus = initialStatus | state::ISO_2022_SHIFTED;
        }

        // ->> Stateless calls close every opened shift; persistent calls leave it open.
        if (NULL == encodeState) {
          if (STRATEGY_FORMAT_HZ_GB_2312 == strategy and 0u != destination) { bytes[width++] = '~'; bytes[width++] = '}'; }
          else if ((STRATEGY_FORMAT_ISO_2022_JP == strategy or STRATEGY_FORMAT_ISO_2022_JP_2 == strategy) and 0u != previous and 7u != destination and 8u != destination) { bytes[width++] = 0x1Bu; bytes[width++] = '('; bytes[width++] = 'B'; }
          else if ((STRATEGY_FORMAT_ISO_2022_KR == strategy or STRATEGY_FORMAT_ISO_2022_CN == strategy or STRATEGY_FORMAT_ISO_2022_CN_EXT == strategy or STRATEGY_FORMAT_KOI7_SWITCHED == strategy) and 0u != destination and 7u != destination and destination < 8u) bytes[width++] = 0x0Fu;
        }
        if (0u != capacity and capacity < width) return state::INSUFFICIENT;
        if (NULL != text) {
          (void) ::std::memcpy(text, bytes, width);
          if (NULL != encodeState) {
            encodeState -> status = static_cast<unsigned char>(nextStatus & (state::ISO_2022_G1_DESIGNATED | state::ISO_2022_G2_DESIGNATED | state::ISO_2022_G3_DESIGNATED | state::ISO_2022_SHIFTED | state::SCSU_UNICODE));
            if (STRATEGY_FORMAT_HZ_GB_2312 != strategy and STRATEGY_FORMAT_KOI7_SWITCHED != strategy) {
              encodeState -> encoder.iso2022.designations[0] = STRATEGY_FORMAT_ISO_2022_JP == strategy or STRATEGY_FORMAT_ISO_2022_JP_2 == strategy ? previous : destination;
              encodeState -> encoder.iso2022.designations[1] = nextG1;
              encodeState -> encoder.iso2022.designations[2] = nextG2;
              encodeState -> encoder.iso2022.designations[3] = nextG3;
            }
          }
        }
        return width;
      }

      switch (strategy) {
        case STRATEGY_FORMAT_UTF_16BE: case STRATEGY_FORMAT_UTF_32BE: endianness = ENDIAN_BIG; break;
        case STRATEGY_FORMAT_UTF_16LE: case STRATEGY_FORMAT_UTF_32LE: endianness = ENDIAN_LITTLE; break;
        default:;
      }

      switch (strategy) {
        case STRATEGY_FORMAT_UCS_2:
        case STRATEGY_FORMAT_UTF_16: case STRATEGY_FORMAT_UTF_16BE: case STRATEGY_FORMAT_UTF_16LE: {
          if ((format::ISO_10646_UCS_BASIC == encoding and scalar > 0x007Fu) or
              (format::ISO_10646_UNICODE_LATIN1 == encoding and scalar > 0x00FFu))
            return state::UNSUPPORTED;
          ::uint_least32_t codeUnits[2] = {scalar, 0u};
          unsigned unitCount = 1u;

          if (scalar > 0xFFFFu) {
            if (STRATEGY_FORMAT_UCS_2 == strategy) return state::UNSUPPORTED;
            codeUnits[0] = 0xD800u + ((scalar - 0x10000u) >> 10u);
            codeUnits[1] = 0xDC00u + ((scalar - 0x10000u) & 0x3FFu);
            unitCount    = 2u;
          }
          for (unsigned unitIndex = 0u; unitIndex != unitCount; ++unitIndex) {
            bytes[width++] = static_cast<unsigned char>(ENDIAN_BIG == endianness ? codeUnits[unitIndex] >> 8u : codeUnits[unitIndex]);
            bytes[width++] = static_cast<unsigned char>(ENDIAN_BIG == endianness ? codeUnits[unitIndex] : codeUnits[unitIndex] >> 8u);
          }
        } break;

        case STRATEGY_FORMAT_UCS_4:
        case STRATEGY_FORMAT_UTF_32: case STRATEGY_FORMAT_UTF_32BE: case STRATEGY_FORMAT_UTF_32LE:
          for (unsigned index = 0u; index != 4u; ++index)
          bytes[width++] = static_cast<unsigned char>(scalar >> (8u * (ENDIAN_BIG == endianness ? 3u - index : index)));
          break;

        case STRATEGY_FORMAT_UTF_8: case STRATEGY_FORMAT_CESU_8: {
          ::uint_least32_t codeUnits[2] = {scalar, 0u};
          unsigned unitCount = 1u;
          if (STRATEGY_FORMAT_CESU_8 == strategy and scalar > 0xFFFFu) {
            codeUnits[0] = 0xD800u + ((scalar - 0x10000u) >> 10u);
            codeUnits[1] = 0xDC00u + ((scalar - 0x10000u) & 0x3FFu);
            unitCount    = 2u;
          }
          for (unsigned unitIndex = 0u; unitIndex != unitCount; ++unitIndex) {
            ::uint_least32_t const value = codeUnits[unitIndex];
            if      (value < 0x80u)    bytes[width++] = static_cast<unsigned char>(value);
            else if (value < 0x800u) { bytes[width++] = static_cast<unsigned char>(0xC0u | (value >> 6u)); bytes[width++] = static_cast<unsigned char>(0x80u | (value & 0x3Fu)); }
            else if (value < 0x10000u) { bytes[width++] = static_cast<unsigned char>(0xE0u | (value >> 12u)); bytes[width++] = static_cast<unsigned char>(0x80u | ((value >> 6u) & 0x3Fu)); bytes[width++] = static_cast<unsigned char>(0x80u | (value & 0x3Fu)); }
            else { bytes[width++] = static_cast<unsigned char>(0xF0u | (value >> 18u)); bytes[width++] = static_cast<unsigned char>(0x80u | ((value >> 12u) & 0x3Fu)); bytes[width++] = static_cast<unsigned char>(0x80u | ((value >> 6u) & 0x3Fu)); bytes[width++] = static_cast<unsigned char>(0x80u | (value & 0x3Fu)); }
          }
        } break;

        case STRATEGY_FORMAT_UTF_7: case STRATEGY_FORMAT_UTF_7_IMAP: {
          char const alphabet[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
          ::uint_least32_t codeUnits[2] = {scalar, 0u};
          unsigned unitCount = 1u;

          if (NULL != encodeState) {
            unsigned char const shift = STRATEGY_FORMAT_UTF_7_IMAP == strategy ? '&' : '+';
            bool const direct = scalar >= 0x20u and scalar <= 0x7Eu;
            if (direct) {
              if (false != utf7.shifted) {
                if (0u != utf7.bitCount) {
                  unsigned const index = (utf7.bitBuffer << (6u - utf7.bitCount)) & 0x3Fu;
                  bytes[width++] = static_cast<unsigned char>(STRATEGY_FORMAT_UTF_7_IMAP == strategy and 63u == index ? ',' : alphabet[index]);
                }
                bytes[width++] = '-';
                utf7.bitBuffer = 0u;
                utf7.bitCount = 0u;
                utf7.shifted = false;
              }
              bytes[width++] = static_cast<unsigned char>(scalar);
              if (shift == scalar) bytes[width++] = '-';
              break;
            }

            if (not utf7.shifted) {
              bytes[width++] = shift;
              utf7.shifted = true;
            }
            if (scalar > 0xFFFFu) {
              codeUnits[0] = 0xD800u + ((scalar - 0x10000u) >> 10u);
              codeUnits[1] = 0xDC00u + ((scalar - 0x10000u) & 0x3FFu);
              unitCount = 2u;
            }
            for (unsigned unitIndex = 0u; unitIndex != unitCount; ++unitIndex) {
              utf7.bitBuffer = (utf7.bitBuffer << 16u) | codeUnits[unitIndex];
              utf7.bitCount += 16u;
              while (utf7.bitCount >= 6u) {
                unsigned const index = (utf7.bitBuffer >> (utf7.bitCount -= 6u)) & 0x3Fu;
                bytes[width++] = static_cast<unsigned char>(STRATEGY_FORMAT_UTF_7_IMAP == strategy and 63u == index ? ',' : alphabet[index]);
                utf7.bitBuffer &= (static_cast< ::uint_least32_t>(1u) << utf7.bitCount) - 1u;
              }
            }
            break;
          }

          if (scalar >= 0x20u and scalar <= 0x7Eu and scalar != (STRATEGY_FORMAT_UTF_7_IMAP == strategy ? '&' : '+')) {
            bytes[width++] = static_cast<unsigned char>(scalar);
            break;
          }
          if (scalar == (STRATEGY_FORMAT_UTF_7_IMAP == strategy ? '&' : '+')) {
            bytes[width++] = static_cast<unsigned char>(scalar);
            bytes[width++] = '-';
            break;
          }
          if (scalar > 0xFFFFu) {
            codeUnits[0] = 0xD800u + ((scalar - 0x10000u) >> 10u);
            codeUnits[1] = 0xDC00u + ((scalar - 0x10000u) & 0x3FFu);
            unitCount    = 2u;
          }
          bytes[width++] = STRATEGY_FORMAT_UTF_7_IMAP == strategy ? '&' : '+';
          for (unsigned unitIndex = 0u; unitIndex != unitCount; ++unitIndex) {
            accumulator = (accumulator << 16u) | codeUnits[unitIndex];
            bitCount += 16u;
            while (bitCount >= 6u) {
              unsigned index;
              bitCount -= 6u;
              index = (accumulator >> bitCount) & 0x3Fu;
              bytes[width++] = static_cast<unsigned char>(STRATEGY_FORMAT_UTF_7_IMAP == strategy and 63u == index ? ',' : alphabet[index]);
              accumulator &= (1u << bitCount) - 1u;
            }
          }
          if (0u != bitCount) {
            unsigned const index = (accumulator << (6u - bitCount)) & 0x3Fu;
            bytes[width++] = static_cast<unsigned char>(STRATEGY_FORMAT_UTF_7_IMAP == strategy and 63u == index ? ',' : alphabet[index]);
          }
          bytes[width++] = '-';
        } break;
        default:;
      }

      if (0u == width) {
        switch (encoding) {
        case format::ADOBE_STANDARD_ENCODING: mappingDirectly = true; mapping = unicode::byte::ADOBE_STANDARD_ENCODING; mappingCount = sizeof(unicode::byte::ADOBE_STANDARD_ENCODING) / sizeof(unicode::byte::ADOBE_STANDARD_ENCODING[0]); break;
        case format::ADOBE_SYMBOL_ENCODING: mappingDirectly = true; mapping = unicode::byte::ADOBE_SYMBOL_ENCODING; mappingCount = sizeof(unicode::byte::ADOBE_SYMBOL_ENCODING) / sizeof(unicode::byte::ADOBE_SYMBOL_ENCODING[0]); break;
        case format::ASMO_449: mappingDirectly = true; mapping = unicode::byte::ASMO_449; mappingCount = sizeof(unicode::byte::ASMO_449) / sizeof(unicode::byte::ASMO_449[0]); break;
        case format::BRF: mappingDirectly = true; mapping = unicode::byte::BRF; mappingCount = sizeof(unicode::byte::BRF) / sizeof(unicode::byte::BRF[0]); break;
        case format::BS_4730: mappingDirectly = true; mapping = unicode::byte::BS_4730; mappingCount = sizeof(unicode::byte::BS_4730) / sizeof(unicode::byte::BS_4730[0]); break;
        case format::CSA_Z243_4_1985_1: mappingDirectly = true; mapping = unicode::byte::CSA_Z243_4_1985_1; mappingCount = sizeof(unicode::byte::CSA_Z243_4_1985_1) / sizeof(unicode::byte::CSA_Z243_4_1985_1[0]); break;
        case format::CSA_Z243_4_1985_2: mappingDirectly = true; mapping = unicode::byte::CSA_Z243_4_1985_2; mappingCount = sizeof(unicode::byte::CSA_Z243_4_1985_2) / sizeof(unicode::byte::CSA_Z243_4_1985_2[0]); break;
        case format::CSN_369103: mappingDirectly = true; mapping = unicode::byte::CSN_369103; mappingCount = sizeof(unicode::byte::CSN_369103) / sizeof(unicode::byte::CSN_369103[0]); break;
        case format::DEC_MCS: mappingDirectly = false; mapping = unicode::byte::DEC_MCS; mappingCount = sizeof(unicode::byte::DEC_MCS) / sizeof(unicode::byte::DEC_MCS[0]); break;
        case format::DIN_66003: mappingDirectly = true; mapping = unicode::byte::DIN_66003; mappingCount = sizeof(unicode::byte::DIN_66003) / sizeof(unicode::byte::DIN_66003[0]); break;
        case format::DS_2089: mappingDirectly = true; mapping = unicode::byte::DS_2089; mappingCount = sizeof(unicode::byte::DS_2089) / sizeof(unicode::byte::DS_2089[0]); break;
        case format::EBCDIC_AT_DE: mappingDirectly = true; mapping = unicode::byte::EBCDIC_AT_DE; mappingCount = sizeof(unicode::byte::EBCDIC_AT_DE) / sizeof(unicode::byte::EBCDIC_AT_DE[0]); break;
        case format::EBCDIC_AT_DE_A: mappingDirectly = true; mapping = unicode::byte::EBCDIC_AT_DE_A; mappingCount = sizeof(unicode::byte::EBCDIC_AT_DE_A) / sizeof(unicode::byte::EBCDIC_AT_DE_A[0]); break;
        case format::EBCDIC_CA_FR: mappingDirectly = true; mapping = unicode::byte::EBCDIC_CA_FR; mappingCount = sizeof(unicode::byte::EBCDIC_CA_FR) / sizeof(unicode::byte::EBCDIC_CA_FR[0]); break;
        case format::EBCDIC_DK_NO: mappingDirectly = true; mapping = unicode::byte::EBCDIC_DK_NO; mappingCount = sizeof(unicode::byte::EBCDIC_DK_NO) / sizeof(unicode::byte::EBCDIC_DK_NO[0]); break;
        case format::EBCDIC_DK_NO_A: mappingDirectly = true; mapping = unicode::byte::EBCDIC_DK_NO_A; mappingCount = sizeof(unicode::byte::EBCDIC_DK_NO_A) / sizeof(unicode::byte::EBCDIC_DK_NO_A[0]); break;
        case format::EBCDIC_ES: mappingDirectly = true; mapping = unicode::byte::EBCDIC_ES; mappingCount = sizeof(unicode::byte::EBCDIC_ES) / sizeof(unicode::byte::EBCDIC_ES[0]); break;
        case format::EBCDIC_ES_A: mappingDirectly = true; mapping = unicode::byte::EBCDIC_ES_A; mappingCount = sizeof(unicode::byte::EBCDIC_ES_A) / sizeof(unicode::byte::EBCDIC_ES_A[0]); break;
        case format::EBCDIC_ES_S: mappingDirectly = true; mapping = unicode::byte::EBCDIC_ES_S; mappingCount = sizeof(unicode::byte::EBCDIC_ES_S) / sizeof(unicode::byte::EBCDIC_ES_S[0]); break;
        case format::EBCDIC_FI_SE: mappingDirectly = true; mapping = unicode::byte::EBCDIC_FI_SE; mappingCount = sizeof(unicode::byte::EBCDIC_FI_SE) / sizeof(unicode::byte::EBCDIC_FI_SE[0]); break;
        case format::EBCDIC_FI_SE_A: mappingDirectly = true; mapping = unicode::byte::EBCDIC_FI_SE_A; mappingCount = sizeof(unicode::byte::EBCDIC_FI_SE_A) / sizeof(unicode::byte::EBCDIC_FI_SE_A[0]); break;
        case format::EBCDIC_FR: mappingDirectly = true; mapping = unicode::byte::EBCDIC_FR; mappingCount = sizeof(unicode::byte::EBCDIC_FR) / sizeof(unicode::byte::EBCDIC_FR[0]); break;
        case format::EBCDIC_IT: mappingDirectly = true; mapping = unicode::byte::EBCDIC_IT; mappingCount = sizeof(unicode::byte::EBCDIC_IT) / sizeof(unicode::byte::EBCDIC_IT[0]); break;
        case format::EBCDIC_PT: mappingDirectly = true; mapping = unicode::byte::EBCDIC_PT; mappingCount = sizeof(unicode::byte::EBCDIC_PT) / sizeof(unicode::byte::EBCDIC_PT[0]); break;
        case format::EBCDIC_UK: mappingDirectly = true; mapping = unicode::byte::EBCDIC_UK; mappingCount = sizeof(unicode::byte::EBCDIC_UK) / sizeof(unicode::byte::EBCDIC_UK[0]); break;
        case format::EBCDIC_US: mappingDirectly = true; mapping = unicode::byte::EBCDIC_US; mappingCount = sizeof(unicode::byte::EBCDIC_US) / sizeof(unicode::byte::EBCDIC_US[0]); break;
        case format::ECMA_CYRILLIC: mappingDirectly = false; mapping = unicode::byte::ECMA_CYRILLIC; mappingCount = sizeof(unicode::byte::ECMA_CYRILLIC) / sizeof(unicode::byte::ECMA_CYRILLIC[0]); break;
        case format::ES: mappingDirectly = true; mapping = unicode::byte::ES; mappingCount = sizeof(unicode::byte::ES) / sizeof(unicode::byte::ES[0]); break;
        case format::ES2: mappingDirectly = true; mapping = unicode::byte::ES2; mappingCount = sizeof(unicode::byte::ES2) / sizeof(unicode::byte::ES2[0]); break;
        case format::GB_1988_80: mappingDirectly = true; mapping = unicode::byte::GB_1988_80; mappingCount = sizeof(unicode::byte::GB_1988_80) / sizeof(unicode::byte::GB_1988_80[0]); break;
        case format::GOST_19768_74: mappingDirectly = false; mapping = unicode::byte::GOST_19768_74; mappingCount = sizeof(unicode::byte::GOST_19768_74) / sizeof(unicode::byte::GOST_19768_74[0]); break;
        case format::GREEK7: mappingDirectly = true; mapping = unicode::byte::GREEK7; mappingCount = sizeof(unicode::byte::GREEK7) / sizeof(unicode::byte::GREEK7[0]); break;
        case format::GREEK7_OLD: mappingDirectly = true; mapping = unicode::byte::GREEK7_OLD; mappingCount = sizeof(unicode::byte::GREEK7_OLD) / sizeof(unicode::byte::GREEK7_OLD[0]); break;
        case format::GREEK_CCITT: mappingDirectly = true; mapping = unicode::byte::GREEK_CCITT; mappingCount = sizeof(unicode::byte::GREEK_CCITT) / sizeof(unicode::byte::GREEK_CCITT[0]); break;
        case format::HP_DESKTOP: mappingDirectly = true; mapping = unicode::byte::HP_DESKTOP; mappingCount = sizeof unicode::byte::HP_DESKTOP / sizeof(::uint_least16_t); break;
        case format::HP_LEGAL: mappingDirectly = true; mapping = unicode::byte::HP_LEGAL; mappingCount = sizeof unicode::byte::HP_LEGAL / sizeof(::uint_least16_t); break;
        case format::HP_MATH8: mappingDirectly = true; mapping = unicode::byte::HP_MATH8; mappingCount = sizeof unicode::byte::HP_MATH8 / sizeof(::uint_least16_t); break;
        case format::HP_PI_FONT: mappingDirectly = true; mapping = unicode::byte::HP_PI_FONT; mappingCount = sizeof unicode::byte::HP_PI_FONT / sizeof(::uint_least16_t); break;
        case format::MICROSOFT_PUBLISHING: mappingDirectly = true; mapping = unicode::byte::MICROSOFT_PUBLISHING; mappingCount = sizeof unicode::byte::MICROSOFT_PUBLISHING / sizeof(::uint_least16_t); break;
        case format::PC8_DANISH_NORWEGIAN: mappingDirectly = true; mapping = unicode::byte::PC8_DANISH_NORWEGIAN; mappingCount = sizeof unicode::byte::PC8_DANISH_NORWEGIAN / sizeof(::uint_least16_t); break;
        case format::PC8_TURKISH: mappingDirectly = true; mapping = unicode::byte::PC8_TURKISH; mappingCount = sizeof unicode::byte::PC8_TURKISH / sizeof(::uint_least16_t); break;
        case format::VENTURA_INTERNATIONAL: mappingDirectly = true; mapping = unicode::byte::VENTURA_INTERNATIONAL; mappingCount = sizeof unicode::byte::VENTURA_INTERNATIONAL / sizeof(::uint_least16_t); break;
        case format::VENTURA_US: mappingDirectly = true; mapping = unicode::byte::VENTURA_US; mappingCount = sizeof unicode::byte::VENTURA_US / sizeof(::uint_least16_t); break;
        case format::VENTURA_MATH: mappingDirectly = true; mapping = unicode::byte::VENTURA_MATH; mappingCount = sizeof unicode::byte::VENTURA_MATH / sizeof(::uint_least16_t); break;
        case format::HP_ROMAN8: mappingDirectly = false; mapping = unicode::byte::HP_ROMAN8; mappingCount = sizeof(unicode::byte::HP_ROMAN8) / sizeof(unicode::byte::HP_ROMAN8[0]); break;
        case format::IBM00858: mappingDirectly = false; mapping = unicode::byte::IBM00858; mappingCount = sizeof(unicode::byte::IBM00858) / sizeof(unicode::byte::IBM00858[0]); break;
        case format::IBM01140: mappingDirectly = true; mapping = unicode::byte::IBM01140; mappingCount = sizeof(unicode::byte::IBM01140) / sizeof(unicode::byte::IBM01140[0]); break;
        case format::IBM01141: mappingDirectly = true; mapping = unicode::byte::IBM01141; mappingCount = sizeof(unicode::byte::IBM01141) / sizeof(unicode::byte::IBM01141[0]); break;
        case format::IBM01142: mappingDirectly = true; mapping = unicode::byte::IBM01142; mappingCount = sizeof(unicode::byte::IBM01142) / sizeof(unicode::byte::IBM01142[0]); break;
        case format::IBM01143: mappingDirectly = true; mapping = unicode::byte::IBM01143; mappingCount = sizeof(unicode::byte::IBM01143) / sizeof(unicode::byte::IBM01143[0]); break;
        case format::IBM01144: mappingDirectly = true; mapping = unicode::byte::IBM01144; mappingCount = sizeof(unicode::byte::IBM01144) / sizeof(unicode::byte::IBM01144[0]); break;
        case format::IBM01145: mappingDirectly = true; mapping = unicode::byte::IBM01145; mappingCount = sizeof(unicode::byte::IBM01145) / sizeof(unicode::byte::IBM01145[0]); break;
        case format::IBM01146: mappingDirectly = true; mapping = unicode::byte::IBM01146; mappingCount = sizeof(unicode::byte::IBM01146) / sizeof(unicode::byte::IBM01146[0]); break;
        case format::IBM01147: mappingDirectly = true; mapping = unicode::byte::IBM01147; mappingCount = sizeof(unicode::byte::IBM01147) / sizeof(unicode::byte::IBM01147[0]); break;
        case format::IBM01148: mappingDirectly = true; mapping = unicode::byte::IBM01148; mappingCount = sizeof(unicode::byte::IBM01148) / sizeof(unicode::byte::IBM01148[0]); break;
        case format::IBM01149: mappingDirectly = true; mapping = unicode::byte::IBM01149; mappingCount = sizeof(unicode::byte::IBM01149) / sizeof(unicode::byte::IBM01149[0]); break;
        case format::IBM037: mappingDirectly = true; mapping = unicode::byte::IBM037; mappingCount = sizeof(unicode::byte::IBM037) / sizeof(unicode::byte::IBM037[0]); break;
        case format::IBM038: mappingDirectly = true; mapping = unicode::byte::IBM038; mappingCount = sizeof(unicode::byte::IBM038) / sizeof(unicode::byte::IBM038[0]); break;
        case format::IBM1026: mappingDirectly = true; mapping = unicode::byte::IBM1026; mappingCount = sizeof(unicode::byte::IBM1026) / sizeof(unicode::byte::IBM1026[0]); break;
        case format::IBM1047: mappingDirectly = true; mapping = unicode::byte::IBM1047; mappingCount = sizeof(unicode::byte::IBM1047) / sizeof(unicode::byte::IBM1047[0]); break;
        case format::IBM273: mappingDirectly = true; mapping = unicode::byte::IBM273; mappingCount = sizeof(unicode::byte::IBM273) / sizeof(unicode::byte::IBM273[0]); break;
        case format::IBM274: mappingDirectly = true; mapping = unicode::byte::IBM274; mappingCount = sizeof(unicode::byte::IBM274) / sizeof(unicode::byte::IBM274[0]); break;
        case format::IBM275: mappingDirectly = true; mapping = unicode::byte::IBM275; mappingCount = sizeof(unicode::byte::IBM275) / sizeof(unicode::byte::IBM275[0]); break;
        case format::IBM277: mappingDirectly = true; mapping = unicode::byte::IBM277; mappingCount = sizeof(unicode::byte::IBM277) / sizeof(unicode::byte::IBM277[0]); break;
        case format::IBM278: mappingDirectly = true; mapping = unicode::byte::IBM278; mappingCount = sizeof(unicode::byte::IBM278) / sizeof(unicode::byte::IBM278[0]); break;
        case format::IBM280: mappingDirectly = true; mapping = unicode::byte::IBM280; mappingCount = sizeof(unicode::byte::IBM280) / sizeof(unicode::byte::IBM280[0]); break;
        case format::IBM281: mappingDirectly = true; mapping = unicode::byte::IBM281; mappingCount = sizeof(unicode::byte::IBM281) / sizeof(unicode::byte::IBM281[0]); break;
        case format::IBM284: mappingDirectly = true; mapping = unicode::byte::IBM284; mappingCount = sizeof(unicode::byte::IBM284) / sizeof(unicode::byte::IBM284[0]); break;
        case format::IBM285: mappingDirectly = true; mapping = unicode::byte::IBM285; mappingCount = sizeof(unicode::byte::IBM285) / sizeof(unicode::byte::IBM285[0]); break;
        case format::IBM290: mappingDirectly = true; mapping = unicode::byte::IBM290; mappingCount = sizeof(unicode::byte::IBM290) / sizeof(unicode::byte::IBM290[0]); break;
        case format::IBM297: mappingDirectly = true; mapping = unicode::byte::IBM297; mappingCount = sizeof(unicode::byte::IBM297) / sizeof(unicode::byte::IBM297[0]); break;
        case format::IBM420: mappingDirectly = true; mapping = unicode::byte::IBM420; mappingCount = sizeof(unicode::byte::IBM420) / sizeof(unicode::byte::IBM420[0]); break;
        case format::IBM423: mappingDirectly = true; mapping = unicode::byte::IBM423; mappingCount = sizeof(unicode::byte::IBM423) / sizeof(unicode::byte::IBM423[0]); break;
        case format::IBM424: mappingDirectly = true; mapping = unicode::byte::IBM424; mappingCount = sizeof(unicode::byte::IBM424) / sizeof(unicode::byte::IBM424[0]); break;
        case format::IBM437: mappingDirectly = false; mapping = unicode::byte::IBM437; mappingCount = sizeof(unicode::byte::IBM437) / sizeof(unicode::byte::IBM437[0]); break;
        case format::IBM500: mappingDirectly = true; mapping = unicode::byte::IBM500; mappingCount = sizeof(unicode::byte::IBM500) / sizeof(unicode::byte::IBM500[0]); break;
        case format::IBM775: mappingDirectly = false; mapping = unicode::byte::IBM775; mappingCount = sizeof(unicode::byte::IBM775) / sizeof(unicode::byte::IBM775[0]); break;
        case format::IBM850: mappingDirectly = false; mapping = unicode::byte::IBM850; mappingCount = sizeof(unicode::byte::IBM850) / sizeof(unicode::byte::IBM850[0]); break;
        case format::IBM851: mappingDirectly = false; mapping = unicode::byte::IBM851; mappingCount = sizeof(unicode::byte::IBM851) / sizeof(unicode::byte::IBM851[0]); break;
        case format::IBM852: mappingDirectly = false; mapping = unicode::byte::IBM852; mappingCount = sizeof(unicode::byte::IBM852) / sizeof(unicode::byte::IBM852[0]); break;
        case format::IBM855: mappingDirectly = false; mapping = unicode::byte::IBM855; mappingCount = sizeof(unicode::byte::IBM855) / sizeof(unicode::byte::IBM855[0]); break;
        case format::IBM857: mappingDirectly = false; mapping = unicode::byte::IBM857; mappingCount = sizeof(unicode::byte::IBM857) / sizeof(unicode::byte::IBM857[0]); break;
        case format::IBM860: mappingDirectly = false; mapping = unicode::byte::IBM860; mappingCount = sizeof(unicode::byte::IBM860) / sizeof(unicode::byte::IBM860[0]); break;
        case format::IBM861: mappingDirectly = false; mapping = unicode::byte::IBM861; mappingCount = sizeof(unicode::byte::IBM861) / sizeof(unicode::byte::IBM861[0]); break;
        case format::IBM862: mappingDirectly = false; mapping = unicode::byte::IBM862; mappingCount = sizeof(unicode::byte::IBM862) / sizeof(unicode::byte::IBM862[0]); break;
        case format::IBM863: mappingDirectly = false; mapping = unicode::byte::IBM863; mappingCount = sizeof(unicode::byte::IBM863) / sizeof(unicode::byte::IBM863[0]); break;
        case format::IBM864: mappingDirectly = true; mapping = unicode::byte::IBM864; mappingCount = sizeof(unicode::byte::IBM864) / sizeof(unicode::byte::IBM864[0]); break;
        case format::IBM865: mappingDirectly = false; mapping = unicode::byte::IBM865; mappingCount = sizeof(unicode::byte::IBM865) / sizeof(unicode::byte::IBM865[0]); break;
        case format::IBM866: mappingDirectly = false; mapping = unicode::byte::IBM866; mappingCount = sizeof(unicode::byte::IBM866) / sizeof(unicode::byte::IBM866[0]); break;
        case format::IBM868: mappingDirectly = false; mapping = unicode::byte::IBM868; mappingCount = sizeof(unicode::byte::IBM868) / sizeof(unicode::byte::IBM868[0]); break;
        case format::IBM869: mappingDirectly = false; mapping = unicode::byte::IBM869; mappingCount = sizeof(unicode::byte::IBM869) / sizeof(unicode::byte::IBM869[0]); break;
        case format::IBM870: mappingDirectly = true; mapping = unicode::byte::IBM870; mappingCount = sizeof(unicode::byte::IBM870) / sizeof(unicode::byte::IBM870[0]); break;
        case format::IBM871: mappingDirectly = true; mapping = unicode::byte::IBM871; mappingCount = sizeof(unicode::byte::IBM871) / sizeof(unicode::byte::IBM871[0]); break;
        case format::IBM880: mappingDirectly = true; mapping = unicode::byte::IBM880; mappingCount = sizeof(unicode::byte::IBM880) / sizeof(unicode::byte::IBM880[0]); break;
        case format::IBM904: mappingDirectly = false; mapping = unicode::byte::IBM904; mappingCount = sizeof(unicode::byte::IBM904) / sizeof(unicode::byte::IBM904[0]); break;
        case format::IBM905: mappingDirectly = true; mapping = unicode::byte::IBM905; mappingCount = sizeof(unicode::byte::IBM905) / sizeof(unicode::byte::IBM905[0]); break;
        case format::IBM918: mappingDirectly = true; mapping = unicode::byte::IBM918; mappingCount = sizeof(unicode::byte::IBM918) / sizeof(unicode::byte::IBM918[0]); break;
        case format::IBM_THAI: mappingDirectly = true; mapping = unicode::byte::IBM_THAI; mappingCount = sizeof(unicode::byte::IBM_THAI) / sizeof(unicode::byte::IBM_THAI[0]); break;
        case format::INIS_8: mappingDirectly = true; mapping = unicode::byte::INIS_8; mappingCount = sizeof(unicode::byte::INIS_8) / sizeof(unicode::byte::INIS_8[0]); break;
        case format::INIS_CYRILLIC: mappingDirectly = true; mapping = unicode::byte::INIS_CYRILLIC; mappingCount = sizeof(unicode::byte::INIS_CYRILLIC) / sizeof(unicode::byte::INIS_CYRILLIC[0]); break;
        case format::ISO_10367_BOX: mappingDirectly = false; mapping = unicode::byte::ISO_10367_BOX; mappingCount = sizeof(unicode::byte::ISO_10367_BOX) / sizeof(unicode::byte::ISO_10367_BOX[0]); break;
        case format::ISO_2033_1983: mappingDirectly = true; mapping = unicode::byte::ISO_2033_1983; mappingCount = sizeof(unicode::byte::ISO_2033_1983) / sizeof(unicode::byte::ISO_2033_1983[0]); break;
        case format::ISO_5427: mappingDirectly = true; mapping = unicode::byte::ISO_5427; mappingCount = sizeof(unicode::byte::ISO_5427) / sizeof(unicode::byte::ISO_5427[0]); break;
        case format::ISO_5427_1981: mappingDirectly = true; mapping = unicode::byte::ISO_5427_1981; mappingCount = sizeof(unicode::byte::ISO_5427_1981) / sizeof(unicode::byte::ISO_5427_1981[0]); break;
        case format::ISO_5428_1980: mappingDirectly = true; mapping = unicode::byte::ISO_5428_1980; mappingCount = sizeof(unicode::byte::ISO_5428_1980) / sizeof(unicode::byte::ISO_5428_1980[0]); break;
        case format::ISO_8859_10: mappingDirectly = false; mapping = unicode::byte::ISO_8859_10; mappingCount = sizeof(unicode::byte::ISO_8859_10) / sizeof(unicode::byte::ISO_8859_10[0]); break;
        case format::ISO_8859_11: mappingDirectly = false; mapping = unicode::byte::ISO_8859_11; mappingCount = sizeof(unicode::byte::ISO_8859_11) / sizeof(unicode::byte::ISO_8859_11[0]); break;
        case format::ISO_8859_13: mappingDirectly = false; mapping = unicode::byte::ISO_8859_13; mappingCount = sizeof(unicode::byte::ISO_8859_13) / sizeof(unicode::byte::ISO_8859_13[0]); break;
        case format::ISO_8859_14: mappingDirectly = false; mapping = unicode::byte::ISO_8859_14; mappingCount = sizeof(unicode::byte::ISO_8859_14) / sizeof(unicode::byte::ISO_8859_14[0]); break;
        case format::ISO_8859_15: mappingDirectly = false; mapping = unicode::byte::ISO_8859_15; mappingCount = sizeof(unicode::byte::ISO_8859_15) / sizeof(unicode::byte::ISO_8859_15[0]); break;
        case format::ISO_8859_16: mappingDirectly = false; mapping = unicode::byte::ISO_8859_16; mappingCount = sizeof(unicode::byte::ISO_8859_16) / sizeof(unicode::byte::ISO_8859_16[0]); break;
        case format::ISO_8859_1_1987: mappingDirectly = false; mapping = unicode::byte::ISO_8859_1_1987; mappingCount = sizeof(unicode::byte::ISO_8859_1_1987) / sizeof(unicode::byte::ISO_8859_1_1987[0]); break;
        case format::ISO_8859_2_1987: mappingDirectly = false; mapping = unicode::byte::ISO_8859_2_1987; mappingCount = sizeof(unicode::byte::ISO_8859_2_1987) / sizeof(unicode::byte::ISO_8859_2_1987[0]); break;
        case format::ISO_8859_3_1988: mappingDirectly = false; mapping = unicode::byte::ISO_8859_3_1988; mappingCount = sizeof(unicode::byte::ISO_8859_3_1988) / sizeof(unicode::byte::ISO_8859_3_1988[0]); break;
        case format::ISO_8859_4_1988: mappingDirectly = false; mapping = unicode::byte::ISO_8859_4_1988; mappingCount = sizeof(unicode::byte::ISO_8859_4_1988) / sizeof(unicode::byte::ISO_8859_4_1988[0]); break;
        case format::ISO_8859_5_1988: mappingDirectly = false; mapping = unicode::byte::ISO_8859_5_1988; mappingCount = sizeof(unicode::byte::ISO_8859_5_1988) / sizeof(unicode::byte::ISO_8859_5_1988[0]); break;
        case format::ISO_8859_6_1987: mappingDirectly = false; mapping = unicode::byte::ISO_8859_6_1987; mappingCount = sizeof(unicode::byte::ISO_8859_6_1987) / sizeof(unicode::byte::ISO_8859_6_1987[0]); break;
        case format::ISO_8859_6_E: mappingDirectly = false; mapping = unicode::byte::ISO_8859_6_1987; mappingCount = sizeof(unicode::byte::ISO_8859_6_1987) / sizeof(unicode::byte::ISO_8859_6_1987[0]); break;
        case format::ISO_8859_6_I: mappingDirectly = false; mapping = unicode::byte::ISO_8859_6_1987; mappingCount = sizeof(unicode::byte::ISO_8859_6_1987) / sizeof(unicode::byte::ISO_8859_6_1987[0]); break;
        case format::ISO_8859_7_1987: mappingDirectly = false; mapping = unicode::byte::ISO_8859_7_1987; mappingCount = sizeof(unicode::byte::ISO_8859_7_1987) / sizeof(unicode::byte::ISO_8859_7_1987[0]); break;
        case format::ISO_8859_8_1988: mappingDirectly = false; mapping = unicode::byte::ISO_8859_8_1988; mappingCount = sizeof(unicode::byte::ISO_8859_8_1988) / sizeof(unicode::byte::ISO_8859_8_1988[0]); break;
        case format::ISO_8859_8_E: mappingDirectly = false; mapping = unicode::byte::ISO_8859_8_1988; mappingCount = sizeof(unicode::byte::ISO_8859_8_1988) / sizeof(unicode::byte::ISO_8859_8_1988[0]); break;
        case format::ISO_8859_8_I: mappingDirectly = false; mapping = unicode::byte::ISO_8859_8_1988; mappingCount = sizeof(unicode::byte::ISO_8859_8_1988) / sizeof(unicode::byte::ISO_8859_8_1988[0]); break;
        case format::ISO_8859_9_1989: mappingDirectly = false; mapping = unicode::byte::ISO_8859_9_1989; mappingCount = sizeof(unicode::byte::ISO_8859_9_1989) / sizeof(unicode::byte::ISO_8859_9_1989[0]); break;
        case format::ISO_IR_90: mappingDirectly = true; mapping = unicode::byte::CSN_369103; mappingCount = sizeof(unicode::byte::CSN_369103) / sizeof(unicode::byte::CSN_369103[0]); break;
        case format::IT: mappingDirectly = true; mapping = unicode::byte::IT; mappingCount = sizeof(unicode::byte::IT) / sizeof(unicode::byte::IT[0]); break;
        case format::JIS_C6220_1969_JP: mappingDirectly = true; mapping = unicode::byte::JIS_C6220_1969_JP; mappingCount = sizeof(unicode::byte::JIS_C6220_1969_JP) / sizeof(unicode::byte::JIS_C6220_1969_JP[0]); break;
        case format::JIS_C6220_1969_RO: mappingDirectly = true; mapping = unicode::byte::JIS_C6220_1969_JP; mappingCount = sizeof(unicode::byte::JIS_C6220_1969_JP) / sizeof(unicode::byte::JIS_C6220_1969_JP[0]); break;
        case format::JIS_C6229_1984_B: mappingDirectly = true; mapping = unicode::byte::JIS_C6229_1984_B; mappingCount = sizeof(unicode::byte::JIS_C6229_1984_B) / sizeof(unicode::byte::JIS_C6229_1984_B[0]); break;
        case format::JIS_X0201: mappingDirectly = true; mapping = unicode::byte::JIS_X0201; mappingCount = sizeof(unicode::byte::JIS_X0201) / sizeof(unicode::byte::JIS_X0201[0]); break;
        case format::JUS_I_B1_002: mappingDirectly = true; mapping = unicode::byte::JUS_I_B1_002; mappingCount = sizeof(unicode::byte::JUS_I_B1_002) / sizeof(unicode::byte::JUS_I_B1_002[0]); break;
        case format::KOI8_R: mappingDirectly = false; mapping = unicode::byte::KOI8_R; mappingCount = sizeof(unicode::byte::KOI8_R) / sizeof(unicode::byte::KOI8_R[0]); break;
        case format::KOI8_U: mappingDirectly = false; mapping = unicode::byte::KOI8_U; mappingCount = sizeof(unicode::byte::KOI8_U) / sizeof(unicode::byte::KOI8_U[0]); break;
        case format::KSC5636: mappingDirectly = true; mapping = unicode::byte::KSC5636; mappingCount = sizeof(unicode::byte::KSC5636) / sizeof(unicode::byte::KSC5636[0]); break;
        case format::KZ_1048: mappingDirectly = false; mapping = unicode::byte::KZ_1048; mappingCount = sizeof(unicode::byte::KZ_1048) / sizeof(unicode::byte::KZ_1048[0]); break;
        case format::LATIN_GREEK: mappingDirectly = true; mapping = unicode::byte::LATIN_GREEK; mappingCount = sizeof(unicode::byte::LATIN_GREEK) / sizeof(unicode::byte::LATIN_GREEK[0]); break;
        case format::LATIN_GREEK_1: mappingDirectly = true; mapping = unicode::byte::LATIN_GREEK_1; mappingCount = sizeof(unicode::byte::LATIN_GREEK_1) / sizeof(unicode::byte::LATIN_GREEK_1[0]); break;
        case format::MACINTOSH: mappingDirectly = false; mapping = unicode::byte::MACINTOSH; mappingCount = sizeof(unicode::byte::MACINTOSH) / sizeof(unicode::byte::MACINTOSH[0]); break;
        case format::MSZ_7795_3: mappingDirectly = true; mapping = unicode::byte::MSZ_7795_3; mappingCount = sizeof(unicode::byte::MSZ_7795_3) / sizeof(unicode::byte::MSZ_7795_3[0]); break;
        case format::NATS_DANO: mappingDirectly = true; mapping = unicode::byte::NATS_DANO; mappingCount = sizeof(unicode::byte::NATS_DANO) / sizeof(unicode::byte::NATS_DANO[0]); break;
        case format::NATS_SEFI: mappingDirectly = true; mapping = unicode::byte::NATS_SEFI; mappingCount = sizeof(unicode::byte::NATS_SEFI) / sizeof(unicode::byte::NATS_SEFI[0]); break;
        case format::NC_NC00_10_81: mappingDirectly = true; mapping = unicode::byte::NC_NC00_10_81; mappingCount = sizeof(unicode::byte::NC_NC00_10_81) / sizeof(unicode::byte::NC_NC00_10_81[0]); break;
        case format::NF_Z_62_010: mappingDirectly = true; mapping = unicode::byte::NF_Z_62_010; mappingCount = sizeof(unicode::byte::NF_Z_62_010) / sizeof(unicode::byte::NF_Z_62_010[0]); break;
        case format::NF_Z_62_010__1973: mappingDirectly = true; mapping = unicode::byte::NF_Z_62_010__1973; mappingCount = sizeof(unicode::byte::NF_Z_62_010__1973) / sizeof(unicode::byte::NF_Z_62_010__1973[0]); break;
        case format::NS_4551_1: mappingDirectly = true; mapping = unicode::byte::NS_4551_1; mappingCount = sizeof(unicode::byte::NS_4551_1) / sizeof(unicode::byte::NS_4551_1[0]); break;
        case format::NS_4551_2: mappingDirectly = true; mapping = unicode::byte::NS_4551_2; mappingCount = sizeof(unicode::byte::NS_4551_2) / sizeof(unicode::byte::NS_4551_2[0]); break;
        case format::PT: mappingDirectly = true; mapping = unicode::byte::PT; mappingCount = sizeof(unicode::byte::PT) / sizeof(unicode::byte::PT[0]); break;
        case format::PT2: mappingDirectly = true; mapping = unicode::byte::PT2; mappingCount = sizeof(unicode::byte::PT2) / sizeof(unicode::byte::PT2[0]); break;
        case format::PTCP154: mappingDirectly = false; mapping = unicode::byte::PTCP154; mappingCount = sizeof(unicode::byte::PTCP154) / sizeof(unicode::byte::PTCP154[0]); break;
        case format::SEN_850200_B: mappingDirectly = true; mapping = unicode::byte::SEN_850200_B; mappingCount = sizeof(unicode::byte::SEN_850200_B) / sizeof(unicode::byte::SEN_850200_B[0]); break;
        case format::SEN_850200_C: mappingDirectly = true; mapping = unicode::byte::SEN_850200_C; mappingCount = sizeof(unicode::byte::SEN_850200_C) / sizeof(unicode::byte::SEN_850200_C[0]); break;
        case format::TIS_620: mappingDirectly = false; mapping = unicode::byte::TIS_620; mappingCount = sizeof(unicode::byte::TIS_620) / sizeof(unicode::byte::TIS_620[0]); break;
        case format::VISCII: mappingDirectly = true; mapping = unicode::byte::VISCII; mappingCount = sizeof(unicode::byte::VISCII) / sizeof(unicode::byte::VISCII[0]); break;
        case format::WINDOWS_1250: mappingDirectly = false; mapping = unicode::byte::WINDOWS_1250; mappingCount = sizeof(unicode::byte::WINDOWS_1250) / sizeof(unicode::byte::WINDOWS_1250[0]); break;
        case format::WINDOWS_1251: mappingDirectly = false; mapping = unicode::byte::WINDOWS_1251; mappingCount = sizeof(unicode::byte::WINDOWS_1251) / sizeof(unicode::byte::WINDOWS_1251[0]); break;
        case format::WINDOWS_1252: mappingDirectly = false; mapping = unicode::byte::WINDOWS_1252; mappingCount = sizeof(unicode::byte::WINDOWS_1252) / sizeof(unicode::byte::WINDOWS_1252[0]); break;
        case format::WINDOWS_1253: mappingDirectly = false; mapping = unicode::byte::WINDOWS_1253; mappingCount = sizeof(unicode::byte::WINDOWS_1253) / sizeof(unicode::byte::WINDOWS_1253[0]); break;
        case format::WINDOWS_1254: mappingDirectly = false; mapping = unicode::byte::WINDOWS_1254; mappingCount = sizeof(unicode::byte::WINDOWS_1254) / sizeof(unicode::byte::WINDOWS_1254[0]); break;
        case format::WINDOWS_1255: mappingDirectly = false; mapping = unicode::byte::WINDOWS_1255; mappingCount = sizeof(unicode::byte::WINDOWS_1255) / sizeof(unicode::byte::WINDOWS_1255[0]); break;
        case format::WINDOWS_1256: mappingDirectly = false; mapping = unicode::byte::WINDOWS_1256; mappingCount = sizeof(unicode::byte::WINDOWS_1256) / sizeof(unicode::byte::WINDOWS_1256[0]); break;
        case format::WINDOWS_1257: mappingDirectly = false; mapping = unicode::byte::WINDOWS_1257; mappingCount = sizeof(unicode::byte::WINDOWS_1257) / sizeof(unicode::byte::WINDOWS_1257[0]); break;
        case format::WINDOWS_1258: mappingDirectly = false; mapping = unicode::byte::WINDOWS_1258; mappingCount = sizeof(unicode::byte::WINDOWS_1258) / sizeof(unicode::byte::WINDOWS_1258[0]); break;
        case format::WINDOWS_874: mappingDirectly = false; mapping = unicode::byte::WINDOWS_874; mappingCount = sizeof(unicode::byte::WINDOWS_874) / sizeof(unicode::byte::WINDOWS_874[0]); break;
        case format::X_ADOBE_ZAPF_DINGBATS_ENCODING: mappingDirectly = true; mapping = unicode::byte::X_ADOBE_ZAPF_DINGBATS_ENCODING; mappingCount = sizeof(unicode::byte::X_ADOBE_ZAPF_DINGBATS_ENCODING) / sizeof(unicode::byte::X_ADOBE_ZAPF_DINGBATS_ENCODING[0]); break;
          case format::IBM00924: mappingDirectly = true; mapping = unicode::byte::IBM00924; mappingCount = sizeof unicode::byte::IBM00924 / sizeof(::uint_least16_t); break;
        case format::IBM891: mappingDirectly = true; mapping = unicode::byte::IBM891; mappingCount = sizeof unicode::byte::IBM891 / sizeof(::uint_least16_t); break;
        case format::IBM903: mappingDirectly = true; mapping = unicode::byte::IBM903; mappingCount = sizeof unicode::byte::IBM903 / sizeof(::uint_least16_t); break;
        case format::IEC_P27_1: mappingDirectly = true; mapping = unicode::byte::IEC_P27_1; mappingCount = sizeof unicode::byte::IEC_P27_1 / sizeof(::uint_least16_t); break;
        case format::INIS: mappingDirectly = true; mapping = unicode::byte::INIS; mappingCount = sizeof unicode::byte::INIS / sizeof(::uint_least16_t); break;
        case format::ISO_11548_1: mappingDirectly = true; mapping = unicode::byte::ISO_11548_1; mappingCount = sizeof unicode::byte::ISO_11548_1 / sizeof(::uint_least16_t); break;
        case format::ISO_646_IRV_1983: mappingDirectly = true; mapping = unicode::byte::ISO_646_IRV_1983; mappingCount = sizeof unicode::byte::ISO_646_IRV_1983 / sizeof(::uint_least16_t); break;
        case format::BS_VIEWDATA: mappingDirectly = true; mapping = unicode::byte::BS_VIEWDATA; mappingCount = sizeof unicode::byte::BS_VIEWDATA / sizeof(::uint_least16_t); break;
        case format::DK_US: mappingDirectly = true; mapping = unicode::byte::DK_US; mappingCount = sizeof unicode::byte::DK_US / sizeof(::uint_least16_t); break;
        case format::ISO_646_BASIC_1983: mappingDirectly = true; mapping = unicode::byte::ISO_646_BASIC_1983; mappingCount = sizeof unicode::byte::ISO_646_BASIC_1983 / sizeof(::uint_least16_t); break;
        case format::JUS_I_B1_003_MAC: mappingDirectly = true; mapping = unicode::byte::JUS_I_B1_003_MAC; mappingCount = sizeof unicode::byte::JUS_I_B1_003_MAC / sizeof(::uint_least16_t); break;
        case format::JUS_I_B1_003_SERB: mappingDirectly = true; mapping = unicode::byte::JUS_I_B1_003_SERB; mappingCount = sizeof unicode::byte::JUS_I_B1_003_SERB / sizeof(::uint_least16_t); break;
        case format::NATS_DANO_ADD: mappingDirectly = true; mapping = unicode::byte::NATS_DANO_ADD; mappingCount = sizeof unicode::byte::NATS_DANO_ADD / sizeof(::uint_least16_t); break;
        case format::NATS_SEFI_ADD: mappingDirectly = true; mapping = unicode::byte::NATS_SEFI_ADD; mappingCount = sizeof unicode::byte::NATS_SEFI_ADD / sizeof(::uint_least16_t); break;
        case format::US_DK: mappingDirectly = true; mapping = unicode::byte::US_DK; mappingCount = sizeof unicode::byte::US_DK / sizeof(::uint_least16_t); break;
        default:;
        }
        if (NULL != mapping) {
          if (not mappingDirectly and scalar < 0x80u) {
            bytes[width++] = static_cast<unsigned char>(scalar);
          } else for (::std::size_t index = 0u; index != mappingCount; ++index)
          if (0xFFFFu != mapping[index] and mapping[index] == scalar) { bytes[width++] = static_cast<unsigned char>(mappingDirectly ? index : 128u + index); break; }
        }
      }

      // ->> Two-byte assignments differ between GB18030:2005 and GB18030:2022.
      if (0u == width and (STRATEGY_FORMAT_GB18030_2005 == strategy or STRATEGY_FORMAT_GB18030_2022 == strategy)) {
        for (::std::size_t index = 0u; index != sizeof unicode::gb18030::TWO_BYTE / sizeof(struct unicode::gb18030); ++index)
        if (scalar == (STRATEGY_FORMAT_GB18030_2005 == strategy ? unicode::gb18030::TWO_BYTE[index].previous : unicode::gb18030::TWO_BYTE[index].current)) {
          bytes[width++] = static_cast<unsigned char>(unicode::gb18030::TWO_BYTE[index].key >> 8u);
          bytes[width++] = static_cast<unsigned char>(unicode::gb18030::TWO_BYTE[index].key);
          break;
        }
      }
      // ->> GBK's historical PUA representations are not GB18030-2005/2022 identities.
      if (0u == width and format::GBK == encoding) {
        struct { ::uint_least32_t unicode; ::uint_least16_t sequence; } const exceptions[] = {
          {0xE78Du, 0xA6D9u}, {0xE78Eu, 0xA6DAu}, {0xE78Fu, 0xA6DBu}, {0xE790u, 0xA6DCu},
          {0xE791u, 0xA6DDu}, {0xE792u, 0xA6DEu}, {0xE793u, 0xA6DFu}, {0xE794u, 0xA6ECu},
          {0xE795u, 0xA6EDu}, {0xE796u, 0xA6F3u}, {0xE81Eu, 0xFE59u}, {0xE826u, 0xFE61u},
          {0xE82Bu, 0xFE66u}, {0xE82Cu, 0xFE67u}, {0xE832u, 0xFE6Du}, {0xE843u, 0xFE7Eu},
          {0xE854u, 0xFE90u}, {0xE864u, 0xFEA0u}
        };
        if (format::GBK == encoding and 0x20ACu == scalar) { bytes[width++] = 0x80u; }
        else for (::std::size_t index = 0u; index != sizeof exceptions / sizeof exceptions[0]; ++index)
        if (scalar == exceptions[index].unicode) {
          bytes[width++] = static_cast<unsigned char>(exceptions[index].sequence >> 8u);
          bytes[width++] = static_cast<unsigned char>(exceptions[index].sequence);
          break;
        }
      }
      // ->> GB18030-2022 swaps 18 previously assigned four-byte scalars for PUA placeholders.
      if (0u == width and STRATEGY_FORMAT_GB18030_2022 == strategy) {
        for (::std::size_t index = 0u; index != sizeof unicode::gb18030::FOUR_BYTE / sizeof(struct unicode::gb18030); ++index)
        if (scalar == unicode::gb18030::FOUR_BYTE[index].current) {
          ::uint_least32_t pointer = unicode::gb18030::FOUR_BYTE[index].key;
          bytes[3] = static_cast<unsigned char>(0x30u + pointer % 10u); pointer /= 10u;
          bytes[2] = static_cast<unsigned char>(0x81u + pointer % 126u); pointer /= 126u;
          bytes[1] = static_cast<unsigned char>(0x30u + pointer % 10u); pointer /= 10u;
          bytes[0] = static_cast<unsigned char>(0x81u + pointer);
          width = 4u;
          break;
        }
      }
      // ->> WHATWG Shift_JIS special bytes and Windows EUDC (0xF040–0xF9FC).
      if (0u == width and (format::SHIFT_JIS == encoding or format::WINDOWS_31J == encoding)) {
        if (0x0080u == scalar) bytes[width++] = 0x80u;
        else if (0x00A5u == scalar) bytes[width++] = 0x5Cu;
        else if (0x203Eu == scalar) bytes[width++] = 0x7Eu;
        else if (scalar >= 0xFF61u and scalar <= 0xFF9Fu) bytes[width++] = static_cast<unsigned char>(0xA1u + scalar - 0xFF61u);
        else if (scalar >= 0xE000u and scalar <= 0xE757u) {
          ::uint_least32_t const pointer = 8836u + scalar - 0xE000u;
          ::uint_least32_t const lead = pointer / 188u;
          ::uint_least32_t const trail = pointer % 188u;
          bytes[width++] = static_cast<unsigned char>(lead + (lead < 31u ? 0x81u : 0xC1u));
          bytes[width++] = static_cast<unsigned char>(trail + (trail < 63u ? 0x40u : 0x41u));
        }
      }
      // ->> GB18030: pointer 7457 is the exceptional four-byte representation for U+E7C7.
      if (0u == width and (STRATEGY_FORMAT_GB18030_2005 == strategy or STRATEGY_FORMAT_GB18030_2022 == strategy) and 0xE7C7u == scalar) {
        ::uint_least32_t pointer = 7457u;
        bytes[3] = static_cast<unsigned char>(0x30u + pointer % 10u); pointer /= 10u;
        bytes[2] = static_cast<unsigned char>(0x81u + pointer % 126u); pointer /= 126u;
        bytes[1] = static_cast<unsigned char>(0x30u + pointer % 10u); pointer /= 10u;
        bytes[0] = static_cast<unsigned char>(0x81u + pointer);
        width = 4u;
      }

      if (0u == width and (format::SHIFT_JIS == encoding or format::WINDOWS_31J == encoding) and 0x2212u == scalar) {
        struct unicode::multibyte const* const mappings = format::SHIFT_JIS == encoding ? unicode::multibyte::SHIFT_JIS : unicode::multibyte::WINDOWS_31J;
        ::std::size_t const count = format::SHIFT_JIS == encoding ? sizeof unicode::multibyte::SHIFT_JIS / sizeof(struct unicode::multibyte) : sizeof unicode::multibyte::WINDOWS_31J / sizeof(struct unicode::multibyte);
        for (::std::size_t index = 0u; index != count; ++index)
        if (0xFF0Du == mappings[index].scalar) {
          bytes[width++] = static_cast<unsigned char>(mappings[index].sequence >> 8u);
          bytes[width++] = static_cast<unsigned char>(mappings[index].sequence);
          break;
        }
      }
      // ->> Multi-scalar TSCII entries are matched by the outer sequence encoder.
      if (0u == width and format::TSCII == encoding) {
        for (unsigned index = 0u; index != 256u; ++index)
        if (0xFFFFu != unicode::byte::TSCII[index][0] and unicode::byte::TSCII[index][0] == scalar and 0u == unicode::byte::TSCII[index][1]) { bytes[width++] = static_cast<unsigned char>(index); break; }
      }

      if (0u == width) {
        switch (encoding) {
          case format::BIG5: entries = unicode::multibyte::BIG5; entryCount = sizeof(unicode::multibyte::BIG5) / sizeof(unicode::multibyte::BIG5[0]); break;
          case format::BIG5_HKSCS: entries = unicode::multibyte::BIG5_HKSCS; entryCount = sizeof(unicode::multibyte::BIG5_HKSCS) / sizeof(unicode::multibyte::BIG5_HKSCS[0]); break;
          case format::CP51932: entries = unicode::multibyte::CP51932; entryCount = sizeof(unicode::multibyte::CP51932) / sizeof(unicode::multibyte::CP51932[0]); break;
          case format::EUC_JP: entries = unicode::multibyte::EUC_JP; entryCount = sizeof(unicode::multibyte::EUC_JP) / sizeof(unicode::multibyte::EUC_JP[0]); break;
          case format::EUC_KR: entries = unicode::multibyte::EUC_KR; entryCount = sizeof(unicode::multibyte::EUC_KR) / sizeof(unicode::multibyte::EUC_KR[0]); break;
          case format::EUC_TW: entries = unicode::multibyte::EUC_TW; entryCount = sizeof(unicode::multibyte::EUC_TW) / sizeof(unicode::multibyte::EUC_TW[0]); break;
          case format::GB18030: case format::GB18030_2005: case format::GB18030_2022: entries = unicode::multibyte::GB18030; entryCount = sizeof(unicode::multibyte::GB18030) / sizeof(unicode::multibyte::GB18030[0]); break;
          case format::GB2312: entries = unicode::multibyte::GB2312; entryCount = sizeof(unicode::multibyte::GB2312) / sizeof(unicode::multibyte::GB2312[0]); break;
          case format::GBK: entries = unicode::multibyte::GBK; entryCount = sizeof(unicode::multibyte::GBK) / sizeof(unicode::multibyte::GBK[0]); break;
          case format::JOHAB: entries = unicode::multibyte::JOHAB; entryCount = sizeof(unicode::multibyte::JOHAB) / sizeof(unicode::multibyte::JOHAB[0]); break;
          case format::SHIFT_JIS: entries = unicode::multibyte::SHIFT_JIS; entryCount = sizeof(unicode::multibyte::SHIFT_JIS) / sizeof(unicode::multibyte::SHIFT_JIS[0]); break;
          case format::WINDOWS_31J: entries = unicode::multibyte::WINDOWS_31J; entryCount = sizeof(unicode::multibyte::WINDOWS_31J) / sizeof(unicode::multibyte::WINDOWS_31J[0]); break;
          case format::WINDOWS_949: entries = unicode::multibyte::WINDOWS_949; entryCount = sizeof(unicode::multibyte::WINDOWS_949) / sizeof(unicode::multibyte::WINDOWS_949[0]); break;
          case format::GB_2312_80: entries = unicode::multibyte::GB2312; entryCount = sizeof(unicode::multibyte::GB2312) / sizeof(unicode::multibyte::GB2312[0]); break;
          case format::JIS_C6226_1978: entries = unicode::multibyte::JIS_C6226_1978; entryCount = sizeof unicode::multibyte::JIS_C6226_1978 / sizeof(struct unicode::multibyte); break;
          case format::JIS_C6226_1983: entries = unicode::multibyte::EUC_JP; entryCount = sizeof(unicode::multibyte::EUC_JP) / sizeof(unicode::multibyte::EUC_JP[0]); break;
          case format::JIS_X0212_1990: entries = unicode::multibyte::EUC_JP; entryCount = sizeof(unicode::multibyte::EUC_JP) / sizeof(unicode::multibyte::EUC_JP[0]); break;
          case format::KS_C_5601_1987: entries = unicode::multibyte::EUC_KR; entryCount = sizeof(unicode::multibyte::EUC_KR) / sizeof(unicode::multibyte::EUC_KR[0]); break;
          default:;
        }
        if (NULL != entries) {
          if (scalar < 0x80u and
              format::GB_2312_80 != encoding and format::JIS_C6226_1978 != encoding and format::JIS_C6226_1983 != encoding and
              format::JIS_X0212_1990 != encoding and format::KS_C_5601_1987 != encoding) {
            bytes[width++] = static_cast<unsigned char>(scalar);
          } else for (::std::size_t index = 0u; index != entryCount; ++index) {
            ::uint_least32_t sequence = entries[index].sequence;
            if (entries[index].scalar != scalar) continue;
            if (STRATEGY_FORMAT_GB18030_2005 == strategy or STRATEGY_FORMAT_GB18030_2022 == strategy) {
              bool replaced = false;
              for (::std::size_t revisionIndex = 0u; revisionIndex != sizeof unicode::gb18030::TWO_BYTE / sizeof(struct unicode::gb18030); ++revisionIndex)
              if (sequence == unicode::gb18030::TWO_BYTE[revisionIndex].key) { replaced = true; break; }
              if (replaced) continue;
            }
            // ->> The four known multi-scalar Big5-HKSCS entries are matched by the outer sequence encoder.
            if (format::BIG5_HKSCS == encoding and (0x8862u == sequence or 0x8864u == sequence or 0x88A3u == sequence or 0x88A5u == sequence)) continue; // ->> Multi-scalar mappings cannot encode a single scalar
            if (format::JIS_X0212_1990 == encoding and 0x8Fu != (sequence >> 16u)) continue;
            if (STRATEGY_DOUBLE_94 == strategy and (
                (sequence & 0xFFu) < 0xA1u or (sequence & 0xFFu) > 0xFEu or
                ((sequence >> 8u) & 0xFFu) < 0xA1u or ((sequence >> 8u) & 0xFFu) > 0xFEu or
                (format::JIS_X0212_1990 != encoding and sequence > 0xFFFFu))) continue;
            if (format::GB_2312_80 == encoding or format::JIS_C6226_1978 == encoding or format::JIS_C6226_1983 == encoding or
                format::JIS_X0212_1990 == encoding or format::KS_C_5601_1987 == encoding) {
              bytes[0] = static_cast<unsigned char>(((sequence >> 8u) & 0xFFu) - 0x80u);
              bytes[1] = static_cast<unsigned char>((sequence & 0xFFu) - 0x80u);
              width    = 2u;
            } else {
              if (sequence > 0xFFFFFFu) bytes[width++] = static_cast<unsigned char>(sequence >> 24u);
              if (sequence > 0xFFFFu)   bytes[width++] = static_cast<unsigned char>(sequence >> 16u);
              if (sequence > 0xFFu)     bytes[width++] = static_cast<unsigned char>(sequence >> 8u);
              bytes[width++] = static_cast<unsigned char>(sequence);
            }
            break;
          }
        }
      }

      if (0u == width and (STRATEGY_FORMAT_GB18030_2005 == strategy or STRATEGY_FORMAT_GB18030_2022 == strategy)) {
        for (::std::size_t index = 0u; index != sizeof(unicode::gb18030::GB18030) / sizeof(struct unicode::gb18030); ++index) {
          struct unicode::gb18030 const& range = unicode::gb18030::GB18030[index];
          ::uint_least32_t sequenceIndex = 0u;
          if (scalar < range.scalar or scalar - range.scalar > range.end - range.begin) continue;
          sequenceIndex = range.begin + scalar - range.scalar;
          bytes[3] = static_cast<unsigned char>(0x30u + sequenceIndex % 10u); sequenceIndex /= 10u;
          bytes[2] = static_cast<unsigned char>(0x81u + sequenceIndex % 126u); sequenceIndex /= 126u;
          bytes[1] = static_cast<unsigned char>(0x30u + sequenceIndex % 10u); sequenceIndex /= 10u;
          bytes[0] = static_cast<unsigned char>(0x81u + sequenceIndex);
          width = 4u;
          break;
        }
      }

      if (0u == width and format::US_ASCII == encoding and scalar < 0x80u)
      bytes[width++] = static_cast<unsigned char>(scalar);

      // UPDATE (Lapys) -> Add explicit reverse maps for remaining declared formats absent from the mapping switch; aliases should be verified independently before sharing a table.
      if (0u == width) return state::UNSUPPORTED;
      if (0u != capacity and capacity < width) return state::INSUFFICIENT;
      if (NULL != text) {
        (void) ::std::memcpy(text, bytes, width);
        if (NULL != encodeState) {
          if (STRATEGY_FORMAT_UTF_7 == strategy or STRATEGY_FORMAT_UTF_7_IMAP == strategy)
          encodeState -> encoder.utf7 = utf7;
          if (STRATEGY_FORMAT_UCS_2 == strategy or STRATEGY_FORMAT_UCS_4 == strategy or
              STRATEGY_FORMAT_UTF_16 == strategy or STRATEGY_FORMAT_UTF_16BE == strategy or STRATEGY_FORMAT_UTF_16LE == strategy or
              STRATEGY_FORMAT_UTF_32 == strategy or STRATEGY_FORMAT_UTF_32BE == strategy or STRATEGY_FORMAT_UTF_32LE == strategy)
          encodeState -> endianness = endianness;
        }
      }
      return width;
    }
  };

  // --> A single legacy byte can represent several Unicode scalars.
  if (0u != scalarLength and NULL == scalars) return state::MALFORMED;
  if (0u != (policy & ENCODE_FINISH) and 0u != scalarLength) return state::MALFORMED;

  if (format::TSCII == encoding and scalarLength >= 2u and scalarLength <= 4u) {
    for (unsigned index = 0u; index != 256u; ++index) {
      // --> The final required slot must be populated; U+0000 is not a padding marker.
      if (0u == unicode::byte::TSCII[index][scalarLength - 1u]) continue;
      bool matching = true;
      for (::std::size_t position = 0u; position != 4u; ++position) {
        ::uint_least32_t const unicode = position < scalarLength ? scalars[position] : 0u;
        if (unicode != unicode::byte::TSCII[index][position]) { matching = false; break; }
      }
      if (matching) {
        if (0u != capacity and capacity < 1u) return state::INSUFFICIENT;
        if (NULL != text) text[0] = static_cast<unsigned char>(index);
        return 1u;
      }
    }
  }

  if (format::BIG5_HKSCS == encoding and 2u == scalarLength) {
    ::uint_least32_t sequence = 0u;
    if (0x00CAu == scalars[0]) sequence = 0x0304u == scalars[1] ? 0x8862u : 0x030Cu == scalars[1] ? 0x8864u : 0u;
    if (0x00EAu == scalars[0]) sequence = 0x0304u == scalars[1] ? 0x88A3u : 0x030Cu == scalars[1] ? 0x88A5u : 0u;
    if (0u != sequence) {
      if (0u != capacity and capacity < 2u) return state::INSUFFICIENT;
      if (NULL != text) { text[0] = static_cast<unsigned char>(sequence >> 8u); text[1] = static_cast<unsigned char>(sequence); }
      return 2u;
    }
  }

  // --> Probe using private storage, then commit output/state only if all scalars fit.
  struct state cursor;
  ::std::size_t total = 0u;
  unsigned char temporary[32] = {};
  if (NULL != encodeState) cursor = *encodeState;
  else cursor.reset(&state::encoder, encoding);

  if (0u == scalarLength and 0u != (policy & ENCODE_FINISH)) {
    ::std::size_t const width = scalar_encoder::one(encoding, temporary, 0u, sizeof temporary, policy, NULL == encodeState ? NULL : &cursor);
    if (width >= state::UNSUPPORTED) return width;
    if (0u != capacity and capacity < width) return state::INSUFFICIENT;
    if (NULL != text) {
      if (0u != width) (void) ::std::memcpy(text, temporary, width);
      if (NULL != encodeState) *encodeState = cursor;
    }
    return width;
  }

  for (::std::size_t index = 0u; index != scalarLength; ++index) {
    ::std::size_t const width = scalar_encoder::one(encoding, temporary, scalars[index], sizeof temporary, policy, NULL == encodeState ? NULL : &cursor);
    if (width >= state::UNSUPPORTED) return width;
    if (total > state::UNSUPPORTED - width) return state::INSUFFICIENT;
    total += width;
  }
  if (0u != capacity and capacity < total) return state::INSUFFICIENT;
  if (NULL == text) return total;

  if (NULL != encodeState) cursor = *encodeState;
  for (::std::size_t index = 0u, offset = 0u; index != scalarLength; ++index) {
    ::std::size_t const width = scalar_encoder::one(encoding, text + offset, scalars[index], total - offset, policy, NULL == encodeState ? NULL : &cursor);
    if (width >= state::UNSUPPORTED) return width;
    offset += width;
  }
  if (NULL != encodeState) *encodeState = cursor;
  return total;
}

// ->> Decode one encoded character or shifted UTF-7 run to a sequence of Unicode scalars.
// ->> NULL output performs a non-mutating size query. A command emits zero scalars.
// ->> The caller must provide enough uint_least32_t slots;
extern "C" ::std::size_t decode(enum format::encoding const encoding, unsigned char const character[], ::std::size_t const byteLength = 0u, ::uint_least32_t scalars[] = NULL, struct state* const decodeState = NULL) /* noexcept */ {
  struct scalar_decoder /* final */ {
    static ::std::size_t one(unsigned char const character[], enum format::encoding const encoding, ::std::size_t const byteLength, struct state* const decodeState) /* noexcept */ {
      typedef struct state nostate;
      struct utf7 /* final */ {
        // ... ->> UTF-7 shifted runs yield one Unicode scalar per call so keep the source pointer at the run’s start until the last scalar has been delivered
        static ::std::size_t shifted(unsigned char const character[], enum format::encoding const encoding, struct state* const state) /* noexcept */ {
          for (::uint_least16_t highSurrogate = 0u; state -> decoder.utf7.byteCount != state -> decoder.utf7.offset; ) {
            unsigned char const byte = character[state -> decoder.utf7.offset++];

            // ...
            if      ('+' == byte)                                          state -> decoder.utf7.bitBuffer = (state -> decoder.utf7.bitBuffer << 6u) | 62u;
            else if (byte == (format::UTF_7_IMAP == encoding ? ',' : '/')) state -> decoder.utf7.bitBuffer = (state -> decoder.utf7.bitBuffer << 6u) | 63u;
            else if (byte >= 'A' and byte <= 'Z')                          state -> decoder.utf7.bitBuffer = (state -> decoder.utf7.bitBuffer << 6u) | (byte - 'A');
            else if (byte >= 'a' and byte <= 'z')                          state -> decoder.utf7.bitBuffer = (state -> decoder.utf7.bitBuffer << 6u) | (byte - 'a' + 26u);
            else if (byte >= '0' and byte <= '9')                          state -> decoder.utf7.bitBuffer = (state -> decoder.utf7.bitBuffer << 6u) | (byte - '0' + 52u);
            else                                                           break; // ->> '-' or implicit run terminator

            state -> decoder.utf7.bitCount += 6u;

            if (state -> decoder.utf7.bitCount >= 16u) {
              ::uint_least16_t unit;

              // ...
              state -> decoder.utf7.bitCount -= 16u;
              unit                    = (state -> decoder.utf7.bitBuffer >> state -> decoder.utf7.bitCount) & 0xFFFFu;
              state -> decoder.utf7.bitBuffer     &= (static_cast< ::uint_least32_t>(1u) << state -> decoder.utf7.bitCount) - 1u;

              if (unit >= 0xD800u and unit <= 0xDBFFu) {
                highSurrogate = unit;
                continue;
              }

              state -> decoder.utf7.pendingCount--;
              state -> decoder.characterCount = 1u;
              state -> decoder.offset        += 0u == state -> decoder.utf7.pendingCount ? state -> decoder.utf7.byteCount : 0u;

              return 0u != highSurrogate ? 0x10000u + ((static_cast< ::uint_least32_t>(highSurrogate) - 0xD800u) << 10u) + (unit - 0xDC00u) : unit;
            }
          }

          return state::MALFORMED; // ->> Inconsistent UTF-7 parser state
        }
      };

      ::std::size_t                                                                                         width           = 0u;
      struct state                                                                                         &state           = NULL == decodeState ? const_cast<struct state&>(static_cast<struct state const&>(nostate())) : *decodeState;
      enum   policy const                                                                                   strategy        = format::strategy(encoding);
      ::std::size_t const                                                                                   position        = state.decoder.offset;
      bool                                                                                                  mappingDirectly = false;
      ::uint_least16_t const                                                                               *mapping         = NULL;
      ::std::size_t                                                                                   const length          = byteLength;
      enum policy                                                                                     const endianness      = state.endianness;
      enum /* : unsigned char:3 */ { CATEGORY, CATEGORY_ASCII, CATEGORY_DOUBLE_94, CATEGORY_UNICODE } const category        = (
        STRATEGY_FORMAT_CESU_8 == strategy or
        STRATEGY_FORMAT_UCS_2  == strategy or STRATEGY_FORMAT_UCS_4      == strategy or
        STRATEGY_FORMAT_UTF_16 == strategy or STRATEGY_FORMAT_UTF_16BE   == strategy or STRATEGY_FORMAT_UTF_16LE == strategy or
        STRATEGY_FORMAT_UTF_32 == strategy or STRATEGY_FORMAT_UTF_32BE   == strategy or STRATEGY_FORMAT_UTF_32LE == strategy or
        STRATEGY_FORMAT_UTF_7  == strategy or STRATEGY_FORMAT_UTF_7_IMAP == strategy or
        STRATEGY_FORMAT_UTF_8  == strategy
          ? CATEGORY_UNICODE :

        format::GB_2312_80     == encoding or
        format::JIS_C6226_1978 == encoding or format::JIS_C6226_1983 == encoding or format::JIS_X0212_1990 == encoding or
        format::KS_C_5601_1987 == encoding
          ? CATEGORY_DOUBLE_94 :

        format::BIG5        == encoding or format::BIG5_HKSCS == encoding or
        format::CP51932     == encoding or
        format::EUC_JP      == encoding or format::EUC_KR      == encoding or format::EUC_TW   == encoding or
        format::GB18030     == encoding or format::GB18030_2005 == encoding or format::GB18030_2022 == encoding or format::GB2312      == encoding or format::GBK      == encoding or
        format::JOHAB       == encoding or format::SHIFT_JIS   == encoding or format::US_ASCII == encoding or
        format::WINDOWS_31J == encoding or format::WINDOWS_949 == encoding
          ? CATEGORY_ASCII :

        CATEGORY
      );

      // ...
      if ((format::UTF_7 == encoding or format::UTF_7_IMAP == encoding) and (0u != state.decoder.utf7.pendingCount and NULL != decodeState))
      return utf7::shifted(character, encoding, &state);

      switch (encoding) {
        // ->> Restrict byte-mapped encodings to explicitly supplied Unicode mappings; Multibyte multibyte formats use embedded mappings and GB18030 range conversion
        case format::ANSI_X3_110_1983: mapping = unicode::byte::ANSI_X3_110_1983; mappingDirectly = true; break;
        case format::T_61_8BIT:        mapping = unicode::byte::T_61_8BIT;        mappingDirectly = true; break;
        case format::ADOBE_STANDARD_ENCODING:        mapping = unicode::byte::ADOBE_STANDARD_ENCODING;        mappingDirectly = true;  break;
        case format::ADOBE_SYMBOL_ENCODING:          mapping = unicode::byte::ADOBE_SYMBOL_ENCODING;          mappingDirectly = true;  break;
        case format::ASMO_449:                       mapping = unicode::byte::ASMO_449;                       mappingDirectly = true;  break;
        case format::BRF:                            mapping = unicode::byte::BRF;                            mappingDirectly = true;  break;
        case format::BS_4730:                        mapping = unicode::byte::BS_4730;                        mappingDirectly = true;  break;
        case format::CSA_Z243_4_1985_1:              mapping = unicode::byte::CSA_Z243_4_1985_1;              mappingDirectly = true;  break;
        case format::CSA_Z243_4_1985_2:              mapping = unicode::byte::CSA_Z243_4_1985_2;              mappingDirectly = true;  break;
        case format::CSN_369103:                     mapping = unicode::byte::CSN_369103;                     mappingDirectly = true;  break;
        case format::DIN_66003:                      mapping = unicode::byte::DIN_66003;                      mappingDirectly = true;  break;
        case format::DS_2089:                        mapping = unicode::byte::DS_2089;                        mappingDirectly = true;  break;
        case format::EBCDIC_AT_DE:                   mapping = unicode::byte::EBCDIC_AT_DE;                   mappingDirectly = true;  break;
        case format::EBCDIC_AT_DE_A:                 mapping = unicode::byte::EBCDIC_AT_DE_A;                 mappingDirectly = true;  break;
        case format::EBCDIC_CA_FR:                   mapping = unicode::byte::EBCDIC_CA_FR;                   mappingDirectly = true;  break;
        case format::EBCDIC_DK_NO:                   mapping = unicode::byte::EBCDIC_DK_NO;                   mappingDirectly = true;  break;
        case format::EBCDIC_DK_NO_A:                 mapping = unicode::byte::EBCDIC_DK_NO_A;                 mappingDirectly = true;  break;
        case format::EBCDIC_ES:                      mapping = unicode::byte::EBCDIC_ES;                      mappingDirectly = true;  break;
        case format::EBCDIC_ES_A:                    mapping = unicode::byte::EBCDIC_ES_A;                    mappingDirectly = true;  break;
        case format::EBCDIC_ES_S:                    mapping = unicode::byte::EBCDIC_ES_S;                    mappingDirectly = true;  break;
        case format::EBCDIC_FI_SE:                   mapping = unicode::byte::EBCDIC_FI_SE;                   mappingDirectly = true;  break;
        case format::EBCDIC_FI_SE_A:                 mapping = unicode::byte::EBCDIC_FI_SE_A;                 mappingDirectly = true;  break;
        case format::EBCDIC_FR:                      mapping = unicode::byte::EBCDIC_FR;                      mappingDirectly = true;  break;
        case format::EBCDIC_IT:                      mapping = unicode::byte::EBCDIC_IT;                      mappingDirectly = true;  break;
        case format::EBCDIC_PT:                      mapping = unicode::byte::EBCDIC_PT;                      mappingDirectly = true;  break;
        case format::EBCDIC_UK:                      mapping = unicode::byte::EBCDIC_UK;                      mappingDirectly = true;  break;
        case format::EBCDIC_US:                      mapping = unicode::byte::EBCDIC_US;                      mappingDirectly = true;  break;
        case format::ES:                             mapping = unicode::byte::ES;                             mappingDirectly = true;  break;
        case format::ES2:                            mapping = unicode::byte::ES2;                            mappingDirectly = true;  break;
        case format::GB_1988_80:                     mapping = unicode::byte::GB_1988_80;                     mappingDirectly = true;  break;
        case format::GREEK7:                         mapping = unicode::byte::GREEK7;                         mappingDirectly = true;  break;
        case format::GREEK7_OLD:                     mapping = unicode::byte::GREEK7_OLD;                     mappingDirectly = true;  break;
        case format::GREEK_CCITT:                    mapping = unicode::byte::GREEK_CCITT;                    mappingDirectly = true;  break;
        case format::IBM01140:                       mapping = unicode::byte::IBM01140;                       mappingDirectly = true;  break;
        case format::IBM01141:                       mapping = unicode::byte::IBM01141;                       mappingDirectly = true;  break;
        case format::IBM01142:                       mapping = unicode::byte::IBM01142;                       mappingDirectly = true;  break;
        case format::IBM01143:                       mapping = unicode::byte::IBM01143;                       mappingDirectly = true;  break;
        case format::IBM01144:                       mapping = unicode::byte::IBM01144;                       mappingDirectly = true;  break;
        case format::IBM01145:                       mapping = unicode::byte::IBM01145;                       mappingDirectly = true;  break;
        case format::IBM01146:                       mapping = unicode::byte::IBM01146;                       mappingDirectly = true;  break;
        case format::IBM01147:                       mapping = unicode::byte::IBM01147;                       mappingDirectly = true;  break;
        case format::IBM01148:                       mapping = unicode::byte::IBM01148;                       mappingDirectly = true;  break;
        case format::IBM01149:                       mapping = unicode::byte::IBM01149;                       mappingDirectly = true;  break;
        case format::IBM037:                         mapping = unicode::byte::IBM037;                         mappingDirectly = true;  break;
        case format::IBM038:                         mapping = unicode::byte::IBM038;                         mappingDirectly = true;  break;
        case format::IBM1026:                        mapping = unicode::byte::IBM1026;                        mappingDirectly = true;  break;
        case format::IBM1047:                        mapping = unicode::byte::IBM1047;                        mappingDirectly = true;  break;
        case format::IBM273:                         mapping = unicode::byte::IBM273;                         mappingDirectly = true;  break;
        case format::IBM274:                         mapping = unicode::byte::IBM274;                         mappingDirectly = true;  break;
        case format::IBM275:                         mapping = unicode::byte::IBM275;                         mappingDirectly = true;  break;
        case format::IBM277:                         mapping = unicode::byte::IBM277;                         mappingDirectly = true;  break;
        case format::IBM278:                         mapping = unicode::byte::IBM278;                         mappingDirectly = true;  break;
        case format::IBM280:                         mapping = unicode::byte::IBM280;                         mappingDirectly = true;  break;
        case format::IBM281:                         mapping = unicode::byte::IBM281;                         mappingDirectly = true;  break;
        case format::IBM284:                         mapping = unicode::byte::IBM284;                         mappingDirectly = true;  break;
        case format::IBM285:                         mapping = unicode::byte::IBM285;                         mappingDirectly = true;  break;
        case format::IBM290:                         mapping = unicode::byte::IBM290;                         mappingDirectly = true;  break;
        case format::IBM297:                         mapping = unicode::byte::IBM297;                         mappingDirectly = true;  break;
        case format::IBM420:                         mapping = unicode::byte::IBM420;                         mappingDirectly = true;  break;
        case format::IBM423:                         mapping = unicode::byte::IBM423;                         mappingDirectly = true;  break;
        case format::IBM424:                         mapping = unicode::byte::IBM424;                         mappingDirectly = true;  break;
        case format::IBM500:                         mapping = unicode::byte::IBM500;                         mappingDirectly = true;  break;
        case format::IBM864:                         mapping = unicode::byte::IBM864;                         mappingDirectly = true;  break;
        case format::IBM870:                         mapping = unicode::byte::IBM870;                         mappingDirectly = true;  break;
        case format::IBM871:                         mapping = unicode::byte::IBM871;                         mappingDirectly = true;  break;
        case format::IBM880:                         mapping = unicode::byte::IBM880;                         mappingDirectly = true;  break;
        case format::IBM905:                         mapping = unicode::byte::IBM905;                         mappingDirectly = true;  break;
        case format::IBM918:                         mapping = unicode::byte::IBM918;                         mappingDirectly = true;  break;
        case format::IBM_THAI:                       mapping = unicode::byte::IBM_THAI;                       mappingDirectly = true;  break;
        case format::INIS_8:                         mapping = unicode::byte::INIS_8;                         mappingDirectly = true;  break;
        case format::INIS_CYRILLIC:                  mapping = unicode::byte::INIS_CYRILLIC;                  mappingDirectly = true;  break;
        case format::ISO_2033_1983:                  mapping = unicode::byte::ISO_2033_1983;                  mappingDirectly = true;  break;
        case format::ISO_5427:                       mapping = unicode::byte::ISO_5427;                       mappingDirectly = true;  break;
        case format::ISO_5427_1981:                  mapping = unicode::byte::ISO_5427_1981;                  mappingDirectly = true;  break;
        case format::ISO_5428_1980:                  mapping = unicode::byte::ISO_5428_1980;                  mappingDirectly = true;  break;
        case format::ISO_IR_90:                      mapping = unicode::byte::CSN_369103;                     mappingDirectly = true;  break;
        case format::IT:                             mapping = unicode::byte::IT;                             mappingDirectly = true;  break;
        case format::JIS_C6220_1969_JP:              mapping = unicode::byte::JIS_C6220_1969_JP;              mappingDirectly = true;  break;
        case format::JIS_C6220_1969_RO:              mapping = unicode::byte::JIS_C6220_1969_JP;              mappingDirectly = true;  break;
        case format::JIS_C6229_1984_B:               mapping = unicode::byte::JIS_C6229_1984_B;               mappingDirectly = true;  break;
        case format::JIS_X0201:                      mapping = unicode::byte::JIS_X0201;                      mappingDirectly = true;  break;
        case format::JUS_I_B1_002:                   mapping = unicode::byte::JUS_I_B1_002;                   mappingDirectly = true;  break;
        case format::KSC5636:                        mapping = unicode::byte::KSC5636;                        mappingDirectly = true;  break;
        case format::LATIN_GREEK:                    mapping = unicode::byte::LATIN_GREEK;                    mappingDirectly = true;  break;
        case format::LATIN_GREEK_1:                  mapping = unicode::byte::LATIN_GREEK_1;                  mappingDirectly = true;  break;
        case format::MSZ_7795_3:                     mapping = unicode::byte::MSZ_7795_3;                     mappingDirectly = true;  break;
        case format::NATS_DANO:                      mapping = unicode::byte::NATS_DANO;                      mappingDirectly = true;  break;
        case format::NATS_SEFI:                      mapping = unicode::byte::NATS_SEFI;                      mappingDirectly = true;  break;
        case format::NC_NC00_10_81:                  mapping = unicode::byte::NC_NC00_10_81;                  mappingDirectly = true;  break;
        case format::NF_Z_62_010:                    mapping = unicode::byte::NF_Z_62_010;                    mappingDirectly = true;  break;
        case format::NF_Z_62_010__1973:              mapping = unicode::byte::NF_Z_62_010__1973;              mappingDirectly = true;  break;
        case format::NS_4551_1:                      mapping = unicode::byte::NS_4551_1;                      mappingDirectly = true;  break;
        case format::NS_4551_2:                      mapping = unicode::byte::NS_4551_2;                      mappingDirectly = true;  break;
        case format::PT:                             mapping = unicode::byte::PT;                             mappingDirectly = true;  break;
        case format::PT2:                            mapping = unicode::byte::PT2;                            mappingDirectly = true;  break;
        case format::SEN_850200_B:                   mapping = unicode::byte::SEN_850200_B;                   mappingDirectly = true;  break;
        case format::SEN_850200_C:                   mapping = unicode::byte::SEN_850200_C;                   mappingDirectly = true;  break;
        case format::VISCII:                         mapping = unicode::byte::VISCII;                         mappingDirectly = true;  break;
        case format::X_ADOBE_ZAPF_DINGBATS_ENCODING: mapping = unicode::byte::X_ADOBE_ZAPF_DINGBATS_ENCODING; mappingDirectly = true;  break;

        case format::DEC_MCS:         mapping = unicode::byte::DEC_MCS;         mappingDirectly = false; break;
        case format::ECMA_CYRILLIC:   mapping = unicode::byte::ECMA_CYRILLIC;   mappingDirectly = false; break;
        case format::GOST_19768_74:   mapping = unicode::byte::GOST_19768_74;   mappingDirectly = false; break;
        case format::HP_DESKTOP: mapping = unicode::byte::HP_DESKTOP; mappingDirectly = true; break;
        case format::HP_LEGAL: mapping = unicode::byte::HP_LEGAL; mappingDirectly = true; break;
        case format::HP_MATH8: mapping = unicode::byte::HP_MATH8; mappingDirectly = true; break;
        case format::HP_PI_FONT: mapping = unicode::byte::HP_PI_FONT; mappingDirectly = true; break;
        case format::MICROSOFT_PUBLISHING: mapping = unicode::byte::MICROSOFT_PUBLISHING; mappingDirectly = true; break;
        case format::PC8_DANISH_NORWEGIAN: mapping = unicode::byte::PC8_DANISH_NORWEGIAN; mappingDirectly = true; break;
        case format::PC8_TURKISH: mapping = unicode::byte::PC8_TURKISH; mappingDirectly = true; break;
        case format::VENTURA_INTERNATIONAL: mapping = unicode::byte::VENTURA_INTERNATIONAL; mappingDirectly = true; break;
        case format::VENTURA_US: mapping = unicode::byte::VENTURA_US; mappingDirectly = true; break;
        case format::VENTURA_MATH: mapping = unicode::byte::VENTURA_MATH; mappingDirectly = true; break;
        case format::HP_ROMAN8:       mapping = unicode::byte::HP_ROMAN8;       mappingDirectly = false; break;
        case format::IBM00858:        mapping = unicode::byte::IBM00858;        mappingDirectly = false; break;
        case format::IBM437:          mapping = unicode::byte::IBM437;          mappingDirectly = false; break;
        case format::IBM775:          mapping = unicode::byte::IBM775;          mappingDirectly = false; break;
        case format::IBM850:          mapping = unicode::byte::IBM850;          mappingDirectly = false; break;
        case format::IBM851:          mapping = unicode::byte::IBM851;          mappingDirectly = false; break;
        case format::IBM852:          mapping = unicode::byte::IBM852;          mappingDirectly = false; break;
        case format::IBM855:          mapping = unicode::byte::IBM855;          mappingDirectly = false; break;
        case format::IBM857:          mapping = unicode::byte::IBM857;          mappingDirectly = false; break;
        case format::IBM860:          mapping = unicode::byte::IBM860;          mappingDirectly = false; break;
        case format::IBM861:          mapping = unicode::byte::IBM861;          mappingDirectly = false; break;
        case format::IBM862:          mapping = unicode::byte::IBM862;          mappingDirectly = false; break;
        case format::IBM863:          mapping = unicode::byte::IBM863;          mappingDirectly = false; break;
        case format::IBM865:          mapping = unicode::byte::IBM865;          mappingDirectly = false; break;
        case format::IBM866:          mapping = unicode::byte::IBM866;          mappingDirectly = false; break;
        case format::IBM868:          mapping = unicode::byte::IBM868;          mappingDirectly = false; break;
        case format::IBM869:          mapping = unicode::byte::IBM869;          mappingDirectly = false; break;
        case format::IBM904:          mapping = unicode::byte::IBM904;          mappingDirectly = false; break;
        case format::ISO_10367_BOX:   mapping = unicode::byte::ISO_10367_BOX;   mappingDirectly = false; break;
        case format::ISO_8859_10:     mapping = unicode::byte::ISO_8859_10;     mappingDirectly = false; break;
        case format::ISO_8859_11:     mapping = unicode::byte::ISO_8859_11;     mappingDirectly = false; break;
        case format::ISO_8859_13:     mapping = unicode::byte::ISO_8859_13;     mappingDirectly = false; break;
        case format::ISO_8859_14:     mapping = unicode::byte::ISO_8859_14;     mappingDirectly = false; break;
        case format::ISO_8859_15:     mapping = unicode::byte::ISO_8859_15;     mappingDirectly = false; break;
        case format::ISO_8859_16:     mapping = unicode::byte::ISO_8859_16;     mappingDirectly = false; break;
        case format::ISO_8859_1_1987: mapping = unicode::byte::ISO_8859_1_1987; mappingDirectly = false; break;
        case format::ISO_8859_2_1987: mapping = unicode::byte::ISO_8859_2_1987; mappingDirectly = false; break;
        case format::ISO_8859_3_1988: mapping = unicode::byte::ISO_8859_3_1988; mappingDirectly = false; break;
        case format::ISO_8859_4_1988: mapping = unicode::byte::ISO_8859_4_1988; mappingDirectly = false; break;
        case format::ISO_8859_5_1988: mapping = unicode::byte::ISO_8859_5_1988; mappingDirectly = false; break;
        case format::ISO_8859_6_1987: mapping = unicode::byte::ISO_8859_6_1987; mappingDirectly = false; break;
        case format::ISO_8859_6_E:    mapping = unicode::byte::ISO_8859_6_1987; mappingDirectly = false; break;
        case format::ISO_8859_6_I:    mapping = unicode::byte::ISO_8859_6_1987; mappingDirectly = false; break;
        case format::ISO_8859_7_1987: mapping = unicode::byte::ISO_8859_7_1987; mappingDirectly = false; break;
        case format::ISO_8859_8_1988: mapping = unicode::byte::ISO_8859_8_1988; mappingDirectly = false; break;
        case format::ISO_8859_8_E:    mapping = unicode::byte::ISO_8859_8_1988; mappingDirectly = false; break;
        case format::ISO_8859_8_I:    mapping = unicode::byte::ISO_8859_8_1988; mappingDirectly = false; break;
        case format::ISO_8859_9_1989: mapping = unicode::byte::ISO_8859_9_1989; mappingDirectly = false; break;
        case format::KOI8_R:          mapping = unicode::byte::KOI8_R;          mappingDirectly = false; break;
        case format::KOI8_U:          mapping = unicode::byte::KOI8_U;          mappingDirectly = false; break;
        case format::KZ_1048:         mapping = unicode::byte::KZ_1048;         mappingDirectly = false; break;
        case format::MACINTOSH:       mapping = unicode::byte::MACINTOSH;       mappingDirectly = false; break;
        case format::PTCP154:         mapping = unicode::byte::PTCP154;         mappingDirectly = false; break;
        case format::TIS_620:         mapping = unicode::byte::TIS_620;         mappingDirectly = false; break;
        case format::WINDOWS_1250:    mapping = unicode::byte::WINDOWS_1250;    mappingDirectly = false; break;
        case format::WINDOWS_1251:    mapping = unicode::byte::WINDOWS_1251;    mappingDirectly = false; break;
        case format::WINDOWS_1252:    mapping = unicode::byte::WINDOWS_1252;    mappingDirectly = false; break;
        case format::WINDOWS_1253:    mapping = unicode::byte::WINDOWS_1253;    mappingDirectly = false; break;
        case format::WINDOWS_1254:    mapping = unicode::byte::WINDOWS_1254;    mappingDirectly = false; break;
        case format::WINDOWS_1255:    mapping = unicode::byte::WINDOWS_1255;    mappingDirectly = false; break;
        case format::WINDOWS_1256:    mapping = unicode::byte::WINDOWS_1256;    mappingDirectly = false; break;
        case format::WINDOWS_1257:    mapping = unicode::byte::WINDOWS_1257;    mappingDirectly = false; break;
        case format::WINDOWS_1258:    mapping = unicode::byte::WINDOWS_1258;    mappingDirectly = false; break;
        case format::WINDOWS_874:     mapping = unicode::byte::WINDOWS_874;     mappingDirectly = false; break;

        case format::IBM00924: mapping = unicode::byte::IBM00924; mappingDirectly = true; break;
        case format::IBM891: mapping = unicode::byte::IBM891; mappingDirectly = true; break;
        case format::IBM903: mapping = unicode::byte::IBM903; mappingDirectly = true; break;
        case format::IEC_P27_1: mapping = unicode::byte::IEC_P27_1; mappingDirectly = true; break;
        case format::INIS: mapping = unicode::byte::INIS; mappingDirectly = true; break;
        case format::ISO_11548_1: mapping = unicode::byte::ISO_11548_1; mappingDirectly = true; break;
        // UPDATE (Lapys) -> Remaining unverified registered byte sets: AMIGA_1251, CSA_Z243_4_1985_GR, IBM_SYMBOLS, LATIN_LAP, T_101_G2, VIDEOTEX_SUPPL and OSD_EBCDIC_DF0x.
        // UPDATE (Lapys) -> Resolve separate byte repertoires or documented aliases for the ISO_8859_*_WINDOWS_* variants and ISO_8859_SUPP instead of silently inheriting the wrong Latin table.
        case format::BS_VIEWDATA: mapping = unicode::byte::BS_VIEWDATA; mappingDirectly = true; break;
        case format::DK_US: mapping = unicode::byte::DK_US; mappingDirectly = true; break;
        case format::ISO_646_BASIC_1983: mapping = unicode::byte::ISO_646_BASIC_1983; mappingDirectly = true; break;
        case format::JUS_I_B1_003_MAC: mapping = unicode::byte::JUS_I_B1_003_MAC; mappingDirectly = true; break;
        case format::JUS_I_B1_003_SERB: mapping = unicode::byte::JUS_I_B1_003_SERB; mappingDirectly = true; break;
        case format::NATS_DANO_ADD: mapping = unicode::byte::NATS_DANO_ADD; mappingDirectly = true; break;
        case format::NATS_SEFI_ADD: mapping = unicode::byte::NATS_SEFI_ADD; mappingDirectly = true; break;
        case format::US_DK: mapping = unicode::byte::US_DK; mappingDirectly = true; break;
        // UPDATE (Lapys) -> Locate the original X_DIN_66303 registration before assigning its national-use graphic positions.
        case format::ISO_646_IRV_1983: mapping = unicode::byte::ISO_646_IRV_1983; mappingDirectly = true; break;

        default:;
      }

      if ((CATEGORY_ASCII == category or format::TSCII == encoding) and (0u != state.decoder.scalars.count and NULL != decodeState)) {
        state.decoder.characterCount = 1u;
        return state.decoder.scalars.pending[--state.decoder.scalars.count];
      }

      if (STRATEGY_FORMAT_BOCU_1 == strategy or STRATEGY_FORMAT_HZ_GB_2312 == strategy or
          STRATEGY_FORMAT_ISO_2022_CN == strategy or STRATEGY_FORMAT_ISO_2022_CN_EXT == strategy or
          STRATEGY_FORMAT_ISO_2022_JP == strategy or STRATEGY_FORMAT_ISO_2022_JP_2 == strategy or
          STRATEGY_FORMAT_ISO_2022_KR == strategy or STRATEGY_FORMAT_KOI7_SWITCHED == strategy or
          STRATEGY_FORMAT_SCSU == strategy) {
        if (NULL == decodeState) state.reset(&state::decoder, encoding);
        width = next(encoding, character, length, &state);
        if (width >= state::UNSUPPORTED) return width;
        return 0u == state.decoder.characterCount ? state::COMMANDED : state.decoder.unicode;
      }

      // UPDATE (Lapys) -> A default byte grammar does not supply Unicode mappings: complete both directions for every declared format that still reaches this unsupported branch.
      if (CATEGORY == category and format::TSCII != encoding and NULL == mapping)
      return state::UNSUPPORTED;

      if (NULL == decodeState)
        state.reset(&state::decoder, encoding);

      width = next(encoding, character, length, &state);

      if (width >= state::UNSUPPORTED) return width;
      if (0u == state.decoder.characterCount)  return state::COMMANDED; // ->> BOM/ Shift command, not a Unicode scalar; Retry at the updated offset

      // ->> T.61 and ANSI X3.110 use a prefix byte followed by a Latin base, not a standalone combining-mark character.
      // UPDATE (Lapys) -> Verify which non-precomposed accent+base combinations are actually assigned in each published T.61/ANSI repertoire before using the sequence-result API for decomposed output.
      if (STRATEGY_ACCENT_PREFIX == strategy) {
        ::uint_least32_t value = 0xFFFFu;
        if (2u == width) {
          struct unicode::multibyte const* entries = format::T_61_8BIT == encoding ? unicode::multibyte::T_61_8BIT : unicode::multibyte::ANSI_X3_110_1983;
          ::std::size_t const count = format::T_61_8BIT == encoding ? sizeof unicode::multibyte::T_61_8BIT / sizeof(struct unicode::multibyte) : sizeof unicode::multibyte::ANSI_X3_110_1983 / sizeof(struct unicode::multibyte);
          ::uint_least32_t const key = (static_cast< ::uint_least32_t>(character[0]) << 8u) | character[1];
          ::std::size_t begin = 0u, end = count;
          while (begin < end) {
            ::std::size_t const middle = begin + (end - begin) / 2u;
            if (entries[middle].sequence < key) begin = middle + 1u;
            else end = middle;
          }
          if (begin != count and key == entries[begin].sequence) value = entries[begin].scalar;
        } else value = mapping[character[0]];
        if (0xFFFFu == value) {
          state.decoder.characterCount = 0u;
          state.decoder.invalidCount = width;
          state.decoder.offset = position;
          return state::MALFORMED;
        }
        return value;
      }

      // ...
      if (NULL != mapping) {
        unsigned char    const byte   = character[0];
        ::uint_least16_t const unicode = byte >= 128u or mappingDirectly ? mapping[byte - (mappingDirectly ? 0u : 128u)] : byte;

        // ...
        if (unicode == 0xFFFFu) {
          state.decoder.characterCount = 0u;
          state.decoder.invalidCount   = 1u;
          state.decoder.offset         = position;

          return state::MALFORMED;
        }

        state.decoder.characterCount = 1u;
        return unicode;
      }

      // ->> TSCII multi-scalar byte mappings are collected by the public decode() sequence API.
      if (format::TSCII == encoding) {
        unsigned char                 pendingCount = 0u;
        ::uint_least16_t const *const sequence     = unicode::byte::TSCII[character[0]];

        // ...
        if (*sequence == 0xFFFFu) {
          state.decoder.characterCount = 0u;
          state.decoder.invalidCount   = 1u;
          state.decoder.offset         = position;

          return state::MALFORMED;
        }

        for (::std::size_t index = 1u; index != sizeof unicode::byte::TSCII[0] / sizeof unicode::byte::TSCII[0][0]; ++index)
        pendingCount += 0u != sequence[index];

        if (0u != pendingCount and NULL == decodeState)
        return state::UNSUPPORTED;

        state.decoder.characterCount = 1u;
        state.decoder.scalars.count  = pendingCount;

        for (unsigned char index = 0u; index != pendingCount; ++index)
        state.decoder.scalars.pending[index] = sequence[pendingCount - index];

        return *sequence;
      }

      if (CATEGORY_ASCII == category or CATEGORY_DOUBLE_94 == category) {
        struct unicode::multibyte const *entries          = NULL;
        ::std::size_t                    entriesLength    = 0u;
        ::uint_least32_t                 pendingScalars[] = {0x000000u};
        ::uint_least32_t                 unicode           = 0xFFFFFFFFu;

        // ...
        if (1u == width and 0x80u == character[0] and ((STRATEGY_FORMAT_GB18030_2005 == strategy or STRATEGY_FORMAT_GB18030_2022 == strategy) or format::GBK == encoding)) return 0x20ACu;
        if (1u == width and 0x80u == character[0] and (format::SHIFT_JIS == encoding or format::WINDOWS_31J == encoding)) return 0x0080u;
        if (1u == width and character[0] >= 0xA1u and character[0] <= 0xDFu and (format::SHIFT_JIS == encoding or format::WINDOWS_31J == encoding)) return 0xFF61u + character[0] - 0xA1u;
        if (2u == width and 0xA3u == character[0] and 0xA0u == character[1] and format::GBK == encoding) return 0x3000u; // ->> WHATWG compatibility; GB18030's own repertoire maps U+E5E5.
        if (format::US_ASCII == encoding or (character[0] < 0x80u and width == 1u))
        return character[0];

        switch (encoding) {
          case format::BIG5:           entries = unicode::multibyte::BIG5;        entriesLength = sizeof unicode::multibyte::BIG5        / sizeof(struct unicode::multibyte); break;
          case format::BIG5_HKSCS:     entries = unicode::multibyte::BIG5_HKSCS;  entriesLength = sizeof unicode::multibyte::BIG5_HKSCS  / sizeof(struct unicode::multibyte); break;
          case format::CP51932:        entries = unicode::multibyte::CP51932;     entriesLength = sizeof unicode::multibyte::CP51932     / sizeof(struct unicode::multibyte); break;
          case format::EUC_JP:         entries = unicode::multibyte::EUC_JP;      entriesLength = sizeof unicode::multibyte::EUC_JP      / sizeof(struct unicode::multibyte); break;
          case format::EUC_KR:         entries = unicode::multibyte::EUC_KR;      entriesLength = sizeof unicode::multibyte::EUC_KR      / sizeof(struct unicode::multibyte); break;
          case format::EUC_TW:         entries = unicode::multibyte::EUC_TW;      entriesLength = sizeof unicode::multibyte::EUC_TW      / sizeof(struct unicode::multibyte); break;
          case format::GB18030: case format::GB18030_2005: case format::GB18030_2022:        entries = unicode::multibyte::GB18030;     entriesLength = sizeof unicode::multibyte::GB18030     / sizeof(struct unicode::multibyte); break;
          case format::GB2312:         entries = unicode::multibyte::GB2312;      entriesLength = sizeof unicode::multibyte::GB2312      / sizeof(struct unicode::multibyte); break;
          case format::GBK:            entries = unicode::multibyte::GBK;         entriesLength = sizeof unicode::multibyte::GBK         / sizeof(struct unicode::multibyte); break;
          case format::JOHAB:          entries = unicode::multibyte::JOHAB;       entriesLength = sizeof unicode::multibyte::JOHAB       / sizeof(struct unicode::multibyte); break;
          case format::SHIFT_JIS:      entries = unicode::multibyte::SHIFT_JIS;   entriesLength = sizeof unicode::multibyte::SHIFT_JIS   / sizeof(struct unicode::multibyte); break;
          case format::WINDOWS_31J:    entries = unicode::multibyte::WINDOWS_31J; entriesLength = sizeof unicode::multibyte::WINDOWS_31J / sizeof(struct unicode::multibyte); break;
          case format::WINDOWS_949:    entries = unicode::multibyte::WINDOWS_949; entriesLength = sizeof unicode::multibyte::WINDOWS_949 / sizeof(struct unicode::multibyte); break;
          case format::GB_2312_80:     entries = unicode::multibyte::GB2312;      entriesLength = sizeof unicode::multibyte::GB2312      / sizeof(struct unicode::multibyte); break;
          case format::JIS_C6226_1978: entries = unicode::multibyte::JIS_C6226_1978; entriesLength = sizeof unicode::multibyte::JIS_C6226_1978 / sizeof(struct unicode::multibyte); break;
          // UPDATE (Lapys) -> JIS 1983 and JIS X 0212 use the EUC-JP planes; audit variant glyph identities separately from code-point assignments.
          case format::JIS_C6226_1983: entries = unicode::multibyte::EUC_JP;      entriesLength = sizeof unicode::multibyte::EUC_JP      / sizeof(struct unicode::multibyte); break;
          case format::JIS_X0212_1990: entries = unicode::multibyte::EUC_JP;      entriesLength = sizeof unicode::multibyte::EUC_JP      / sizeof(struct unicode::multibyte); break;
          case format::KS_C_5601_1987: entries = unicode::multibyte::EUC_KR;      entriesLength = sizeof unicode::multibyte::EUC_KR      / sizeof(struct unicode::multibyte); break;
          default:;
        }

        if ((STRATEGY_FORMAT_GB18030_2005 == strategy or STRATEGY_FORMAT_GB18030_2022 == strategy) and width == 4u) {
          ::std::size_t          beginIndex    = 0u;
          ::std::size_t          endIndex      = sizeof unicode::gb18030::GB18030 / sizeof(struct unicode::gb18030);
          ::uint_least32_t const sequenceIndex = (
            ((static_cast< ::uint_least32_t>(character[0]) - 0x81u) * 10u  * 126u * 10u) +
            ((static_cast< ::uint_least32_t>(character[1]) - 0x30u) * 126u * 10u) +
            ((static_cast< ::uint_least32_t>(character[2]) - 0x81u) * 10u) +
            ((static_cast< ::uint_least32_t>(character[3]) - 0x30u) * 1u)
          );

          // ...
          while (beginIndex < endIndex) {
            ::std::size_t const midpointIndex = beginIndex + (endIndex - beginIndex) / 2u;

            if (sequenceIndex > unicode::gb18030::GB18030[midpointIndex].end) beginIndex = midpointIndex + 1u;
            else                                                              endIndex   = midpointIndex;
          }

          if (7457u == sequenceIndex) unicode = 0xE7C7u;
          else if (beginIndex != sizeof unicode::gb18030::GB18030 / sizeof(struct unicode::gb18030) and sequenceIndex >= unicode::gb18030::GB18030[beginIndex].begin)
          unicode = (unicode::gb18030::GB18030[beginIndex].scalar + sequenceIndex) - unicode::gb18030::GB18030[beginIndex].begin;

          if (STRATEGY_FORMAT_GB18030_2022 == strategy) {
            for (::std::size_t index = 0u; index != sizeof unicode::gb18030::FOUR_BYTE / sizeof(struct unicode::gb18030); ++index)
            if (sequenceIndex == unicode::gb18030::FOUR_BYTE[index].key) {
              unicode = unicode::gb18030::FOUR_BYTE[index].current;
              break;
            }
          }
        }

        else if (NULL != entries) {
          ::std::size_t    beginIndex  = 0u;
          ::std::size_t    endIndex    = entriesLength;
          ::uint_least32_t sequenceKey = 0u;

          // ...
          switch (encoding) {
            case format::GB_2312_80: case format::JIS_C6226_1978: case format::JIS_C6226_1983: case format::JIS_X0212_1990: case format::KS_C_5601_1987: {
              if (format::JIS_X0212_1990 == encoding)
              sequenceKey = 0x8Fu;

              for (::std::size_t index = 0u; index != width; ++index)
              sequenceKey = (sequenceKey << 8u) | (character[index] + 0x80u);
            } break;

            default: {
              for (::std::size_t index = 0u; index != width; ++index)
              sequenceKey = (sequenceKey << 8u) | character[index];
            }
          }

          while (beginIndex < endIndex) {
            ::std::size_t const midpointIndex = beginIndex + (endIndex - beginIndex) / 2u;

            if (entries[midpointIndex].sequence < sequenceKey) beginIndex = midpointIndex + 1u;
            else                                               endIndex   = midpointIndex;
          }

          if (beginIndex != entriesLength and entries[beginIndex].sequence == sequenceKey) {
            unicode = entries[beginIndex].scalar;
            if (STRATEGY_FORMAT_GB18030_2005 == strategy or STRATEGY_FORMAT_GB18030_2022 == strategy) {
              for (::std::size_t index = 0u; index != sizeof unicode::gb18030::TWO_BYTE / sizeof(struct unicode::gb18030); ++index)
              if (sequenceKey == unicode::gb18030::TWO_BYTE[index].key) {
                unicode = STRATEGY_FORMAT_GB18030_2005 == strategy ? unicode::gb18030::TWO_BYTE[index].previous : unicode::gb18030::TWO_BYTE[index].current;
                break;
              }
            }

            // ->> GNU iconv reports exactly four Big5-HKSCS byte pairs with two-scalar Unicode output.
            if (format::BIG5_HKSCS == encoding) {
              // ->> Yields U+00CA followed by U+0304 (combining macron) or U+030C (combining caron)
              if (0x00008862u == sequenceKey) pendingScalars[0] = 0x000304u;
              if (0x00008864u == sequenceKey) pendingScalars[0] = 0x00030Cu;

              // ... ->> Yields U+00EA followed by the same respective combining marks
              if (0x000088A3u == sequenceKey) pendingScalars[0] = 0x000304u;
              if (0x000088A5u == sequenceKey) pendingScalars[0] = 0x00030Cu;
            }
          }
        }

        // ->> Shift_JIS Windows EUDC: 0xF040–0xF9FC, excluding invalid trailing bytes.
        if (0xFFFFFFFFu == unicode and 2u == width and (format::SHIFT_JIS == encoding or format::WINDOWS_31J == encoding)) {
          if (character[0] >= 0xF0u and character[0] <= 0xF9u) {
            ::uint_least32_t const pointer = (static_cast< ::uint_least32_t>(character[0]) - 0xC1u) * 188u + (static_cast< ::uint_least32_t>(character[1]) - (character[1] < 0x7Fu ? 0x40u : 0x41u));
            if (pointer >= 8836u and pointer <= 10715u) unicode = 0xE000u + pointer - 8836u;
          }
        }

        // ...
        if (unicode == 0xFFFFFFFFu) {
          state.decoder.characterCount = 0u;
          state.decoder.invalidCount   = width;
          state.decoder.offset         = position;

          return state::MALFORMED;
        }

        if (0x000000u != pendingScalars[0]) {
          if (NULL == decodeState) {
            state.decoder.characterCount = 0u;
            state.decoder.offset         = position;

            return state::UNSUPPORTED;
          }

          state.decoder.scalars.count      = 1u;
          state.decoder.scalars.pending[0] = pendingScalars[0];
        }

        return unicode;
      }

      switch (strategy) {
        case STRATEGY_FORMAT_CESU_8: case STRATEGY_FORMAT_UTF_8: {
          union {
            ::uint_least16_t         unicode; // ->> UTF-8 decoded three-byte scalars
            union state::utf16 units;  // ->> CESU-8 decoded surrogates
          };

          // ...
          if (width == 1u) return character[0];
          if (width == 2u) return ((character[0] & 0x1Fu) << 6u) | ((character[1] & 0x3Fu) << 0u);

          unicode = ((character[0] & 0x0Fu) << 12u) | ((character[1] & 0x3Fu) << 6u) | ((character[2] & 0x3Fu) << 0u);

          if (width == 3u) return unicode;
          if (width == 4u) return ((static_cast< ::uint_least32_t>(character[0] & 0x07u)) << 18u) | ((static_cast< ::uint_least32_t>(character[1] & 0x3Fu)) << 12u) | ((static_cast< ::uint_least32_t>(character[2]) & 0x3Fu) << 6u) | ((static_cast< ::uint_least32_t>(character[3]) & 0x3Fu) << 0u);

          units.surrogate.high = unicode; // ->> C++17+ standard
          units.surrogate.low  = ((character[3] & 0x0Fu) << 12u) | ((character[4] & 0x3Fu) << 6u) | ((character[5] & 0x3Fu) << 0u);

          return ((static_cast< ::uint_least32_t>(units.surrogate.high) - 0xD800u) << 10u) + ((static_cast< ::uint_least32_t>(units.surrogate.low) - 0xDC00u) << 0u) + 0x10000u;
        } break;

        // UPDATE (Lapys) -> Enforce the remaining historical repertoire restrictions for ISO_10646_J_1 and IBM Unicode variants; UCS-Basic and Unicode-Latin1 are restricted below.
        case STRATEGY_FORMAT_UCS_2: case STRATEGY_FORMAT_UTF_16: case STRATEGY_FORMAT_UTF_16BE: case STRATEGY_FORMAT_UTF_16LE: {
          union state::utf16 const units = {
            static_cast< ::uint_least16_t>(ENDIAN_BIG == state.endianness ? (character[0] << 8u) | (character[1] << 0u) : (character[0] << 0u) | (character[1] << 8u)),
            static_cast< ::uint_least16_t>(4u == width ? (ENDIAN_BIG == state.endianness ? (character[2] << 8u) | (character[3] << 0u) : (character[2] << 0u) | (character[3] << 8u)) : 0)
          };

          // ...
          if (width == 2u) {
            // ->> IANA's UCS-Basic and Unicode-Latin1 are explicit subsets of UCS-2.
            if ((format::ISO_10646_UCS_BASIC == encoding and units.surrogate.high > 0x007Fu) or
                (format::ISO_10646_UNICODE_LATIN1 == encoding and units.surrogate.high > 0x00FFu))
              return state::UNSUPPORTED;
            return units.surrogate.high;
          }

          state.decoder.utf16 = units;
          return ((static_cast< ::uint_least32_t>(units.surrogate.high) - 0xD800u) << 10u) + ((static_cast< ::uint_least32_t>(units.surrogate.low) - 0xDC00u) << 0u) + 0x10000u;
        } break;

        case STRATEGY_FORMAT_UCS_4: case STRATEGY_FORMAT_UTF_32: case STRATEGY_FORMAT_UTF_32BE: case STRATEGY_FORMAT_UTF_32LE: {
          return ENDIAN_BIG == state.endianness
          ? (static_cast< ::uint_least32_t>(character[0]) << 24u) | (static_cast< ::uint_least32_t>(character[1]) << 16u) | (static_cast< ::uint_least32_t>(character[2]) << 8u)  | (static_cast< ::uint_least32_t>(character[3]) << 0u)
          : (static_cast< ::uint_least32_t>(character[0]) << 0u)  | (static_cast< ::uint_least32_t>(character[1]) << 8u)  | (static_cast< ::uint_least32_t>(character[2]) << 16u) | (static_cast< ::uint_least32_t>(character[3]) << 24u);
        } break;

        case STRATEGY_FORMAT_UTF_7:
        case STRATEGY_FORMAT_UTF_7_IMAP: {
          if ((width == 1u) or (width == 2u and character[1] == '-')) return character[0];
          if (state.decoder.characterCount > 1u and NULL == decodeState)     return state::UNSUPPORTED;

          state.decoder.offset              = position;
          state.decoder.utf7.bitCount     = 0u;
          state.decoder.utf7.bitBuffer    = 0u;
          state.decoder.utf7.byteCount    = width;
          state.decoder.utf7.offset       = 1u;
          state.decoder.utf7.pendingCount = state.decoder.characterCount;

          return utf7::shifted(character, encoding, &state);
        } break;

        default:;
      }

      state.endianness = endianness;
      return state::UNSUPPORTED;
    }
  };

  struct state cursor;
  ::std::size_t count = 0u;
  ::std::size_t result = 0u;
  ::std::size_t const length = byteLength;

  if (NULL != decodeState) cursor = *decodeState;
  else cursor.reset(&state::decoder, encoding);

  result = scalar_decoder::one(character, encoding, length, &cursor);
  if (state::COMMANDED == result) {
    if (NULL != scalars and NULL != decodeState) *decodeState = cursor;
    return 0u;
  }
  if (result >= state::UNSUPPORTED) {
    if (NULL != scalars and NULL != decodeState) *decodeState = cursor;
    return result;
  }

  if (NULL != scalars) scalars[count] = static_cast< ::uint_least32_t>(result);
  ++count;

  // --> TSCII and Big5-HKSCS may map one encoded character to multiple scalars.
  if (format::TSCII == encoding or format::BIG5_HKSCS == encoding) {
    while (0u != cursor.decoder.scalars.count) {
      ::uint_least32_t const unicode = cursor.decoder.scalars.pending[--cursor.decoder.scalars.count];
      if (NULL != scalars) scalars[count] = unicode;
      ++count;
    }
  }

  // --> One Base64-shifted UTF-7 run may contain multiple UTF-16 code points.
  if (format::UTF_7 == encoding or format::UTF_7_IMAP == encoding) {
    while (0u != cursor.decoder.utf7.pendingCount) {
      result = scalar_decoder::one(character, encoding, length, &cursor);
      if (result >= state::UNSUPPORTED) return result;
      if (NULL != scalars) scalars[count] = static_cast< ::uint_least32_t>(result);
      ++count;
    }
  }

  cursor.decoder.characterCount = count;
  if (NULL != scalars and NULL != decodeState) *decodeState = cursor;
  return count;
}

extern "C" ::std::size_t bytelength(enum format::encoding const encoding, unsigned char const text[], struct state* const state = NULL) /* noexcept */ {
  ::std::size_t     length   = 0u;
  enum policy const strategy = format::strategy(encoding);

  // ... ->> Find the encoded terminator without decoding characters
  if (STRATEGY_FORMAT_SCSU == strategy)
  for (bool unicoded = NULL != state and 0u != (state -> status & state::SCSU_UNICODE); ; ) {
    unsigned char width = 1u;

    // ...
    if (unicoded) {
      if (0x00u == text[length + 0u] and 0x00u == text[length + 1u])
      break;

      else if (text[length] == 0xF0u)                             width = 3u;
      else if (text[length] == 0xF1u)                           { width = 3u; unicoded = false; }
      else if (text[length] >= 0xE0u and text[length] <= 0xE7u) { width = 1u; unicoded = false; }
      else if (text[length] >= 0xE8u and text[length] <= 0xEFu) { width = 2u; unicoded = false; }
      else                                                        width = 2u;
    }

    else {
      if (0x00u == text[length])
      break;

      else if ((text[length] == 0x0Fu))                                                                                unicoded = true;
      else if ((text[length] == 0x0Bu)                           or (text[length] == 0x0Eu))                           width    = 3u;
      else if ((text[length] >= 0x01u and text[length] <= 0x08u) or (text[length] >= 0x18u and text[length] <= 0x1Fu)) width    = 2u;
    }

    if (length >= state::UNSUPPORTED - width)
    return state::INSUFFICIENT;

    length += width;
  }

  else
  for (struct /* final */ {
    unsigned char       value[6]; // --> format::maximum<encoding>::value
    ::std::size_t const width;
  } shift = {"\0", nul(encoding, shift.value) % (state::UNSUPPORTED + 1u)}; ; ) {
    if (0     == ::std::memcmp(&text[length], shift.value, shift.width))                                         break;
    if (0x00u == text[length] and (STRATEGY_FORMAT_UTF_7 == strategy or STRATEGY_FORMAT_UTF_7_IMAP == strategy)) break;

    if (length >= state::UNSUPPORTED - shift.width)
    return state::INSUFFICIENT;

    length += shift.width;
  }

  return length;
}

extern "C" ::std::size_t bom(enum format::encoding encoding, unsigned char bom[], ::std::size_t const capacity = 0u, enum policy const endianness = ENDIAN_LITTLE) /* noexcept */ {
  switch (encoding) {
    case format::UTF_16: switch (endianness) { case ENDIAN_BIG: encoding = format::UTF_16BE; break; case ENDIAN_LITTLE: encoding = format::UTF_16LE; break; default:; } break;
    case format::UTF_32: switch (endianness) { case ENDIAN_BIG: encoding = format::UTF_32BE; break; case ENDIAN_LITTLE: encoding = format::UTF_32LE; break; default:; } break;
    default:;
  }

  switch (encoding) {
    case format::UTF_7:    { unsigned char const sequence[] = {'+', '/', 'v', '8', '-'};    return not capacity or capacity >= sizeof sequence ? (void) (NULL != bom ? ::std::memcpy(bom, sequence, sizeof sequence) : NULL), sizeof sequence : state::INSUFFICIENT; } break;
    case format::UTF_8:    { unsigned char const sequence[] = {0xEFu, 0xBBu, 0xBFu};        return not capacity or capacity >= sizeof sequence ? (void) (NULL != bom ? ::std::memcpy(bom, sequence, sizeof sequence) : NULL), sizeof sequence : state::INSUFFICIENT; } break;
    case format::UTF_16BE: { unsigned char const sequence[] = {0xFEu, 0xFFu};               return not capacity or capacity >= sizeof sequence ? (void) (NULL != bom ? ::std::memcpy(bom, sequence, sizeof sequence) : NULL), sizeof sequence : state::INSUFFICIENT; } break;
    case format::UTF_16LE: { unsigned char const sequence[] = {0xFFu, 0xFEu};               return not capacity or capacity >= sizeof sequence ? (void) (NULL != bom ? ::std::memcpy(bom, sequence, sizeof sequence) : NULL), sizeof sequence : state::INSUFFICIENT; } break;
    case format::UTF_32BE: { unsigned char const sequence[] = {0x00u, 0x00u, 0xFEu, 0xFFu}; return not capacity or capacity >= sizeof sequence ? (void) (NULL != bom ? ::std::memcpy(bom, sequence, sizeof sequence) : NULL), sizeof sequence : state::INSUFFICIENT; } break;
    case format::UTF_32LE: { unsigned char const sequence[] = {0xFFu, 0xFEu, 0x00u, 0x00u}; return not capacity or capacity >= sizeof sequence ? (void) (NULL != bom ? ::std::memcpy(bom, sequence, sizeof sequence) : NULL), sizeof sequence : state::INSUFFICIENT; } break;
    default:;
  }

  return state::UNSUPPORTED;
}

/* Main */
int main(int, char*[]) {}
