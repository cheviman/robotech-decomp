/**
 *    Name:        test_crt.c
 *    Description: runs the C runtime's functions written by hand and their recompiled originals over the
 *                 same arguments, and compares what each leaves
 *    Version:     0.2.0
 *    Created:     08-12-2026
 *    Modified:    18-12-2026
 *    Author:      Sebastian Toyos
 *
 *    cmake --build build --config Release --target test_crt
 *    build\tests\test_crt.exe [default.xbe]
 *
 *    tests/crt/originals.py writes the recompiled CRT (src/recomp/gen/xdk/crt.c) with its functions renamed
 *    orig_..., so that both are in one program, with the game's memory mapped as the game maps it. The x87
 *    is the recompiled code's on both sides (doubles, rounded as the control word says): what is compared
 *    is the port against what ran until now.
 *
 *    Each case runs the original and then the one by hand from the same memory and registers, and compares
 *    the registers the contract has, the x87's top, st(0) and control word, and the memory the arguments
 *    point into. The heap, the date and the start-up are not compared: they are the system's. Of the
 *    start-up, _fpclear, _cfltcvt_init and _fpmath are: they fill a table of the runtime's and set the x87.
 */
#include <windows.h>
#include <setjmp.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <xbox/xboxrecomp.h>

#include "game/decomp.h"
#include "clock_bridge.h"

struct crt_original { uint32_t address; void (*function)(void); };
extern const struct crt_original crt_originals[];

#define PAIR(name)      extern void orig_##name(void)
PAIR(crt_floor);        PAIR(crt_modf);         PAIR(crt_ftol2);        PAIR(crt_CIacos);
PAIR(crt_CIasin);       PAIR(crt_CIfmod);       PAIR(crt_CIpow);
PAIR(crt_sprintf);      PAIR(crt_vsprintf);     PAIR(crt_snprintf);     PAIR(crt_snwprintf);
PAIR(crt_vswprintf);
PAIR(crt_memmove);      PAIR(crt_strncpy);      PAIR(crt_strstr);       PAIR(crt_tolower);
PAIR(crt_stricmp);      PAIR(crt_strlwr);       PAIR(crt_strupr);       PAIR(crt_itoa);
PAIR(crt_wcslen);       PAIR(crt_wcscat);       PAIR(crt_wcscmp);       PAIR(crt_wcsncpy);
PAIR(crt_wcsstr);       PAIR(crt_qsort);
PAIR(crt_chkstk);       PAIR(crt_SEH_prolog);   PAIR(crt_SEH_epilog);   PAIR(crt_allmul);
PAIR(crt_alldiv);       PAIR(crt_aulldiv);      PAIR(crt_aullrem);      PAIR(crt_aullshr);
PAIR(crt_setdefaultprecision); PAIR(crt_fpclear);    PAIR(crt_cfltcvt_init); PAIR(crt_fpmath);

/* ── What the game's program has and this one stands in for ──────────────────────────────────────── */

static jmp_buf out_of_the_case;
static const char *stopped_at;

static void stop(const char *what)
{
    stopped_at = what;
    longjmp(out_of_the_case, 1);
}

#define STAND_IN(name)  void name(void) { stop(#name); }
STAND_IN(XRegisterThreadNotifyRoutine)  STAND_IN(krnl_RtlUnwind)
STAND_IN(xapi_CloseHandle)              STAND_IN(xapi_FlushFileBuffers)
STAND_IN(xapi_GetSystemTimeAsFileTime)  STAND_IN(xapi_OutputDebugStringA)
STAND_IN(xapi_RaiseException)           STAND_IN(xapi_WriteFile)

/* The runtime's errno is in a block of the thread's, which an original that sets it takes from the heap
 * the first time. The ones by hand set none: nothing outside the runtime reads it. */
void xapi_GetProcessHeap(void)      { g_eax = 1u; g_esp += 4u; }
void xapi_GetCurrentThreadId(void)  { g_eax = 1u; g_esp += 4u; }
void xapi_HeapFree(void)            { g_eax = 1u; g_esp += 16u; }

void xapi_RtlAllocateHeap(void)
{
    g_eax = XBOX_HEAP_BASE;
    memset((void *)XBOX_PTR(g_eax), 0, ARG32(2));
    g_esp += 16u;
}

/* The two entries of fmod's table that the disassembler found no function at (they were crt_math.c's,
 * while the recompiled runtime ran): a result of 0, and the indefinite value with a domain error. */
static void table_zero(void)
{
    g_fp_top = (g_fp_top + 1) & 7;
    g_fp_stack[g_fp_top] = 0.0;
    g_esp += 4u;
}

static void table_indefinite(void)
{
    uint32_t ebp = g_seh_ebp;

    g_fp_top = (g_fp_top + 1) & 7;
    g_fp_stack[g_fp_top] = recomp_f80_load(0xC000000000000000ull, 0xFFFF);
    if ((int8_t)MEM8(ebp - 0x90u) <= 0)
        MEM8(ebp - 0x90u) = 1u;
    g_ebp = g_seh_ebp = ebp;
    g_esp += 4u;
}

uint64_t clock_SystemTime(void) { return 0; }

/* qsort's comparators: items by their first byte, and by their first 16 bits with their sign */
#define BY_BYTE         0x00011000u
#define BY_WORD         0x00011010u

static void by_byte(void)
{
    g_eax = (uint32_t)(MEM8(ARG32(0)) - MEM8(ARG32(1)));
    g_esp += 4u;
}

static void by_word(void)
{
    g_eax = (uint32_t)((int16_t)MEM16(ARG32(0)) - (int16_t)MEM16(ARG32(1)));
    g_esp += 4u;
}

recomp_func_t recomp_lookup_manual(uint32_t va)
{
    const struct crt_original *o;

    if (va == BY_BYTE)
        return by_byte;
    if (va == BY_WORD)
        return by_word;
    if (va == 0x0014ABC8u)
        return table_zero;
    if (va == 0x0014AC6Au)
        return table_indefinite;
    for (o = crt_originals; o->function; o++)
        if (o->address == va)
            return o->function;
    return 0;
}

recomp_func_t recomp_lookup(uint32_t va) { (void)va; return 0; }
void recomp_icall_fail_log(uint32_t va) { printf("no function at %08X\n", va); stop("an indirect call"); }
void recomp_icall_not_code_log(uint32_t va) { printf("no code at %08X\n", va); stop("an indirect call"); }

uint32_t decomp_Call(void (*function)(void), unsigned count, const uint32_t *args)
{
    uint32_t esp = g_esp;

    while (count--)
        PUSH32(g_esp, args[count]);
    PUSH32(g_esp, 0xDEC0DEu);
    function();
    g_esp = esp;
    return g_eax;
}

uint32_t decomp_CallAt(uint32_t va, unsigned count, const uint32_t *args)
{
    return decomp_Call(recomp_lookup_manual(va), count, args);
}

/* ── One case ────────────────────────────────────────────────────────────────────────────────────── */

#define SCRATCH_SIZE    0x10000u
#define RESULTS         0x0000u         /* where the results are written */
#define FORMAT          0x4000u
#define STRINGS         0x5000u
#define VALIST          0x7000u
#define ARRAY           0x8000u

enum { EAX = 1, EDX = 2, ST0 = 4, EBP = 8, STACK = 16, ANY_NAN = 32 };

typedef struct {
    uint32_t args[40];
    int count;
    double st[2];               /* st[0] ends on top */
    int pushed;                 /* how many of them are on the x87 stack */
    uint16_t cw;
    uint32_t eax, ecx, edx, ebp;
} Case;

typedef struct {
    uint32_t eax, edx, esp, ebp, chain;
    double st0;
    int top;
    uint16_t cw;
    int stopped;
    uint8_t scratch[SCRATCH_SIZE];
    uint8_t stack[0x200];
} Left;

static uint32_t scratch;        /* the guest address of the memory the arguments point into */
static uint32_t stack_top;
static uint8_t before[SCRATCH_SIZE];
static Left left_original, left_by_hand;

static void run(void (*function)(void), const Case *c, Left *left)
{
    int i;

    memcpy((void *)XBOX_PTR(scratch), before, SCRATCH_SIZE);
    memset((void *)XBOX_PTR(stack_top - 0x1000), 0, 0x1000);
    MEM32(XBOX_FS_BASE) = 0xFFFFFFFFu;
    g_esp = stack_top - 0x200;
    for (i = c->count - 1; i >= 0; i--)
        PUSH32(g_esp, c->args[i]);
    PUSH32(g_esp, 0xDEC0DEu);
    g_eax = c->eax;
    g_ecx = c->ecx;
    g_edx = c->edx;
    g_ebx = g_esi = g_edi = 0;
    g_ebp = c->ebp;
    g_seh_ebp = c->ebp;
    for (i = 0; i < 8; i++)
        g_fp_stack[i] = 1234.5;
    g_fp_top = 0;
    for (i = c->pushed - 1; i >= 0; i--) {
        g_fp_top = (g_fp_top + 7u) & 7u;
        g_fp_stack[g_fp_top] = c->st[i];
    }
    g_fp_control_word = c->cw;
    stopped_at = 0;
    left->stopped = 0;
    if (!setjmp(out_of_the_case))
        function();
    else
        left->stopped = 1;
    left->eax = g_eax;
    left->edx = g_edx;
    left->esp = g_esp;
    left->ebp = g_ebp;
    left->chain = MEM32(XBOX_FS_BASE);
    left->top = g_fp_top & 7;
    left->st0 = g_fp_stack[g_fp_top & 7];
    left->cw = g_fp_control_word;
    memcpy(left->scratch, (void *)XBOX_PTR(scratch), SCRATCH_SIZE);
    memcpy(left->stack, (void *)XBOX_PTR(stack_top - 0x200), sizeof left->stack);
}

typedef struct { const char *name; long cases, differ, stopped; } Tally;

static int told;                /* the differences already told of the function under test */

#define VARIABLES       0x001AE720u     /* the XBE's .data, which has the runtime's: the locale, errno... */
#define VARIABLES_SIZE  0x00112528u
static uint8_t as_started[VARIABLES_SIZE];

static void from_the_start(Tally *tally, const char *name)
{
    memcpy((void *)XBOX_PTR(VARIABLES), as_started, VARIABLES_SIZE);
    tally->name = name;
    told = 0;
}

/* 1 when the two left the same; tells the first differences of each function */
static int compare_case(Tally *tally, void (*original)(void), void (*by_hand)(void), const Case *c, int what,
                        const char *shown)
{
    const Left *a = &left_original, *b = &left_by_hand;
    const char *why = 0;
    uint32_t at = 0;

    run(original, c, &left_original);
    if (left_original.stopped) {
        if (!tally->stopped++)
            printf("  %s: the original stops at %s (%s)\n", tally->name, stopped_at, shown ? shown : "");
        return 1;
    }
    run(by_hand, c, &left_by_hand);
    tally->cases++;
    if (b->stopped)
        why = "stops";
    else if ((what & EAX) && a->eax != b->eax)
        why = "eax";
    else if ((what & EDX) && a->edx != b->edx)
        why = "edx";
    else if (a->esp != b->esp)
        why = "esp";
    else if (a->top != b->top)
        why = "the x87's top";
    else if (a->cw != b->cw)
        why = "the control word";
    else if ((what & ST0) && memcmp(&a->st0, &b->st0, sizeof a->st0)
             && !((what & ANY_NAN) && a->st0 != a->st0 && b->st0 != b->st0))
        why = "st0";
    else if ((what & EBP) && (a->ebp != b->ebp || a->chain != b->chain))
        why = "ebp or the chain";
    else if (memcmp(a->scratch, b->scratch, SCRATCH_SIZE)) {
        why = "memory";
        while (a->scratch[at] == b->scratch[at])
            at++;
    } else if ((what & STACK) && memcmp(a->stack, b->stack, sizeof a->stack)) {
        why = "the stack";
        while (a->stack[at] == b->stack[at])
            at++;
    }
    if (!why)
        return 1;
    tally->differ++;
    if (told++ < 6) {
        uint64_t x[2], y, z;

        memcpy(x, c->st, sizeof x);
        memcpy(&y, &a->st0, 8);
        memcpy(&z, &b->st0, 8);
        printf("  %s differs in %s: %s\n", tally->name, why, shown ? shown : "");
        printf("    args %08X %08X %08X %08X  st %016llX %016llX  cw %04X\n", c->args[0], c->args[1],
               c->args[2], c->args[3], x[0], x[1], c->cw);
        printf("    original eax %08X edx %08X st0 %016llX esp %08X top %d cw %04X\n", a->eax, a->edx, y,
               a->esp, a->top, a->cw);
        printf("    by hand  eax %08X edx %08X st0 %016llX esp %08X top %d cw %04X\n", b->eax, b->edx, z,
               b->esp, b->top, b->cw);
        if (!strcmp(why, "memory")) {
            printf("    at +%X:\n      original", at);
            for (y = 0; y < 48 && at + y < SCRATCH_SIZE; y++)
                printf(" %02X", a->scratch[at + y]);
            printf("\n      by hand ");
            for (y = 0; y < 48 && at + y < SCRATCH_SIZE; y++)
                printf(" %02X", b->scratch[at + y]);
            printf("\n");
        }
    }
    return 0;
}

/* ── Values ──────────────────────────────────────────────────────────────────────────────────────── */

static uint64_t seed = 0x9E3779B97F4A7C15ull;

static uint64_t random64(void)
{
    seed ^= seed << 13;
    seed ^= seed >> 7;
    seed ^= seed << 17;
    return seed;
}

static unsigned below(unsigned n)
{
    return (unsigned)(random64() % n);
}

static double of_bits(uint64_t bits)
{
    double d;

    memcpy(&d, &bits, sizeof d);
    return d;
}

static const uint64_t SPECIAL[] = {
    0x0000000000000000ull, 0x8000000000000000ull, 0x3FF0000000000000ull, 0xBFF0000000000000ull,
    0x3FE0000000000000ull, 0xBFE0000000000000ull, 0x4000000000000000ull, 0xC000000000000000ull,
    0x4008000000000000ull, 0xC008000000000000ull, 0x3FF8000000000000ull, 0xBFF8000000000000ull,
    0x4004000000000000ull, 0x4024000000000000ull, 0x3FB999999999999Aull, 0x7E37E43C8800759Cull,
    0xFE37E43C8800759Cull, 0x01A56E1FC2F8F359ull, 0x7FEFFFFFFFFFFFFFull, 0xFFEFFFFFFFFFFFFFull,
    0x0010000000000000ull, 0x0000000000000001ull, 0x8000000000000001ull, 0x7FF0000000000000ull,
    0xFFF0000000000000ull, 0x7FF8000000000000ull, 0xFFF8000000000000ull, 0x7FF0000000000001ull,
    0xFFF0000000000001ull, 0x7FF8000000001234ull, 0x7FF4000000000000ull, 0x3FF0000000000001ull,
    0x3FEFFFFFFFFFFFFFull, 0xBFF0000000000001ull, 0xBFEFFFFFFFFFFFFFull, 0x41E0000000000000ull,
    0xC1E0000000200000ull, 0x41F0000000000000ull, 0x43E158E460913D00ull, 0xC3E158E460913D00ull,
    0x4330000000000000ull, 0xC330000000000001ull, 0x433FFFFFFFFFFFFFull, 0x4340000000000000ull,
    0x4059000000000000ull, 0xC059000000000000ull, 0x408FF80000000000ull, 0xC090CC0000000000ull,
    0x4090000000000000ull, 0x3FEFAE147AE147AEull,
};
#define SPECIALS        ((unsigned)(sizeof SPECIAL / sizeof SPECIAL[0]))

/* a number for the maths: a special one, any bits, a small one, a whole or half one, or a power's range */
static double number(void)
{
    switch (below(6)) {
    case 0:
        return of_bits(SPECIAL[below(SPECIALS)]);
    case 1:
        return of_bits(random64());
    case 2:
        return ((double)(random64() >> 11) / 9007199254740992.0) * 2.0 - 1.0;
    case 3:
        return ((double)(random64() >> 11) / 9007199254740992.0) * 200.0 - 100.0;
    case 4:
        return ((int)below(81) - 40) * 0.5;
    default:
        return of_bits((random64() & 0x800FFFFFFFFFFFFFull) | ((uint64_t)(900 + below(250)) << 52));
    }
}

static const uint16_t CONTROL[] = { 0x027F, 0x037F, 0x007F, 0x0C7F, 0x067F, 0x0A7F, 0x0F7F };
#define CONTROLS        ((unsigned)(sizeof CONTROL / sizeof CONTROL[0]))

/* 0 zero, 1 a number, 2 infinite, 3 not a number; and 4 more below zero */
static int kind(double d)
{
    uint64_t bits;
    int exponent;

    memcpy(&bits, &d, 8);
    exponent = (int)(bits >> 52) & 0x7FF;
    return (int)(bits >> 63) * 4 + (exponent == 0x7FF ? (bits << 12 ? 3 : 2) : (bits << 1) != 0);
}

/* ── The maths ───────────────────────────────────────────────────────────────────────────────────── */

enum { FLOOR, MODF, FTOL2, ACOS, ASIN, FMOD, POW, MATHS };

static void check_maths(Tally *tallies, long random_cases)
{
    static const char *const names[MATHS] = { "floor", "modf", "ftol2", "_CIacos", "_CIasin", "_CIfmod",
                                              "_CIpow" };
    static void (*const originals[MATHS])(void) = { orig_crt_floor, orig_crt_modf, orig_crt_ftol2,
        orig_crt_CIacos, orig_crt_CIasin, orig_crt_CIfmod, orig_crt_CIpow };
    static void (*const by_hand[MATHS])(void) = { crt_floor, crt_modf, crt_ftol2, crt_CIacos, crt_CIasin,
        crt_CIfmod, crt_CIpow };
    int f;

    for (f = 0; f < MATHS; f++) {
        Tally *tally = &tallies[f];
        long i, pairs = f == FMOD || f == POW ? (long)SPECIALS * SPECIALS : (long)SPECIALS;

        static uint8_t seen[8][8];

        from_the_start(tally, names[f]);
        memset(seen, 0, sizeof seen);
        for (i = 0; i < pairs * (long)CONTROLS + random_cases; i++) {
            Case c = { 0 };
            double x, y;
            uint64_t bits;

            if (i < pairs * (long)CONTROLS) {
                long pair = i / CONTROLS;

                c.cw = CONTROL[i % CONTROLS];
                x = of_bits(SPECIAL[pair % SPECIALS]);
                y = of_bits(SPECIAL[pair / SPECIALS % SPECIALS]);
            } else {
                c.cw = CONTROL[below(CONTROLS)];
                x = number();
                y = number();
            }
            memcpy(&bits, &x, 8);
            if (f == FLOOR || f == MODF) {
                c.args[0] = (uint32_t)bits;
                c.args[1] = (uint32_t)(bits >> 32);
                c.args[2] = scratch + RESULTS;
                c.count = f == FLOOR ? 2 : 3;
            } else if (f == FMOD || f == POW) {
                c.st[0] = y;
                c.st[1] = x;
                c.pushed = 2;
            } else {
                c.st[0] = x;
                c.pushed = 1;
            }
            /* one difference told of each pair of kinds */
            told = seen[kind(x)][kind(y)] ? 100 : 5;
            /* With two NaNs, which comes out is the host compiler's order of a sum in the recompiled code:
             * only that one does is compared */
            if (!compare_case(tally, originals[f], by_hand[f], &c,
                              f == FTOL2 ? EAX | EDX : (f == FMOD || f == POW) && x != x && y != y
                                         ? ST0 | ANY_NAN : ST0, 0))
                seen[kind(x)][kind(y)] = 1;
        }
    }
}

/* ── printf ──────────────────────────────────────────────────────────────────────────────────────── */

static void put(uint32_t at, const char *text, int wide)
{
    do {
        if (wide) {
            MEM16(at) = (uint8_t)*text;
            at += 2u;
        } else {
            MEM8(at++) = (uint8_t)*text;
        }
    } while (*text++);
}

/* a number for %e, %f and %g: also the ties and near ties of the rounding */
static double printed(void)
{
    static const double TIES[] = { 0.5, 1.5, 2.5, 0.125, 0.375, 9.995, 99.995, 0.0005, 1.0005, 5e-5, 9.9999999,
                                   99999.5, 100000.0, 1000000.0, 123456.5, 0.0001, 0.00001, 1e15, 1e16, 1e17 };

    switch (below(7)) {
    case 0:
        return of_bits(SPECIAL[below(SPECIALS)]);
    case 1:
        return of_bits(random64());
    case 2:
        return TIES[below(sizeof TIES / sizeof TIES[0])] * (below(2) ? 1.0 : -1.0);
    case 3:
        return (double)below(2000001) / 1000.0 - 1000.0;
    case 4:
        return (double)below(100001) / 100.0;
    case 5:
        return (double)(float)((double)below(1000000) / 7.0);
    default:
        return of_bits((random64() & 0x800FFFFFFFFFFFFFull) | ((uint64_t)(960 + below(130)) << 52));
    }
}

typedef struct {
    uint32_t words[32];
    int count;
    uint32_t strings;           /* where the next string goes */
} Arguments;

static void word(Arguments *a, uint32_t value)
{
    if (a->count < 32)
        a->words[a->count++] = value;
}

/* a string argument of the kind asked for: its address, or now and then 0 */
static uint32_t string_of(Arguments *a, int wide)
{
    uint32_t at = a->strings, i, length = below(12);

    if (!below(10))
        return 0;
    for (i = 0; i < length; i++) {
        unsigned c = below(8) ? 0x20 + below(95) : 0x80 + below(wide ? 0x180 : 0x80);

        if (wide)
            MEM16(at + 2u * i) = (uint16_t)c;
        else
            MEM8(at + i) = (uint8_t)c;
    }
    if (wide)
        MEM16(at + 2u * length) = 0;
    else
        MEM8(at + length) = 0;
    a->strings += 0x40u;
    return at;
}

static void append(char *to, const char *text)
{
    strcat(to, text);
}

/* a format with its arguments */
static void format_of(char *format, Arguments *a, int wide_output)
{
    static const char *const SIZES[] = { "", "", "", "h", "l", "w", "I64", "L", "I" };
    static const char TYPES[] = "diouxXcsSCpneEfgGZ%dsfdsfq";
    int pieces = 1 + (int)below(6), n;

    format[0] = 0;
    for (n = 0; n < pieces; n++) {
        char one[32], digits[8];
        const char *size;
        char type;
        int i, wide;
        double d;
        uint64_t bits;

        for (i = (int)below(5), one[0] = 0; i > 0; i--) {
            digits[0] = (char)(0x20 + below(95));
            digits[1] = 0;
            if (digits[0] != '%')
                append(one, digits);
        }
        append(format, one);
        append(format, "%");
        for (i = (int)below(3); i > 0; i--) {
            digits[0] = "-+ #0"[below(5)];
            digits[1] = 0;
            append(format, digits);
        }
        switch (below(4)) {
        case 0:
            sprintf(digits, "%u", below(30));
            append(format, digits);
            break;
        case 1:
            append(format, "*");
            word(a, (uint32_t)((int)below(40) - 15));
            break;
        }
        switch (below(4)) {
        case 0:
            append(format, ".");
            sprintf(digits, "%u", below(24));
            append(format, digits);
            break;
        case 1:
            append(format, ".*");
            word(a, (uint32_t)((int)below(30) - 4));
            break;
        case 2:
            if (!below(4))
                append(format, ".");
            break;
        }
        size = SIZES[below(sizeof SIZES / sizeof SIZES[0])];
        type = TYPES[below(sizeof TYPES - 1)];
        /* I and I64 are a size in front of the integers only: anywhere else the runtime prints them and
         * takes no argument, and a pointer would be the next width */
        if (size[0] == 'I' && !strchr("diouxX", type))
            size = "";
        if (type == 'Z' && !below(3))
            size = "w";
        digits[0] = type;
        digits[1] = 0;
        append(format, size);
        append(format, digits);
        switch (type) {
        case 'd': case 'i': case 'o': case 'u': case 'x': case 'X':
            bits = below(3) ? random64() : (uint64_t)((int)below(200) - 100);
            word(a, (uint32_t)bits);
            if (!strcmp(size, "I64"))
                word(a, (uint32_t)(bits >> 32));
            break;
        case 'c': case 'C':
            word(a, below(8) ? 0x20 + below(95) : below(0x200));
            break;
        case 's': case 'S':
            wide = type == 's' ? wide_output : !wide_output;
            if (!strcmp(size, "h"))
                wide = 0;
            else if (!strcmp(size, "l") || !strcmp(size, "w"))
                wide = 1;
            word(a, string_of(a, wide));
            break;
        case 'p':
            word(a, (uint32_t)random64());
            break;
        case 'n':
            word(a, scratch + RESULTS + 0x3F00u + 4u * (uint32_t)n);
            break;
        case 'e': case 'E': case 'f': case 'g': case 'G':
            d = printed();
            memcpy(&bits, &d, 8);
            word(a, (uint32_t)bits);
            word(a, (uint32_t)(bits >> 32));
            break;
        case 'Z':
            wide = !strcmp(size, "w");
            if (!below(8)) {
                word(a, 0);
            } else {
                uint32_t text = string_of(a, wide), head = a->strings;

                a->strings += 0x40u;
                MEM16(head) = (uint16_t)(text ? 2 * below(3) : 0);
                MEM16(head + 2u) = 16;
                MEM32(head + 4u) = text;
                word(a, head);
            }
            break;
        }
    }
}

enum { SPRINTF, VSPRINTF, SNPRINTF, SNWPRINTF, VSWPRINTF, PRINTFS };

static void check_printf(Tally *tallies, long cases)
{
    static const char *const names[PRINTFS] = { "sprintf", "vsprintf", "_snprintf", "_snwprintf",
                                                "vswprintf" };
    static void (*const originals[PRINTFS])(void) = { orig_crt_sprintf, orig_crt_vsprintf,
        orig_crt_snprintf, orig_crt_snwprintf, orig_crt_vswprintf };
    static void (*const by_hand[PRINTFS])(void) = { crt_sprintf, crt_vsprintf, crt_snprintf, crt_snwprintf,
        crt_vswprintf };
    int f;

    for (f = 0; f < PRINTFS; f++) {
        Tally *tally = &tallies[f];
        int wide = f >= SNWPRINTF;
        long i;

        from_the_start(tally, names[f]);
        for (i = 0; i < cases; i++) {
            static char format[1024];
            Arguments a = { 0 };
            Case c = { 0 };
            int n;

            memset((void *)XBOX_PTR(scratch), 0xCD, SCRATCH_SIZE);
            a.strings = scratch + STRINGS;
            format_of(format, &a, wide);
            put(scratch + FORMAT, format, wide);
            c.cw = below(4) ? 0x027F : 0x007F;
            c.args[c.count++] = scratch + RESULTS;
            if (f == SNPRINTF || f == SNWPRINTF)
                c.args[c.count++] = below(3) ? below(60) : below(2000);
            c.args[c.count++] = scratch + FORMAT;
            if (f == VSPRINTF || f == VSWPRINTF) {
                c.args[c.count++] = scratch + VALIST;
                for (n = 0; n < a.count; n++)
                    MEM32(scratch + VALIST + 4u * (uint32_t)n) = a.words[n];
            } else {
                for (n = 0; n < a.count; n++)
                    c.args[c.count++] = a.words[n];
            }
            memcpy(before, (void *)XBOX_PTR(scratch), SCRATCH_SIZE);
            compare_case(tally, originals[f], by_hand[f], &c, EAX, format);
        }
    }
    memset(before, 0xCD, sizeof before);
}

/* ── Bytes, strings and qsort ────────────────────────────────────────────────────────────────────── */

/* a string of a few characters, so that searches and comparisons meet: its guest address */
static uint32_t few(uint32_t at, unsigned most, int wide)
{
    static const unsigned OF[] = { 'a', 'A', 'b', 'B', 'z', 'Z', '[', '@', ' ', '_', 0x7F, 0x80, 0xC0, 0xE9,
                                   0xFF, 0x141 };
    unsigned i, length = below(most + 1), letters = 2 + below(15);

    for (i = 0; i < length; i++) {
        unsigned c = OF[below(letters)];

        if (wide)
            MEM16(at + 2u * i) = (uint16_t)c;
        else
            MEM8(at + i) = (uint8_t)(c > 0xFF ? 'a' : c);
    }
    if (wide)
        MEM16(at + 2u * length) = 0;
    else
        MEM8(at + length) = 0;
    return at;
}

enum { MEMMOVE, STRNCPY, STRSTR, TOLOWER, STRICMP, STRLWR, STRUPR, ITOA, WCSLEN, WCSCAT, WCSCMP, WCSNCPY,
       WCSSTR, QSORT, STRINGWISE };

static void check_strings(Tally *tallies, long cases)
{
    static const char *const names[STRINGWISE] = { "memmove", "strncpy", "strstr", "tolower", "_stricmp",
        "_strlwr", "_strupr", "_itoa", "wcslen", "wcscat", "wcscmp", "wcsncpy", "wcsstr", "qsort" };
    static void (*const originals[STRINGWISE])(void) = { orig_crt_memmove, orig_crt_strncpy, orig_crt_strstr,
        orig_crt_tolower, orig_crt_stricmp, orig_crt_strlwr, orig_crt_strupr, orig_crt_itoa, orig_crt_wcslen,
        orig_crt_wcscat, orig_crt_wcscmp, orig_crt_wcsncpy, orig_crt_wcsstr, orig_crt_qsort };
    static void (*const by_hand[STRINGWISE])(void) = { crt_memmove, crt_strncpy, crt_strstr, crt_tolower,
        crt_stricmp, crt_strlwr, crt_strupr, crt_itoa, crt_wcslen, crt_wcscat, crt_wcscmp, crt_wcsncpy,
        crt_wcsstr, crt_qsort };
    int f;

    for (f = 0; f < STRINGWISE; f++) {
        Tally *tally = &tallies[f];
        long i, count = f == TOLOWER ? 429 : cases;

        from_the_start(tally, names[f]);
        for (i = 0; i < count; i++) {
            Case c = { 0 };
            uint32_t first = scratch + STRINGS, second = scratch + STRINGS + 0x800u, j;
            int what = EAX;

            c.cw = 0x027F;
            memset((void *)XBOX_PTR(scratch), 0xCD, SCRATCH_SIZE);
            switch (f) {
            case MEMMOVE:
                for (j = 0; j < 0x800u; j++)
                    MEM8(scratch + ARRAY + j) = (uint8_t)random64();
                c.args[0] = scratch + ARRAY + below(0x200);
                c.args[1] = scratch + ARRAY + below(0x200);
                c.args[2] = below(2) ? below(32) : below(0x600);
                c.count = 3;
                break;
            case STRNCPY:
            case WCSNCPY:
                c.args[0] = scratch + RESULTS;
                c.args[1] = few(first, 20, f == WCSNCPY);
                c.args[2] = below(32);
                c.count = 3;
                break;
            case STRSTR:
            case WCSSTR:
            case STRICMP:
            case WCSCMP:
                c.args[0] = few(first, f == STRSTR || f == WCSSTR ? 24 : 6, f == WCSSTR || f == WCSCMP);
                c.args[1] = few(second, f == STRSTR || f == WCSSTR ? 4 : 6, f == WCSSTR || f == WCSCMP);
                c.count = 2;
                break;
            case TOLOWER:
                c.args[0] = (uint32_t)((int)i - 128);
                c.count = 1;
                break;
            case STRLWR:
            case STRUPR:
            case WCSLEN:
                c.args[0] = few(first, 24, f == WCSLEN);
                c.count = 1;
                break;
            case WCSCAT:
                c.args[0] = few(first, 12, 1);
                c.args[1] = few(second, 12, 1);
                c.count = 2;
                break;
            case ITOA:
                c.args[0] = below(3) ? (uint32_t)random64() : (uint32_t)((int)below(41) - 20);
                if (!below(20))
                    c.args[0] = 0x80000000u;
                c.args[1] = scratch + RESULTS;
                c.args[2] = below(3) ? 10u : 2u + below(35);
                c.count = 3;
                break;
            case QSORT: {
                uint32_t width = 1u + below(12), items = below(3) ? below(24) : below(300);
                int words = width >= 2 && below(2);
                unsigned keys = 1 + below(words ? 400 : 200);

                for (j = 0; j < items; j++) {
                    uint32_t at = scratch + ARRAY + j * width, k;

                    for (k = 0; k < width; k++)
                        MEM8(at + k) = (uint8_t)random64();
                    if (words)
                        MEM16(at) = (uint16_t)((int)below(keys) - (int)keys / 2);
                    else
                        MEM8(at) = (uint8_t)below(keys);
                }
                c.args[0] = scratch + ARRAY;
                c.args[1] = items;
                c.args[2] = width;
                c.args[3] = words ? BY_WORD : BY_BYTE;
                c.count = 4;
                what = 0;
                break;
            }
            }
            memcpy(before, (void *)XBOX_PTR(scratch), SCRATCH_SIZE);
            compare_case(tally, originals[f], by_hand[f], &c, what, 0);
        }
    }
    memset(before, 0xCD, sizeof before);
}

/* ── The compiler's helpers ──────────────────────────────────────────────────────────────────────── */

enum { ALLMUL, ALLDIV, AULLDIV, AULLREM, AULLSHR, CHKSTK, PRECISION, HELPERS };

static void check_helpers(Tally *tallies, long cases)
{
    static const char *const names[HELPERS] = { "_allmul", "_alldiv", "_aulldiv", "_aullrem", "_aullshr",
                                                "_chkstk", "_setdefaultprecision" };
    static void (*const originals[HELPERS])(void) = { orig_crt_allmul, orig_crt_alldiv, orig_crt_aulldiv,
        orig_crt_aullrem, orig_crt_aullshr, orig_crt_chkstk, orig_crt_setdefaultprecision };
    static void (*const by_hand[HELPERS])(void) = { crt_allmul, crt_alldiv, crt_aulldiv, crt_aullrem,
        crt_aullshr, crt_chkstk, crt_setdefaultprecision };
    int f;

    for (f = 0; f < HELPERS; f++) {
        Tally *tally = &tallies[f];
        long i;

        from_the_start(tally, names[f]);
        for (i = 0; i < cases; i++) {
            Case c = { 0 };
            uint64_t a = random64() >> below(64), b = random64() >> below(64);
            int what = EAX | EDX;

            c.cw = 0x027F;
            if (f <= AULLREM) {
                if (!below(3))
                    a = 0 - a;
                if (!below(3))
                    b = 0 - b;
                if (f != ALLMUL && !b)
                    b = 3;
                if (f == ALLDIV && b == ~0ull && a == 0x8000000000000000ull)
                    b = 5;
                c.args[0] = (uint32_t)a;
                c.args[1] = (uint32_t)(a >> 32);
                c.args[2] = (uint32_t)b;
                c.args[3] = (uint32_t)(b >> 32);
                c.count = 4;
            } else if (f == AULLSHR) {
                c.eax = (uint32_t)a;
                c.edx = (uint32_t)(a >> 32);
                c.ecx = below(4) ? below(72) : (uint32_t)random64();
            } else if (f == CHKSTK) {
                c.eax = below(0x400);
                what = EAX;
            } else {
                c.cw = (uint16_t)random64();
                what = 0;
            }
            compare_case(tally, originals[f], by_hand[f], &c, what, 0);
        }
    }
}

/* ── The start-up ────────────────────────────────────────────────────────────────────────────────── */

/* _fpclear, _cfltcvt_init and _fpmath, which XAPI's start calls: each runs with crt_cfltcvt_tab cleared,
 * which the last two fill, and what it leaves in the table is copied where the cases' memory is compared.
 * They return nothing: eax and edx are left as they come (_setdefaultprecision's, inside _fpmath, are
 * _controlfp's), as with _setdefaultprecision among the helpers. */
enum { FPCLEAR, CFLTCVT_INIT, FPMATH, STARTUPS };
#define FORMATS         6u              /* crt_cfltcvt_tab's entries */
static int startup;
static void (*const startup_originals[STARTUPS])(void) = { orig_crt_fpclear, orig_crt_cfltcvt_init,
    orig_crt_fpmath };
static void (*const startup_by_hand[STARTUPS])(void) = { crt_fpclear, crt_cfltcvt_init, crt_fpmath };

static void startup_run(void (*function)(void))
{
    uint32_t i;

    for (i = 0; i < FORMATS; i++)
        MEM32(crt_cfltcvt_tab_VA + 4u * i) = 0xCDCDCDCDu;
    PUSH32(g_esp, 0x3333u);
    function();
    for (i = 0; i < FORMATS; i++)
        MEM32(scratch + 4u * i) = MEM32(crt_cfltcvt_tab_VA + 4u * i);
    g_esp += 4u;
}

static void original_startup(void)
{
    startup_run(startup_originals[startup]);
}

static void by_hand_startup(void)
{
    startup_run(startup_by_hand[startup]);
}

static void check_startup(Tally *tallies, long cases)
{
    static const char *const names[STARTUPS] = { "_fpclear", "_cfltcvt_init", "_fpmath" };
    long i;

    for (startup = 0; startup < STARTUPS; startup++) {
        from_the_start(&tallies[startup], names[startup]);
        for (i = 0; i < cases; i++) {
            Case c = { 0 };

            c.cw = (uint16_t)random64();
            c.eax = (uint32_t)random64();
            compare_case(&tallies[startup], original_startup, by_hand_startup, &c, 0, 0);
        }
    }
}

/* __SEH_prolog and then __SEH_epilog, which the original's functions open and close their frame with */
static void original_frame(void)
{
    uint32_t handler = ARG32(0), size = ARG32(1);

    PUSH32(g_esp, size);
    PUSH32(g_esp, handler);
    PUSH32(g_esp, 0x1111u);
    orig_crt_SEH_prolog();
    MEM32(scratch) = g_esp;
    MEM32(scratch + 4u) = g_ebp;
    MEM32(scratch + 8u) = MEM32(XBOX_FS_BASE);
    memcpy((void *)XBOX_PTR(scratch + 0x100u), (void *)XBOX_PTR(g_esp), stack_top - 0x200u - g_esp);
    PUSH32(g_esp, 0x2222u);
    orig_crt_SEH_epilog();
    g_esp += 4u;
}

static void by_hand_frame(void)
{
    uint32_t handler = ARG32(0), size = ARG32(1);

    PUSH32(g_esp, size);
    PUSH32(g_esp, handler);
    PUSH32(g_esp, 0x1111u);
    crt_SEH_prolog();
    MEM32(scratch) = g_esp;
    MEM32(scratch + 4u) = g_ebp;
    MEM32(scratch + 8u) = MEM32(XBOX_FS_BASE);
    memcpy((void *)XBOX_PTR(scratch + 0x100u), (void *)XBOX_PTR(g_esp), stack_top - 0x200u - g_esp);
    PUSH32(g_esp, 0x2222u);
    crt_SEH_epilog();
    g_esp += 4u;
}

static void check_frames(Tally *tally, long cases)
{
    long i;

    from_the_start(tally, "__SEH_prolog and __SEH_epilog");
    for (i = 0; i < cases; i++) {
        Case c = { 0 };

        c.cw = 0x027F;
        c.args[0] = 0x00100000u + below(0x10000);
        c.args[1] = 4u * below(32);
        c.count = 2;
        c.ebp = stack_top - 0x100u;
        compare_case(tally, original_frame, by_hand_frame, &c, EBP, 0);
    }
}

/* ── The program ─────────────────────────────────────────────────────────────────────────────────── */

static long report(const Tally *tallies, int count)
{
    long bad = 0;
    int i;

    for (i = 0; i < count; i++) {
        printf("%-32s %8ld cases, %ld differ, %ld not compared\n", tallies[i].name, tallies[i].cases,
               tallies[i].differ, tallies[i].stopped);
        bad += tallies[i].differ;
    }
    return bad;
}

int main(int argc, char **argv)
{
    const char *path = argc > 1 ? argv[1] : "game/default.xbe";
    static Tally maths[MATHS], printfs[PRINTFS], strings[STRINGWISE], helpers[HELPERS], startups[STARTUPS];
    static Tally frames;
    FILE *file = fopen(path, "rb");
    long size, bad;
    void *xbe;

    if (!file) {
        printf("cannot open %s\n", path);
        return 2;
    }
    fseek(file, 0, SEEK_END);
    size = ftell(file);
    fseek(file, 0, SEEK_SET);
    xbe = malloc((size_t)size);
    if (!xbe || fread(xbe, 1, (size_t)size, file) != (size_t)size)
        return 2;
    fclose(file);
    if (!xbox_MemoryLayoutInit(xbe, (size_t)size))
        return 2;
    g_xbox_mem_offset = xbox_GetMemoryOffset();
    stack_top = XBOX_STACK_TOP;
    scratch = XBOX_HEAP_BASE + 0x10000u;    /* above the errno block */
    /* _cfltcvt_tab, which the start-up fills (crt_cfltcvt_init): the originals' formats of the floats */
    MEM32(0x1BB490) = 0x148D4E;
    MEM32(0x1BB494) = 0x1489F9;
    MEM32(0x1BB498) = 0x148A5E;
    MEM32(0x1BB49C) = 0x1489A1;
    MEM32(0x1BB4A0) = 0x148A44;
    MEM32(0x1BB4A4) = 0x148D4E;
    memset(before, 0xCD, sizeof before);
    memcpy(as_started, (void *)XBOX_PTR(VARIABLES), VARIABLES_SIZE);

    check_maths(maths, 300000);
    check_printf(printfs, 150000);
    check_strings(strings, 20000);
    check_helpers(helpers, 20000);
    check_startup(startups, 1000);
    check_frames(&frames, 1000);

    bad = report(maths, MATHS);
    bad += report(printfs, PRINTFS);
    bad += report(strings, STRINGWISE);
    bad += report(helpers, HELPERS);
    bad += report(startups, STARTUPS);
    bad += report(&frames, 1);
    printf(bad ? "%ld cases differ\n" : "all alike\n", bad);
    return bad != 0;
}
