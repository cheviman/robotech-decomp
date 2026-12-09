/**
 *    Name:        x86.h
 *    Description: what the decompiled C (tools/decompile.py) calls for the x86's own arithmetic: shifts
 *                 by a count the processor masks, the flags of an addition or a subtraction, the string
 *                 instructions, the 64-bit divisions, the calls of functions that stay recompiled
 *                 and through a pointer
 *    Version:     0.5.0
 *    Created:     26-10-2026
 *    Modified:    09-12-2026
 *    Author:      Sebastian Toyos
 *
 *    Each does what the Pentium III does: a shift's count is taken modulo 32 (64 for a 64-bit value), a
 *    string instruction walks upwards (the game never sets the direction flag) a unit at a time, as the
 *    processor does, so a copy over itself goes as the original's; DIV and IDIV divide EDX:EAX. The
 *    guest's memory is the recompiled code's (MEM8, XBOX_PTR: recomp_types.h).
 */
#ifndef DECOMPILED_X86_H
#define DECOMPILED_X86_H

#include <stdarg.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include <math.h>

#include "recomp_types.h"

/* where the C never goes: past a switch over a jump table whose every case returns, which only an index
   past the table would leave, and the original's guard never lets one through (C23's unreachable()) */
#ifndef unreachable
#if defined(_MSC_VER)
#define unreachable() __assume(0)
#else
#define unreachable() __builtin_unreachable()
#endif
#endif

/* ── Shifts by a count the processor masks ────────────────────────────────────────────────────────── */

static inline uint32_t shl32(uint32_t value, int count)
{
    return value << (count & 31);
}

static inline uint32_t shr32(uint32_t value, int count)
{
    return value >> (count & 31);
}

static inline int32_t sar32(int32_t value, int count)
{
    return value >> (count & 31);
}

static inline uint64_t shl64(uint64_t value, int count)
{
    return value << (count & 63);
}

static inline uint64_t shr64(uint64_t value, int count)
{
    return value >> (count & 63);
}

/* ── The flags of an addition or a subtraction (with a carry or borrow in) ───────────────────────── */

#define X86_FLAGS(bits, type)                                                                              \
    static inline uint32_t x86_carry_add##bits(uint32_t a, uint32_t b, uint32_t carry)                     \
    {                                                                                                      \
        return (uint32_t)(((uint64_t)(type)a + (type)b + carry) >> (bits));                                \
    }                                                                                                      \
    static inline uint32_t x86_overflow_add##bits(uint32_t a, uint32_t b, uint32_t carry)                  \
    {                                                                                                      \
        type result = (type)((type)a + (type)b + (type)carry);                                             \
        return (uint32_t)(((~((type)a ^ (type)b) & ((type)a ^ result)) >> ((bits) - 1)) & 1u);             \
    }                                                                                                      \
    static inline uint32_t x86_carry_sub##bits(uint32_t a, uint32_t b, uint32_t borrow)                   \
    {                                                                                                      \
        return (uint64_t)(type)a < (uint64_t)(type)b + borrow;                                             \
    }                                                                                                      \
    static inline uint32_t x86_overflow_sub##bits(uint32_t a, uint32_t b, uint32_t borrow)                 \
    {                                                                                                      \
        type result = (type)((type)a - (type)b - (type)borrow);                                            \
        return (uint32_t)(((((type)a ^ (type)b) & ((type)a ^ result)) >> ((bits) - 1)) & 1u);             \
    }

X86_FLAGS(8, uint8_t)
X86_FLAGS(16, uint16_t)
X86_FLAGS(32, uint32_t)

/* ── The string instructions, REP: count units from the guest's address up ───────────────────────── */

static inline void x86_rep_stos8(uint32_t to, uint32_t value, uint32_t count)
{
    for (uint32_t n = 0; n < count; n++)
        MEM8(to + n) = (uint8_t)value;
}

static inline void x86_rep_stos16(uint32_t to, uint32_t value, uint32_t count)
{
    for (uint32_t n = 0; n < count; n++)
        MEM16(to + 2u * n) = (uint16_t)value;
}

static inline void x86_rep_stos32(uint32_t to, uint32_t value, uint32_t count)
{
    for (uint32_t n = 0; n < count; n++)
        MEM32(to + 4u * n) = value;
}

static inline void x86_rep_movs8(uint32_t to, uint32_t from, uint32_t count)
{
    for (uint32_t n = 0; n < count; n++)
        MEM8(to + n) = MEM8(from + n);
}

static inline void x86_rep_movs16(uint32_t to, uint32_t from, uint32_t count)
{
    for (uint32_t n = 0; n < count; n++)
        MEM16(to + 2u * n) = MEM16(from + 2u * n);
}

static inline void x86_rep_movs32(uint32_t to, uint32_t from, uint32_t count)
{
    for (uint32_t n = 0; n < count; n++)
        MEM32(to + 4u * n) = MEM32(from + 4u * n);
}

/* REPE CMPS: the pairs compared, in order, until one differs or count of them have been: how many. */
static inline uint32_t x86_repe_cmps8(uint32_t source, uint32_t target, uint32_t count)
{
    uint32_t n = 0;

    while (n < count) {
        n++;
        if (MEM8(source + n - 1u) != MEM8(target + n - 1u))
            break;
    }
    return n;
}

static inline uint32_t x86_repe_cmps16(uint32_t source, uint32_t target, uint32_t count)
{
    uint32_t n = 0;

    while (n < count) {
        n++;
        if (MEM16(source + 2u * (n - 1u)) != MEM16(target + 2u * (n - 1u)))
            break;
    }
    return n;
}

static inline uint32_t x86_repe_cmps32(uint32_t source, uint32_t target, uint32_t count)
{
    uint32_t n = 0;

    while (n < count) {
        n++;
        if (MEM32(source + 4u * (n - 1u)) != MEM32(target + 4u * (n - 1u)))
            break;
    }
    return n;
}

/* ── DIV and IDIV: EDX:EAX by a 32-bit value ─────────────────────────────────────────────────────── */

static inline uint32_t x86_udiv64(uint32_t high, uint32_t low, uint32_t divisor)
{
    return (uint32_t)((((uint64_t)high << 32) | low) / divisor);
}

static inline uint32_t x86_urem64(uint32_t high, uint32_t low, uint32_t divisor)
{
    return (uint32_t)((((uint64_t)high << 32) | low) % divisor);
}

static inline uint32_t x86_sdiv64(uint32_t high, uint32_t low, uint32_t divisor)
{
    return (uint32_t)(int32_t)((int64_t)(((uint64_t)high << 32) | low) / (int32_t)divisor);
}

static inline uint32_t x86_srem64(uint32_t high, uint32_t low, uint32_t divisor)
{
    return (uint32_t)(int32_t)((int64_t)(((uint64_t)high << 32) | low) % (int32_t)divisor);
}

/* ── A call of a function that stays recompiled ──────────────────────────────────────────────────── */

/* As the recompiled code calls it: its 'count' arguments on the guest's stack as the original pushes
 * them, the return address the original's call pushes over them, SP back where it was afterwards (the
 * function drops what it drops, the caller the rest). The registers it reads are in the globals already;
 * what it hands back in EAX is the value. */
static inline uint32_t x86_call(void (*function)(void), uint32_t return_address, int count, ...)
{
    uint32_t sp = g_esp;
    va_list arguments;
    va_start(arguments, count);
    g_esp -= 4u * (uint32_t)count;
    for (int n = 0; n < count; n++)
        MEM32(g_esp + 4u * (uint32_t)n) = va_arg(arguments, uint32_t);
    va_end(arguments);
    g_esp -= 4u;
    MEM32(g_esp) = return_address;
    function();
    g_esp = sp;
    return g_eax;
}

/* A call through a pointer, as the recompiled code makes it (RECOMP_ICALL_SAFE_AT, recomp_types.h): the
 * function at the guest's address by the recompiler's tables (one written by hand, recompiled or
 * decompiled), or the kernel's; its arguments and return address as x86_call puts them. An address that
 * is no code, or that no table has, calls nothing, with EAX 0, and is told as the recompiled code tells
 * it. 'site' is the call's own address, for the record of where the game's calls go. */
static inline uint32_t x86_icall(uint32_t address, uint32_t site, uint32_t return_address, int count, ...)
{
    uint32_t sp = g_esp;
    recomp_func_t function = NULL;
    va_list arguments;

    (void)site;
    va_start(arguments, count);
    g_esp -= 4u * (uint32_t)count;
    for (int n = 0; n < count; n++)
        MEM32(g_esp + 4u * (uint32_t)n) = va_arg(arguments, uint32_t);
    va_end(arguments);
    g_esp -= 4u;
    MEM32(g_esp) = return_address;
    g_icall_trace[g_icall_trace_idx & (ICALL_TRACE_SIZE - 1)] = address;
    g_icall_trace_idx++;
    g_icall_count++;
    if (!RECOMP_ICALL_IS_CODE(address)) {
        recomp_icall_not_code_log(address);
        g_eax = 0;
    } else {
        RECOMP_ICALL_OBSERVE_SITE(site, address);
        function = recomp_lookup_manual(address);
        if (!function)
            function = recomp_lookup(address);
        if (!function)
            function = recomp_lookup_kernel(address);
        if (function) {
            RECOMP_ICALL_OBSERVE(address, RECOMP_ICALL_SEEN_RESOLVED);
            RECOMP_ABI_CALL(address, function);
        } else {
            RECOMP_ICALL_OBSERVE(address, RECOMP_ICALL_SEEN_UNRESOLVED);
            recomp_icall_fail_log(address);
            g_eax = 0;
        }
    }
    g_esp = sp;
    return g_eax;
}

/* A jump to a function that stays recompiled from one whose stack stays in memory: it runs on the
 * frame the jumping function laid out of its return address and arguments ('frame' bytes under where SP
 * stands, 0 where it laid none), so that it finds the arguments as that function left them, and SP is put
 * back after. */
static inline uint32_t x86_jump(void (*function)(void), uint32_t frame)
{
    uint32_t sp = g_esp;
    g_esp -= frame;
    function();
    g_esp = sp;
    return g_eax;
}

/* A jump through a table to an entry it does not have: the game's guard before each table keeps it from
 * happening. */
static inline void invalid_jump(uint32_t value)
{
    fprintf(stderr, "a jump through a table to an entry it does not have: %u\n", value);
    abort();
}

/* ── The x87's floating point (tools/x86/x87.py, tools/core/decompiler/floats.py) ─────────────────── */

/* The x87's registers are doubles in the C, as in the recompiled code (recomp_types.h). A float is made one
 * as FLD makes it (FLOAT_AT); each operation is rounded as the control word's precision says (x87_round:
 * at 24 bits, a float's precision with the exponent kept, which a float's range does not have; the game
 * also runs at 53, a double's); a value becomes a float where memory holds one. What C has no operator
 * for is the x87's own, as the recompiled code works it out: its trigonometry, its conversions to
 * integers, its status word. */

/* What the x87's arithmetic needs of the recompiler's runtime, written here as it has it (xboxrecomp's
 * recomp_types.h, MIT, sp00nz: recomp_fp_round24, RECOMP_FCMP, recomp_frndint, recomp_fist,
 * recomp_fp_trig_in_range and recomp_x87_sin, cos and tan), so that the decompiled C does not take them from
 * the header the recompiler writes. What they read of the guest is still the recompiled code's: the control
 * word and the status's condition bits (g_fp_control_word, g_fp_cc). */

/* PC narrows the significand only: at 24 bits the exponent keeps the register's range, so a float's cast is
 * right only inside float's range, and the rest goes the long way. */
static inline double x87_round24(double x)
{
    double ax = fabs(x);
    int e;

    if ((ax <= 3.4028234663852886e38 && ax >= 1.1754943508222875e-38) || ax == 0.0
        || x != x || ax == INFINITY)
        return (double)(float)x;
    x = frexp(x, &e);                      /* |x| in [0.5, 1): float-exact range */
    return ldexp((double)(float)x, e);
}

/* FCOM's outcome: 2 unordered, -1 below, 1 above, 0 equal; and its condition bits C3 C2 C0 */
static inline int x87_compare(double a, double b)
{
    return (a != a || b != b) ? 2 : a < b ? -1 : a > b ? 1 : 0;
}

static inline uint16_t x87_compare_bits(int outcome)
{
    return (uint16_t)(outcome == 2 ? 0x4500u : outcome < 0 ? 0x0100u : outcome > 0 ? 0u : 0x4000u);
}

/* FRNDINT: rounded as the control word's RC bits say */
static inline double x87_rint(double value, uint16_t control)
{
    double rounded;

    if (!isfinite(value))
        return value;
    switch ((control >> 10) & 3) {
    case 1: rounded = floor(value); break;
    case 2: rounded = ceil(value); break;
    case 3: rounded = trunc(value); break;
    default: {
        double lo = floor(value), fraction = value - lo;

        rounded = lo;
        if (fraction > 0.5 || (fraction == 0.5 && fmod(lo, 2.0) != 0.0))
            rounded = lo + 1.0;
        break;
    }
    }
    return rounded == 0.0 ? copysign(0.0, value) : rounded;
}

/* FIST(P) to BITS bits: the integer indefinite for what is out of range or not a number */
static inline int64_t x87_store_int(double value, uint16_t control, unsigned bits)
{
    double rounded = x87_rint(value, control);
    double limit = ldexp(1.0, (int)bits - 1);

    if (!isfinite(rounded) || rounded < -limit || rounded >= limit)
        return bits == 64 ? INT64_MIN : -(INT64_C(1) << (bits - 1));
    return (int64_t)rounded;
}

/* Past 2^63 the trigonometry leaves the value as it was and sets C2 */
static inline int x87_trig_in_range(double value)
{
    if (isfinite(value) && fabs(value) >= 0x1p63) {
        g_fp_cc |= 0x0400u;
        return 0;
    }
    g_fp_cc &= (uint16_t)~0x0400u;
    return 1;
}

/* The x87 reduces the operand modulo pi/4 with a 66-bit pi, 0xC90FDAA22168C234C * 2^-66, not the true pi
 * libm reduces with: the hardware returns f(x * (1 + D)), D = (pi - pi66) / pi66, where libm returns f(x).
 * The shift is applied as a correction to libm's sine and cosine by angle addition, in the versine form,
 * which keeps a result near a zero of the function accurate. For |x| <= pi/4 libm's value is returned. */
#define X87_PI66_D 1.2874146789751208e-21 /* 0x1.8518e2da2e893p-70 */

static inline int x87_reduces(double x)
{
    return isfinite(x) && fabs(x) > 0.78539816339744830962;
}

static inline void x87_sincos_pi66(double x, double *s, double *c)
{
    double e = x * X87_PI66_D, se, v, sx = sin(x), cx = cos(x);

    if (fabs(e) < 1.4901161193847656e-08) { /* 2^-26 */
        se = e; v = 0.0;
    } else {
        double h = sin(0.5 * e);

        se = sin(e); v = 2.0 * h * h;
    }
    *s = sx + (cx * se - sx * v);
    *c = cx - (sx * se + cx * v);
}

/* An arithmetic result as the x87 rounds it, under the control word's precision. */
static inline double x87_round(double value)
{
    return (g_fp_control_word & 0x300u) ? value : x87_round24(value);
}

/* A float's bits as FLD loads them: a double, a signaling NaN made quiet (so a float loaded and stored
 * again is not always a copy of its bits). */
static inline double x87_float(uint32_t bits)
{
    if ((bits & 0x7F800000u) == 0x7F800000u && (bits & 0x007FFFFFu) != 0u)
        bits |= 0x00400000u;
    return (double)float_from_bits(bits);
}

/* The float at a guest address, as FLD loads it. */
#define FLOAT_AT(address) x87_float(MEM32(address))

/* A 64-bit integer at a guest address, as FILD and FISTP load and store it whole. */
#define MEM64(address) (*(volatile uint64_t *)XBOX_PTR(address))

/* The float a function that stays recompiled hands back in st(0), taken off the recompiled code's stack:
 * read or not, as the original's caller pops it. */
static inline double x87_pop(void)
{
    double value = g_fp_stack[g_fp_top & 7];

    g_fp_top = (g_fp_top + 1) & 7;
    return value;
}

/* The float a decompiled function hands back to the recompiled code that calls it, onto its stack: st(0),
 * where the original leaves it. */
static inline void x87_push(double value)
{
    g_fp_top = (g_fp_top + 7) & 7;
    g_fp_stack[g_fp_top] = value;
}

/* The C runtime's x87 helpers (_CIacos, _CIasin, _CIfmod, _CIpow: tools/x86/x87.py, CRT_HELPERS), with their
 * values in and out as C's (src/crt_math.c): the original's return address, which the recompiled code's call
 * pushes, is not needed. */
double port_crt_acos(double x);
double port_crt_asin(double x);
double port_crt_fmod(double x, double y);
double port_crt_pow(double x, double y);

#define x87_CIacos(return_address, x) port_crt_acos(x)
#define x87_CIasin(return_address, x) port_crt_asin(x)
#define x87_CIfmod(return_address, a, b) port_crt_fmod((a), (b))
#define x87_CIpow(return_address, a, b) port_crt_pow((a), (b))

static inline double double_from_bits(uint64_t bits)
{
    double d;

    memcpy(&d, &bits, 8);
    return d;
}

static inline uint64_t double_to_bits(double d)
{
    uint64_t bits;

    memcpy(&bits, &d, 8);
    return bits;
}

/* True when a or b is a NaN: a compare's unordered outcome. */
static inline int x87_unordered(double a, double b)
{
    return a != a || b != b;
}

/* FSIN and FCOS: past 2^63 the x87 leaves the value as it was. */
static inline double x87_sin(double value)
{
    double s, c;

    if (!x87_trig_in_range(value))
        return value;
    if (!x87_reduces(value))
        return sin(value);
    x87_sincos_pi66(value, &s, &c);
    return s;
}

static inline double x87_cos(double value)
{
    double s, c;

    if (!x87_trig_in_range(value))
        return value;
    if (!x87_reduces(value))
        return cos(value);
    x87_sincos_pi66(value, &s, &c);
    return c;
}

/* FPTAN: the tangent, and the 1 it pushes after it, a NaN for an infinite or NaN angle. */
static inline double x87_tan(double value)
{
    double s, c;

    if (!x87_trig_in_range(value))
        return value;
    if (!x87_reduces(value))
        return tan(value);
    x87_sincos_pi66(value, &s, &c);
    return s / c;
}

static inline double x87_tan_one(double angle)
{
    return isfinite(angle) ? 1.0 : angle - angle;
}

/* PF of a byte: set when an even number of its bits are ones (a "jp" after "test ah, mask" on the status
 * of a compare another block made). */
static inline uint32_t x86_parity_even(uint32_t value)
{
    value ^= value >> 4;
    return (0x9669u >> (value & 0xFu)) & 1u;
}

/* FIST(P): rounded as the control word says (to nearest, the game's), the integer indefinite past range. */
static inline uint64_t x87_fist(double value, uint32_t bits)
{
    return (uint64_t)x87_store_int(value, g_fp_control_word, bits);
}

/* The C runtime's _ftol2, which C's (int) of a float calls: the value rounded to nearest by FISTP, then
 * one back toward 0 when the rounding went past it, as the float of the difference's sign says; 0 and the
 * integer indefinite as FISTP gives them. EDX:EAX. */
static inline uint64_t x87_ftol(double value)
{
    int64_t n = x87_store_int(value, g_fp_control_word, 64);
    uint32_t sign = float_to_bits((float)value), difference;

    if ((uint32_t)n == 0u && ((uint64_t)n >> 32 & 0x7FFFFFFFu) == 0u)
        return (uint64_t)n;
    difference = float_to_bits((float)x87_round(value - (double)n));
    if (!(sign & 0x80000000u)) {
        if (difference > 0x80000000u)
            n -= 1;
    } else if ((difference ^ 0x80000000u) > 0x80000000u) {
        n += 1;
    }
    return (uint64_t)n;
}

/* FNSTSW AX after a compare of a with b, with 'depth' values on the stack: TOP in bits 11-13 (the stack the
 * recompiled code keeps does not move while the decompiled C works), C3 C2 C0 as the outcome sets them. */
static inline uint64_t x87_status(double a, double b, uint32_t depth)
{
    return (((uint32_t)(g_fp_top - (int)depth) & 7u) << 11) | x87_compare_bits(x87_compare(a, b));
}

#endif
