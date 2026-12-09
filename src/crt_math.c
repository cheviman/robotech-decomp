/**
 *    Name:        crt_math.c
 *    Description: the entries of the XDK's C runtime that compute with the x87, in C
 *    Version:     0.3.0
 *    Created:     01-12-2026
 *    Modified:    09-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The game's maths from the C runtime: floor, modf, acos, asin, fmod, pow and the conversion of a float
 *    to an integer (_ftol2). Their results go into the game's state, so they are the original's bits, not
 *    the host library's: each rounds to the precision the caller's control word asks for after the same
 *    operations as the original, which for acos, asin and pow are not the host's functions at all (acos is
 *    atan2 of sqrt((1+x)(1-x)); pow is 2^(y log2 x), its fraction through expm1). The special cases give
 *    what the original gives. tests/crt/test_crt.c compares them with the recompiled CRT.
 *
 *    The control words the original switches to meanwhile are left out: it computes pow in the caller's
 *    precision, rounding to nearest, and fmod exactly, and puts the caller's back, so the emulated one is
 *    never changed here. Neither is errno set: nothing reads it.
 *
 *    The compiler's own helpers (the _CI forms, _ftol2) take their arguments on the x87's stack.
 */
#include <float.h>
#include <math.h>
#include <stdint.h>
#include <string.h>

#include "game/decomp.h"

/* ── The x87's stack ─────────────────────────────────────────────────────────────────────────────── */

static double pop(void)
{
    double value = g_fp_stack[g_fp_top];

    g_fp_top = (g_fp_top + 1) & 7;
    return value;
}

static uint64_t bits_of(double x)
{
    uint64_t bits;

    memcpy(&bits, &x, 8);
    return bits;
}

/* The value the x87 gives for an operation with no result: the runtime loads it from its data. */
static double indefinite(void)
{
    return recomp_f80_load(0xC000000000000000ull, 0xFFFFu);
}

static int signalling(double x)
{
    return x != x && !(bits_of(x) & 0x0008000000000000ull);
}

/* A NaN as an operation passes it on. With two of them, which one comes out was the host compiler's
 * order of a sum in the recompiled runtime: here it is y's. */
static double quieted(double x)
{
    uint64_t bits = bits_of(x) | 0x0008000000000000ull;

    memcpy(&x, &bits, 8);
    return x;
}

/* The value after the runtime's store and load of it in 80 bits, which it does with a NaN before it
 * returns it: the emulated x87 keeps its sign and not its payload. */
static double reloaded(double x)
{
    uint64_t mantissa;
    uint16_t exponent = recomp_f80_store(x, &mantissa);

    return recomp_f80_load(mantissa, exponent);
}

/* ── floor, modf, _ftol2 ─────────────────────────────────────────────────────────────────────────── */

/* floor(x), the result in st(0) */
void crt_floor(void)
{
    double x = MEMD(g_esp + 4u);

    decomp_FpPush(x != x ? x + 1.0 : floor(x));
    g_esp += 4u;
}

/* modf(x, &whole), the fraction in st(0), with x's sign */
void crt_modf(void)
{
    double x = MEMD(g_esp + 4u), whole, fraction;

    if (x != x) {
        whole = fraction = x + 1.0;
    } else {
        whole = trunc(x);
        fraction = copysign(isinf(x) ? 0.0 : x - whole, x);
    }
    MEMD(MEM32(g_esp + 12u)) = whole;
    decomp_FpPush(fraction);
    g_esp += 4u;
}

/* _ftol2: st(0) off the stack, truncated, in edx:eax. The original rounds to the nearest and then
 * steps back by the sign of what that left over (the decompiled C has the same inline, x86.h). */
void crt_ftol2(void)
{
    double value = pop();
    int64_t n = recomp_fist(value, g_fp_control_word, 64);

    if ((uint32_t)n != 0u || ((uint64_t)n >> 32 & 0x7FFFFFFFu) != 0u) {
        uint32_t left_over = float_to_bits((float)RECOMP_FP_PC(value - (double)n));

        if (!(float_to_bits((float)value) & 0x80000000u)) {
            if (left_over > 0x80000000u)
                n -= 1;
        } else if ((left_over ^ 0x80000000u) > 0x80000000u) {
            n += 1;
        }
    }
    g_eax = (uint32_t)n;
    g_edx = (uint32_t)((uint64_t)n >> 32);
    g_esp += 4u;
}

/* ── acos, asin ──────────────────────────────────────────────────────────────────────────────────── */

/* The sine or cosine that goes with x, sqrt((1+x)(1-x)), for |x| < 1. */
static double other_leg(double x)
{
    double above = RECOMP_FP_PC(1.0 + x), below = RECOMP_FP_PC(1.0 - x);
    double product = RECOMP_FP_PC(above * below);

    return RECOMP_FP_PC(sqrt(product));
}

static double arc(double x, int cosine)
{
    double magnitude = fabs(x);

    if (x != x)
        return signalling(x) ? RECOMP_FP_PC(x + 1.0) : x;
    if (magnitude < 1.0)
        return cosine ? atan2(other_leg(x), x) : atan2(x, other_leg(x));
    if (magnitude > 1.0)
        return indefinite();
    if (cosine)
        return x < 0.0 ? 3.14159265358979323846 : 0.0;
    magnitude = recomp_f80_load(0xC90FDAA22168C235ull, 0x3FFFu);        /* pi / 2 */
    return x < 0.0 ? -magnitude : magnitude;
}

/* acos, asin, fmod and pow with their values in and out as C's, not on the x87's stack: what the decompiled
 * C calls (x87_CIacos... in src/decompiled/x86.h), and the entries below take off the stack and put back */
double port_crt_acos(double x)
{
    return arc(x, 1);
}

double port_crt_asin(double x)
{
    return arc(x, 0);
}

void crt_CIacos(void)
{
    decomp_FpPush(port_crt_acos(pop()));
    g_esp += 4u;
}

void crt_CIasin(void)
{
    decomp_FpPush(port_crt_asin(pop()));
    g_esp += 4u;
}

/* ── fmod ────────────────────────────────────────────────────────────────────────────────────────── */

/* The runtime sorts each argument into a number, zero, infinite or not a number, and has an entry of a
 * table for each pair. Not C's rules: an infinite y gives no result, and a zero x gives +0. */
static double remainder_of(double x, double y)
{
    if (x != x)
        return y != y ? quieted(y) : reloaded(x);
    if (y != y)
        return reloaded(y);
    if (isinf(x) || isinf(y) || y == 0.0)
        return indefinite();
    if (x == 0.0)
        return 0.0;
    do                                  /* fprem takes off up to 63 bits of the quotient at a time */
        x = recomp_fprem(x, y, 0);
    while (g_fp_cc & 0x0400u);
    return x;
}

double port_crt_fmod(double x, double y)
{
    return remainder_of(x, y);
}

/* _CIfmod: x in st(1) and y in st(0), the remainder of x / y with x's sign in their place */
void crt_CIfmod(void)
{
    double y = pop(), x = pop();

    decomp_FpPush(port_crt_fmod(x, y));
    g_esp += 4u;
}

/* ── pow ─────────────────────────────────────────────────────────────────────────────────────────── */

/* 0: y is not a whole number; 1: an odd one; 2: an even one. The half is rounded to the caller's
 * precision, except in _powhlp, which computes with all 64 bits. */
static int whole_kind(double y, int exact)
{
    double half;

    if (recomp_frndint(y, 0) != y)
        return 0;
    half = exact ? y * 0.5 : RECOMP_FP_PC(y * 0.5);
    return recomp_frndint(half, 0) == half ? 2 : 1;
}

/* 2^(y log2 x) for x > 0, as the original takes it apart: into the nearest whole number, which scales,
 * and the rest, through expm1. */
static double positive_power(double x, double y)
{
    double t = y * log2(x);
    double whole = recomp_frndint(t, 0);
    double below = RECOMP_FP_PC(whole - t);
    double part = expm1(-below * 0.69314718055994530942);

    return recomp_fscale(RECOMP_FP_PC(part + 1.0), whole);
}

/* One of the two infinite (the runtime's _powhlp). */
static double pow_of_infinite(double x, double y)
{
    double magnitude = x < 0.0 ? -x : x;
    int kind;

    if (isinf(y)) {
        if (magnitude == 1.0)
            return indefinite();
        return (magnitude > 1.0) == (y > 0.0) ? (double)INFINITY : 0.0;
    }
    if (x > 0.0)
        return y > 0.0 ? (double)INFINITY : y < 0.0 ? 0.0 : 1.0;
    kind = whole_kind(y, 1);
    if (y > 0.0)
        return kind == 1 ? -(double)INFINITY : (double)INFINITY;
    if (y < 0.0)
        return kind == 1 ? -0.0 : 0.0;
    return 1.0;
}

/* A result that is not a finite number goes to the runtime's error handling as one too large, which
 * hands back what the caller's rounding gives for it: infinite, or the largest number when that rounding
 * goes towards zero. One that is not a number (y log2 x infinite) is taken as below zero. */
static double in_range(double result)
{
    int rounding = g_fp_control_word >> 10 & 3;          /* 0 nearest, 1 down, 2 up, 3 towards zero */
    int above = result > 0.0;
    double largest;

    if (isfinite(result))
        return result;
    largest = rounding == 3 || rounding == (above ? 1 : 2) ? DBL_MAX : (double)INFINITY;
    return above ? largest : -largest;
}

static double power(double x, double y)
{
    int kind;
    double result;

    if (y != y)
        return RECOMP_FP_PC(quieted(y));
    if (x != x)
        return RECOMP_FP_PC(reloaded(x));
    if (isinf(x) || isinf(y))
        return pow_of_infinite(x, y);
    if (x == 0.0) {
        if (y == 0.0)
            return 1.0;
        result = y > 0.0 ? 0.0 : (double)INFINITY;
        return signbit(x) && whole_kind(y, 0) == 1 ? -result : result;
    }
    if (x > 0.0)
        return in_range(positive_power(x, y));
    kind = whole_kind(y, 0);
    if (!kind)
        return indefinite();
    result = positive_power(-x, y);
    return in_range(kind == 1 ? -result : result);
}

double port_crt_pow(double x, double y)
{
    return power(x, y);
}

/* _CIpow: x in st(1) and y in st(0), x^y in their place */
void crt_CIpow(void)
{
    double y = pop(), x = pop();

    decomp_FpPush(port_crt_pow(x, y));
    g_esp += 4u;
}
