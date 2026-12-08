/**
 *    Name:        crt_format.c
 *    Description: the entries of the XDK's C runtime printf family, in C
 *    Version:     0.1.0
 *    Created:     08-12-2026
 *    Modified:    08-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The game and its XAPI format with the C runtime that was linked into the XBE: sprintf, vsprintf,
 *    snprintf, snwprintf and vswprintf. The host's are not them: they round a float's digits another way
 *    (the original rounds its 17 digits half up at the place asked for, so 0.125 at two places is "0.13"),
 *    write another exponent and take other size prefixes and conversions (%S, %Z, %I64d, "(null)"). So the
 *    two engines are kept as the original's, decompiled: MSVC 7.1's output.c and woutput.c, one here with a
 *    flag for the wide one, and the float conversion under them (cvt.c, and the digits from its own 96-bit
 *    arithmetic, which the host's does not match digit for digit either). tests/crt/test_crt.c compares
 *    them with the recompiled CRT.
 *
 *    The C locale throughout, as the game never sets another: no lead bytes, a wide character is a byte
 *    under 256, the decimal point is '.'.
 */
#include <limits.h>
#include <stdint.h>
#include <string.h>

#include "game/decomp.h"

/* ── The digits of a double ─────────────────────────────────────────────────────────────────────── */

/* The runtime's own format: 80 bits of mantissa (w[0] the lowest), then the sign and the exponent. */
typedef struct {
    uint16_t w[6];
} Ld12;

/* The powers of ten it multiplies by, as it has them: 1 to 7, 8 to 56 by 8 and 64 to 448 by 64. */
static const Ld12 TEN_UP[21] = {
    {{ 0x0000, 0x0000, 0x0000, 0x0000, 0xA000, 0x4002 }}, /* 10^1 */
    {{ 0x0000, 0x0000, 0x0000, 0x0000, 0xC800, 0x4005 }}, /* 10^2 */
    {{ 0x0000, 0x0000, 0x0000, 0x0000, 0xFA00, 0x4008 }}, /* 10^3 */
    {{ 0x0000, 0x0000, 0x0000, 0x0000, 0x9C40, 0x400C }}, /* 10^4 */
    {{ 0x0000, 0x0000, 0x0000, 0x0000, 0xC350, 0x400F }}, /* 10^5 */
    {{ 0x0000, 0x0000, 0x0000, 0x0000, 0xF424, 0x4012 }}, /* 10^6 */
    {{ 0x0000, 0x0000, 0x0000, 0x8000, 0x9896, 0x4016 }}, /* 10^7 */
    {{ 0x0000, 0x0000, 0x0000, 0x2000, 0xBEBC, 0x4019 }}, /* 10^8 */
    {{ 0x0000, 0x0000, 0x0400, 0xC9BF, 0x8E1B, 0x4034 }}, /* 10^16 */
    {{ 0x0000, 0xA100, 0xCCED, 0x1BCE, 0xD3C2, 0x404E }}, /* 10^24 */
    {{ 0xF020, 0xB59E, 0x2B70, 0xADA8, 0x9DC5, 0x4069 }}, /* 10^32 */
    {{ 0x5DD0, 0x25FD, 0x1AE5, 0x4F8E, 0xEB19, 0x4083 }}, /* 10^40 */
    {{ 0x9671, 0x95D7, 0x0E43, 0x8D05, 0xAF29, 0x409E }}, /* 10^48 */
    {{ 0xBFF9, 0x44A0, 0x81ED, 0x8F12, 0x8281, 0x40B9 }}, /* 10^56 */
    {{ 0x3CBF, 0xA6D5, 0xFFCF, 0x1F49, 0xC278, 0x40D3 }}, /* 10^64 */
    {{ 0xC66F, 0x8CE0, 0x80E9, 0x47C9, 0x93BA, 0x41A8 }}, /* 10^128 */
    {{ 0x85BC, 0x556B, 0x3927, 0xF78D, 0xE070, 0x427C }}, /* 10^192 */
    {{ 0xDDBC, 0xDE8E, 0x9DF9, 0xEBFB, 0xAA7E, 0x4351 }}, /* 10^256 */
    {{ 0xE6A1, 0xE376, 0xF2CC, 0x2F29, 0x8184, 0x4426 }}, /* 10^320 */
    {{ 0x1028, 0xAA17, 0xAEF8, 0xE310, 0xC4C5, 0x44FA }}, /* 10^384 */
    {{ 0xA7EB, 0xF3D4, 0xEBF7, 0x4AE1, 0x957A, 0x45CF }}, /* 10^448 */
};

static const Ld12 TEN_DOWN[21] = {
    {{ 0xCCCD, 0xCCCD, 0xCCCC, 0xCCCC, 0xCCCC, 0x3FFB }}, /* 10^-1 */
    {{ 0x3D71, 0xD70A, 0x70A3, 0x0A3D, 0xA3D7, 0x3FF8 }}, /* 10^-2 */
    {{ 0x645A, 0xDF3B, 0x8D4F, 0x6E97, 0x8312, 0x3FF5 }}, /* 10^-3 */
    {{ 0xD3C3, 0x652C, 0xE219, 0x1758, 0xD1B7, 0x3FF1 }}, /* 10^-4 */
    {{ 0x0FD0, 0x8423, 0x1B47, 0xAC47, 0xA7C5, 0x3FEE }}, /* 10^-5 */
    {{ 0xA640, 0x69B6, 0xAF6C, 0xBD05, 0x8637, 0x3FEB }}, /* 10^-6 */
    {{ 0x3D33, 0x42BC, 0xE57A, 0x94D5, 0xD6BF, 0x3FE7 }}, /* 10^-7 */
    {{ 0xFDC2, 0xCEFD, 0x8461, 0x7711, 0xABCC, 0x3FE4 }}, /* 10^-8 */
    {{ 0x4C2F, 0xE15B, 0xC44D, 0x94BE, 0xE695, 0x3FC9 }}, /* 10^-16 */
    {{ 0xC492, 0x3B53, 0x4475, 0x14CD, 0x9ABE, 0x3FAF }}, /* 10^-24 */
    {{ 0x67DE, 0x94BA, 0x4539, 0x1EAD, 0xCFB1, 0x3F94 }}, /* 10^-32 */
    {{ 0x2324, 0xE2C6, 0xBABC, 0x313B, 0x8B61, 0x3F7A }}, /* 10^-40 */
    {{ 0x5561, 0xC159, 0xB17E, 0x7C53, 0xBB12, 0x3F5F }}, /* 10^-48 */
    {{ 0xEED7, 0x8D2F, 0xBE06, 0x8592, 0xFB15, 0x3F44 }}, /* 10^-56 */
    {{ 0x3F24, 0xE9A5, 0xA539, 0xEA27, 0xA87F, 0x3F2A }}, /* 10^-64 */
    {{ 0xAC7D, 0xE4A1, 0x64BC, 0x467C, 0xDDD0, 0x3E55 }}, /* 10^-128 */
    {{ 0x7B63, 0xCC06, 0x5423, 0x8377, 0x91FF, 0x3D81 }}, /* 10^-192 */
    {{ 0xFA91, 0x193A, 0x637A, 0x4325, 0xC031, 0x3CAC }}, /* 10^-256 */
    {{ 0x8921, 0x38D1, 0x4782, 0xB897, 0xFD00, 0x3BD7 }}, /* 10^-320 */
    {{ 0x88DC, 0x0858, 0xB11B, 0xE3E8, 0xA686, 0x3B03 }}, /* 10^-384 */
    {{ 0x84C6, 0x4245, 0xB607, 0x7599, 0xDB37, 0x3A2E }}, /* 10^-448 */
};

static const Ld12 TENTH = {{ 0xCCCC, 0xCCCC, 0xCCCC, 0xCCCC, 0xCCCC, 0x3FFB }};

static void ld12_shl(Ld12 *x)
{
    int i;

    for (i = 5; i > 0; i--)
        x->w[i] = (uint16_t)((x->w[i] << 1) | (x->w[i - 1] >> 15));
    x->w[0] = (uint16_t)(x->w[0] << 1);
}

static void ld12_shr(Ld12 *x)
{
    int i;

    for (i = 0; i < 5; i++)
        x->w[i] = (uint16_t)((x->w[i] >> 1) | (x->w[i + 1] << 15));
    x->w[5] >>= 1;
}

static void ld12_add(Ld12 *x, const Ld12 *y)
{
    uint32_t sum = 0;
    int i;

    for (i = 0; i < 6; i++) {
        sum += (uint32_t)x->w[i] + y->w[i];
        x->w[i] = (uint16_t)sum;
        sum >>= 16;
    }
}

/* The runtime's __ld12mul: a = a * b, the lower columns of the product dropped. */
static void ld12_mul(Ld12 *a, const Ld12 *b)
{
    unsigned sign = (a->w[5] ^ b->w[5]) & 0x8000u;
    unsigned a_exponent = a->w[5] & 0x7FFFu, b_exponent = b->w[5] & 0x7FFFu;
    uint32_t e = a_exponent + b_exponent;
    uint64_t carry = 0;
    Ld12 r;
    int i, k;

    if (a_exponent >= 0x7FFFu || b_exponent >= 0x7FFFu || e > 0xBFFDu)
        goto infinite;
    if (e <= 0x3FBFu) {
        memset(a, 0, sizeof *a);
        return;
    }
    if (a_exponent == 0) {
        e++;
        if (!(a->w[0] | a->w[1] | a->w[2] | a->w[3] | a->w[4])) {
            a->w[5] = 0;
            return;
        }
    }
    if (b_exponent == 0) {
        e++;
        if (!(b->w[0] | b->w[1] | b->w[2] | b->w[3] | b->w[4])) {
            memset(a, 0, sizeof *a);
            return;
        }
    }
    for (k = 0; k < 5; k++) {
        uint64_t sum = carry;

        for (i = k; i < 5; i++)
            sum += (uint64_t)a->w[i] * b->w[4 + k - i];
        r.w[k] = (uint16_t)sum;
        carry = sum >> 16;
    }
    r.w[5] = (uint16_t)carry;

    e += 0xC002u;
    if ((int16_t)e > 0)
        while (!(r.w[5] & 0x8000u)) {
            ld12_shl(&r);
            e += 0xFFFFu;
            if ((int16_t)e <= 0)
                break;
        }
    if ((int16_t)e <= 0) {
        e += 0xFFFFu;
        if ((int16_t)e < 0) {           /* denormal */
            unsigned n = (uint16_t)(0u - e), sticky = 0;

            e += n;
            do {
                sticky |= r.w[0] & 1u;
                ld12_shr(&r);
            } while (--n);
            r.w[0] |= (uint16_t)sticky;
        }
    }
    if (r.w[0] > 0x8000u || ((((uint32_t)r.w[1] << 16) | r.w[0]) & 0x1FFFFu) == 0x18000u) {
        for (i = 1; i < 6; i++)
            if (++r.w[i] != 0)
                break;
        if (i == 6) {
            r.w[5] = 0x8000u;
            e++;
        }
    }
    if ((uint16_t)e >= 0x7FFFu)
        goto infinite;
    for (i = 0; i < 5; i++)
        a->w[i] = r.w[i + 1];
    a->w[5] = (uint16_t)(e | sign);
    return;

infinite:
    memset(a, 0, sizeof *a);
    a->w[4] = 0x8000u;
    a->w[5] = sign ? 0xFFFFu : 0x7FFFu;
}

static void ld12_times_ten_to(Ld12 *x, int power)
{
    const Ld12 *table = TEN_UP;

    if (power < 0) {
        power = -power;
        table = TEN_DOWN;
    }
    for (; power; power >>= 3, table += 7) {
        if (power & 7) {
            Ld12 entry = table[(power & 7) - 1];

            if (entry.w[0] >= 0x8000u) {        /* rounded up in the table: taken back */
                uint32_t middle = (entry.w[1] | ((uint32_t)entry.w[2] << 16)) - 1u;

                entry.w[1] = (uint16_t)middle;
                entry.w[2] = (uint16_t)(middle >> 16);
            }
            ld12_mul(x, &entry);
        }
    }
}

/* What the runtime's _fltout2 hands its formats: up to 17 significant digits, and where the point is. */
typedef struct {
    int negative;
    int decpt;
    char digits[24];
} Digits;

#define SIGNIFICANT     17

static void digits_of(double value, Digits *out)
{
    uint64_t bits, mantissa;
    unsigned biased, e;
    uint32_t high;
    int32_t e10;
    int i, last;
    Ld12 x, tenfold;

    memcpy(&bits, &value, 8);
    biased = (unsigned)(bits >> 52) & 0x7FFu;
    mantissa = bits & 0x000FFFFFFFFFFFFFull;
    out->negative = (int)(bits >> 63);
    out->decpt = 0;
    if (!biased && !mantissa)
        goto zero;

    mantissa <<= 11;
    e = biased == 0x7FFu ? 0x7FFFu : biased ? biased + 0x3C00u : 0x3C01u;
    if (biased)
        mantissa |= 1ull << 63;
    while (!(mantissa >> 63)) {
        mantissa <<= 1;
        e--;
    }
    high = (uint32_t)(mantissa >> 32);

    if (e == 0x7FFFu) {                 /* infinite or not a number: its name for digits */
        int quiet = (high & 0x40000000u) != 0, exact = (uint32_t)mantissa == 0;
        const char *name = "1#QNAN";

        out->decpt = 1;
        if (high == 0x80000000u && exact)
            name = "1#INF";
        else if (!quiet)
            name = "1#SNAN";
        else if (out->negative && high == 0xC0000000u && exact)
            name = "1#IND";
        strcpy(out->digits, name);
        return;
    }

    e10 = (int32_t)(((e >> 8) + 2u * (high >> 24)) * 0x4Du + e * 0x4D10u - 0x134312F4u) >> 16;
    x.w[0] = 0;
    for (i = 0; i < 4; i++)
        x.w[1 + i] = (uint16_t)(mantissa >> (16 * i));
    x.w[5] = (uint16_t)e;
    ld12_times_ten_to(&x, -(int)(int16_t)e10);
    if (x.w[5] >= 0x3FFFu) {
        e10++;
        ld12_mul(&x, &TENTH);
    }
    out->decpt = (int16_t)e10;

    /* the digits come out of the top byte, one each time it is multiplied by ten */
    e = (unsigned)(x.w[5] - 0x3FFE);
    x.w[5] = 0;
    for (i = 0; i < 8; i++)
        ld12_shl(&x);
    if ((int)e < 0)
        for (i = (int)((0u - e) & 0xFFu); i > 0; i--)
            ld12_shr(&x);
    for (i = 0; i <= SIGNIFICANT; i++) {
        tenfold = x;
        ld12_shl(&x);
        ld12_shl(&x);
        ld12_add(&x, &tenfold);
        ld12_shl(&x);
        out->digits[i] = (char)('0' + (x.w[5] >> 8));
        x.w[5] &= 0xFFu;
    }

    /* the 18th rounds the 17, and the zeros at the end are dropped */
    last = SIGNIFICANT - 1;
    if (out->digits[SIGNIFICANT] >= '5') {
        while (last >= 0 && out->digits[last] == '9')
            out->digits[last--] = '0';
        if (last < 0) {
            last = 0;
            out->decpt++;
        }
        out->digits[last]++;
    } else {
        while (last >= 0 && out->digits[last] == '0')
            last--;
        if (last < 0)
            goto zero;
    }
    out->digits[last + 1] = 0;
    return;

zero:
    out->negative = 0;
    out->decpt = 0;
    strcpy(out->digits, "0");
}

/* ── A double as %e, %f or %g write it (the runtime's cvt.c) ─────────────────────────────────────── */

/* The string from here on, n places further. */
static void shift(char *s, int n)
{
    if (n)
        memmove(s + n, s, strlen(s) + 1);
}

/* 'count' of the digits into buffer, rounded half up on the next one. */
static void round_to(char *buffer, int count, Digits *d)
{
    const char *m = d->digits;
    char *p = buffer;

    *p++ = '0';
    for (; count > 0; count--)
        *p++ = *m ? *m++ : '0';
    *p = 0;
    if (count >= 0 && *m >= '5') {
        while (*--p == '9')
            *p = '0';
        (*p)++;
    }
    if (buffer[0] == '1')
        d->decpt++;
    else
        memmove(buffer, buffer + 1, strlen(buffer + 1) + 1);
}

static void e_form(char *buffer, int places, int capital, const Digits *d, int general)
{
    char *p = buffer;
    int exponent;

    if (general)
        shift(buffer + d->negative, places > 0);
    if (d->negative)
        *p++ = '-';
    if (places > 0) {
        p[0] = p[1];
        *++p = '.';
    }
    p += places + !general;
    strcpy(p, "e+000");
    if (capital)
        *p = 'E';
    p++;
    if (d->digits[0] != '0') {
        exponent = d->decpt - 1;
        if (exponent < 0) {
            exponent = -exponent;
            *p = '-';
        }
        p++;
        if (exponent >= 100) {
            *p += (char)(exponent / 100);
            exponent %= 100;
        }
        p++;
        if (exponent >= 10) {
            *p += (char)(exponent / 10);
            exponent %= 10;
        }
        *++p += (char)exponent;
    }
}

static void f_form(char *buffer, int places, const Digits *d, int general)
{
    char *p = buffer;

    if (general && d->decpt - 1 == places) {
        char *end = buffer + d->negative + (d->decpt - 1);

        end[0] = '0';
        end[1] = 0;
    }
    if (d->negative)
        *p++ = '-';
    if (d->decpt <= 0) {
        shift(p, 1);
        *p++ = '0';
    } else {
        p += d->decpt;
    }
    if (places > 0) {
        shift(p, 1);
        *p++ = '.';
        if (d->decpt < 0) {
            int zeros = -d->decpt;

            if (!general && places < zeros)
                zeros = places;
            shift(p, zeros);
            memset(p, '0', (size_t)zeros);
        }
    }
}

static void convert(double value, char *buffer, char conversion, int precision, int capital)
{
    Digits d;
    char *p;
    int before, after;

    digits_of(value, &d);
    if (conversion == 'e') {
        round_to(buffer + d.negative + (precision > 0), precision + 1, &d);
        e_form(buffer, precision, capital, &d, 0);
    } else if (conversion == 'f') {
        round_to(buffer + d.negative, d.decpt + precision, &d);
        f_form(buffer, precision, &d, 0);
    } else {
        before = d.decpt - 1;
        p = buffer + d.negative;
        round_to(p, precision, &d);
        after = d.decpt - 1;
        if (after < -4 || after >= precision) {
            e_form(buffer, precision, capital, &d, 1);
        } else {
            if (before < after) {       /* rounding added a digit: the last one goes */
                while (*p++)
                    ;
                p[-2] = 0;
            }
            f_form(buffer, precision, &d, 1);
        }
    }
}

static int is_digit(char c)
{
    return c >= '0' && c <= '9';
}

/* '#' with no decimals: the point is put in all the same (the runtime's _forcdecpt). */
static void force_point(char *s)
{
    char held, next;

    if ((*s | 0x20) != 'e')
        do
            s++;
        while (is_digit(*s));
    held = *s;
    *s = '.';
    do {
        next = *++s;
        *s = held;
        held = next;
    } while (s[0]);
}

/* %g without '#': the zeros at the end of the decimals go, and the point if none is left (_cropzeros). */
static void crop_zeros(char *s)
{
    char *stop;

    while (*s && *s != '.')
        s++;
    if (!*s++)
        return;
    while (*s && *s != 'e' && *s != 'E')
        s++;
    stop = s--;
    while (*s == '0')
        s--;
    if (*s == '.')
        s--;
    while ((*++s = *stop++) != 0)
        ;
}

/* ── The two engines ─────────────────────────────────────────────────────────────────────────────── */

/* The class of each character from ' ' to 'x' in the low nibble, and in the high one the state that
 * follows class c in state s, at c * 8 + s. */
static const uint8_t TABLE[89] = {
    0x06, 0x00, 0x00, 0x06, 0x00, 0x01, 0x00, 0x00, 0x10, 0x00, 0x03, 0x06, 0x00, 0x06, 0x02, 0x10,
    0x04, 0x45, 0x45, 0x45, 0x05, 0x05, 0x05, 0x05, 0x05, 0x35, 0x30, 0x00, 0x50, 0x00, 0x00, 0x00,
    0x00, 0x20, 0x28, 0x38, 0x50, 0x58, 0x07, 0x08, 0x00, 0x37, 0x30, 0x30, 0x57, 0x50, 0x07, 0x00,
    0x00, 0x20, 0x20, 0x08, 0x00, 0x00, 0x00, 0x00, 0x08, 0x60, 0x68, 0x60, 0x60, 0x60, 0x60, 0x00,
    0x00, 0x70, 0x70, 0x78, 0x78, 0x78, 0x78, 0x08, 0x07, 0x08, 0x00, 0x00, 0x07, 0x00, 0x08, 0x08,
    0x08, 0x00, 0x00, 0x08, 0x00, 0x08, 0x00, 0x07, 0x08,
};

enum { NORMAL, PERCENT, FLAG, WIDTH, DOT, PRECISION, SIZE, TYPE };

#define SIGN            0x00001u        /* '+' */
#define SPACE           0x00002u        /* ' ' */
#define LEFT            0x00004u        /* '-' */
#define ZERO_PAD        0x00008u        /* '0' */
#define LONG            0x00010u        /* l */
#define SHORT           0x00020u        /* h */
#define SIGNED_VALUE    0x00040u
#define ALTERNATE       0x00080u        /* '#' */
#define NEGATIVE        0x00100u
#define OCTAL_ZERO      0x00200u
#define WIDE_SIZE       0x00800u        /* w */
#define QUAD            0x08000u        /* I64 */

#define PRECISION_MOST  512
#define BUFFER_SIZE     1024            /* a double's 309 digits and PRECISION_MOST decimals fit */

/* Where the characters go: bytes of room left in the guest's buffer, as the original's string stream
 * counts them. A wide character takes two. */
typedef struct {
    uint8_t *at;                        /* NULL: only counted */
    int32_t room;
    int wide;
    int32_t count;                      /* -1 once one did not fit */
} Sink;

static void put(Sink *sink, uint16_t c)
{
    if (sink->at) {
        sink->room = (int32_t)((uint32_t)sink->room - (sink->wide ? 2u : 1u));
        if (sink->room < 0) {
            sink->count = -1;
            return;
        }
        if (sink->wide) {
            memcpy(sink->at, &c, 2);
            sink->at += 2;
        } else {
            *sink->at++ = (uint8_t)c;
        }
    }
    sink->count++;
}

static void put_many(Sink *sink, char c, int n)
{
    for (; n > 0; n--) {
        put(sink, (uint8_t)c);
        if (sink->count == -1)
            break;
    }
}

static uint16_t unit(const uint8_t *p, int wide)
{
    uint16_t c;

    if (!wide)
        return *p;
    memcpy(&c, p, 2);
    return c;
}

/* A piece of text, of bytes or of wide characters, into a sink of either. In the C locale a byte
 * widens as it is and a wide character narrows if it is under 256; the narrow engine stops a wide
 * string at one that is not, the wide engine a byte string at a NUL. */
static void put_text(Sink *sink, const uint8_t *text, int length, int text_wide)
{
    if (!sink->at && text_wide == sink->wide) {
        sink->count += length;
        return;
    }
    for (; length > 0; length--, text += text_wide ? 2 : 1) {
        uint16_t c = unit(text, text_wide);

        if (text_wide && !sink->wide && c > 0xFF)
            break;
        if (!text_wide && sink->wide && !c)
            break;
        put(sink, c);
        if (sink->count == -1)
            break;
    }
}

static uint32_t take32(uint32_t *args)
{
    uint32_t value = MEM32(*args);

    *args += 4u;
    return value;
}

static uint64_t take64(uint32_t *args)
{
    uint64_t low = take32(args);

    return low | ((uint64_t)take32(args) << 32);
}

/* What both engines do with a format and its arguments (the guest's addresses), into 'sink'. The wide
 * one reads a wide format, and %s and %c are wide in it and %S and %C narrow: the other way round. */
static void format_into(Sink *sink, uint32_t format, uint32_t args)
{
    const int wide = sink->wide;
    const uint32_t step = wide ? 2u : 1u;
    int state = NORMAL, width = 0, precision = 0, prefix_length = 0, length = 0;
    int capital = 0, nothing = 0, text_wide = 0;
    unsigned flags = 0;
    const uint8_t *text = NULL;
    char prefix[2] = { 0, 0 };
    char buffer[BUFFER_SIZE];
    uint8_t one[2];
    static const uint8_t NOTHING_WIDE[] = { '(', 0, 'n', 0, 'u', 0, 'l', 0, 'l', 0, ')', 0, 0, 0 };

    for (;;) {
        uint16_t c = unit((const uint8_t *)XBOX_PTR(format), wide);
        unsigned class_of = 0, radix, hex_add = 7;
        uint64_t value;
        int padding;

        format += step;
        if (!c || sink->count < 0)
            return;
        if (c >= ' ' && c <= 'x')
            class_of = TABLE[c - ' '] & 0xFu;
        state = TABLE[class_of * 8u + (unsigned)state] >> 4;

        switch (state) {
        case NORMAL:
        normal:
            put(sink, c);
            continue;
        case PERCENT:
            precision = -1;
            capital = nothing = text_wide = 0;
            width = prefix_length = 0;
            flags = 0;
            continue;
        case FLAG:
            if (c == ' ')
                flags |= SPACE;
            else if (c == '#')
                flags |= ALTERNATE;
            else if (c == '+')
                flags |= SIGN;
            else if (c == '-')
                flags |= LEFT;
            else if (c == '0')
                flags |= ZERO_PAD;
            continue;
        case WIDTH:
            if (c != '*') {
                width = (int)((uint32_t)width * 10u + c - '0');
            } else if ((width = (int)take32(&args)) < 0) {
                flags |= LEFT;
                width = (int)(0u - (uint32_t)width);
            }
            continue;
        case DOT:
            precision = 0;
            continue;
        case PRECISION:
            if (c != '*')
                precision = (int)((uint32_t)precision * 10u + c - '0');
            else if ((precision = (int)take32(&args)) < 0)
                precision = -1;
            continue;
        case SIZE:
            if (c == 'l') {
                flags |= LONG;
            } else if (c == 'h') {
                flags |= SHORT;
            } else if (c == 'w') {
                flags |= WIDE_SIZE;
            } else if (c == 'I') {
                uint16_t first = unit((const uint8_t *)XBOX_PTR(format), wide);
                uint16_t second = first ? unit((const uint8_t *)XBOX_PTR(format + step), wide) : 0;

                if (first == '6' && second == '4') {
                    format += 2u * step;
                    flags |= QUAD;
                } else if (first == '3' && second == '2') {
                    format += 2u * step;
                    flags &= ~QUAD;
                } else if (first != 'd' && first != 'i' && first != 'o' && first != 'u' && first != 'x'
                           && first != 'X') {
                    state = NORMAL;     /* not a size: the 'I' is text */
                    goto normal;
                }
            }
            continue;
        default:
            break;
        }

        /* TYPE */
        switch (c) {
        case 'C':
        case 'c': {
            uint32_t argument;
            int other;                  /* the argument is the other kind of character than the engine's */

            if (c == 'C' && !(flags & (SHORT | LONG | WIDE_SIZE)))
                flags |= wide ? SHORT : WIDE_SIZE;
            argument = take32(&args);
            other = wide ? (flags & SHORT) != 0 : (flags & (LONG | WIDE_SIZE)) != 0;
            length = 1;
            text_wide = wide;
            text = one;
            if (wide) {
                uint16_t w = other ? (uint16_t)(argument & 0xFFu) : (uint16_t)argument;

                memcpy(one, &w, 2);
            } else {
                if (other && (uint16_t)argument > 0xFF) {
                    nothing = 1;
                    length = -1;
                }
                one[0] = (uint8_t)argument;
            }
            break;
        }
        case 'Z': {                     /* the kernel's ANSI_STRING: a length and a pointer */
            uint32_t string = take32(&args);

            if (!string || !MEM32(string + 4u)) {
                text = (const uint8_t *)"(null)";
                length = 6;
                break;
            }
            text = (const uint8_t *)XBOX_PTR(MEM32(string + 4u));
            length = (int16_t)MEM16(string);
            text_wide = (flags & WIDE_SIZE) != 0;
            if (text_wide)
                length /= 2;
            break;
        }
        case 'S':
        case 's': {
            int most, narrow;
            uint32_t string;

            if (c == 'S' && !(flags & (SHORT | LONG | WIDE_SIZE)))
                flags |= wide ? SHORT : WIDE_SIZE;
            most = precision == -1 ? INT_MAX : precision;
            string = take32(&args);
            narrow = wide ? (flags & SHORT) != 0 : !(flags & (LONG | WIDE_SIZE));
            text_wide = !narrow;
            if (string)
                text = (const uint8_t *)XBOX_PTR(string);
            else
                text = narrow ? (const uint8_t *)"(null)" : NOTHING_WIDE;
            for (length = 0; length < most && unit(text + (narrow ? 1 : 2) * length, !narrow); length++)
                ;
            break;
        }
        case 'E':
        case 'G':
            capital = 1;
            c += 'a' - 'A';
            /* fall through */
        case 'e':
        case 'f':
        case 'g': {
            double number;
            uint64_t bits;

            flags |= SIGNED_VALUE;
            if (precision < 0)
                precision = 6;
            else if (!precision && c == 'g')
                precision = 1;
            else if (precision > PRECISION_MOST)
                precision = PRECISION_MOST;
            bits = take64(&args);
            memcpy(&number, &bits, 8);
            convert(number, buffer, (char)c, precision, capital);
            if ((flags & ALTERNATE) && !precision)
                force_point(buffer);
            if (c == 'g' && !(flags & ALTERNATE))
                crop_zeros(buffer);
            text = (const uint8_t *)buffer;
            text_wide = 0;
            if (*text == '-') {
                flags |= NEGATIVE;
                text++;
            }
            length = (int)strlen((const char *)text);
            break;
        }
        case 'd':
        case 'i':
            flags |= SIGNED_VALUE;
            radix = 10;
            goto number;
        case 'u':
            radix = 10;
            goto number;
        case 'p':
            precision = 8;
            /* fall through */
        case 'X':
        hexadecimal:
            radix = 16;
            if (flags & ALTERNATE) {
                prefix[0] = '0';
                prefix[1] = (char)(0x51 + hex_add);     /* 'x' or 'X' */
                prefix_length = 2;
            }
            goto number;
        case 'x':
            hex_add = 0x27;
            goto hexadecimal;
        case 'o':
            radix = 8;
            if (flags & ALTERNATE)
                flags |= OCTAL_ZERO;
        number: {
            char *end = buffer + PRECISION_MOST, *p = end;

            if (flags & QUAD)
                value = take64(&args);
            else if (flags & SHORT)
                value = flags & SIGNED_VALUE ? (uint64_t)(int64_t)(int16_t)take32(&args)
                                             : (uint64_t)(uint16_t)take32(&args);
            else
                value = flags & SIGNED_VALUE ? (uint64_t)(int64_t)(int32_t)take32(&args)
                                             : (uint64_t)take32(&args);
            if ((flags & SIGNED_VALUE) && (int64_t)value < 0) {
                value = 0u - value;
                flags |= NEGATIVE;
            }
            if (!(flags & QUAD))
                value &= 0xFFFFFFFFu;
            if (precision < 0) {
                precision = 1;
            } else {
                flags &= ~ZERO_PAD;
                if (precision > PRECISION_MOST)
                    precision = PRECISION_MOST;
            }
            if (!value)
                prefix_length = 0;
            while (precision-- > 0 || value) {
                unsigned digit = (unsigned)(value % radix) + '0';

                value /= radix;
                if (digit > '9')
                    digit += hex_add;
                *p-- = (char)digit;
            }
            length = (int)(end - p);
            p++;
            if ((flags & OCTAL_ZERO) && (!length || *p != '0')) {
                *--p = '0';
                length++;
            }
            text = (const uint8_t *)p;
            text_wide = 0;
            break;
        }
        case 'n': {
            uint32_t where = take32(&args);

            if (flags & SHORT)
                MEM16(where) = (uint16_t)sink->count;
            else
                MEM32(where) = (uint32_t)sink->count;
            nothing = 1;
            break;
        }
        default:
            break;                      /* the text of the conversion before is written again */
        }

        if (nothing)
            continue;
        if (flags & SIGNED_VALUE) {
            if (flags & NEGATIVE) {
                prefix[0] = '-';
                prefix_length = 1;
            } else if (flags & SIGN) {
                prefix[0] = '+';
                prefix_length = 1;
            } else if (flags & SPACE) {
                prefix[0] = ' ';
                prefix_length = 1;
            }
        }
        padding = (int)((uint32_t)width - (uint32_t)prefix_length - (uint32_t)length);
        if (!(flags & (LEFT | ZERO_PAD)))
            put_many(sink, ' ', padding);
        put_text(sink, (const uint8_t *)prefix, prefix_length, 0);
        if ((flags & ZERO_PAD) && !(flags & LEFT))
            put_many(sink, '0', padding);
        if (text)
            put_text(sink, text, length, text_wide);
        if (flags & LEFT)
            put_many(sink, ' ', padding);
    }
}

/* Into the guest's buffer of 'room' bytes, and the NUL if there is room for it: what each of the family
 * does around its engine. The characters written, or -1 when they did not fit. */
static int print_to(uint32_t buffer, int32_t room, uint32_t format, uint32_t args, int wide)
{
    Sink sink = { buffer ? (uint8_t *)XBOX_PTR(buffer) : NULL, room, wide, 0 };
    int i;

    format_into(&sink, format, args);
    for (i = 0; i < (wide ? 2 : 1); i++) {
        sink.room = (int32_t)((uint32_t)sink.room - 1u);
        if (sink.at && sink.room >= 0)
            *sink.at++ = 0;
    }
    return sink.count;
}

/* ── The entries ─────────────────────────────────────────────────────────────────────────────────── */

/* sprintf(buffer, format, ...) */
void crt_sprintf(void)
{
    g_eax = (uint32_t)print_to(ARG32(0), INT_MAX, ARG32(1), g_esp + 12u, 0);
    g_esp += 4u;
}

/* vsprintf(buffer, format, arguments) */
void crt_vsprintf(void)
{
    g_eax = (uint32_t)print_to(ARG32(0), INT_MAX, ARG32(1), ARG32(2), 0);
    g_esp += 4u;
}

/* _snprintf(buffer, count, format, ...): no NUL when the buffer is filled, -1 when it does not fit */
void crt_snprintf(void)
{
    g_eax = (uint32_t)print_to(ARG32(0), (int32_t)ARG32(1), ARG32(2), g_esp + 16u, 0);
    g_esp += 4u;
}

/* _snwprintf(buffer, count, format, ...) */
void crt_snwprintf(void)
{
    g_eax = (uint32_t)print_to(ARG32(0), (int32_t)(ARG32(1) * 2u), ARG32(2), g_esp + 16u, 1);
    g_esp += 4u;
}

/* vswprintf(buffer, format, arguments) */
void crt_vswprintf(void)
{
    g_eax = (uint32_t)print_to(ARG32(0), INT_MAX, ARG32(1), ARG32(2), 1);
    g_esp += 4u;
}
