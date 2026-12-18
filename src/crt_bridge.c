/**
 *    Name:        crt_bridge.c
 *    Description: the entries of the XDK's C runtime the game and its XAPI call, in standard C and on the
 *                 port's system: the heap, the strings, qsort, the compiler's helpers, the date, the
 *                 start-up
 *    Version:     0.2.0
 *    Created:     08-12-2026
 *    Modified:    18-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The XBE carries its C runtime (LIBCMT). None of it is in the build: each function something outside
 *    it reaches is answered here, in crt_format.c (printf) or in crt_math.c (the x87), and the rest of
 *    the runtime is left to the traps. The contracts were read from the recompiled CRT
 *    (src/recomp/gen/xdk/crt.c), and tests/crt/test_crt.c compares these with it.
 *
 *    The heap is still XAPI's, which the runtime's malloc sat on: the game's pointers are the guest's, in
 *    its memory, until its structures move to the host's (PENDING.md, "To decide" 2).
 *
 *    The strings are the C locale's, the only one the game has. Several are written out rather than the
 *    host's called: what the original returns (-1, 0 or 1), the wide characters of 16 bits, and a tolower
 *    that reads below its table for a negative character.
 *
 *    Not answered: the exception handlers (__except_handler2 and the unwinding), which xboxrecomp's
 *    kernel never calls: it raises no exception through the guest's chain.
 */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game/decomp.h"
#include "clock_bridge.h"

/* ── The heap ────────────────────────────────────────────────────────────────────────────────────── */

#define HEAP_MOST       0xFFFFFFE0u     /* the most one block may ask for */
#define HEAP_ZERO       8u              /* HEAP_ZERO_MEMORY */

static uint32_t take(uint32_t flags, uint32_t bytes)
{
    return CALL(xapi_RtlAllocateHeap, CALL0(xapi_GetProcessHeap), flags, bytes);
}

/* malloc(bytes): in steps of 16, and 16 for none */
void crt_malloc(void)
{
    uint32_t bytes = ARG32(0);

    if (bytes > HEAP_MOST)
        g_eax = 0;
    else
        g_eax = take(0, ((bytes ? bytes : 1u) + 15u) & ~15u);
    g_esp += 4u;
}

/* calloc(count, size) */
void crt_calloc(void)
{
    uint32_t bytes = ARG32(0) * ARG32(1);

    if (!bytes)
        bytes = 1u;
    g_eax = bytes > HEAP_MOST ? 0u : take(HEAP_ZERO, bytes);
    g_esp += 4u;
}

/* free(block) */
void crt_free(void)
{
    uint32_t block = ARG32(0);

    if (block)
        CALL(xapi_HeapFree, CALL0(xapi_GetProcessHeap), 0u, block);
    g_esp += 4u;
}

/* ── Bytes and strings ───────────────────────────────────────────────────────────────────────────── */

/* memmove(to, from, bytes) */
void crt_memmove(void)
{
    guest_copy(ARG32(0), ARG32(1), ARG32(2));
    g_eax = ARG32(0);
    g_esp += 4u;
}

/* strncpy(to, from, count): the rest of 'to' is filled with zeros */
void crt_strncpy(void)
{
    uint32_t to = ARG32(0), from = ARG32(1), count = ARG32(2), at = to;
    uint8_t c = 1;

    for (; count; count--, at++) {
        if (c)
            c = MEM8(from++);
        MEM8(at) = c;
    }
    g_eax = to;
    g_esp += 4u;
}

/* strstr(string, sought) */
void crt_strstr(void)
{
    uint32_t string = ARG32(0);
    const char *text = (const char *)XBOX_PTR(string);
    const char *found = strstr(text, (const char *)XBOX_PTR(ARG32(1)));

    g_eax = found ? string + (uint32_t)(found - text) : 0u;
    g_esp += 4u;
}

/* The runtime's tolower reads its table's "upper case" bit at the character it is given, and the game
 * gives it characters with their sign (engine/format.c): below zero it reads what is before the table,
 * which has the bit set for these (of 0x80 to 0xFF), a bit each from -128. */
static const uint32_t UPPER_BELOW_ZERO[4] = { 0x998B8640u, 0x0D109819u, 0x800007A6u, 0x000001E1u };

static int lower(int c)
{
    if (c >= 'A' && c <= 'Z')
        return c + 0x20;
    if (c >= -128 && c < 0 && (UPPER_BELOW_ZERO[(c + 128) / 32] >> ((c + 128) % 32) & 1u))
        return c + 0x20;
    return c;
}

/* tolower(c) */
void crt_tolower(void)
{
    g_eax = (uint32_t)lower((int)ARG32(0));
    g_esp += 4u;
}

/* _stricmp(first, second): -1, 0 or 1, only A to Z folded */
void crt_stricmp(void)
{
    uint32_t first = ARG32(0), second = ARG32(1);
    int a, b;

    do {
        a = MEM8(first++);
        b = MEM8(second++);
        if (a >= 'A' && a <= 'Z')
            a += 0x20;
        if (b >= 'A' && b <= 'Z')
            b += 0x20;
    } while (a && a == b);
    g_eax = a < b ? 0xFFFFFFFFu : a > b;
    g_esp += 4u;
}

static void change_case(uint32_t string, int from, int to)
{
    for (; MEM8(string); string++)
        if (MEM8(string) >= from && MEM8(string) <= to)
            MEM8(string) ^= 0x20;
}

/* _strlwr(string) */
void crt_strlwr(void)
{
    change_case(ARG32(0), 'A', 'Z');
    g_eax = ARG32(0);
    g_esp += 4u;
}

/* _strupr(string) */
void crt_strupr(void)
{
    change_case(ARG32(0), 'a', 'z');
    g_eax = ARG32(0);
    g_esp += 4u;
}

/* _itoa(value, to, radix): a sign only in radix 10, the digits above 9 in lower case */
void crt_itoa(void)
{
    uint32_t value = ARG32(0), to = ARG32(1), radix = ARG32(2), at = to, first, last;

    if (radix == 10u && (int32_t)value < 0) {
        MEM8(at++) = '-';
        value = 0u - value;
    }
    first = at;
    do {
        uint32_t digit = value % radix;

        value /= radix;
        MEM8(at++) = (uint8_t)(digit > 9u ? digit + 'a' - 10u : digit + '0');
    } while (value);
    MEM8(at) = 0;
    for (last = at - 1u; first < last; first++, last--) {
        uint8_t c = MEM8(first);

        MEM8(first) = MEM8(last);
        MEM8(last) = c;
    }
    g_eax = to;
    g_esp += 4u;
}

/* ── Wide strings: 16 bits a character, whatever the host's wchar_t is ───────────────────────────── */

static uint32_t wide_length(uint32_t string)
{
    uint32_t n = 0;

    while (MEM16(string + 2u * n))
        n++;
    return n;
}

/* wcslen(string) */
void crt_wcslen(void)
{
    g_eax = wide_length(ARG32(0));
    g_esp += 4u;
}

/* wcscat(to, from) */
void crt_wcscat(void)
{
    uint32_t to = ARG32(0), from = ARG32(1), at = to + 2u * wide_length(to);
    uint16_t c;

    do {
        c = MEM16(from);
        MEM16(at) = c;
        from += 2u;
        at += 2u;
    } while (c);
    g_eax = to;
    g_esp += 4u;
}

/* wcscmp(first, second): -1, 0 or 1 */
void crt_wcscmp(void)
{
    uint32_t first = ARG32(0), second = ARG32(1);
    uint16_t a, b;

    do {
        a = MEM16(first);
        b = MEM16(second);
        first += 2u;
        second += 2u;
    } while (a && a == b);
    g_eax = a < b ? 0xFFFFFFFFu : a > b;
    g_esp += 4u;
}

/* wcsncpy(to, from, count): the rest of 'to' is filled with zeros */
void crt_wcsncpy(void)
{
    uint32_t to = ARG32(0), from = ARG32(1), count = ARG32(2), at = to;
    uint16_t c = 1;

    for (; count; count--, at += 2u) {
        if (c) {
            c = MEM16(from);
            from += 2u;
        }
        MEM16(at) = c;
    }
    g_eax = to;
    g_esp += 4u;
}

/* wcsstr(string, sought) */
void crt_wcsstr(void)
{
    uint32_t string = ARG32(0), sought = ARG32(1), i;

    g_eax = 0;
    if (!MEM16(sought)) {
        g_eax = string;
    } else {
        for (; MEM16(string); string += 2u) {
            for (i = 0; MEM16(sought + i) && MEM16(string + i) == MEM16(sought + i); i += 2u)
                ;
            if (!MEM16(sought + i)) {
                g_eax = string;
                break;
            }
        }
    }
    g_esp += 4u;
}

/* ── qsort ───────────────────────────────────────────────────────────────────────────────────────── */

/* The original's own, not the host's: items that compare equal end in the order this algorithm leaves
 * them, which the game sees. MSVC 7.1's qsort.c: a quicksort with the median of three, a selection sort
 * for eight items or fewer, and the larger side kept for later. */
#define SHORT_SORT      8u
#define PENDING_SIDES   30

static int compare(uint32_t function, uint32_t a, uint32_t b)
{
    return (int32_t)CALL_AT(function, a, b);
}

static void swap(uint32_t a, uint32_t b, uint32_t width)
{
    if (a == b)
        return;
    for (; width; width--, a++, b++) {
        uint8_t byte = MEM8(a);

        MEM8(a) = MEM8(b);
        MEM8(b) = byte;
    }
}

static void selection_sort(uint32_t low, uint32_t high, uint32_t width, uint32_t function)
{
    while (high > low) {
        uint32_t most = low, p;

        for (p = low + width; p <= high; p += width)
            if (compare(function, p, most) > 0)
                most = p;
        swap(most, high, width);
        high -= width;
    }
}

static void sort(uint32_t base, uint32_t count, uint32_t width, uint32_t function)
{
    uint32_t lows[PENDING_SIDES], highs[PENDING_SIDES];
    uint32_t low = base, high = base + width * (count - 1u);
    uint32_t size, middle, up, down;
    int pending = 0;

    if (count < 2u || !width)
        return;
    for (;;) {
        size = (high - low) / width + 1u;
        if (size <= SHORT_SORT) {
            selection_sort(low, high, width, function);
        } else {
            middle = low + size / 2u * width;
            if (compare(function, low, middle) > 0)
                swap(low, middle, width);
            if (compare(function, low, high) > 0)
                swap(low, high, width);
            if (compare(function, middle, high) > 0)
                swap(middle, high, width);

            up = low;
            down = high;
            for (;;) {
                if (middle > up)
                    do
                        up += width;
                    while (up < middle && compare(function, up, middle) <= 0);
                if (middle <= up)
                    do
                        up += width;
                    while (up <= high && compare(function, up, middle) <= 0);
                do
                    down -= width;
                while (down > middle && compare(function, down, middle) > 0);
                if (down < up)
                    break;
                swap(up, down, width);
                if (middle == down)
                    middle = up;
            }

            /* the items equal to the middle one are left out of both sides */
            down += width;
            if (middle < down)
                do
                    down -= width;
                while (down > middle && compare(function, down, middle) == 0);
            if (middle >= down)
                do
                    down -= width;
                while (down > low && compare(function, down, middle) == 0);

            if ((int32_t)(down - low) >= (int32_t)(high - up)) {
                if (low < down) {
                    lows[pending] = low;
                    highs[pending++] = down;
                }
                if (up < high) {
                    low = up;
                    continue;
                }
            } else {
                if (up < high) {
                    lows[pending] = up;
                    highs[pending++] = high;
                }
                if (low < down) {
                    high = down;
                    continue;
                }
            }
        }
        if (!pending)
            return;
        low = lows[--pending];
        high = highs[pending];
    }
}

/* qsort(base, count, width, compare) */
void crt_qsort(void)
{
    sort(ARG32(0), ARG32(1), ARG32(2), ARG32(3));
    g_esp += 4u;
}

/* ── The compiler's helpers ──────────────────────────────────────────────────────────────────────── */

/* _chkstk: eax bytes taken from the stack; the return address, which it hands back in eax, goes below
 * them */
void crt_chkstk(void)
{
    uint32_t bytes = g_eax, entry = g_esp, back = MEM32(entry);

    if (!bytes) {
        g_esp += 4u;
        return;
    }
    if (bytes >= 0x1000u)
        MEM32(entry - 4u) = g_ecx;      /* saved while it probes the pages */
    g_esp = entry + 4u - bytes;
    MEM32(g_esp - 4u) = back;
    g_eax = back;
}

#define SEH_HANDLER     0x0014A058u     /* __except_handler2, which the frame names */

/* __SEH_prolog, called with the size of the locals and the table of the __try blocks pushed: the frame,
 * linked into the thread's chain at fs:[0] */
void crt_SEH_prolog(void)
{
    uint32_t frame, locals, scopes, back;

    PUSH32(g_esp, SEH_HANDLER);
    PUSH32(g_esp, MEM32(XBOX_FS_BASE));
    locals = MEM32(g_esp + 0x10u);
    MEM32(g_esp + 0x10u) = g_seh_ebp;
    frame = g_esp + 0x10u;
    g_esp -= locals;
    PUSH32(g_esp, g_ebx);
    PUSH32(g_esp, g_esi);
    PUSH32(g_esp, g_edi);
    back = MEM32(frame - 8u);
    MEM32(frame - 24u) = g_esp;
    PUSH32(g_esp, back);
    scopes = MEM32(frame - 4u);
    MEM32(frame - 4u) = 0xFFFFFFFFu;
    MEM32(frame - 8u) = scopes;
    g_eax = frame - 16u;
    MEM32(XBOX_FS_BASE) = g_eax;
    g_ebp = g_seh_ebp = frame;
    g_esp += 4u;
}

/* __SEH_epilog: the frame unlinked and left */
void crt_SEH_epilog(void)
{
    uint32_t frame = g_seh_ebp;

    MEM32(XBOX_FS_BASE) = MEM32(frame - 16u);
    POP32(g_esp, g_ecx);
    POP32(g_esp, g_edi);
    POP32(g_esp, g_esi);
    POP32(g_esp, g_ebx);
    g_esp = frame;
    POP32(g_esp, g_ebp);
    g_seh_ebp = g_ebp;
    PUSH32(g_esp, g_ecx);
    g_esp += 4u;
}

/* The 64-bit arithmetic of a 32-bit machine: two 64-bit arguments, popped, the result in edx:eax. */
static uint64_t argument64(int n)
{
    return ARG32(2 * n) | (uint64_t)ARG32(2 * n + 1) << 32;
}

static void leave64(uint64_t result)
{
    g_eax = (uint32_t)result;
    g_edx = (uint32_t)(result >> 32);
    g_esp += 4u + 16u;
}

/* __allmul */
void crt_allmul(void)
{
    leave64(argument64(0) * argument64(1));
}

/* __alldiv: signed, toward zero; the one quotient that does not fit wraps */
void crt_alldiv(void)
{
    int64_t a = (int64_t)argument64(0), b = (int64_t)argument64(1);

    leave64(b == -1 ? 0u - (uint64_t)a : (uint64_t)(a / b));
}

/* __aulldiv */
void crt_aulldiv(void)
{
    leave64(argument64(0) / argument64(1));
}

/* __aullrem */
void crt_aullrem(void)
{
    leave64(argument64(0) % argument64(1));
}

/* __aullshr: edx:eax right by cl bits */
void crt_aullshr(void)
{
    uint64_t value = g_eax | (uint64_t)g_edx << 32;
    uint32_t by = g_ecx & 0xFFu;

    value = by < 64u ? value >> by : 0u;
    g_eax = (uint32_t)value;
    g_edx = (uint32_t)(value >> 32);
    g_esp += 4u;
}

/* ── The date and the seed ───────────────────────────────────────────────────────────────────────── */

#define TO_1970         116444736000000000ull   /* 100 ns units from 1601 to 1970 */

/* time(&seconds): the seconds since 1970, from the port's date (clock_bridge.c: the host's through
 * sys/sys.h, or the frames' for a scenario) */
void crt_time(void)
{
    uint64_t seconds = (clock_SystemTime() - TO_1970) / 10000000u;
    uint32_t out = ARG32(0);

    if (out)
        MEM32(out) = (uint32_t)seconds;
    g_eax = (uint32_t)seconds;
    g_edx = (uint32_t)(seconds >> 32);
    g_esp += 4u;
}

/* srand(seed): it seeds rand, and the XBE has no rand: the game has its own generators. What the engine
 * calls as it starts, srand(time(0)), changes nothing the game reads. */
void crt_srand(void)
{
    g_esp += 4u;
}

/* ── Start-up and exit ───────────────────────────────────────────────────────────────────────────── */

/* What XAPI's start calls by address out of the runtime's tables: the threads' data and locks, the
 * file handles, the stdio streams, the code page. Nothing of the port's C needs any. */
static void nothing_to_set_up(void)
{
    g_eax = 0;
    g_esp += 4u;
}

void crt_mtinit(void)
{
    nothing_to_set_up();
}

void crt_ioinit(void)
{
    nothing_to_set_up();
}

void crt_initstdio(void)
{
    nothing_to_set_up();
}

void crt_initmbctable(void)
{
    nothing_to_set_up();
}

/* _fpclear, which crt_FPmtinit and crt_FPmtterm point at: nothing */
void crt_fpclear(void)
{
    g_esp += 4u;
}

/* crt_cfltcvt_tab, the runtime's formatting of the floats, which its printf reaches through the table for
 * %e, %f and %g. crt_format.c's printf reads none of it; it is filled as the original leaves it. */
static void float_formats(void)
{
    MEM32(crt_cfltcvt_tab_VA) = crt_cfltcvt_VA;
    MEM32(crt_cfltcvt_tab_VA + 4u) = crt_cropzeros_VA;
    MEM32(crt_cfltcvt_tab_VA + 8u) = crt_fassign_VA;
    MEM32(crt_cfltcvt_tab_VA + 12u) = crt_forcdecpt_VA;
    MEM32(crt_cfltcvt_tab_VA + 16u) = crt_positive_VA;
    MEM32(crt_cfltcvt_tab_VA + 20u) = crt_cfltcvt_VA;
}

/* the x87 to 53 bits, as _controlfp puts the control word back together: the exceptions' masks, the
 * rounding and the infinity kept */
static void default_precision(void)
{
    g_fp_control_word = (uint16_t)((g_fp_control_word & 0x1C3Fu) | 0x0200u);
}

/* _cfltcvt_init */
void crt_cfltcvt_init(void)
{
    float_formats();
    g_esp += 4u;
}

/* _setdefaultprecision */
void crt_setdefaultprecision(void)
{
    default_precision();
    g_esp += 4u;
}

/* _fpmath, which XAPI's start reaches through xapi_FPinit as the program starts: _cfltcvt_init and
 * _setdefaultprecision. The fnclex after them clears the x87's exception flags, which the port's x87 does
 * not keep. */
void crt_fpmath(void)
{
    float_formats();
    default_precision();
    g_esp += 4u;
}

/* _amsg_exit(number): the runtime's fatal errors; the game reaches it through a pure virtual call */
void crt_amsg_exit(void)
{
    fprintf(stderr, "[CRT] runtime error R60%02u\n", ARG32(0));
    exit(255);
}

/* _purecall, what a pure virtual function's slot holds: run-time error 25 */
void crt_purecall(void)
{
    CALL(crt_amsg_exit, 25u);
}
