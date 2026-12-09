/**
 *    Name:        engine/vector.c
 *    Description: the engine's vector maths: points turned and moved
 *    Version:     0.1.0
 *    Created:     26-10-2026
 *    Modified:    26-10-2026
 *    Author:      Sebastian Toyos
 *
 *    Written by tools/decompile.py: edit the tool or symbols/symbols.txt, never this file.
 */
#include "decompiled.h"

/* Returns the dot product of the two 3-float vectors at a and b (x*x + y*y + z*z). */
double Vector3DotProduct(uint32_t a, uint32_t b)
{
	uint32_t vector3 = 0, vector3_2 = 0;
	uint32_t stack = 0;
	double f0 = 0, t1 = 0;

	vector3 = a;
	vector3_2 = b;
	t1 = x87_round((double)Vector3_z(vector3) * (double)Vector3_z(vector3_2));
	stack = float_to_bits((float)x87_round(t1 + x87_round(x87_round((double)Vector3_y(vector3) * (double)Vector3_y(vector3_2)) + x87_round((double)Vector3_x(vector3) * (double)Vector3_x(vector3_2)))));
	f0 = x87_float(stack);
	return f0;
}

/* Writes the cross product of the vectors at a and b into the vector at out. */
void Vector3CrossProduct(uint32_t out, uint32_t a, uint32_t b, uint32_t *p_eax, uint32_t *p_ecx)
{
	uint32_t vector3 = 0, vector3_2 = 0, vector3_3 = 0;
	double f0 = 0, f1 = 0;

	vector3 = a;
	vector3_2 = b;
	vector3_3 = out;
	f0 = x87_round(x87_round((double)Vector3_y(vector3) * (double)Vector3_z(vector3_2)) - x87_round((double)Vector3_z(vector3) * (double)Vector3_y(vector3_2)));
	f1 = x87_round(x87_round((double)Vector3_z(vector3) * (double)Vector3_x(vector3_2)) - x87_round((double)Vector3_x(vector3) * (double)Vector3_z(vector3_2)));
	Vector3_z(vector3_3) = (float)x87_round(x87_round((double)Vector3_x(vector3) * (double)Vector3_y(vector3_2)) - x87_round((double)Vector3_y(vector3) * (double)Vector3_x(vector3_2)));
	Vector3_y(vector3_3) = (float)f1;
	Vector3_x(vector3_3) = (float)f0;
	*p_eax = vector3_3;
	*p_ecx = vector3_2;
}

/* Adds the vectors at a and b componentwise into the vector at out. */
void VectorAdd(uint32_t out, uint32_t a, uint32_t b)
{
	uint32_t vector3 = 0, vector3_2 = 0, vector3_3 = 0;
	double f1 = 0, t1 = 0;

	vector3 = a;
	vector3_2 = b;
	vector3_3 = out;
	f1 = x87_round((double)Vector3_y(vector3) + (double)Vector3_y(vector3_2));
	t1 = x87_round((double)Vector3_z(vector3) + (double)Vector3_z(vector3_2));
	Vector3_x(vector3_3) = (float)x87_round((double)Vector3_x(vector3) + (double)Vector3_x(vector3_2));
	Vector3_y(vector3_3) = (float)f1;
	Vector3_z(vector3_3) = (float)t1;
}

/* Subtracts the vector at b from the vector at a componentwise into the vector at out. */
uint32_t VectorSubtract(uint32_t out, uint32_t a, uint32_t b)
{
	uint32_t vector3 = 0, vector3_2 = 0, vector3_3 = 0;
	double f1 = 0, t1 = 0;

	vector3 = a;
	vector3_2 = b;
	vector3_3 = out;
	f1 = x87_round((double)Vector3_y(vector3) - (double)Vector3_y(vector3_2));
	t1 = x87_round((double)Vector3_z(vector3) - (double)Vector3_z(vector3_2));
	Vector3_x(vector3_3) = (float)x87_round((double)Vector3_x(vector3) - (double)Vector3_x(vector3_2));
	Vector3_y(vector3_3) = (float)f1;
	Vector3_z(vector3_3) = (float)t1;
	return vector3_2;
}

/* Scales the vector at vector by the float scale into the vector at out. */
uint32_t VectorScale(uint32_t out, uint32_t vector, uint32_t scale)
{
	uint32_t vector3 = 0, vector3_2 = 0;
	double f1 = 0, t1 = 0;

	vector3 = vector;
	vector3_2 = out;
	f1 = x87_round((double)Vector3_y(vector3) * x87_float(scale));
	t1 = x87_round((double)Vector3_z(vector3) * x87_float(scale));
	Vector3_x(vector3_2) = (float)x87_round((double)Vector3_x(vector3) * x87_float(scale));
	Vector3_y(vector3_2) = (float)f1;
	Vector3_z(vector3_2) = (float)t1;
	return vector3_2;
}

/* Not a function: the return of VectorScale, which the disassembler cut off as a function of its own: a
   lone ret. Nothing calls it. */
void VectorScaleReturn(void)
{
}

/* Scales the vector at vector by the float scale and adds the vector at base into the vector at out. */
void VectorScaleAdd(uint32_t out, uint32_t base, uint32_t vector, uint32_t scale, uint32_t *p_eax, uint32_t *p_ecx)
{
	uint32_t vector3 = 0, vector3_2 = 0, vector3_3 = 0;
	double t1 = 0, t2 = 0, t3 = 0;

	vector3 = vector;
	vector3_2 = base;
	vector3_3 = out;
	t1 = x87_round((double)Vector3_z(vector3) * x87_float(scale));
	t2 = x87_round(x87_round((double)Vector3_x(vector3) * x87_float(scale)) + (double)Vector3_x(vector3_2));
	t3 = x87_round(x87_round((double)Vector3_y(vector3) * x87_float(scale)) + (double)Vector3_y(vector3_2));
	Vector3_z(vector3_3) = (float)x87_round(t1 + (double)Vector3_z(vector3_2));
	Vector3_x(vector3_3) = (float)t2;
	Vector3_y(vector3_3) = (float)t3;
	*p_eax = vector3_3;
	*p_ecx = vector3_2;
}

/* Interpolates between the vectors at from and to by the float fraction into the vector at out. */
uint32_t VectorLerp(uint32_t out, uint32_t from, uint32_t to, uint32_t fraction)
{
	uint32_t vector3 = 0, vector3_2 = 0, vector3_3 = 0;
	double t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0;

	vector3 = from;
	vector3_2 = to;
	vector3_3 = out;
	t1 = x87_round((double)Vector3_z(vector3_2) - (double)Vector3_z(vector3));
	t2 = x87_round(x87_round((double)Vector3_x(vector3_2) - (double)Vector3_x(vector3)) * x87_float(fraction));
	t3 = x87_round(x87_round((double)Vector3_y(vector3_2) - (double)Vector3_y(vector3)) * x87_float(fraction));
	t4 = x87_round(t1 * x87_float(fraction));
	t5 = x87_round(t2 + (double)Vector3_x(vector3));
	t6 = x87_round(t3 + (double)Vector3_y(vector3));
	t7 = x87_round(t4 + (double)Vector3_z(vector3));
	Vector3_x(vector3_3) = (float)t5;
	Vector3_y(vector3_3) = (float)t6;
	Vector3_z(vector3_3) = (float)t7;
	return vector3_3;
}

/* Normalizes the vector in place at the passed pointer, dividing by its length and returning that
   length. */
void VectorNormalize(uint32_t ecx, uint32_t vector, uint32_t *p_eax, uint32_t *p_ebx, uint32_t *p_ebp, double *p_f0)
{
	uint32_t ebx = *p_ebx;
	uint32_t ebp = *p_ebp;
	uint16_t eax = 0;
	uint32_t ebp_2 = 0, ebx_2 = 0;
	double f0 = 0, f1 = 0, f3 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	g_esp = g_esp - 8u;
	MEM32(g_esp + 4u) = vector;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebp;
	ebp_2 = g_esp;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ecx;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebx;
	ebx_2 = MEM32(ebp_2 + 8u);
	t1 = x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(ebx_2 + 8u));
	f0 = x87_round(t1 + x87_round(x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(ebx_2 + 4u)) + x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(ebx_2))));
	f1 = 0.0f;
	eax = (uint16_t)x87_status(f1, f0, 1u);
	if (!(f1 >= f0))
	{
		f0 = x87_round(sqrt(f0));
		f1 = x87_round(1.0 / f0);
		f3 = f1;
		t2 = x87_round(FLOAT_AT(ebx_2 + 8u) * f3);
		t3 = x87_round(FLOAT_AT(ebx_2 + 4u) * f1);
		t4 = x87_round(f3 * FLOAT_AT(ebx_2));
		MEMF(ebx_2 + 8u) = (float)t2;
		MEMF(ebx_2 + 4u) = (float)t3;
		MEMF(ebx_2) = (float)t4;
		MEMF(ebp_2 - 4u) = (float)f0;
	}
	else
		MEMF(ebp_2 - 4u) = (float)f0;
	f0 = FLOAT_AT(ebp_2 - 4u);
	ebx_2 = MEM32(g_esp);
	g_esp = ebp_2;
	ebp_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	g_esp = g_esp + 8u;
	*p_eax = (*p_eax & 0xFFFF0000u) | eax;
	*p_ebx = ebx_2;
	*p_ebp = ebp_2;
	*p_f0 = f0;
}

/* Returns the distance between the points at a and b from the square root of the summed squared
   component differences. */
double VectorDistance(uint32_t a, uint32_t b)
{
	uint32_t vector3 = 0, vector3_2 = 0;
	uint32_t stack = 0;
	double f0 = 0, f1 = 0, f2 = 0;

	vector3 = a;
	vector3_2 = b;
	f0 = x87_round((double)Vector3_x(vector3) - (double)Vector3_x(vector3_2));
	f1 = x87_round((double)Vector3_y(vector3) - (double)Vector3_y(vector3_2));
	f2 = x87_round((double)Vector3_z(vector3) - (double)Vector3_z(vector3_2));
	stack = float_to_bits((float)x87_round(sqrt(x87_round(x87_round(f0 * f0) + x87_round(x87_round(f1 * f1) + x87_round(f2 * f2))))));
	f0 = x87_float(stack);
	return f0;
}

/* Multiplies the 3x3 matrix by the 3-float vector and writes the 3-float result, returning it. */
uint32_t Matrix3x3MultiplyVector(uint32_t out, uint32_t matrix, uint32_t vector)
{
	uint32_t matrix3x3 = 0, vector3 = 0, vector3_2 = 0;
	double f1 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	vector3 = out;
	matrix3x3 = matrix;
	vector3_2 = vector;
	t1 = x87_round((double)Matrix3x3_xz(matrix3x3) * (double)Vector3_z(vector3_2));
	t2 = x87_round((double)Matrix3x3_yz(matrix3x3) * (double)Vector3_z(vector3_2));
	f1 = x87_round(t2 + x87_round(x87_round((double)Matrix3x3_yy(matrix3x3) * (double)Vector3_y(vector3_2)) + x87_round((double)Matrix3x3_yx(matrix3x3) * (double)Vector3_x(vector3_2))));
	t3 = x87_round((double)Matrix3x3_zz(matrix3x3) * (double)Vector3_z(vector3_2));
	t4 = x87_round(t3 + x87_round(x87_round((double)Matrix3x3_zy(matrix3x3) * (double)Vector3_y(vector3_2)) + x87_round((double)Matrix3x3_zx(matrix3x3) * (double)Vector3_x(vector3_2))));
	Vector3_x(vector3) = (float)x87_round(t1 + x87_round(x87_round((double)Matrix3x3_xy(matrix3x3) * (double)Vector3_y(vector3_2)) + x87_round((double)Matrix3x3_xx(matrix3x3) * (double)Vector3_x(vector3_2))));
	Vector3_y(vector3) = (float)f1;
	Vector3_z(vector3) = (float)t4;
	return vector3;
}

/* Multiplies the transpose of the 3x3 matrix by the 3-float vector and writes the 3-float result,
   returning it. */
void Matrix3x3MultiplyVectorTransposed(uint32_t out, uint32_t matrix, uint32_t vector, uint32_t *p_eax, uint32_t *p_ecx)
{
	uint32_t matrix3x3 = 0, vector3 = 0, vector3_2 = 0;
	double f1 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	vector3 = out;
	matrix3x3 = matrix;
	vector3_2 = vector;
	t1 = x87_round((double)Matrix3x3_zx(matrix3x3) * (double)Vector3_z(vector3_2));
	t2 = x87_round((double)Matrix3x3_zy(matrix3x3) * (double)Vector3_z(vector3_2));
	f1 = x87_round(t2 + x87_round(x87_round((double)Matrix3x3_yy(matrix3x3) * (double)Vector3_y(vector3_2)) + x87_round((double)Matrix3x3_xy(matrix3x3) * (double)Vector3_x(vector3_2))));
	t3 = x87_round((double)Matrix3x3_zz(matrix3x3) * (double)Vector3_z(vector3_2));
	t4 = x87_round(t3 + x87_round(x87_round((double)Matrix3x3_yz(matrix3x3) * (double)Vector3_y(vector3_2)) + x87_round((double)Matrix3x3_xz(matrix3x3) * (double)Vector3_x(vector3_2))));
	Vector3_x(vector3) = (float)x87_round(t1 + x87_round(x87_round((double)Matrix3x3_yx(matrix3x3) * (double)Vector3_y(vector3_2)) + x87_round((double)Matrix3x3_xx(matrix3x3) * (double)Vector3_x(vector3_2))));
	Vector3_y(vector3) = (float)f1;
	Vector3_z(vector3) = (float)t4;
	*p_eax = vector3;
	*p_ecx = vector3_2;
}

/* Multiplies the two 3x3 matrices into the result matrix and returns it. */
uint32_t Matrix3x3Multiply(uint32_t out, uint32_t a, uint32_t b)
{
	uint32_t matrix3x3 = 0, matrix3x3_2 = 0, matrix3x3_3 = 0;
	double f1 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0, t11 = 0, t12 = 0;

	matrix3x3 = out;
	matrix3x3_2 = a;
	matrix3x3_3 = b;
	t1 = x87_round((double)Matrix3x3_xz(matrix3x3_2) * (double)Matrix3x3_zx(matrix3x3_3));
	t2 = x87_round((double)Matrix3x3_xz(matrix3x3_2) * (double)Matrix3x3_zy(matrix3x3_3));
	f1 = x87_round(t2 + x87_round(x87_round((double)Matrix3x3_xy(matrix3x3_2) * (double)Matrix3x3_yy(matrix3x3_3)) + x87_round((double)Matrix3x3_xx(matrix3x3_2) * (double)Matrix3x3_xy(matrix3x3_3))));
	t3 = x87_round((double)Matrix3x3_xz(matrix3x3_2) * (double)Matrix3x3_zz(matrix3x3_3));
	t4 = x87_round(t3 + x87_round(x87_round((double)Matrix3x3_xy(matrix3x3_2) * (double)Matrix3x3_yz(matrix3x3_3)) + x87_round((double)Matrix3x3_xx(matrix3x3_2) * (double)Matrix3x3_xz(matrix3x3_3))));
	Matrix3x3_xx(matrix3x3) = (float)x87_round(t1 + x87_round(x87_round((double)Matrix3x3_xy(matrix3x3_2) * (double)Matrix3x3_yx(matrix3x3_3)) + x87_round((double)Matrix3x3_xx(matrix3x3_2) * (double)Matrix3x3_xx(matrix3x3_3))));
	Matrix3x3_xy(matrix3x3) = (float)f1;
	Matrix3x3_xz(matrix3x3) = (float)t4;
	t5 = x87_round((double)Matrix3x3_yz(matrix3x3_2) * (double)Matrix3x3_zx(matrix3x3_3));
	t6 = x87_round((double)Matrix3x3_yz(matrix3x3_2) * (double)Matrix3x3_zy(matrix3x3_3));
	f1 = x87_round(t6 + x87_round(x87_round((double)Matrix3x3_yy(matrix3x3_2) * (double)Matrix3x3_yy(matrix3x3_3)) + x87_round((double)Matrix3x3_yx(matrix3x3_2) * (double)Matrix3x3_xy(matrix3x3_3))));
	t7 = x87_round((double)Matrix3x3_yz(matrix3x3_2) * (double)Matrix3x3_zz(matrix3x3_3));
	t8 = x87_round(t7 + x87_round(x87_round((double)Matrix3x3_yy(matrix3x3_2) * (double)Matrix3x3_yz(matrix3x3_3)) + x87_round((double)Matrix3x3_yx(matrix3x3_2) * (double)Matrix3x3_xz(matrix3x3_3))));
	Matrix3x3_yx(matrix3x3) = (float)x87_round(t5 + x87_round(x87_round((double)Matrix3x3_yy(matrix3x3_2) * (double)Matrix3x3_yx(matrix3x3_3)) + x87_round((double)Matrix3x3_yx(matrix3x3_2) * (double)Matrix3x3_xx(matrix3x3_3))));
	Matrix3x3_yy(matrix3x3) = (float)f1;
	Matrix3x3_yz(matrix3x3) = (float)t8;
	t9 = x87_round((double)Matrix3x3_zz(matrix3x3_2) * (double)Matrix3x3_zx(matrix3x3_3));
	t10 = x87_round((double)Matrix3x3_zz(matrix3x3_2) * (double)Matrix3x3_zy(matrix3x3_3));
	f1 = x87_round(t10 + x87_round(x87_round((double)Matrix3x3_zy(matrix3x3_2) * (double)Matrix3x3_yy(matrix3x3_3)) + x87_round((double)Matrix3x3_zx(matrix3x3_2) * (double)Matrix3x3_xy(matrix3x3_3))));
	t11 = x87_round((double)Matrix3x3_zz(matrix3x3_2) * (double)Matrix3x3_zz(matrix3x3_3));
	t12 = x87_round(t11 + x87_round(x87_round((double)Matrix3x3_zy(matrix3x3_2) * (double)Matrix3x3_yz(matrix3x3_3)) + x87_round((double)Matrix3x3_zx(matrix3x3_2) * (double)Matrix3x3_xz(matrix3x3_3))));
	Matrix3x3_zx(matrix3x3) = (float)x87_round(t9 + x87_round(x87_round((double)Matrix3x3_zy(matrix3x3_2) * (double)Matrix3x3_yx(matrix3x3_3)) + x87_round((double)Matrix3x3_zx(matrix3x3_2) * (double)Matrix3x3_xx(matrix3x3_3))));
	Matrix3x3_zy(matrix3x3) = (float)f1;
	Matrix3x3_zz(matrix3x3) = (float)t12;
	return matrix3x3;
}

/* Multiplies the first 3x3 matrix by the transpose of the second into the result matrix. */
void Matrix3x3MultiplyTransposeRight(uint32_t out, uint32_t a, uint32_t b)
{
	uint32_t matrix3x3 = 0, matrix3x3_2 = 0, matrix3x3_3 = 0;
	double f1 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0, t11 = 0, t12 = 0;

	matrix3x3 = out;
	matrix3x3_2 = a;
	matrix3x3_3 = b;
	t1 = x87_round((double)Matrix3x3_xz(matrix3x3_2) * (double)Matrix3x3_xz(matrix3x3_3));
	t2 = x87_round((double)Matrix3x3_xz(matrix3x3_2) * (double)Matrix3x3_yz(matrix3x3_3));
	f1 = x87_round(t2 + x87_round(x87_round((double)Matrix3x3_xy(matrix3x3_2) * (double)Matrix3x3_yy(matrix3x3_3)) + x87_round((double)Matrix3x3_xx(matrix3x3_2) * (double)Matrix3x3_yx(matrix3x3_3))));
	t3 = x87_round((double)Matrix3x3_xz(matrix3x3_2) * (double)Matrix3x3_zz(matrix3x3_3));
	t4 = x87_round(t3 + x87_round(x87_round((double)Matrix3x3_xy(matrix3x3_2) * (double)Matrix3x3_zy(matrix3x3_3)) + x87_round((double)Matrix3x3_xx(matrix3x3_2) * (double)Matrix3x3_zx(matrix3x3_3))));
	Matrix3x3_xx(matrix3x3) = (float)x87_round(t1 + x87_round(x87_round((double)Matrix3x3_xy(matrix3x3_2) * (double)Matrix3x3_xy(matrix3x3_3)) + x87_round((double)Matrix3x3_xx(matrix3x3_2) * (double)Matrix3x3_xx(matrix3x3_3))));
	Matrix3x3_xy(matrix3x3) = (float)f1;
	Matrix3x3_xz(matrix3x3) = (float)t4;
	t5 = x87_round((double)Matrix3x3_yz(matrix3x3_2) * (double)Matrix3x3_xz(matrix3x3_3));
	t6 = x87_round((double)Matrix3x3_yz(matrix3x3_2) * (double)Matrix3x3_yz(matrix3x3_3));
	f1 = x87_round(t6 + x87_round(x87_round((double)Matrix3x3_yy(matrix3x3_2) * (double)Matrix3x3_yy(matrix3x3_3)) + x87_round((double)Matrix3x3_yx(matrix3x3_2) * (double)Matrix3x3_yx(matrix3x3_3))));
	t7 = x87_round((double)Matrix3x3_yz(matrix3x3_2) * (double)Matrix3x3_zz(matrix3x3_3));
	t8 = x87_round(t7 + x87_round(x87_round((double)Matrix3x3_yy(matrix3x3_2) * (double)Matrix3x3_zy(matrix3x3_3)) + x87_round((double)Matrix3x3_yx(matrix3x3_2) * (double)Matrix3x3_zx(matrix3x3_3))));
	Matrix3x3_yx(matrix3x3) = (float)x87_round(t5 + x87_round(x87_round((double)Matrix3x3_yy(matrix3x3_2) * (double)Matrix3x3_xy(matrix3x3_3)) + x87_round((double)Matrix3x3_yx(matrix3x3_2) * (double)Matrix3x3_xx(matrix3x3_3))));
	Matrix3x3_yy(matrix3x3) = (float)f1;
	Matrix3x3_yz(matrix3x3) = (float)t8;
	t9 = x87_round((double)Matrix3x3_zz(matrix3x3_2) * (double)Matrix3x3_xz(matrix3x3_3));
	t10 = x87_round((double)Matrix3x3_zz(matrix3x3_2) * (double)Matrix3x3_yz(matrix3x3_3));
	f1 = x87_round(t10 + x87_round(x87_round((double)Matrix3x3_zy(matrix3x3_2) * (double)Matrix3x3_yy(matrix3x3_3)) + x87_round((double)Matrix3x3_zx(matrix3x3_2) * (double)Matrix3x3_yx(matrix3x3_3))));
	t11 = x87_round((double)Matrix3x3_zz(matrix3x3_2) * (double)Matrix3x3_zz(matrix3x3_3));
	t12 = x87_round(t11 + x87_round(x87_round((double)Matrix3x3_zy(matrix3x3_2) * (double)Matrix3x3_zy(matrix3x3_3)) + x87_round((double)Matrix3x3_zx(matrix3x3_2) * (double)Matrix3x3_zx(matrix3x3_3))));
	Matrix3x3_zx(matrix3x3) = (float)x87_round(t9 + x87_round(x87_round((double)Matrix3x3_zy(matrix3x3_2) * (double)Matrix3x3_xy(matrix3x3_3)) + x87_round((double)Matrix3x3_zx(matrix3x3_2) * (double)Matrix3x3_xx(matrix3x3_3))));
	Matrix3x3_zy(matrix3x3) = (float)f1;
	Matrix3x3_zz(matrix3x3) = (float)t12;
}

/* Multiplies the transpose of the first 3x3 matrix by the second into the result matrix, returning it. */
void Matrix3x3MultiplyTransposeLeft(uint32_t out, uint32_t a, uint32_t b)
{
	uint32_t matrix3x3 = 0, matrix3x3_2 = 0, matrix3x3_3 = 0;
	double f1 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0, t11 = 0, t12 = 0;

	matrix3x3 = out;
	matrix3x3_2 = a;
	matrix3x3_3 = b;
	t1 = x87_round((double)Matrix3x3_zx(matrix3x3_2) * (double)Matrix3x3_zx(matrix3x3_3));
	t2 = x87_round((double)Matrix3x3_zx(matrix3x3_2) * (double)Matrix3x3_zy(matrix3x3_3));
	f1 = x87_round(t2 + x87_round(x87_round((double)Matrix3x3_yx(matrix3x3_2) * (double)Matrix3x3_yy(matrix3x3_3)) + x87_round((double)Matrix3x3_xx(matrix3x3_2) * (double)Matrix3x3_xy(matrix3x3_3))));
	t3 = x87_round((double)Matrix3x3_zx(matrix3x3_2) * (double)Matrix3x3_zz(matrix3x3_3));
	t4 = x87_round(t3 + x87_round(x87_round((double)Matrix3x3_yx(matrix3x3_2) * (double)Matrix3x3_yz(matrix3x3_3)) + x87_round((double)Matrix3x3_xx(matrix3x3_2) * (double)Matrix3x3_xz(matrix3x3_3))));
	Matrix3x3_xx(matrix3x3) = (float)x87_round(t1 + x87_round(x87_round((double)Matrix3x3_yx(matrix3x3_2) * (double)Matrix3x3_yx(matrix3x3_3)) + x87_round((double)Matrix3x3_xx(matrix3x3_2) * (double)Matrix3x3_xx(matrix3x3_3))));
	Matrix3x3_xy(matrix3x3) = (float)f1;
	Matrix3x3_xz(matrix3x3) = (float)t4;
	t5 = x87_round((double)Matrix3x3_zy(matrix3x3_2) * (double)Matrix3x3_zx(matrix3x3_3));
	t6 = x87_round((double)Matrix3x3_zy(matrix3x3_2) * (double)Matrix3x3_zy(matrix3x3_3));
	f1 = x87_round(t6 + x87_round(x87_round((double)Matrix3x3_yy(matrix3x3_2) * (double)Matrix3x3_yy(matrix3x3_3)) + x87_round((double)Matrix3x3_xy(matrix3x3_2) * (double)Matrix3x3_xy(matrix3x3_3))));
	t7 = x87_round((double)Matrix3x3_zy(matrix3x3_2) * (double)Matrix3x3_zz(matrix3x3_3));
	t8 = x87_round(t7 + x87_round(x87_round((double)Matrix3x3_yy(matrix3x3_2) * (double)Matrix3x3_yz(matrix3x3_3)) + x87_round((double)Matrix3x3_xy(matrix3x3_2) * (double)Matrix3x3_xz(matrix3x3_3))));
	Matrix3x3_yx(matrix3x3) = (float)x87_round(t5 + x87_round(x87_round((double)Matrix3x3_yy(matrix3x3_2) * (double)Matrix3x3_yx(matrix3x3_3)) + x87_round((double)Matrix3x3_xy(matrix3x3_2) * (double)Matrix3x3_xx(matrix3x3_3))));
	Matrix3x3_yy(matrix3x3) = (float)f1;
	Matrix3x3_yz(matrix3x3) = (float)t8;
	t9 = x87_round((double)Matrix3x3_zz(matrix3x3_2) * (double)Matrix3x3_zx(matrix3x3_3));
	t10 = x87_round((double)Matrix3x3_zz(matrix3x3_2) * (double)Matrix3x3_zy(matrix3x3_3));
	f1 = x87_round(t10 + x87_round(x87_round((double)Matrix3x3_yz(matrix3x3_2) * (double)Matrix3x3_yy(matrix3x3_3)) + x87_round((double)Matrix3x3_xz(matrix3x3_2) * (double)Matrix3x3_xy(matrix3x3_3))));
	t11 = x87_round((double)Matrix3x3_zz(matrix3x3_2) * (double)Matrix3x3_zz(matrix3x3_3));
	t12 = x87_round(t11 + x87_round(x87_round((double)Matrix3x3_yz(matrix3x3_2) * (double)Matrix3x3_yz(matrix3x3_3)) + x87_round((double)Matrix3x3_xz(matrix3x3_2) * (double)Matrix3x3_xz(matrix3x3_3))));
	Matrix3x3_zx(matrix3x3) = (float)x87_round(t9 + x87_round(x87_round((double)Matrix3x3_yz(matrix3x3_2) * (double)Matrix3x3_yx(matrix3x3_3)) + x87_round((double)Matrix3x3_xz(matrix3x3_2) * (double)Matrix3x3_xx(matrix3x3_3))));
	Matrix3x3_zy(matrix3x3) = (float)f1;
	Matrix3x3_zz(matrix3x3) = (float)t12;
}

/* Multiplies the two 4x4 matrices into the result matrix and returns it. */
void Matrix4x4Multiply(uint32_t result, uint32_t left, uint32_t right)
{
	uint32_t matrix4x4 = 0, matrix4x4_2 = 0, matrix4x4_3 = 0;
	double f2 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0, t11 = 0, t12 = 0, t13 = 0, t14 = 0, t15 = 0, t16 = 0, t17 = 0, t18 = 0, t19 = 0, t20 = 0, t21 = 0, t22 = 0, t23 = 0, t24 = 0, t25 = 0, t26 = 0, t27 = 0, t28 = 0, t29 = 0, t30 = 0, t31 = 0, t32 = 0, t33 = 0, t34 = 0, t35 = 0, t36 = 0, t37 = 0, t38 = 0, t39 = 0, t40 = 0;

	matrix4x4 = result;
	matrix4x4_2 = left;
	matrix4x4_3 = right;
	t1 = x87_round((double)Matrix4x4_xz(matrix4x4_2) * (double)Matrix4x4_zx(matrix4x4_3));
	t2 = x87_round((double)Matrix4x4_xw(matrix4x4_2) * (double)Matrix4x4_translation_x(matrix4x4_3));
	t3 = x87_round((double)Matrix4x4_xz(matrix4x4_2) * (double)Matrix4x4_zy(matrix4x4_3));
	t4 = x87_round((double)Matrix4x4_xw(matrix4x4_2) * (double)Matrix4x4_translation_y(matrix4x4_3));
	t5 = x87_round((double)Matrix4x4_xz(matrix4x4_2) * (double)Matrix4x4_zz(matrix4x4_3));
	t6 = x87_round((double)Matrix4x4_xw(matrix4x4_2) * (double)Matrix4x4_translation_z(matrix4x4_3));
	t7 = x87_round(t5 + x87_round(t6 + x87_round(x87_round((double)Matrix4x4_xx(matrix4x4_2) * (double)Matrix4x4_xz(matrix4x4_3)) + x87_round((double)Matrix4x4_xy(matrix4x4_2) * (double)Matrix4x4_yz(matrix4x4_3)))));
	f2 = x87_round(t3 + x87_round(t4 + x87_round(x87_round((double)Matrix4x4_xx(matrix4x4_2) * (double)Matrix4x4_xy(matrix4x4_3)) + x87_round((double)Matrix4x4_xy(matrix4x4_2) * (double)Matrix4x4_yy(matrix4x4_3)))));
	t8 = x87_round((double)Matrix4x4_xz(matrix4x4_2) * (double)Matrix4x4_zw(matrix4x4_3));
	t9 = x87_round((double)Matrix4x4_xw(matrix4x4_2) * (double)Matrix4x4_translation_w(matrix4x4_3));
	t10 = x87_round(t8 + x87_round(t9 + x87_round(x87_round((double)Matrix4x4_xx(matrix4x4_2) * (double)Matrix4x4_xw(matrix4x4_3)) + x87_round((double)Matrix4x4_xy(matrix4x4_2) * (double)Matrix4x4_yw(matrix4x4_3)))));
	Matrix4x4_xx(matrix4x4) = (float)x87_round(t1 + x87_round(t2 + x87_round(x87_round((double)Matrix4x4_xx(matrix4x4_2) * (double)Matrix4x4_xx(matrix4x4_3)) + x87_round((double)Matrix4x4_xy(matrix4x4_2) * (double)Matrix4x4_yx(matrix4x4_3)))));
	Matrix4x4_xy(matrix4x4) = (float)f2;
	Matrix4x4_xz(matrix4x4) = (float)t7;
	Matrix4x4_xw(matrix4x4) = (float)t10;
	t11 = x87_round((double)Matrix4x4_yz(matrix4x4_2) * (double)Matrix4x4_zx(matrix4x4_3));
	t12 = x87_round((double)Matrix4x4_yw(matrix4x4_2) * (double)Matrix4x4_translation_x(matrix4x4_3));
	t13 = x87_round((double)Matrix4x4_yz(matrix4x4_2) * (double)Matrix4x4_zy(matrix4x4_3));
	t14 = x87_round((double)Matrix4x4_yw(matrix4x4_2) * (double)Matrix4x4_translation_y(matrix4x4_3));
	t15 = x87_round((double)Matrix4x4_yz(matrix4x4_2) * (double)Matrix4x4_zz(matrix4x4_3));
	t16 = x87_round((double)Matrix4x4_yw(matrix4x4_2) * (double)Matrix4x4_translation_z(matrix4x4_3));
	t17 = x87_round(t15 + x87_round(t16 + x87_round(x87_round((double)Matrix4x4_yx(matrix4x4_2) * (double)Matrix4x4_xz(matrix4x4_3)) + x87_round((double)Matrix4x4_yy(matrix4x4_2) * (double)Matrix4x4_yz(matrix4x4_3)))));
	f2 = x87_round(t13 + x87_round(t14 + x87_round(x87_round((double)Matrix4x4_yx(matrix4x4_2) * (double)Matrix4x4_xy(matrix4x4_3)) + x87_round((double)Matrix4x4_yy(matrix4x4_2) * (double)Matrix4x4_yy(matrix4x4_3)))));
	t18 = x87_round((double)Matrix4x4_yz(matrix4x4_2) * (double)Matrix4x4_zw(matrix4x4_3));
	t19 = x87_round((double)Matrix4x4_yw(matrix4x4_2) * (double)Matrix4x4_translation_w(matrix4x4_3));
	t20 = x87_round(t18 + x87_round(t19 + x87_round(x87_round((double)Matrix4x4_yx(matrix4x4_2) * (double)Matrix4x4_xw(matrix4x4_3)) + x87_round((double)Matrix4x4_yy(matrix4x4_2) * (double)Matrix4x4_yw(matrix4x4_3)))));
	Matrix4x4_yx(matrix4x4) = (float)x87_round(t11 + x87_round(t12 + x87_round(x87_round((double)Matrix4x4_yx(matrix4x4_2) * (double)Matrix4x4_xx(matrix4x4_3)) + x87_round((double)Matrix4x4_yy(matrix4x4_2) * (double)Matrix4x4_yx(matrix4x4_3)))));
	Matrix4x4_yy(matrix4x4) = (float)f2;
	Matrix4x4_yz(matrix4x4) = (float)t17;
	Matrix4x4_yw(matrix4x4) = (float)t20;
	t21 = x87_round((double)Matrix4x4_zz(matrix4x4_2) * (double)Matrix4x4_zx(matrix4x4_3));
	t22 = x87_round((double)Matrix4x4_zw(matrix4x4_2) * (double)Matrix4x4_translation_x(matrix4x4_3));
	t23 = x87_round((double)Matrix4x4_zz(matrix4x4_2) * (double)Matrix4x4_zy(matrix4x4_3));
	t24 = x87_round((double)Matrix4x4_zw(matrix4x4_2) * (double)Matrix4x4_translation_y(matrix4x4_3));
	t25 = x87_round((double)Matrix4x4_zz(matrix4x4_2) * (double)Matrix4x4_zz(matrix4x4_3));
	t26 = x87_round((double)Matrix4x4_zw(matrix4x4_2) * (double)Matrix4x4_translation_z(matrix4x4_3));
	t27 = x87_round(t25 + x87_round(t26 + x87_round(x87_round((double)Matrix4x4_zx(matrix4x4_2) * (double)Matrix4x4_xz(matrix4x4_3)) + x87_round((double)Matrix4x4_zy(matrix4x4_2) * (double)Matrix4x4_yz(matrix4x4_3)))));
	f2 = x87_round(t23 + x87_round(t24 + x87_round(x87_round((double)Matrix4x4_zx(matrix4x4_2) * (double)Matrix4x4_xy(matrix4x4_3)) + x87_round((double)Matrix4x4_zy(matrix4x4_2) * (double)Matrix4x4_yy(matrix4x4_3)))));
	t28 = x87_round((double)Matrix4x4_zz(matrix4x4_2) * (double)Matrix4x4_zw(matrix4x4_3));
	t29 = x87_round((double)Matrix4x4_zw(matrix4x4_2) * (double)Matrix4x4_translation_w(matrix4x4_3));
	t30 = x87_round(t28 + x87_round(t29 + x87_round(x87_round((double)Matrix4x4_zx(matrix4x4_2) * (double)Matrix4x4_xw(matrix4x4_3)) + x87_round((double)Matrix4x4_zy(matrix4x4_2) * (double)Matrix4x4_yw(matrix4x4_3)))));
	Matrix4x4_zx(matrix4x4) = (float)x87_round(t21 + x87_round(t22 + x87_round(x87_round((double)Matrix4x4_zx(matrix4x4_2) * (double)Matrix4x4_xx(matrix4x4_3)) + x87_round((double)Matrix4x4_zy(matrix4x4_2) * (double)Matrix4x4_yx(matrix4x4_3)))));
	Matrix4x4_zy(matrix4x4) = (float)f2;
	Matrix4x4_zz(matrix4x4) = (float)t27;
	Matrix4x4_zw(matrix4x4) = (float)t30;
	t31 = x87_round((double)Matrix4x4_translation_z(matrix4x4_2) * (double)Matrix4x4_zx(matrix4x4_3));
	t32 = x87_round((double)Matrix4x4_translation_w(matrix4x4_2) * (double)Matrix4x4_translation_x(matrix4x4_3));
	t33 = x87_round((double)Matrix4x4_translation_z(matrix4x4_2) * (double)Matrix4x4_zy(matrix4x4_3));
	t34 = x87_round((double)Matrix4x4_translation_w(matrix4x4_2) * (double)Matrix4x4_translation_y(matrix4x4_3));
	t35 = x87_round((double)Matrix4x4_translation_z(matrix4x4_2) * (double)Matrix4x4_zz(matrix4x4_3));
	t36 = x87_round((double)Matrix4x4_translation_w(matrix4x4_2) * (double)Matrix4x4_translation_z(matrix4x4_3));
	t37 = x87_round(t35 + x87_round(t36 + x87_round(x87_round((double)Matrix4x4_translation_x(matrix4x4_2) * (double)Matrix4x4_xz(matrix4x4_3)) + x87_round((double)Matrix4x4_translation_y(matrix4x4_2) * (double)Matrix4x4_yz(matrix4x4_3)))));
	f2 = x87_round(t33 + x87_round(t34 + x87_round(x87_round((double)Matrix4x4_translation_x(matrix4x4_2) * (double)Matrix4x4_xy(matrix4x4_3)) + x87_round((double)Matrix4x4_translation_y(matrix4x4_2) * (double)Matrix4x4_yy(matrix4x4_3)))));
	t38 = x87_round((double)Matrix4x4_translation_z(matrix4x4_2) * (double)Matrix4x4_zw(matrix4x4_3));
	t39 = x87_round((double)Matrix4x4_translation_w(matrix4x4_2) * (double)Matrix4x4_translation_w(matrix4x4_3));
	t40 = x87_round(t38 + x87_round(t39 + x87_round(x87_round((double)Matrix4x4_translation_x(matrix4x4_2) * (double)Matrix4x4_xw(matrix4x4_3)) + x87_round((double)Matrix4x4_translation_y(matrix4x4_2) * (double)Matrix4x4_yw(matrix4x4_3)))));
	Matrix4x4_translation_x(matrix4x4) = (float)x87_round(t31 + x87_round(t32 + x87_round(x87_round((double)Matrix4x4_translation_x(matrix4x4_2) * (double)Matrix4x4_xx(matrix4x4_3)) + x87_round((double)Matrix4x4_translation_y(matrix4x4_2) * (double)Matrix4x4_yx(matrix4x4_3)))));
	Matrix4x4_translation_y(matrix4x4) = (float)f2;
	Matrix4x4_translation_z(matrix4x4) = (float)t37;
	Matrix4x4_translation_w(matrix4x4) = (float)t40;
}

/* Multiplies the 4x4 matrix at arg1 by the 4x4 matrix at arg2, writing the 16 floats to arg0 with the
   last column forced to 0,0,0,1. */
void MatrixMultiply4x4(uint32_t result, uint32_t left, uint32_t right)
{
	uint32_t matrix4x4 = 0, matrix4x4_2 = 0, matrix4x4_3 = 0;
	double f1 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0, t11 = 0, t12 = 0, t13 = 0, t14 = 0, t15 = 0, t16 = 0;

	matrix4x4 = result;
	matrix4x4_2 = left;
	matrix4x4_3 = right;
	t1 = x87_round((double)Matrix4x4_xz(matrix4x4_2) * (double)Matrix4x4_zx(matrix4x4_3));
	t2 = x87_round((double)Matrix4x4_xz(matrix4x4_2) * (double)Matrix4x4_zy(matrix4x4_3));
	f1 = x87_round(t2 + x87_round(x87_round((double)Matrix4x4_xy(matrix4x4_2) * (double)Matrix4x4_yy(matrix4x4_3)) + x87_round((double)Matrix4x4_xx(matrix4x4_2) * (double)Matrix4x4_xy(matrix4x4_3))));
	t3 = x87_round((double)Matrix4x4_xz(matrix4x4_2) * (double)Matrix4x4_zz(matrix4x4_3));
	t4 = x87_round(t3 + x87_round(x87_round((double)Matrix4x4_xy(matrix4x4_2) * (double)Matrix4x4_yz(matrix4x4_3)) + x87_round((double)Matrix4x4_xx(matrix4x4_2) * (double)Matrix4x4_xz(matrix4x4_3))));
	Matrix4x4_xx(matrix4x4) = (float)x87_round(t1 + x87_round(x87_round((double)Matrix4x4_xy(matrix4x4_2) * (double)Matrix4x4_yx(matrix4x4_3)) + x87_round((double)Matrix4x4_xx(matrix4x4_2) * (double)Matrix4x4_xx(matrix4x4_3))));
	Matrix4x4_xy(matrix4x4) = (float)f1;
	Matrix4x4_xz(matrix4x4) = (float)t4;
	t5 = x87_round((double)Matrix4x4_yz(matrix4x4_2) * (double)Matrix4x4_zx(matrix4x4_3));
	t6 = x87_round((double)Matrix4x4_yz(matrix4x4_2) * (double)Matrix4x4_zy(matrix4x4_3));
	f1 = x87_round(t6 + x87_round(x87_round((double)Matrix4x4_yy(matrix4x4_2) * (double)Matrix4x4_yy(matrix4x4_3)) + x87_round((double)Matrix4x4_yx(matrix4x4_2) * (double)Matrix4x4_xy(matrix4x4_3))));
	t7 = x87_round((double)Matrix4x4_yz(matrix4x4_2) * (double)Matrix4x4_zz(matrix4x4_3));
	t8 = x87_round(t7 + x87_round(x87_round((double)Matrix4x4_yy(matrix4x4_2) * (double)Matrix4x4_yz(matrix4x4_3)) + x87_round((double)Matrix4x4_yx(matrix4x4_2) * (double)Matrix4x4_xz(matrix4x4_3))));
	Matrix4x4_yx(matrix4x4) = (float)x87_round(t5 + x87_round(x87_round((double)Matrix4x4_yy(matrix4x4_2) * (double)Matrix4x4_yx(matrix4x4_3)) + x87_round((double)Matrix4x4_yx(matrix4x4_2) * (double)Matrix4x4_xx(matrix4x4_3))));
	Matrix4x4_yy(matrix4x4) = (float)f1;
	Matrix4x4_yz(matrix4x4) = (float)t8;
	t9 = x87_round((double)Matrix4x4_zz(matrix4x4_2) * (double)Matrix4x4_zx(matrix4x4_3));
	t10 = x87_round((double)Matrix4x4_zz(matrix4x4_2) * (double)Matrix4x4_zy(matrix4x4_3));
	f1 = x87_round(t10 + x87_round(x87_round((double)Matrix4x4_zy(matrix4x4_2) * (double)Matrix4x4_yy(matrix4x4_3)) + x87_round((double)Matrix4x4_zx(matrix4x4_2) * (double)Matrix4x4_xy(matrix4x4_3))));
	t11 = x87_round((double)Matrix4x4_zz(matrix4x4_2) * (double)Matrix4x4_zz(matrix4x4_3));
	t12 = x87_round(t11 + x87_round(x87_round((double)Matrix4x4_zy(matrix4x4_2) * (double)Matrix4x4_yz(matrix4x4_3)) + x87_round((double)Matrix4x4_zx(matrix4x4_2) * (double)Matrix4x4_xz(matrix4x4_3))));
	Matrix4x4_zx(matrix4x4) = (float)x87_round(t9 + x87_round(x87_round((double)Matrix4x4_zy(matrix4x4_2) * (double)Matrix4x4_yx(matrix4x4_3)) + x87_round((double)Matrix4x4_zx(matrix4x4_2) * (double)Matrix4x4_xx(matrix4x4_3))));
	Matrix4x4_zy(matrix4x4) = (float)f1;
	Matrix4x4_zz(matrix4x4) = (float)t12;
	t13 = x87_round((double)Matrix4x4_translation_z(matrix4x4_2) * (double)Matrix4x4_zx(matrix4x4_3));
	t14 = x87_round((double)Matrix4x4_translation_z(matrix4x4_2) * (double)Matrix4x4_zy(matrix4x4_3));
	f1 = x87_round(t14 + x87_round(x87_round((double)Matrix4x4_translation_y(matrix4x4_2) * (double)Matrix4x4_yy(matrix4x4_3)) + x87_round(x87_round((double)Matrix4x4_translation_x(matrix4x4_2) * (double)Matrix4x4_xy(matrix4x4_3)) + (double)Matrix4x4_translation_y(matrix4x4_3))));
	t15 = x87_round((double)Matrix4x4_translation_z(matrix4x4_2) * (double)Matrix4x4_zz(matrix4x4_3));
	t16 = x87_round(t15 + x87_round(x87_round((double)Matrix4x4_translation_y(matrix4x4_2) * (double)Matrix4x4_yz(matrix4x4_3)) + x87_round(x87_round((double)Matrix4x4_translation_x(matrix4x4_2) * (double)Matrix4x4_xz(matrix4x4_3)) + (double)Matrix4x4_translation_z(matrix4x4_3))));
	Matrix4x4_translation_x(matrix4x4) = (float)x87_round(t13 + x87_round(x87_round((double)Matrix4x4_translation_y(matrix4x4_2) * (double)Matrix4x4_yx(matrix4x4_3)) + x87_round(x87_round((double)Matrix4x4_translation_x(matrix4x4_2) * (double)Matrix4x4_xx(matrix4x4_3)) + (double)Matrix4x4_translation_x(matrix4x4_3))));
	Matrix4x4_translation_y(matrix4x4) = (float)f1;
	Matrix4x4_translation_z(matrix4x4) = (float)t16;
	matrix4x4 = result;
	Matrix4x4_xw_BITS(matrix4x4) = 0u;
	Matrix4x4_yw_BITS(matrix4x4) = 0u;
	Matrix4x4_zw_BITS(matrix4x4) = 0u;
	Matrix4x4_translation_w_BITS(matrix4x4) = 0x3F800000u;
}

/* Transforms the 3D point at point by the matrix at matrix (including its translation at 0x30-0x38) and
   writes the three resulting floats to out. */
void MatrixTransformPoint(uint32_t out, uint32_t point, uint32_t matrix)
{
	uint32_t matrix4x4 = 0, vector3 = 0, vector3_2 = 0;
	double f1 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	vector3 = out;
	matrix4x4 = matrix;
	vector3_2 = point;
	t1 = x87_round((double)Vector3_z(vector3_2) * (double)Matrix4x4_zx(matrix4x4));
	t2 = x87_round((double)Vector3_z(vector3_2) * (double)Matrix4x4_zy(matrix4x4));
	f1 = x87_round(t2 + x87_round(x87_round((double)Vector3_y(vector3_2) * (double)Matrix4x4_yy(matrix4x4)) + x87_round(x87_round((double)Vector3_x(vector3_2) * (double)Matrix4x4_xy(matrix4x4)) + (double)Matrix4x4_translation_y(matrix4x4))));
	t3 = x87_round((double)Vector3_z(vector3_2) * (double)Matrix4x4_zz(matrix4x4));
	t4 = x87_round(t3 + x87_round(x87_round((double)Vector3_y(vector3_2) * (double)Matrix4x4_yz(matrix4x4)) + x87_round(x87_round((double)Vector3_x(vector3_2) * (double)Matrix4x4_xz(matrix4x4)) + (double)Matrix4x4_translation_z(matrix4x4))));
	Vector3_x(vector3) = (float)x87_round(t1 + x87_round(x87_round((double)Vector3_y(vector3_2) * (double)Matrix4x4_yx(matrix4x4)) + x87_round(x87_round((double)Vector3_x(vector3_2) * (double)Matrix4x4_xx(matrix4x4)) + (double)Matrix4x4_translation_x(matrix4x4))));
	Vector3_y(vector3) = (float)f1;
	Vector3_z(vector3) = (float)t4;
}

/* Returns the length of the three floats at vector (the square root of x*x + y*y + z*z), rounded to a
   float; MoveToPointSteeringSeekForce, FollowPathSteeringFindNearestSegment and LensFlareDraw use it. */
double VectorLength(uint32_t vector)
{
	uint32_t vector3 = 0;
	uint32_t stack = 0;
	double f0 = 0, t1 = 0;

	vector3 = vector;
	t1 = x87_round((double)Vector3_z(vector3) * (double)Vector3_z(vector3));
	stack = float_to_bits((float)x87_round(sqrt(x87_round(t1 + x87_round(x87_round((double)Vector3_y(vector3) * (double)Vector3_y(vector3)) + x87_round((double)Vector3_x(vector3) * (double)Vector3_x(vector3)))))));
	f0 = x87_float(stack);
	return f0;
}

/* Wraps crt_modf to return the fractional part of the float value in *p_f0. */
void FloatFractionalPart(uint32_t value, uint32_t *p_ecx, uint32_t *p_edx, double *p_f0)
{
	uint32_t eax = 0;
	double f0 = 0, f0_2 = 0;

	g_esp = g_esp - 8u;
	MEM32(g_esp + 4u) = value;
	f0 = FLOAT_AT(g_esp + 4u);
	g_esp = g_esp - 8u;
	eax = g_esp;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = eax;
	g_esp = g_esp - 8u;
	MEMD(g_esp) = f0;
	g_ecx = *p_ecx;
	g_edx = *p_edx;
	x86_call(crt_modf, 0x00012437u, 0);
	*p_ecx = g_ecx;
	*p_edx = g_edx;
	f0_2 = x87_pop();
	g_esp = g_esp + 0x14u;
	g_esp = g_esp + 8u;
	*p_f0 = f0_2;
}

/* Subtracts two 3D vectors, calls VectorNormalize on each to normalize them, takes the acos of their dot
   product in degrees, and returns 1 when that angle is below the passed angle threshold, otherwise 0. */
void VectorAngleLessThan(uint32_t object, uint32_t point, uint32_t angle, uint32_t *p_eax, uint32_t *p_ebp)
{
	uint32_t eax = 0, ebx = 0, ecx = 0, edx = 0, ignored = 0, vector = 0;
	uint32_t stack_1C = 0, stack = 0, saved_angle = 0, stack_1FFFFC = 0;
	double f1 = 0, ignored64 = 0, t1 = 0, t2 = 0;

	g_esp = g_esp - 0x18u;
	stack_1FFFFC = object;
	saved_angle = angle;
	eax = stack_1FFFFC;
	edx = MEM32(eax + 0x44u);
	MEM32(g_esp) = MEM32(eax + 0x38u);
	ecx = MEM32(eax + 0x50u);
	MEM32(g_esp + 4u) = edx;
	MEM32(g_esp + 8u) = ecx;
	stack = eax + 8u;
	stack_1FFFFC = g_esp + 0xCu;
	ebx = point;
	ecx = stack;
	eax = stack_1FFFFC;
	f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
	t1 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	vector = g_esp;
	MEM32(g_esp + 4u) = 0u;
	MEM32(g_esp + 0x10u) = 0u;
	VectorNormalize(ecx, vector, &ignored, &ebx, p_ebp, &ignored64);
	ecx = g_esp + 0xCu;
	vector = ecx;
	VectorNormalize(ecx, vector, &ignored, &ebx, p_ebp, &ignored64);
	stack_1FFFFC = g_esp;
	stack = g_esp + 0xCu;
	ebx = stack;
	ecx = stack_1FFFFC;
	t2 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
	stack_1C = float_to_bits((float)x87_round(t2 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx)))));
	if (!(x87_round(57.29578f * x87_CIacos(0x1BF88u, x87_float(stack_1C))) < x87_float(saved_angle)))
	{
		eax = 0u;
		g_esp = g_esp + 0x18u;
		*p_eax = eax;
		return;
	}
	eax = 1u;
	g_esp = g_esp + 0x18u;
	*p_eax = eax;
}

/* Adds the vector at esi to the array of vectors at eax and writes the average of all the array's
   vectors back to esi. */
void VectorListAddAverage(uint32_t eax, uint32_t esi)
{
	uint32_t ecx = 0, edx = 0;
	uint32_t stack = 0, saved_ecx = 0;
	uint32_t t2 = 0;
	double f0 = 0, f1 = 0, f2 = 0, t1 = 0, t3 = 0, t4 = 0, t5 = 0;

	ecx = 1u;
	if ((int32_t)MEM32(eax + 0x18u) >= 1)
		MEM32(eax + 0x18u) = ecx;
	f0 = 0.0f;
	MEM32(eax + 0x18u) = 0u;
	f1 = 0.0f;
	f2 = 0.0f;
	MEM32(eax + 0x1Cu) = Vector3_x_BITS(esi);
	stack = float_to_bits((float)f2);
	MEM32(eax + MEM32(eax + 0x18u) * 3u * 4u + 0x20u) = Vector3_y_BITS(esi);
	MEM32(eax + (MEM32(eax + 0x18u) + 3u) * 3u * 4u) = Vector3_z_BITS(esi);
	edx = MEM32(eax + 0x18u) + 1u;
	ecx = edx;
	MEM32(eax + 0x18u) = edx;
	edx = ecx - 1u;
	saved_ecx = ecx;
	if ((int32_t)edx < 0)
	{
		Vector3_x(esi) = (float)x87_round(f0 / (double)(int32_t)saved_ecx);
		Vector3_y(esi) = (float)x87_round(f1 / (double)(int32_t)MEM32(eax + 0x18u));
		Vector3_z(esi) = (float)x87_round(x87_float(stack) / (double)(int32_t)MEM32(eax + 0x18u));
		return;
	}
	ecx = eax + edx * 3u * 4u + 0x20u;
	edx++;
	do
	{
		t1 = f2;
		t2 = edx;
		edx = t2 - 1u;
		ecx -= 0xCu;
		t3 = x87_round(f0 + FLOAT_AT(ecx + 8u));
		f0 = t3;
		t4 = t1;
		t5 = x87_round(f1 + FLOAT_AT(ecx + 0xCu));
		f1 = t5;
		f2 = x87_round(t4 + FLOAT_AT(ecx + 0x10u));
	} while (t2 != 1u);
	stack = float_to_bits((float)f2);
	Vector3_x(esi) = (float)x87_round(f0 / (double)(int32_t)saved_ecx);
	Vector3_y(esi) = (float)x87_round(f1 / (double)(int32_t)MEM32(eax + 0x18u));
	Vector3_z(esi) = (float)x87_round(x87_float(stack) / (double)(int32_t)MEM32(eax + 0x18u));
}

/* Returns 1 when the squared length of the vector at vector is less than the square of the float limit,
   else 0. */
uint32_t VectorSquaredLengthLessThanSquaredValue(uint32_t vector, uint32_t limit)
{
	uint32_t eax = 0, vector3 = 0, vector3_2 = 0;
	uint32_t stack = 0;
	double t1 = 0;

	vector3 = vector;
	vector3_2 = vector;
	t1 = x87_round((double)Vector3_z(vector3) * (double)Vector3_z(vector3_2));
	stack = float_to_bits((float)x87_round(t1 + x87_round(x87_round((double)Vector3_y(vector3) * (double)Vector3_y(vector3_2)) + x87_round((double)Vector3_x(vector3) * (double)Vector3_x(vector3_2)))));
	if (!(x87_round(x87_float(limit) * x87_float(limit)) > x87_float(stack)))
	{
		eax = 0u;
		return eax;
	}
	eax = 1u;
	return eax;
}

/* Builds a 3x3 orthonormal basis matrix in the output pointer by taking the difference of two vectors,
   normalizing it through VectorNormalize and crossing it with the up vector; still uncertain because
   VectorNormalize is unnamed. */
uint32_t MatrixBuildOrthonormalBasis(uint32_t ebp, uint32_t out, uint32_t eye, uint32_t target)
{
	uint32_t eax = 0, ebx = 0, ecx = 0, edx = 0, ignored = 0, target_2 = 0, vector = 0;
	uint32_t stack = 0, stack_38 = 0, stack_3C = 0, saved_out = 0;
	double f0 = 0, f1 = 0, ignored64 = 0, t1 = 0;

	g_esp = g_esp - 0x30u;
	saved_out = out;
	MEM32(g_esp) = 0u;
	MEM32(g_esp + 4u) = 0x3F800000u;
	MEM32(g_esp + 8u) = 0u;
	stack_3C = g_esp + 0x24u;
	ebx = eye;
	target_2 = target;
	eax = stack_3C;
	f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(target_2 + 4u));
	t1 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(target_2 + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(target_2));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	ecx = g_esp + 0x24u;
	vector = ecx;
	VectorNormalize(ecx, vector, &ignored, &ebx, &ebp, &ignored64);
	stack_38 = g_esp + 0x24u;
	stack = g_esp;
	stack_3C = g_esp + 0xCu;
	ebx = stack;
	ecx = stack_38;
	eax = stack_3C;
	f0 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 8u)) - x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 4u)));
	f1 = x87_round(x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx)) - x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx + 8u)));
	MEMF(eax + 8u) = (float)x87_round(x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx + 4u)) - x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx)));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax) = (float)f0;
	vector = g_esp + 0xCu;
	VectorNormalize(ecx, vector, &ignored, &ebx, &ebp, &ignored64);
	stack_38 = g_esp + 0xCu;
	stack_3C = g_esp + 0x24u;
	stack = g_esp + 0x18u;
	ebx = stack_3C;
	ecx = stack_38;
	eax = stack;
	f0 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 8u)) - x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 4u)));
	f1 = x87_round(x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx)) - x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx + 8u)));
	MEMF(eax + 8u) = (float)x87_round(x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx + 4u)) - x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx)));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax) = (float)f0;
	vector = g_esp + 0x18u;
	VectorNormalize(ecx, vector, &ignored, &ebx, &ebp, &ignored64);
	eax = saved_out;
	ecx = MEM32(g_esp + 0x18u);
	MEMF(eax) = (float)FLOAT_AT(g_esp + 0xCu);
	edx = MEM32(g_esp + 0x24u);
	MEM32(eax + 4u) = ecx;
	ecx = MEM32(g_esp + 0x10u);
	MEM32(eax + 8u) = edx;
	edx = MEM32(g_esp + 0x1Cu);
	MEM32(eax + 0xCu) = ecx;
	ecx = MEM32(g_esp + 0x28u);
	MEM32(eax + 0x10u) = edx;
	edx = MEM32(g_esp + 0x14u);
	MEM32(eax + 0x14u) = ecx;
	ecx = MEM32(g_esp + 0x20u);
	MEM32(eax + 0x18u) = edx;
	edx = MEM32(g_esp + 0x2Cu);
	MEM32(eax + 0x1Cu) = ecx;
	MEM32(eax + 0x20u) = edx;
	g_esp = g_esp + 0x30u;
	return ebp;
}

/* Resolves penetration along three axis vectors of arg3 (offsets 0, 0xC, 0x18) against a vector at
   arg1+0x14 by dotting them, comparing each magnitude to limits at arg2+0x7C/0x80/0x84, clamping the
   correction to the negatives at arg2+0x58/0x5C/0x60 scaled by arg2+0x2C*30.30303, and writing the
   summed correction to the vec3 at arg4. */
void Vector3ResolveAxisLimits(uint32_t entity, uint32_t spec, uint32_t matrix, uint32_t result)
{
	uint32_t eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, entity_spec = 0, esi = 0, speed_limit_forward = 0, speed_limit_sideways = 0, speed_limit_vertical = 0, vector3 = 0, vector3_2 = 0;
	uint32_t stack = 0, stack_8 = 0, stack_C = 0, stack_10 = 0, stack_14 = 0, stack_18 = 0, stack_1FFFF4 = 0, stack_1FFFF8 = 0, stack_1FFFFC = 0;
	double f0 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0, t11 = 0, t12 = 0, t13 = 0, t14 = 0, t15 = 0, t16 = 0, t17 = 0, t18 = 0, t19 = 0, t20 = 0, t21 = 0;

	stack_1FFFFC = entity;
	stack_1FFFF8 = spec;
	stack_1FFFF4 = matrix;
	edx = stack_1FFFF4;
	esi = edx + 0x18u;
	eax = stack_1FFFFC + 0x14u;
	stack_1FFFFC = eax;
	stack_8 = esi;
	ebx = stack_8;
	ecx = stack_1FFFFC;
	t1 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
	stack_18 = float_to_bits((float)x87_round(t1 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx)))));
	stack_8 = eax;
	stack_1FFFFC = float_to_bits((float)fabs(x87_float(stack_18)));
	ebx = stack_1FFFF4;
	ecx = stack_8;
	t2 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
	stack_10 = float_to_bits((float)x87_round(t2 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx)))));
	edi = edx + 0xCu;
	stack_C = eax;
	stack_14 = float_to_bits((float)fabs(x87_float(stack_10)));
	stack = edi;
	ebx = stack;
	ecx = stack_C;
	t3 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
	stack_8 = float_to_bits((float)x87_round(t3 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx)))));
	entity_spec = stack_1FFFF8;
	stack_C = float_to_bits((float)fabs(x87_float(stack_8)));
	vector3 = result;
	f0 = x87_round(FLOAT_AT(EntitySpec_mass(entity_spec)) * 30.30303f);
	Vector3_x_BITS(vector3) = 0u;
	Vector3_y_BITS(vector3) = 0u;
	Vector3_z_BITS(vector3) = 0u;
	stack_1FFFF8 = float_to_bits((float)f0);
	speed_limit_forward = EntitySpec_speed_limit_forward(entity_spec);
	if (x87_float(stack_1FFFFC) > FLOAT_AT(speed_limit_forward))
	{
		stack_1FFFFC = float_to_bits((float)x87_round(x87_round(FLOAT_AT(speed_limit_forward) - x87_float(stack_1FFFFC)) * x87_float(stack_1FFFF8)));
		f0 = -FLOAT_AT(EntitySpec_limit_force_forward(entity_spec));
		if (x87_float(stack_1FFFFC) < f0)
			stack_1FFFFC = float_to_bits((float)f0);
		stack = esi;
		if (!(x87_float(stack_18) >= 0.0f))
		{
			stack_1FFFFC = float_to_bits((float)-x87_float(stack_1FFFFC));
			ebx = stack;
			vector3_2 = result;
			vector3 = result;
			t4 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(stack_1FFFFC));
			t5 = x87_round(x87_round(FLOAT_AT(ebx) * x87_float(stack_1FFFFC)) + (double)Vector3_x(vector3_2));
			t6 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * x87_float(stack_1FFFFC)) + (double)Vector3_y(vector3_2));
			Vector3_z(vector3) = (float)x87_round(t4 + (double)Vector3_z(vector3_2));
			Vector3_x(vector3) = (float)t5;
			Vector3_y(vector3) = (float)t6;
		}
		else
		{
			ebx = stack;
			vector3_2 = result;
			vector3 = result;
			t7 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(stack_1FFFFC));
			t8 = x87_round(x87_round(FLOAT_AT(ebx) * x87_float(stack_1FFFFC)) + (double)Vector3_x(vector3_2));
			t9 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * x87_float(stack_1FFFFC)) + (double)Vector3_y(vector3_2));
			Vector3_z(vector3) = (float)x87_round(t7 + (double)Vector3_z(vector3_2));
			Vector3_x(vector3) = (float)t8;
			Vector3_y(vector3) = (float)t9;
		}
	}
	speed_limit_sideways = EntitySpec_speed_limit_sideways(entity_spec);
	if (x87_float(stack_14) > FLOAT_AT(speed_limit_sideways))
	{
		stack_1FFFFC = float_to_bits((float)x87_round(x87_round(FLOAT_AT(speed_limit_sideways) - x87_float(stack_14)) * x87_float(stack_1FFFF8)));
		f0 = -FLOAT_AT(EntitySpec_limit_force_sideways(entity_spec));
		if (x87_float(stack_1FFFFC) < f0)
			stack_1FFFFC = float_to_bits((float)f0);
		if (!(x87_float(stack_10) >= 0.0f))
		{
			stack_1FFFFC = float_to_bits((float)-x87_float(stack_1FFFFC));
			ebx = stack_1FFFF4;
			vector3_2 = result;
			vector3 = result;
			t10 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(stack_1FFFFC));
			t11 = x87_round(x87_round(FLOAT_AT(ebx) * x87_float(stack_1FFFFC)) + (double)Vector3_x(vector3_2));
			t12 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * x87_float(stack_1FFFFC)) + (double)Vector3_y(vector3_2));
			Vector3_z(vector3) = (float)x87_round(t10 + (double)Vector3_z(vector3_2));
			Vector3_x(vector3) = (float)t11;
			Vector3_y(vector3) = (float)t12;
		}
		else
		{
			ebx = stack_1FFFF4;
			vector3_2 = result;
			vector3 = result;
			t13 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(stack_1FFFFC));
			t14 = x87_round(x87_round(FLOAT_AT(ebx) * x87_float(stack_1FFFFC)) + (double)Vector3_x(vector3_2));
			t15 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * x87_float(stack_1FFFFC)) + (double)Vector3_y(vector3_2));
			Vector3_z(vector3) = (float)x87_round(t13 + (double)Vector3_z(vector3_2));
			Vector3_x(vector3) = (float)t14;
			Vector3_y(vector3) = (float)t15;
		}
	}
	speed_limit_vertical = EntitySpec_speed_limit_vertical(entity_spec);
	if (!(x87_float(stack_C) > FLOAT_AT(speed_limit_vertical)))
		return;
	stack_1FFFFC = float_to_bits((float)x87_round(x87_round(FLOAT_AT(speed_limit_vertical) - x87_float(stack_C)) * x87_float(stack_1FFFF8)));
	f0 = -FLOAT_AT(EntitySpec_limit_force_vertical(entity_spec));
	if (x87_float(stack_1FFFFC) < f0)
		stack_1FFFFC = float_to_bits((float)f0);
	if (!(x87_float(stack_8) >= 0.0f))
	{
		f0 = x87_float(stack_1FFFFC);
		stack_1FFFFC = edi;
		stack_1FFFF4 = float_to_bits((float)-f0);
		ebx = stack_1FFFFC;
		vector3_2 = result;
		vector3 = result;
		t16 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(stack_1FFFF4));
		t17 = x87_round(x87_round(FLOAT_AT(ebx) * x87_float(stack_1FFFF4)) + (double)Vector3_x(vector3_2));
		t18 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * x87_float(stack_1FFFF4)) + (double)Vector3_y(vector3_2));
		Vector3_z(vector3) = (float)x87_round(t16 + (double)Vector3_z(vector3_2));
		Vector3_x(vector3) = (float)t17;
		Vector3_y(vector3) = (float)t18;
		return;
	}
	stack_1FFFF4 = edi;
	ebx = stack_1FFFF4;
	vector3_2 = result;
	vector3 = result;
	t19 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(stack_1FFFFC));
	t20 = x87_round(x87_round(FLOAT_AT(ebx) * x87_float(stack_1FFFFC)) + (double)Vector3_x(vector3_2));
	t21 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * x87_float(stack_1FFFFC)) + (double)Vector3_y(vector3_2));
	Vector3_z(vector3) = (float)x87_round(t19 + (double)Vector3_z(vector3_2));
	Vector3_x(vector3) = (float)t20;
	Vector3_y(vector3) = (float)t21;
}

/* Returns half the distance between the two 3D points at points and points+0xC. */
double VectorHalfDistance(uint32_t points)
{
	uint32_t ebx = 0, vector3 = 0;
	uint32_t stack = 0, stack_8 = 0;
	double f0 = 0, f1 = 0, f2 = 0;

	stack_8 = points + 0xCu;
	ebx = stack_8;
	vector3 = points;
	f0 = x87_round(FLOAT_AT(ebx) - (double)Vector3_x(vector3));
	f1 = x87_round(FLOAT_AT(ebx + 4u) - (double)Vector3_y(vector3));
	f2 = x87_round(FLOAT_AT(ebx + 8u) - (double)Vector3_z(vector3));
	stack = float_to_bits((float)x87_round(sqrt(x87_round(x87_round(f0 * f0) + x87_round(x87_round(f1 * f1) + x87_round(f2 * f2))))));
	f0 = x87_round(x87_float(stack) * 0.5);
	return f0;
}

/* Returns 1 when any of the three floats at a differs from the matching float at b by more than 0.04,
   else 0. */
uint32_t VectorDiffersBeyondTolerance(uint32_t a, uint32_t b)
{
	uint32_t eax = 0, vector3 = 0, vector3_2 = 0;

	vector3 = a;
	vector3_2 = b;
	if (fabs(x87_round((double)Vector3_x(vector3) - (double)Vector3_x(vector3_2))) > 0.04f || fabs(x87_round((double)Vector3_y(vector3) - (double)Vector3_y(vector3_2))) > 0.04f || fabs(x87_round((double)Vector3_z(vector3) - (double)Vector3_z(vector3_2))) > 0.04f)
	{
		eax = 1u;
		return eax;
	}
	eax = 0u;
	return eax;
}

/* Copies a 3-float vector from arg1 to arg0 and returns the third word of the source. */
void Vector3Copy(uint32_t out, uint32_t vector)
{
	uint32_t vector3 = 0, vector3_2 = 0;

	vector3 = vector;
	vector3_2 = out;
	Vector3_x_BITS(vector3_2) = Vector3_x_BITS(vector3);
	Vector3_y_BITS(vector3_2) = Vector3_y_BITS(vector3);
	Vector3_z_BITS(vector3_2) = Vector3_z_BITS(vector3);
}

/* Stores a float at offset 0 and the two raw arguments at offsets 4 and 8 of a 12-byte vector. */
void Vector3Set(uint32_t out, uint32_t x, uint32_t y, uint32_t z)
{
	uint32_t vector3 = 0;

	vector3 = out;
	Vector3_x(vector3) = (float)x87_float(x);
	Vector3_y_BITS(vector3) = y;
	Vector3_z_BITS(vector3) = z;
}

/* Stores a float at offset 0 and the three raw arguments at offsets 4, 8 and 0xC of a 16-byte vector. */
void Vector4Set(uint32_t out, uint32_t x, uint32_t y, uint32_t z, uint32_t w)
{
	uint32_t vector4 = 0;

	vector4 = out;
	Vector4_x(vector4) = (float)x87_float(x);
	Vector4_y_BITS(vector4) = y;
	Vector4_z_BITS(vector4) = z;
	Vector4_w_BITS(vector4) = w;
}

/* Copies two words from arg1 to arg0 and returns the second word and the destination through the output
   pointers. */
uint32_t Vector2Copy(uint32_t out, uint32_t vector)
{
	uint32_t vector2 = 0, vector2_2 = 0, y = 0;

	vector2 = vector;
	vector2_2 = out;
	Vector2_x_BITS(vector2_2) = Vector2_x_BITS(vector2);
	y = Vector2_y_BITS(vector2);
	Vector2_y_BITS(vector2_2) = y;
	return y;
}

/* Returns the dot product of the 3-float vectors at arg0 and arg1. */
double Vector3Dot(uint32_t a, uint32_t b)
{
	double f0 = 0;

	f0 = x87_round(x87_round(x87_round((double)Vector3_z(a) * (double)Vector3_z(b)) + x87_round((double)Vector3_y(a) * (double)Vector3_y(b))) + x87_round((double)Vector3_x(a) * (double)Vector3_x(b)));
	return f0;
}

/* Writes the cross product of the 3-float vectors arg1 and arg2 into arg0. */
void Vector3Cross(uint32_t out, uint32_t a, uint32_t b)
{
	uint32_t vector3 = 0, vector3_2 = 0, vector3_3 = 0;

	vector3 = b;
	vector3_2 = a;
	vector3_3 = out;
	Vector3_x(vector3_3) = (float)x87_round(x87_round((double)Vector3_z(vector3) * (double)Vector3_y(vector3_2)) - x87_round((double)Vector3_z(vector3_2) * (double)Vector3_y(vector3)));
	Vector3_y(vector3_3) = (float)x87_round(x87_round((double)Vector3_z(vector3_2) * (double)Vector3_x(vector3)) - x87_round((double)Vector3_z(vector3) * (double)Vector3_x(vector3_2)));
	Vector3_z(vector3_3) = (float)x87_round(x87_round((double)Vector3_x(vector3_2) * (double)Vector3_y(vector3)) - x87_round((double)Vector3_x(vector3) * (double)Vector3_y(vector3_2)));
}

/* Adds two 3D vectors and stores the sum in the destination vector. */
void Vector3Add(uint32_t out, uint32_t a, uint32_t b)
{
	uint32_t vector3 = 0, vector3_2 = 0, vector3_3 = 0;

	vector3 = a;
	vector3_2 = b;
	vector3_3 = out;
	Vector3_x(vector3_3) = (float)x87_round((double)Vector3_x(vector3) + (double)Vector3_x(vector3_2));
	Vector3_y(vector3_3) = (float)x87_round((double)Vector3_y(vector3) + (double)Vector3_y(vector3_2));
	Vector3_z(vector3_3) = (float)x87_round((double)Vector3_z(vector3) + (double)Vector3_z(vector3_2));
}

/* Subtracts the second 3D vector from the first and stores the difference in the destination vector. */
void Vector3Subtract(uint32_t out, uint32_t a, uint32_t b)
{
	uint32_t vector3 = 0, vector3_2 = 0, vector3_3 = 0;

	vector3 = a;
	vector3_2 = b;
	vector3_3 = out;
	Vector3_x(vector3_3) = (float)x87_round((double)Vector3_x(vector3) - (double)Vector3_x(vector3_2));
	Vector3_y(vector3_3) = (float)x87_round((double)Vector3_y(vector3) - (double)Vector3_y(vector3_2));
	Vector3_z(vector3_3) = (float)x87_round((double)Vector3_z(vector3) - (double)Vector3_z(vector3_2));
}

/* Multiplies a 3D vector by a scalar and stores the result in the destination vector. */
void Vector3Scale(uint32_t out, uint32_t vector, uint32_t scale)
{
	uint32_t vector3 = 0, vector3_2 = 0;

	vector3 = vector;
	vector3_2 = out;
	Vector3_x(vector3_2) = (float)x87_round(x87_float(scale) * (double)Vector3_x(vector3));
	Vector3_y(vector3_2) = (float)x87_round(x87_float(scale) * (double)Vector3_y(vector3));
	Vector3_z(vector3_2) = (float)x87_round(x87_float(scale) * (double)Vector3_z(vector3));
}

/* Adds a scaled 3D vector to another 3D vector and stores the result in the destination vector. */
void Vector3AddScaled(uint32_t out, uint32_t base, uint32_t vector, uint32_t scale)
{
	uint32_t vector3 = 0, vector3_2 = 0, vector3_3 = 0;

	vector3 = vector;
	vector3_2 = base;
	vector3_3 = out;
	Vector3_x(vector3_3) = (float)x87_round(x87_round(x87_float(scale) * (double)Vector3_x(vector3)) + (double)Vector3_x(vector3_2));
	Vector3_y(vector3_3) = (float)x87_round(x87_round(x87_float(scale) * (double)Vector3_y(vector3)) + (double)Vector3_y(vector3_2));
	Vector3_z(vector3_3) = (float)x87_round(x87_round(x87_float(scale) * (double)Vector3_z(vector3)) + (double)Vector3_z(vector3_2));
}

/* Clamps each component of the 3-float vector arg0 between the minimum arg1 and the maximum arg2. */
uint32_t Vector3Clamp(uint32_t eax, uint32_t vector, uint32_t minimum, uint32_t maximum)
{
	uint32_t minimum_2 = 0, vector3 = 0, z_2 = 0;
	double f0 = 0, z = 0, t1 = 0;

	vector3 = vector;
	if (!((double)Vector3_x(vector3) < x87_float(minimum)))
	{
		if (!((double)Vector3_x(vector3) > x87_float(maximum)))
			f0 = (double)Vector3_x(vector3);
		else
			f0 = x87_float(maximum);
	}
	else
		f0 = x87_float(minimum);
	Vector3_x(vector3) = (float)f0;
	if (!((double)Vector3_y(vector3) < x87_float(minimum)))
	{
		if (!((double)Vector3_y(vector3) > x87_float(maximum)))
			f0 = (double)Vector3_y(vector3);
		else
			f0 = x87_float(maximum);
	}
	else
		f0 = x87_float(minimum);
	Vector3_y(vector3) = (float)f0;
	if ((double)Vector3_z(vector3) < x87_float(minimum))
	{
		minimum_2 = minimum;
		Vector3_z_BITS(vector3) = minimum_2;
		return minimum_2;
	}
	z = (double)Vector3_z(vector3);
	t1 = x87_float(maximum);
	eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(z, t1, 0u);
	if (!(z > t1))
	{
		z_2 = Vector3_z_BITS(vector3);
		Vector3_z_BITS(vector3) = z_2;
		return z_2;
	}
	Vector3_z_BITS(vector3) = maximum;
	return eax;
}

/* Writes into arg0 the 4x4 matrix product of the 4x4 matrices arg1 and arg2, each of the sixteen
   elements being the sum of four products of their terms. */
uint32_t Matrix4x4MultiplyInto(uint32_t out, uint32_t a, uint32_t b)
{
	uint32_t matrix4x4 = 0, matrix4x4_2 = 0, matrix4x4_3 = 0;

	matrix4x4 = b;
	matrix4x4_2 = a;
	matrix4x4_3 = out;
	Matrix4x4_xx(matrix4x4_3) = (float)x87_round(x87_round(x87_round(x87_round((double)Matrix4x4_zx(matrix4x4) * (double)Matrix4x4_xz(matrix4x4_2)) + x87_round((double)Matrix4x4_xy(matrix4x4_2) * (double)Matrix4x4_yx(matrix4x4))) + x87_round((double)Matrix4x4_xx(matrix4x4_2) * (double)Matrix4x4_xx(matrix4x4))) + x87_round((double)Matrix4x4_xw(matrix4x4_2) * (double)Matrix4x4_translation_x(matrix4x4)));
	Matrix4x4_xy(matrix4x4_3) = (float)x87_round(x87_round(x87_round(x87_round((double)Matrix4x4_zy(matrix4x4) * (double)Matrix4x4_xz(matrix4x4_2)) + x87_round((double)Matrix4x4_xx(matrix4x4_2) * (double)Matrix4x4_xy(matrix4x4))) + x87_round((double)Matrix4x4_xy(matrix4x4_2) * (double)Matrix4x4_yy(matrix4x4))) + x87_round((double)Matrix4x4_translation_y(matrix4x4) * (double)Matrix4x4_xw(matrix4x4_2)));
	Matrix4x4_xz(matrix4x4_3) = (float)x87_round(x87_round(x87_round(x87_round((double)Matrix4x4_zz(matrix4x4) * (double)Matrix4x4_xz(matrix4x4_2)) + x87_round((double)Matrix4x4_xz(matrix4x4) * (double)Matrix4x4_xx(matrix4x4_2))) + x87_round((double)Matrix4x4_xy(matrix4x4_2) * (double)Matrix4x4_yz(matrix4x4))) + x87_round((double)Matrix4x4_translation_z(matrix4x4) * (double)Matrix4x4_xw(matrix4x4_2)));
	Matrix4x4_xw(matrix4x4_3) = (float)x87_round(x87_round(x87_round(x87_round((double)Matrix4x4_xy(matrix4x4_2) * (double)Matrix4x4_yw(matrix4x4)) + x87_round((double)Matrix4x4_xw(matrix4x4_2) * (double)Matrix4x4_translation_w(matrix4x4))) + x87_round((double)Matrix4x4_zw(matrix4x4) * (double)Matrix4x4_xz(matrix4x4_2))) + x87_round((double)Matrix4x4_xw(matrix4x4) * (double)Matrix4x4_xx(matrix4x4_2)));
	Matrix4x4_yx(matrix4x4_3) = (float)x87_round(x87_round(x87_round(x87_round((double)Matrix4x4_yy(matrix4x4_2) * (double)Matrix4x4_yx(matrix4x4)) + x87_round((double)Matrix4x4_zx(matrix4x4) * (double)Matrix4x4_yz(matrix4x4_2))) + x87_round((double)Matrix4x4_yw(matrix4x4_2) * (double)Matrix4x4_translation_x(matrix4x4))) + x87_round((double)Matrix4x4_yx(matrix4x4_2) * (double)Matrix4x4_xx(matrix4x4)));
	Matrix4x4_yy(matrix4x4_3) = (float)x87_round(x87_round(x87_round(x87_round((double)Matrix4x4_yx(matrix4x4_2) * (double)Matrix4x4_xy(matrix4x4)) + x87_round((double)Matrix4x4_yy(matrix4x4) * (double)Matrix4x4_yy(matrix4x4_2))) + x87_round((double)Matrix4x4_zy(matrix4x4) * (double)Matrix4x4_yz(matrix4x4_2))) + x87_round((double)Matrix4x4_translation_y(matrix4x4) * (double)Matrix4x4_yw(matrix4x4_2)));
	Matrix4x4_yz(matrix4x4_3) = (float)x87_round(x87_round(x87_round(x87_round((double)Matrix4x4_yy(matrix4x4_2) * (double)Matrix4x4_yz(matrix4x4)) + x87_round((double)Matrix4x4_zz(matrix4x4) * (double)Matrix4x4_yz(matrix4x4_2))) + x87_round((double)Matrix4x4_translation_z(matrix4x4) * (double)Matrix4x4_yw(matrix4x4_2))) + x87_round((double)Matrix4x4_yx(matrix4x4_2) * (double)Matrix4x4_xz(matrix4x4)));
	Matrix4x4_yw(matrix4x4_3) = (float)x87_round(x87_round(x87_round(x87_round((double)Matrix4x4_yx(matrix4x4_2) * (double)Matrix4x4_xw(matrix4x4)) + x87_round((double)Matrix4x4_yw(matrix4x4_2) * (double)Matrix4x4_translation_w(matrix4x4))) + x87_round((double)Matrix4x4_yz(matrix4x4_2) * (double)Matrix4x4_zw(matrix4x4))) + x87_round((double)Matrix4x4_yy(matrix4x4_2) * (double)Matrix4x4_yw(matrix4x4)));
	Matrix4x4_zx(matrix4x4_3) = (float)x87_round(x87_round(x87_round(x87_round((double)Matrix4x4_zy(matrix4x4_2) * (double)Matrix4x4_yx(matrix4x4)) + x87_round((double)Matrix4x4_zx(matrix4x4) * (double)Matrix4x4_zz(matrix4x4_2))) + x87_round((double)Matrix4x4_zw(matrix4x4_2) * (double)Matrix4x4_translation_x(matrix4x4))) + x87_round((double)Matrix4x4_zx(matrix4x4_2) * (double)Matrix4x4_xx(matrix4x4)));
	Matrix4x4_zy(matrix4x4_3) = (float)x87_round(x87_round(x87_round(x87_round((double)Matrix4x4_zx(matrix4x4_2) * (double)Matrix4x4_xy(matrix4x4)) + x87_round((double)Matrix4x4_yy(matrix4x4) * (double)Matrix4x4_zy(matrix4x4_2))) + x87_round((double)Matrix4x4_translation_y(matrix4x4) * (double)Matrix4x4_zw(matrix4x4_2))) + x87_round((double)Matrix4x4_zy(matrix4x4) * (double)Matrix4x4_zz(matrix4x4_2)));
	Matrix4x4_zz(matrix4x4_3) = (float)x87_round(x87_round(x87_round(x87_round((double)Matrix4x4_zy(matrix4x4_2) * (double)Matrix4x4_yz(matrix4x4)) + x87_round((double)Matrix4x4_translation_z(matrix4x4) * (double)Matrix4x4_zw(matrix4x4_2))) + x87_round((double)Matrix4x4_zz(matrix4x4) * (double)Matrix4x4_zz(matrix4x4_2))) + x87_round((double)Matrix4x4_zx(matrix4x4_2) * (double)Matrix4x4_xz(matrix4x4)));
	Matrix4x4_zw(matrix4x4_3) = (float)x87_round(x87_round(x87_round(x87_round((double)Matrix4x4_zx(matrix4x4_2) * (double)Matrix4x4_xw(matrix4x4)) + x87_round((double)Matrix4x4_zw(matrix4x4_2) * (double)Matrix4x4_translation_w(matrix4x4))) + x87_round((double)Matrix4x4_zz(matrix4x4_2) * (double)Matrix4x4_zw(matrix4x4))) + x87_round((double)Matrix4x4_zy(matrix4x4_2) * (double)Matrix4x4_yw(matrix4x4)));
	Matrix4x4_translation_x(matrix4x4_3) = (float)x87_round(x87_round(x87_round(x87_round((double)Matrix4x4_translation_y(matrix4x4_2) * (double)Matrix4x4_yx(matrix4x4)) + x87_round((double)Matrix4x4_zx(matrix4x4) * (double)Matrix4x4_translation_z(matrix4x4_2))) + x87_round((double)Matrix4x4_translation_w(matrix4x4_2) * (double)Matrix4x4_translation_x(matrix4x4))) + x87_round((double)Matrix4x4_translation_x(matrix4x4_2) * (double)Matrix4x4_xx(matrix4x4)));
	Matrix4x4_translation_y(matrix4x4_3) = (float)x87_round(x87_round(x87_round(x87_round((double)Matrix4x4_translation_x(matrix4x4_2) * (double)Matrix4x4_xy(matrix4x4)) + x87_round((double)Matrix4x4_yy(matrix4x4) * (double)Matrix4x4_translation_y(matrix4x4_2))) + x87_round((double)Matrix4x4_translation_y(matrix4x4) * (double)Matrix4x4_translation_w(matrix4x4_2))) + x87_round((double)Matrix4x4_zy(matrix4x4) * (double)Matrix4x4_translation_z(matrix4x4_2)));
	Matrix4x4_translation_z(matrix4x4_3) = (float)x87_round(x87_round(x87_round(x87_round((double)Matrix4x4_translation_y(matrix4x4_2) * (double)Matrix4x4_yz(matrix4x4)) + x87_round((double)Matrix4x4_translation_z(matrix4x4) * (double)Matrix4x4_translation_w(matrix4x4_2))) + x87_round((double)Matrix4x4_zz(matrix4x4) * (double)Matrix4x4_translation_z(matrix4x4_2))) + x87_round((double)Matrix4x4_translation_x(matrix4x4_2) * (double)Matrix4x4_xz(matrix4x4)));
	Matrix4x4_translation_w(matrix4x4_3) = (float)x87_round(x87_round(x87_round(x87_round((double)Matrix4x4_translation_x(matrix4x4_2) * (double)Matrix4x4_xw(matrix4x4)) + x87_round((double)Matrix4x4_translation_w(matrix4x4_2) * (double)Matrix4x4_translation_w(matrix4x4))) + x87_round((double)Matrix4x4_translation_z(matrix4x4_2) * (double)Matrix4x4_zw(matrix4x4))) + x87_round((double)Matrix4x4_translation_y(matrix4x4_2) * (double)Matrix4x4_yw(matrix4x4)));
	return matrix4x4_2;
}

/* Multiplies the two affine 4x4 matrices arg1 and arg2 and writes the result into arg0 with the last
   column set to (0,0,0,1). */
void Matrix4MultiplyAffine(uint32_t out, uint32_t a, uint32_t b)
{
	uint32_t matrix4x4 = 0, matrix4x4_2 = 0, matrix4x4_3 = 0;
	double f0 = 0, f1 = 0;

	matrix4x4 = a;
	matrix4x4_2 = b;
	matrix4x4_3 = out;
	Matrix4x4_xx(matrix4x4_3) = (float)x87_round(x87_round(x87_round((double)Matrix4x4_xy(matrix4x4) * (double)Matrix4x4_yx(matrix4x4_2)) + x87_round((double)Matrix4x4_xx(matrix4x4) * (double)Matrix4x4_xx(matrix4x4_2))) + x87_round((double)Matrix4x4_xz(matrix4x4) * (double)Matrix4x4_zx(matrix4x4_2)));
	Matrix4x4_xy(matrix4x4_3) = (float)x87_round(x87_round(x87_round((double)Matrix4x4_xy(matrix4x4) * (double)Matrix4x4_yy(matrix4x4_2)) + x87_round((double)Matrix4x4_xy(matrix4x4_2) * (double)Matrix4x4_xx(matrix4x4))) + x87_round((double)Matrix4x4_zy(matrix4x4_2) * (double)Matrix4x4_xz(matrix4x4)));
	f0 = x87_round(x87_round((double)Matrix4x4_xy(matrix4x4) * (double)Matrix4x4_yz(matrix4x4_2)) + x87_round((double)Matrix4x4_xz(matrix4x4_2) * (double)Matrix4x4_xx(matrix4x4)));
	f1 = x87_round((double)Matrix4x4_zz(matrix4x4_2) * (double)Matrix4x4_xz(matrix4x4));
	Matrix4x4_xw_BITS(matrix4x4_3) = 0u;
	Matrix4x4_xz(matrix4x4_3) = (float)x87_round(f0 + f1);
	Matrix4x4_yx(matrix4x4_3) = (float)x87_round(x87_round(x87_round((double)Matrix4x4_yx(matrix4x4) * (double)Matrix4x4_xx(matrix4x4_2)) + x87_round((double)Matrix4x4_yz(matrix4x4) * (double)Matrix4x4_zx(matrix4x4_2))) + x87_round((double)Matrix4x4_yy(matrix4x4) * (double)Matrix4x4_yx(matrix4x4_2)));
	Matrix4x4_yy(matrix4x4_3) = (float)x87_round(x87_round(x87_round((double)Matrix4x4_zy(matrix4x4_2) * (double)Matrix4x4_yz(matrix4x4)) + x87_round((double)Matrix4x4_yy(matrix4x4_2) * (double)Matrix4x4_yy(matrix4x4))) + x87_round((double)Matrix4x4_xy(matrix4x4_2) * (double)Matrix4x4_yx(matrix4x4)));
	f0 = x87_round(x87_round((double)Matrix4x4_zz(matrix4x4_2) * (double)Matrix4x4_yz(matrix4x4)) + x87_round((double)Matrix4x4_yz(matrix4x4_2) * (double)Matrix4x4_yy(matrix4x4)));
	f1 = x87_round((double)Matrix4x4_xz(matrix4x4_2) * (double)Matrix4x4_yx(matrix4x4));
	Matrix4x4_yw_BITS(matrix4x4_3) = 0u;
	Matrix4x4_yz(matrix4x4_3) = (float)x87_round(f0 + f1);
	Matrix4x4_zx(matrix4x4_3) = (float)x87_round(x87_round(x87_round((double)Matrix4x4_zx(matrix4x4) * (double)Matrix4x4_xx(matrix4x4_2)) + x87_round((double)Matrix4x4_zz(matrix4x4) * (double)Matrix4x4_zx(matrix4x4_2))) + x87_round((double)Matrix4x4_zy(matrix4x4) * (double)Matrix4x4_yx(matrix4x4_2)));
	Matrix4x4_zy(matrix4x4_3) = (float)x87_round(x87_round(x87_round((double)Matrix4x4_zy(matrix4x4_2) * (double)Matrix4x4_zz(matrix4x4)) + x87_round((double)Matrix4x4_yy(matrix4x4_2) * (double)Matrix4x4_zy(matrix4x4))) + x87_round((double)Matrix4x4_xy(matrix4x4_2) * (double)Matrix4x4_zx(matrix4x4)));
	f0 = x87_round(x87_round((double)Matrix4x4_zz(matrix4x4_2) * (double)Matrix4x4_zz(matrix4x4)) + x87_round((double)Matrix4x4_yz(matrix4x4_2) * (double)Matrix4x4_zy(matrix4x4)));
	f1 = x87_round((double)Matrix4x4_xz(matrix4x4_2) * (double)Matrix4x4_zx(matrix4x4));
	Matrix4x4_zw_BITS(matrix4x4_3) = 0u;
	Matrix4x4_zz(matrix4x4_3) = (float)x87_round(f0 + f1);
	Matrix4x4_translation_x(matrix4x4_3) = (float)x87_round(x87_round(x87_round(x87_round((double)Matrix4x4_translation_x(matrix4x4) * (double)Matrix4x4_xx(matrix4x4_2)) + x87_round((double)Matrix4x4_translation_z(matrix4x4) * (double)Matrix4x4_zx(matrix4x4_2))) + x87_round((double)Matrix4x4_translation_y(matrix4x4) * (double)Matrix4x4_yx(matrix4x4_2))) + (double)Matrix4x4_translation_x(matrix4x4_2));
	Matrix4x4_translation_y(matrix4x4_3) = (float)x87_round(x87_round(x87_round(x87_round((double)Matrix4x4_zy(matrix4x4_2) * (double)Matrix4x4_translation_z(matrix4x4)) + x87_round((double)Matrix4x4_yy(matrix4x4_2) * (double)Matrix4x4_translation_y(matrix4x4))) + x87_round((double)Matrix4x4_xy(matrix4x4_2) * (double)Matrix4x4_translation_x(matrix4x4))) + (double)Matrix4x4_translation_y(matrix4x4_2));
	f0 = x87_round(x87_round(x87_round(x87_round((double)Matrix4x4_zz(matrix4x4_2) * (double)Matrix4x4_translation_z(matrix4x4)) + x87_round((double)Matrix4x4_yz(matrix4x4_2) * (double)Matrix4x4_translation_y(matrix4x4))) + x87_round((double)Matrix4x4_xz(matrix4x4_2) * (double)Matrix4x4_translation_x(matrix4x4))) + (double)Matrix4x4_translation_z(matrix4x4_2));
	Matrix4x4_translation_w_BITS(matrix4x4_3) = 0x3F800000u;
	Matrix4x4_translation_z(matrix4x4_3) = (float)f0;
}

/* Computes the same 4x4 matrix product as Matrix4x4MultiplyInto but stores the result transposed; called
   by RenderCachedObjectGeometry and WaterDraw. */
void Matrix4x4MultiplyTransposed(uint32_t out, uint32_t a, uint32_t b)
{
	uint32_t matrix4x4 = 0, matrix4x4_2 = 0, matrix4x4_3 = 0;

	matrix4x4 = b;
	matrix4x4_2 = a;
	matrix4x4_3 = out;
	Matrix4x4_xx(matrix4x4_3) = (float)x87_round(x87_round(x87_round(x87_round((double)Matrix4x4_zx(matrix4x4) * (double)Matrix4x4_xz(matrix4x4_2)) + x87_round((double)Matrix4x4_xy(matrix4x4_2) * (double)Matrix4x4_yx(matrix4x4))) + x87_round((double)Matrix4x4_xx(matrix4x4_2) * (double)Matrix4x4_xx(matrix4x4))) + x87_round((double)Matrix4x4_xw(matrix4x4_2) * (double)Matrix4x4_translation_x(matrix4x4)));
	Matrix4x4_yx(matrix4x4_3) = (float)x87_round(x87_round(x87_round(x87_round((double)Matrix4x4_zy(matrix4x4) * (double)Matrix4x4_xz(matrix4x4_2)) + x87_round((double)Matrix4x4_xx(matrix4x4_2) * (double)Matrix4x4_xy(matrix4x4))) + x87_round((double)Matrix4x4_xy(matrix4x4_2) * (double)Matrix4x4_yy(matrix4x4))) + x87_round((double)Matrix4x4_translation_y(matrix4x4) * (double)Matrix4x4_xw(matrix4x4_2)));
	Matrix4x4_zx(matrix4x4_3) = (float)x87_round(x87_round(x87_round(x87_round((double)Matrix4x4_zz(matrix4x4) * (double)Matrix4x4_xz(matrix4x4_2)) + x87_round((double)Matrix4x4_xz(matrix4x4) * (double)Matrix4x4_xx(matrix4x4_2))) + x87_round((double)Matrix4x4_xy(matrix4x4_2) * (double)Matrix4x4_yz(matrix4x4))) + x87_round((double)Matrix4x4_translation_z(matrix4x4) * (double)Matrix4x4_xw(matrix4x4_2)));
	Matrix4x4_translation_x(matrix4x4_3) = (float)x87_round(x87_round(x87_round(x87_round((double)Matrix4x4_xy(matrix4x4_2) * (double)Matrix4x4_yw(matrix4x4)) + x87_round((double)Matrix4x4_xw(matrix4x4_2) * (double)Matrix4x4_translation_w(matrix4x4))) + x87_round((double)Matrix4x4_zw(matrix4x4) * (double)Matrix4x4_xz(matrix4x4_2))) + x87_round((double)Matrix4x4_xw(matrix4x4) * (double)Matrix4x4_xx(matrix4x4_2)));
	Matrix4x4_xy(matrix4x4_3) = (float)x87_round(x87_round(x87_round(x87_round((double)Matrix4x4_yy(matrix4x4_2) * (double)Matrix4x4_yx(matrix4x4)) + x87_round((double)Matrix4x4_zx(matrix4x4) * (double)Matrix4x4_yz(matrix4x4_2))) + x87_round((double)Matrix4x4_yw(matrix4x4_2) * (double)Matrix4x4_translation_x(matrix4x4))) + x87_round((double)Matrix4x4_yx(matrix4x4_2) * (double)Matrix4x4_xx(matrix4x4)));
	Matrix4x4_yy(matrix4x4_3) = (float)x87_round(x87_round(x87_round(x87_round((double)Matrix4x4_yx(matrix4x4_2) * (double)Matrix4x4_xy(matrix4x4)) + x87_round((double)Matrix4x4_yy(matrix4x4) * (double)Matrix4x4_yy(matrix4x4_2))) + x87_round((double)Matrix4x4_zy(matrix4x4) * (double)Matrix4x4_yz(matrix4x4_2))) + x87_round((double)Matrix4x4_translation_y(matrix4x4) * (double)Matrix4x4_yw(matrix4x4_2)));
	Matrix4x4_zy(matrix4x4_3) = (float)x87_round(x87_round(x87_round(x87_round((double)Matrix4x4_yy(matrix4x4_2) * (double)Matrix4x4_yz(matrix4x4)) + x87_round((double)Matrix4x4_zz(matrix4x4) * (double)Matrix4x4_yz(matrix4x4_2))) + x87_round((double)Matrix4x4_translation_z(matrix4x4) * (double)Matrix4x4_yw(matrix4x4_2))) + x87_round((double)Matrix4x4_yx(matrix4x4_2) * (double)Matrix4x4_xz(matrix4x4)));
	Matrix4x4_translation_y(matrix4x4_3) = (float)x87_round(x87_round(x87_round(x87_round((double)Matrix4x4_yx(matrix4x4_2) * (double)Matrix4x4_xw(matrix4x4)) + x87_round((double)Matrix4x4_yw(matrix4x4_2) * (double)Matrix4x4_translation_w(matrix4x4))) + x87_round((double)Matrix4x4_yz(matrix4x4_2) * (double)Matrix4x4_zw(matrix4x4))) + x87_round((double)Matrix4x4_yy(matrix4x4_2) * (double)Matrix4x4_yw(matrix4x4)));
	Matrix4x4_xz(matrix4x4_3) = (float)x87_round(x87_round(x87_round(x87_round((double)Matrix4x4_zy(matrix4x4_2) * (double)Matrix4x4_yx(matrix4x4)) + x87_round((double)Matrix4x4_zx(matrix4x4) * (double)Matrix4x4_zz(matrix4x4_2))) + x87_round((double)Matrix4x4_zw(matrix4x4_2) * (double)Matrix4x4_translation_x(matrix4x4))) + x87_round((double)Matrix4x4_zx(matrix4x4_2) * (double)Matrix4x4_xx(matrix4x4)));
	Matrix4x4_yz(matrix4x4_3) = (float)x87_round(x87_round(x87_round(x87_round((double)Matrix4x4_zx(matrix4x4_2) * (double)Matrix4x4_xy(matrix4x4)) + x87_round((double)Matrix4x4_yy(matrix4x4) * (double)Matrix4x4_zy(matrix4x4_2))) + x87_round((double)Matrix4x4_translation_y(matrix4x4) * (double)Matrix4x4_zw(matrix4x4_2))) + x87_round((double)Matrix4x4_zy(matrix4x4) * (double)Matrix4x4_zz(matrix4x4_2)));
	Matrix4x4_zz(matrix4x4_3) = (float)x87_round(x87_round(x87_round(x87_round((double)Matrix4x4_zy(matrix4x4_2) * (double)Matrix4x4_yz(matrix4x4)) + x87_round((double)Matrix4x4_translation_z(matrix4x4) * (double)Matrix4x4_zw(matrix4x4_2))) + x87_round((double)Matrix4x4_zz(matrix4x4) * (double)Matrix4x4_zz(matrix4x4_2))) + x87_round((double)Matrix4x4_zx(matrix4x4_2) * (double)Matrix4x4_xz(matrix4x4)));
	Matrix4x4_translation_z(matrix4x4_3) = (float)x87_round(x87_round(x87_round(x87_round((double)Matrix4x4_zx(matrix4x4_2) * (double)Matrix4x4_xw(matrix4x4)) + x87_round((double)Matrix4x4_zw(matrix4x4_2) * (double)Matrix4x4_translation_w(matrix4x4))) + x87_round((double)Matrix4x4_zz(matrix4x4_2) * (double)Matrix4x4_zw(matrix4x4))) + x87_round((double)Matrix4x4_zy(matrix4x4_2) * (double)Matrix4x4_yw(matrix4x4)));
	Matrix4x4_xw(matrix4x4_3) = (float)x87_round(x87_round(x87_round(x87_round((double)Matrix4x4_translation_y(matrix4x4_2) * (double)Matrix4x4_yx(matrix4x4)) + x87_round((double)Matrix4x4_zx(matrix4x4) * (double)Matrix4x4_translation_z(matrix4x4_2))) + x87_round((double)Matrix4x4_translation_w(matrix4x4_2) * (double)Matrix4x4_translation_x(matrix4x4))) + x87_round((double)Matrix4x4_translation_x(matrix4x4_2) * (double)Matrix4x4_xx(matrix4x4)));
	Matrix4x4_yw(matrix4x4_3) = (float)x87_round(x87_round(x87_round(x87_round((double)Matrix4x4_translation_x(matrix4x4_2) * (double)Matrix4x4_xy(matrix4x4)) + x87_round((double)Matrix4x4_yy(matrix4x4) * (double)Matrix4x4_translation_y(matrix4x4_2))) + x87_round((double)Matrix4x4_translation_y(matrix4x4) * (double)Matrix4x4_translation_w(matrix4x4_2))) + x87_round((double)Matrix4x4_zy(matrix4x4) * (double)Matrix4x4_translation_z(matrix4x4_2)));
	Matrix4x4_zw(matrix4x4_3) = (float)x87_round(x87_round(x87_round(x87_round((double)Matrix4x4_translation_y(matrix4x4_2) * (double)Matrix4x4_yz(matrix4x4)) + x87_round((double)Matrix4x4_translation_z(matrix4x4) * (double)Matrix4x4_translation_w(matrix4x4_2))) + x87_round((double)Matrix4x4_zz(matrix4x4) * (double)Matrix4x4_translation_z(matrix4x4_2))) + x87_round((double)Matrix4x4_translation_x(matrix4x4_2) * (double)Matrix4x4_xz(matrix4x4)));
	Matrix4x4_translation_w(matrix4x4_3) = (float)x87_round(x87_round(x87_round(x87_round((double)Matrix4x4_translation_x(matrix4x4_2) * (double)Matrix4x4_xw(matrix4x4)) + x87_round((double)Matrix4x4_translation_w(matrix4x4_2) * (double)Matrix4x4_translation_w(matrix4x4))) + x87_round((double)Matrix4x4_translation_z(matrix4x4_2) * (double)Matrix4x4_zw(matrix4x4))) + x87_round((double)Matrix4x4_translation_y(matrix4x4_2) * (double)Matrix4x4_yw(matrix4x4)));
}

/* Transforms a 3D point by a 4x4 matrix and divides the result by the computed w component. */
void Matrix4x4TransformPointProjective(uint32_t out, uint32_t point, uint32_t matrix)
{
	uint32_t matrix4x4 = 0, vector3 = 0, vector3_2 = 0;
	double f0 = 0;

	matrix4x4 = matrix;
	vector3 = point;
	vector3_2 = out;
	Vector3_x(vector3_2) = (float)x87_round(x87_round(x87_round(x87_round((double)Matrix4x4_zx(matrix4x4) * (double)Vector3_z(vector3)) + x87_round((double)Matrix4x4_yx(matrix4x4) * (double)Vector3_y(vector3))) + x87_round((double)Vector3_x(vector3) * (double)Matrix4x4_xx(matrix4x4))) + (double)Matrix4x4_translation_x(matrix4x4));
	Vector3_y(vector3_2) = (float)x87_round(x87_round(x87_round(x87_round((double)Matrix4x4_zy(matrix4x4) * (double)Vector3_z(vector3)) + x87_round((double)Matrix4x4_yy(matrix4x4) * (double)Vector3_y(vector3))) + x87_round((double)Matrix4x4_xy(matrix4x4) * (double)Vector3_x(vector3))) + (double)Matrix4x4_translation_y(matrix4x4));
	Vector3_z(vector3_2) = (float)x87_round(x87_round(x87_round(x87_round((double)Matrix4x4_zz(matrix4x4) * (double)Vector3_z(vector3)) + x87_round((double)Matrix4x4_yz(matrix4x4) * (double)Vector3_y(vector3))) + x87_round((double)Matrix4x4_xz(matrix4x4) * (double)Vector3_x(vector3))) + (double)Matrix4x4_translation_z(matrix4x4));
	f0 = x87_round(x87_round(x87_round(x87_round((double)Matrix4x4_zw(matrix4x4) * (double)Vector3_z(vector3)) + x87_round((double)Matrix4x4_yw(matrix4x4) * (double)Vector3_y(vector3))) + x87_round((double)Matrix4x4_xw(matrix4x4) * (double)Vector3_x(vector3))) + (double)Matrix4x4_translation_w(matrix4x4));
	if (f0 != 0.0f)
	{
		f0 = x87_round(1.0 / f0);
		Vector3_x(vector3_2) = (float)x87_round(f0 * (double)Vector3_x(vector3_2));
		Vector3_y(vector3_2) = (float)x87_round(f0 * (double)Vector3_y(vector3_2));
		Vector3_z(vector3_2) = (float)x87_round(f0 * (double)Vector3_z(vector3_2));
	}
}

/* Transforms a point (point) by a 4x4 matrix (matrix), its translation included, and writes it to out. */
void Matrix4x4TransformPoint(uint32_t out, uint32_t point, uint32_t matrix)
{
	uint32_t matrix4x4 = 0, vector3 = 0, vector3_2 = 0;

	matrix4x4 = matrix;
	vector3 = point;
	vector3_2 = out;
	Vector3_x(vector3_2) = (float)x87_round(x87_round(x87_round(x87_round((double)Matrix4x4_zx(matrix4x4) * (double)Vector3_z(vector3)) + x87_round((double)Matrix4x4_yx(matrix4x4) * (double)Vector3_y(vector3))) + x87_round((double)Vector3_x(vector3) * (double)Matrix4x4_xx(matrix4x4))) + (double)Matrix4x4_translation_x(matrix4x4));
	Vector3_y(vector3_2) = (float)x87_round(x87_round(x87_round(x87_round((double)Matrix4x4_zy(matrix4x4) * (double)Vector3_z(vector3)) + x87_round((double)Matrix4x4_yy(matrix4x4) * (double)Vector3_y(vector3))) + x87_round((double)Matrix4x4_xy(matrix4x4) * (double)Vector3_x(vector3))) + (double)Matrix4x4_translation_y(matrix4x4));
	Vector3_z(vector3_2) = (float)x87_round(x87_round(x87_round(x87_round((double)Matrix4x4_zz(matrix4x4) * (double)Vector3_z(vector3)) + x87_round((double)Matrix4x4_yz(matrix4x4) * (double)Vector3_y(vector3))) + x87_round((double)Matrix4x4_xz(matrix4x4) * (double)Vector3_x(vector3))) + (double)Matrix4x4_translation_z(matrix4x4));
}

/* Transforms a 3D direction vector by the 3x3 rotation part of a 4x4 matrix. */
void Matrix4x4TransformVector(uint32_t out, uint32_t vector, uint32_t matrix)
{
	uint32_t matrix4x4 = 0, vector3 = 0, vector3_2 = 0;

	matrix4x4 = matrix;
	vector3 = vector;
	vector3_2 = out;
	Vector3_x(vector3_2) = (float)x87_round(x87_round(x87_round((double)Matrix4x4_xy(matrix4x4) * (double)Vector3_y(vector3)) + x87_round((double)Matrix4x4_xz(matrix4x4) * (double)Vector3_z(vector3))) + x87_round((double)Vector3_x(vector3) * (double)Matrix4x4_xx(matrix4x4)));
	Vector3_y(vector3_2) = (float)x87_round(x87_round(x87_round((double)Matrix4x4_yy(matrix4x4) * (double)Vector3_y(vector3)) + x87_round((double)Matrix4x4_yx(matrix4x4) * (double)Vector3_x(vector3))) + x87_round((double)Matrix4x4_yz(matrix4x4) * (double)Vector3_z(vector3)));
	Vector3_z(vector3_2) = (float)x87_round(x87_round(x87_round((double)Matrix4x4_zy(matrix4x4) * (double)Vector3_y(vector3)) + x87_round((double)Matrix4x4_zx(matrix4x4) * (double)Vector3_x(vector3))) + x87_round((double)Matrix4x4_zz(matrix4x4) * (double)Vector3_z(vector3)));
}

/* Initializes a 3x3 matrix to identity and sets the associated w component to 1.0. */
void Matrix3x3Identity(uint32_t matrix, uint32_t *p_eax, uint32_t *p_edx)
{
	uint32_t matrix3x3 = 0;

	matrix3x3 = matrix;
	*p_edx = 0x3F800000u;
	Matrix3x3_xx_BITS(matrix3x3) = 0x3F800000u;
	Matrix3x3_xy_BITS(matrix3x3) = 0u;
	Matrix3x3_xz_BITS(matrix3x3) = 0u;
	Matrix3x3_yx_BITS(matrix3x3) = 0u;
	Matrix3x3_yy_BITS(matrix3x3) = 0x3F800000u;
	Matrix3x3_yz_BITS(matrix3x3) = 0u;
	Matrix3x3_zx_BITS(matrix3x3) = 0u;
	Matrix3x3_zy_BITS(matrix3x3) = 0u;
	Matrix3x3_zz_BITS(matrix3x3) = 0x3F800000u;
	*p_eax = matrix3x3;
}

/* Initializes a 4x4 matrix to identity. */
uint32_t Matrix4x4Identity(uint32_t matrix)
{
	uint32_t ecx = 0, matrix4x4 = 0;

	matrix4x4 = matrix;
	ecx = 0u;
	Matrix4x4_xx_BITS(matrix4x4) = 0x3F800000u;
	Matrix4x4_xy_BITS(matrix4x4) = 0u;
	Matrix4x4_xz_BITS(matrix4x4) = 0u;
	Matrix4x4_xw_BITS(matrix4x4) = 0u;
	Matrix4x4_yx_BITS(matrix4x4) = 0u;
	Matrix4x4_yy_BITS(matrix4x4) = 0x3F800000u;
	Matrix4x4_yz_BITS(matrix4x4) = 0u;
	Matrix4x4_yw_BITS(matrix4x4) = 0u;
	Matrix4x4_zx_BITS(matrix4x4) = 0u;
	Matrix4x4_zy_BITS(matrix4x4) = 0u;
	Matrix4x4_zz_BITS(matrix4x4) = 0x3F800000u;
	Matrix4x4_zw_BITS(matrix4x4) = 0u;
	Matrix4x4_translation_x_BITS(matrix4x4) = 0u;
	Matrix4x4_translation_y_BITS(matrix4x4) = 0u;
	Matrix4x4_translation_z_BITS(matrix4x4) = 0u;
	Matrix4x4_translation_w_BITS(matrix4x4) = 0x3F800000u;
	return ecx;
}

/* Builds a 4x4 matrix from a transposed 3x3 rotation matrix and a 3D translation vector. */
void Matrix4x4FromRotationAndTranslation(uint32_t out, uint32_t rotation, uint32_t translation)
{
	uint32_t matrix3x3 = 0, matrix4x4 = 0, vector3 = 0;

	matrix4x4 = out;
	matrix3x3 = rotation;
	Matrix4x4_xx_BITS(matrix4x4) = Matrix3x3_xx_BITS(matrix3x3);
	Matrix4x4_xy_BITS(matrix4x4) = Matrix3x3_yx_BITS(matrix3x3);
	Matrix4x4_xz_BITS(matrix4x4) = Matrix3x3_zx_BITS(matrix3x3);
	Matrix4x4_xw_BITS(matrix4x4) = 0u;
	Matrix4x4_yx_BITS(matrix4x4) = Matrix3x3_xy_BITS(matrix3x3);
	Matrix4x4_yy_BITS(matrix4x4) = Matrix3x3_yy_BITS(matrix3x3);
	Matrix4x4_yz_BITS(matrix4x4) = Matrix3x3_zy_BITS(matrix3x3);
	Matrix4x4_yw_BITS(matrix4x4) = 0u;
	Matrix4x4_zx_BITS(matrix4x4) = Matrix3x3_xz_BITS(matrix3x3);
	Matrix4x4_zy_BITS(matrix4x4) = Matrix3x3_yz_BITS(matrix3x3);
	Matrix4x4_zz_BITS(matrix4x4) = Matrix3x3_zz_BITS(matrix3x3);
	vector3 = translation;
	Matrix4x4_zw_BITS(matrix4x4) = 0u;
	Matrix4x4_translation_x_BITS(matrix4x4) = Vector3_x_BITS(vector3);
	Matrix4x4_translation_y_BITS(matrix4x4) = Vector3_y_BITS(vector3);
	Matrix4x4_translation_z_BITS(matrix4x4) = Vector3_z_BITS(vector3);
	Matrix4x4_translation_w_BITS(matrix4x4) = 0x3F800000u;
}

/* Copies 16 dwords (64 bytes) from one 4x4 matrix to another. */
void Matrix4x4Copy(uint32_t out, uint32_t matrix)
{
	x86_rep_movs32(out, matrix, 0x10u);
}

/* Transposes a 3x3 matrix in place by swapping rows and columns. */
void Matrix3x3Transpose(uint32_t out, uint32_t matrix)
{
	uint32_t matrix3x3 = 0, matrix3x3_2 = 0;

	matrix3x3 = matrix;
	matrix3x3_2 = out;
	Matrix3x3_xx_BITS(matrix3x3_2) = Matrix3x3_xx_BITS(matrix3x3);
	Matrix3x3_xy_BITS(matrix3x3_2) = Matrix3x3_yx_BITS(matrix3x3);
	Matrix3x3_xz_BITS(matrix3x3_2) = Matrix3x3_zx_BITS(matrix3x3);
	Matrix3x3_yx_BITS(matrix3x3_2) = Matrix3x3_xy_BITS(matrix3x3);
	Matrix3x3_yy_BITS(matrix3x3_2) = Matrix3x3_yy_BITS(matrix3x3);
	Matrix3x3_yz_BITS(matrix3x3_2) = Matrix3x3_zy_BITS(matrix3x3);
	Matrix3x3_zx_BITS(matrix3x3_2) = Matrix3x3_xz_BITS(matrix3x3);
	Matrix3x3_zy_BITS(matrix3x3_2) = Matrix3x3_yz_BITS(matrix3x3);
	Matrix3x3_zz_BITS(matrix3x3_2) = Matrix3x3_zz_BITS(matrix3x3);
}

/* Computes the inverse of a 3x3 matrix, falling back to identity if the determinant is near zero. */
void Matrix3x3Invert(uint32_t out, uint32_t matrix)
{
	uint32_t matrix3x3 = 0, matrix3x3_2 = 0;
	double f0 = 0, f1 = 0, t1 = 0;

	matrix3x3 = matrix;
	f0 = x87_round(x87_round((double)Matrix3x3_yy(matrix3x3) * (double)Matrix3x3_zz(matrix3x3)) - x87_round((double)Matrix3x3_zy(matrix3x3) * (double)Matrix3x3_yz(matrix3x3)));
	f1 = x87_round(x87_round(x87_round(f0 * (double)Matrix3x3_xx(matrix3x3)) - x87_round(x87_round(x87_round((double)Matrix3x3_yx(matrix3x3) * (double)Matrix3x3_zz(matrix3x3)) - x87_round((double)Matrix3x3_zx(matrix3x3) * (double)Matrix3x3_yz(matrix3x3))) * (double)Matrix3x3_xy(matrix3x3))) + x87_round(x87_round(x87_round((double)Matrix3x3_zy(matrix3x3) * (double)Matrix3x3_yx(matrix3x3)) - x87_round((double)Matrix3x3_zx(matrix3x3) * (double)Matrix3x3_yy(matrix3x3))) * (double)Matrix3x3_xz(matrix3x3)));
	matrix3x3_2 = out;
	if (!(fabs(f1) < 0.001f))
	{
		t1 = x87_round(1.0 / f1);
		f1 = f0;
		f0 = t1;
		Matrix3x3_xx(matrix3x3_2) = (float)x87_round(f1 * f0);
		Matrix3x3_xy(matrix3x3_2) = (float)-x87_round(x87_round(x87_round((double)Matrix3x3_xy(matrix3x3) * (double)Matrix3x3_zz(matrix3x3)) - x87_round((double)Matrix3x3_zy(matrix3x3) * (double)Matrix3x3_xz(matrix3x3))) * f0);
		Matrix3x3_xz(matrix3x3_2) = (float)x87_round(x87_round(x87_round((double)Matrix3x3_xy(matrix3x3) * (double)Matrix3x3_yz(matrix3x3)) - x87_round((double)Matrix3x3_xz(matrix3x3) * (double)Matrix3x3_yy(matrix3x3))) * f0);
		Matrix3x3_yx(matrix3x3_2) = (float)-x87_round(x87_round(x87_round((double)Matrix3x3_yx(matrix3x3) * (double)Matrix3x3_zz(matrix3x3)) - x87_round((double)Matrix3x3_zx(matrix3x3) * (double)Matrix3x3_yz(matrix3x3))) * f0);
		Matrix3x3_yy(matrix3x3_2) = (float)x87_round(x87_round(x87_round((double)Matrix3x3_xx(matrix3x3) * (double)Matrix3x3_zz(matrix3x3)) - x87_round((double)Matrix3x3_zx(matrix3x3) * (double)Matrix3x3_xz(matrix3x3))) * f0);
		Matrix3x3_yz(matrix3x3_2) = (float)-x87_round(x87_round(x87_round((double)Matrix3x3_xx(matrix3x3) * (double)Matrix3x3_yz(matrix3x3)) - x87_round((double)Matrix3x3_yx(matrix3x3) * (double)Matrix3x3_xz(matrix3x3))) * f0);
		Matrix3x3_zx(matrix3x3_2) = (float)x87_round(x87_round(x87_round((double)Matrix3x3_zy(matrix3x3) * (double)Matrix3x3_yx(matrix3x3)) - x87_round((double)Matrix3x3_zx(matrix3x3) * (double)Matrix3x3_yy(matrix3x3))) * f0);
		Matrix3x3_zy(matrix3x3_2) = (float)-x87_round(x87_round(x87_round((double)Matrix3x3_zy(matrix3x3) * (double)Matrix3x3_xx(matrix3x3)) - x87_round((double)Matrix3x3_zx(matrix3x3) * (double)Matrix3x3_xy(matrix3x3))) * f0);
		Matrix3x3_zz(matrix3x3_2) = (float)x87_round(x87_round(x87_round((double)Matrix3x3_yy(matrix3x3) * (double)Matrix3x3_xx(matrix3x3)) - x87_round((double)Matrix3x3_yx(matrix3x3) * (double)Matrix3x3_xy(matrix3x3))) * f0);
		return;
	}
	Matrix3x3_xx_BITS(matrix3x3_2) = 0x3F800000u;
	Matrix3x3_xy_BITS(matrix3x3_2) = 0u;
	Matrix3x3_xz_BITS(matrix3x3_2) = 0u;
	Matrix3x3_yx_BITS(matrix3x3_2) = 0u;
	Matrix3x3_yy_BITS(matrix3x3_2) = 0x3F800000u;
	Matrix3x3_yz_BITS(matrix3x3_2) = 0u;
	Matrix3x3_zx_BITS(matrix3x3_2) = 0u;
	Matrix3x3_zy_BITS(matrix3x3_2) = 0u;
	Matrix3x3_zz_BITS(matrix3x3_2) = 0x3F800000u;
}

/* Copies the elements of a 4x4 matrix into a 3x3 array, skipping row arg2 and column arg3, for use by
   Matrix4x4Determinant and Matrix4x4Invert. */
uint32_t Matrix4x4ExtractSubmatrix(uint32_t ecx, uint32_t matrix, uint32_t out, uint32_t row, uint32_t column)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx_2 = 0, edi = 0, edx = 0, esi = 0;
	uint32_t stack = 0;

	stack = ecx;
	eax = stack;
	ebp = row;
	ecx_2 = 0u;
	ebx = 0u;
	stack = 0u;
	edx = stack;
	edi = column;
	esi = eax * 3u;
	do
	{
		if ((int32_t)ebp <= (int32_t)ecx_2)
		{
			if ((int32_t)ebp < (int32_t)ecx_2)
				esi = ebx - 3u;
		}
		else
			esi = ebx;
		eax = 0u;
		do
		{
			if ((int32_t)edi <= (int32_t)eax)
			{
				if ((int32_t)edi < (int32_t)eax)
					edx = eax - 1u;
			}
			else
				edx = eax;
			if (ecx_2 != ebp && eax != edi)
			{
				MEM32(out + (esi + edx) * 4u) = MEM32(matrix + (eax + ecx_2 * 4u) * 4u);
				ebp = row;
				edi = column;
				ebx = stack;
			}
			eax++;
		} while ((int32_t)eax < 4);
		ecx_2++;
		ebx += 3u;
		stack = ebx;
	} while ((int32_t)ebx < 0xC);
	ecx_2 = stack;
	return ecx_2;
}

/* Computes the determinant of a 4x4 matrix by cofactor expansion, calling Matrix4x4ExtractSubmatrix for
   each minor. */
double Matrix4x4Determinant(uint32_t ecx, uint32_t matrix)
{
	uint32_t column = 0, esi = 0, matrix_2 = 0, out = 0, row = 0;
	double f0 = 0, f1 = 0;

	f0 = 0.0f;
	f1 = 1.0;
	matrix_2 = matrix;
	esi = 0u;
	g_esp = g_esp - 0x24u;
	do
	{
		column = esi;
		row = 0u;
		out = g_esp;
		matrix = matrix_2;
		ecx = Matrix4x4ExtractSubmatrix(ecx, matrix, out, row, column);
		esi++;
		f0 = x87_round(f0 + x87_round(x87_round(x87_round(x87_round(x87_round(x87_round(x87_round(FLOAT_AT(g_esp + 0x20u) * FLOAT_AT(g_esp + 0x10u)) - x87_round(FLOAT_AT(g_esp + 0x1Cu) * FLOAT_AT(g_esp + 0x14u))) * FLOAT_AT(g_esp)) - x87_round(x87_round(x87_round(FLOAT_AT(g_esp + 0xCu) * FLOAT_AT(g_esp + 0x20u)) - x87_round(FLOAT_AT(g_esp + 0x18u) * FLOAT_AT(g_esp + 0x14u))) * FLOAT_AT(g_esp + 4u))) + x87_round(x87_round(x87_round(FLOAT_AT(g_esp + 0xCu) * FLOAT_AT(g_esp + 0x1Cu)) - x87_round(FLOAT_AT(g_esp + 0x18u) * FLOAT_AT(g_esp + 0x10u))) * FLOAT_AT(g_esp + 8u))) * FLOAT_AT(matrix_2 + esi * 4u - 4u)) * f1));
		f1 = x87_round(f1 * -1.0);
	} while ((int32_t)esi < 4);
	g_esp = g_esp + 0x24u;
	return f0;
}

/* Inverts a 4x4 matrix, using Matrix4x4Determinant and Matrix4x4ExtractSubmatrix to build the cofactor
   matrix scaled by 1/determinant, and writing the identity matrix when the determinant is zero. */
void Matrix4x4Invert(uint32_t ecx, uint32_t out, uint32_t matrix)
{
	uint32_t column = 0, eax = 0, ebx = 0, ecx_2 = 0, edi = 0, edx = 0, esi = 0, matrix_2 = 0, matrix_3 = 0, out_2 = 0, row = 0;
	uint32_t saved_out = 0;
	uint32_t t1 = 0;
	double f0 = 0, f1 = 0;

	g_esp = g_esp - 0x2Cu;
	saved_out = out;
	matrix_2 = matrix;
	matrix_3 = matrix_2;
	f0 = Matrix4x4Determinant(ecx, matrix_3);
	eax = saved_out;
	if (!(fabs(f0) < 0.0f))
	{
		f0 = x87_round(1.0 / f0);
		edi = 0u;
		MEM32(g_esp) = eax;
		do
		{
			ebx = MEM32(g_esp);
			esi = 0u;
			do
			{
				column = esi;
				row = edi;
				ecx_2 = g_esp + 8u;
				out_2 = ecx_2;
				matrix_3 = matrix_2;
				Matrix4x4ExtractSubmatrix(ecx_2, matrix_3, out_2, row, column);
				t1 = (esi + edi) & 0x80000001u;
				edx = t1;
				f1 = x87_round(x87_round(x87_round(x87_round(x87_round(FLOAT_AT(g_esp + 0x28u) * FLOAT_AT(g_esp + 0x18u)) - x87_round(FLOAT_AT(g_esp + 0x24u) * FLOAT_AT(g_esp + 0x1Cu))) * FLOAT_AT(g_esp + 8u)) - x87_round(x87_round(x87_round(FLOAT_AT(g_esp + 0x14u) * FLOAT_AT(g_esp + 0x28u)) - x87_round(FLOAT_AT(g_esp + 0x20u) * FLOAT_AT(g_esp + 0x1Cu))) * FLOAT_AT(g_esp + 0xCu))) + x87_round(x87_round(x87_round(FLOAT_AT(g_esp + 0x14u) * FLOAT_AT(g_esp + 0x24u)) - x87_round(FLOAT_AT(g_esp + 0x20u) * FLOAT_AT(g_esp + 0x18u))) * FLOAT_AT(g_esp + 0x10u)));
				if ((int32_t)t1 < 0)
					edx = ((edx - 1u) | 0xFFFFFFFEu) + 1u;
				MEM32(g_esp + 4u) = 1u - (edx << 1);
				ebx += 0x10u;
				MEMF(ebx - 0x10u) = (float)x87_round(x87_round(f1 * (double)(int32_t)MEM32(g_esp + 4u)) * f0);
				esi++;
			} while ((int32_t)esi < 4);
			MEM32(g_esp) = MEM32(g_esp) + 4u;
			edi++;
		} while ((int32_t)edi < 4);
		g_esp = g_esp + 0x2Cu;
		return;
	}
	MEM32(eax) = 0x3F800000u;
	MEM32(eax + 4u) = 0u;
	MEM32(eax + 8u) = 0u;
	MEM32(eax + 0xCu) = 0u;
	MEM32(eax + 0x10u) = 0u;
	MEM32(eax + 0x14u) = 0x3F800000u;
	MEM32(eax + 0x18u) = 0u;
	MEM32(eax + 0x1Cu) = 0u;
	MEM32(eax + 0x20u) = 0u;
	MEM32(eax + 0x24u) = 0u;
	MEM32(eax + 0x28u) = 0x3F800000u;
	MEM32(eax + 0x2Cu) = 0u;
	MEM32(eax + 0x30u) = 0u;
	MEM32(eax + 0x34u) = 0u;
	MEM32(eax + 0x38u) = 0u;
	MEM32(eax + 0x3Cu) = 0x3F800000u;
	g_esp = g_esp + 0x2Cu;
}

/* Builds a 3x3 rotation matrix at arg0 from two angles in degrees using x87_sin and x87_cos. */
void MatrixSetHeadingPitch(uint32_t out, uint32_t heading, uint32_t pitch, uint32_t *p_eax, uint32_t *p_ecx)
{
	uint32_t matrix3x3 = 0;
	uint32_t stack = 0, stack_1FFFF8 = 0, stack_1FFFFC = 0;
	double f0 = 0, f1 = 0, t1 = 0;

	stack_1FFFFC = heading;
	stack_1FFFF8 = pitch;
	matrix3x3 = out;
	f0 = x87_round(x87_float(stack_1FFFFC) * 0.017453292f);
	Matrix3x3_yx_BITS(matrix3x3) = 0u;
	stack = float_to_bits((float)x87_cos(f0));
	t1 = x87_round(x87_float(stack_1FFFF8) * 0.017453292f);
	f1 = f0;
	f0 = t1;
	stack_1FFFFC = float_to_bits((float)x87_sin(f1));
	stack_1FFFF8 = float_to_bits((float)x87_cos(f0));
	f0 = x87_sin(f0);
	Matrix3x3_yy_BITS(matrix3x3) = stack_1FFFF8;
	Matrix3x3_xx(matrix3x3) = (float)x87_float(stack);
	Matrix3x3_xy(matrix3x3) = (float)-x87_round(x87_float(stack_1FFFFC) * f0);
	Matrix3x3_xz(matrix3x3) = (float)x87_round(x87_float(stack_1FFFF8) * x87_float(stack_1FFFFC));
	Matrix3x3_yz(matrix3x3) = (float)f0;
	Matrix3x3_zx(matrix3x3) = (float)-x87_float(stack_1FFFFC);
	Matrix3x3_zy(matrix3x3) = (float)-x87_round(f0 * x87_float(stack));
	Matrix3x3_zz(matrix3x3) = (float)x87_round(x87_float(stack_1FFFF8) * x87_float(stack));
	*p_ecx = stack;
	*p_eax = matrix3x3;
}

/* Builds a 3x3 rotation matrix at arg0 from three angles in degrees using x87_sin and x87_cos. */
uint32_t MatrixSetEulerAngles(uint32_t out, uint32_t heading, uint32_t pitch, uint32_t roll)
{
	uint32_t matrix3x3 = 0;
	uint32_t stack_1FFFF4 = 0, stack_1FFFF8 = 0, stack_1FFFFC = 0;
	double f0 = 0, f1 = 0, f2 = 0, f3 = 0, f4 = 0, t1 = 0, t2 = 0, t3 = 0;

	stack_1FFFFC = heading;
	stack_1FFFF8 = pitch;
	stack_1FFFF4 = roll;
	matrix3x3 = out;
	f0 = x87_round(x87_float(stack_1FFFFC) * 0.017453292f);
	stack_1FFFF8 = float_to_bits((float)x87_round(x87_float(stack_1FFFF8) * 0.017453292f));
	stack_1FFFF4 = float_to_bits((float)x87_round(x87_float(stack_1FFFF4) * 0.017453292f));
	stack_1FFFFC = float_to_bits((float)x87_cos(f0));
	f0 = x87_sin(f0);
	f1 = x87_cos(x87_float(stack_1FFFF8));
	f2 = x87_sin(x87_float(stack_1FFFF8));
	f3 = x87_cos(x87_float(stack_1FFFF4));
	f4 = x87_sin(x87_float(stack_1FFFF4));
	stack_1FFFF8 = float_to_bits((float)f4);
	f4 = x87_round(f4 * f2);
	Matrix3x3_xx(matrix3x3) = (float)x87_round(x87_round(f4 * f0) + x87_round(f3 * x87_float(stack_1FFFFC)));
	stack_1FFFF4 = float_to_bits((float)x87_round(f3 * f2));
	Matrix3x3_xy(matrix3x3) = (float)x87_round(x87_round(x87_float(stack_1FFFF8) * x87_float(stack_1FFFFC)) - x87_round(x87_float(stack_1FFFF4) * f0));
	Matrix3x3_xz(matrix3x3) = (float)x87_round(f1 * f0);
	Matrix3x3_yx(matrix3x3) = (float)-x87_round(x87_float(stack_1FFFF8) * f1);
	Matrix3x3_yy(matrix3x3) = (float)x87_round(f3 * f1);
	t1 = f4;
	Matrix3x3_yz(matrix3x3) = (float)f2;
	t2 = f3;
	t3 = x87_round(t1 * x87_float(stack_1FFFFC));
	Matrix3x3_zx(matrix3x3) = (float)x87_round(t3 - x87_round(t2 * f0));
	Matrix3x3_zy(matrix3x3) = (float)x87_round(-x87_round(x87_float(stack_1FFFF8) * f0) - x87_round(x87_float(stack_1FFFF4) * x87_float(stack_1FFFFC)));
	Matrix3x3_zz(matrix3x3) = (float)x87_round(f1 * x87_float(stack_1FFFFC));
	return matrix3x3;
}

/* Returns the heading angle in degrees of a matrix, computed as atan2 of the x and z components of one
   of its basis vectors. */
double MatrixGetForwardHeading(uint32_t matrix)
{
	double f0 = 0;

	f0 = x87_round(atan2((double)Matrix3x3_xz(matrix), (double)Matrix3x3_zz(matrix)) * 57.29578f);
	return f0;
}

/* Writes the heading and pitch angles in degrees of a matrix into arg1 and arg2 using atan2 and
   x87_CIasin. */
uint32_t MatrixGetHeadingPitch(uint32_t matrix, uint32_t heading, uint32_t pitch)
{
	uint32_t matrix3x3 = 0;

	matrix3x3 = matrix;
	MEMF(heading) = (float)x87_round(atan2((double)Matrix3x3_xz(matrix3x3), (double)Matrix3x3_zz(matrix3x3)) * 57.29578f);
	MEMF(pitch) = (float)x87_round(x87_CIasin(0x114EC0u, (double)Matrix3x3_yz(matrix3x3)) * 57.29578f);
	return matrix3x3;
}

/* Writes the heading, pitch and roll angles in degrees of a matrix into arg1, arg2 and arg3 using atan2
   and x87_CIasin. */
uint32_t MatrixGetHeadingPitchRoll(uint32_t matrix, uint32_t heading, uint32_t pitch, uint32_t roll)
{
	uint32_t heading_2 = 0, matrix3x3 = 0;

	matrix3x3 = matrix;
	heading_2 = heading;
	MEMF(heading_2) = (float)x87_round(atan2((double)Matrix3x3_xz(matrix3x3), (double)Matrix3x3_zz(matrix3x3)) * 57.29578f);
	MEMF(pitch) = (float)x87_round(x87_CIasin(0x114EF1u, (double)Matrix3x3_yz(matrix3x3)) * 57.29578f);
	MEMF(roll) = (float)x87_round(atan2(-(double)Matrix3x3_yx(matrix3x3), (double)Matrix3x3_yy(matrix3x3)) * 57.29578f);
	return heading_2;
}

/* Builds a unit direction vector at arg0 from heading and pitch angles in degrees using x87_sin and
   x87_cos. */
uint32_t VectorSetFromHeadingPitch(uint32_t out, uint32_t heading, uint32_t pitch)
{
	uint32_t vector3 = 0;
	uint32_t stack_1FFFFC = 0;
	double f0 = 0, f1 = 0;

	stack_1FFFFC = heading;
	vector3 = out;
	f0 = x87_round(x87_float(stack_1FFFFC) * 0.017453292f);
	f1 = x87_round(x87_float(pitch) * 0.017453292f);
	stack_1FFFFC = float_to_bits((float)x87_cos(f1));
	Vector3_x(vector3) = (float)x87_round(x87_sin(f0) * x87_float(stack_1FFFFC));
	Vector3_y(vector3) = (float)x87_sin(f1);
	Vector3_z(vector3) = (float)x87_round(x87_cos(f0) * x87_float(stack_1FFFFC));
	return vector3;
}

/* Writes the pitch angle in degrees from the y component of a matrix's basis vector into arg2 via
   x87_CIasin and the heading from its x and z components into arg1 via atan2. */
uint32_t MatrixGetPitchHeading(uint32_t matrix, uint32_t heading, uint32_t pitch)
{
	uint32_t matrix3x3 = 0, pitch_2 = 0;

	matrix3x3 = matrix;
	pitch_2 = pitch;
	MEMF(pitch_2) = (float)x87_round(x87_CIasin(0x114F6Du, (double)Matrix3x3_xy(matrix3x3)) * 57.29578f);
	MEMF(heading) = (float)x87_round(atan2((double)Matrix3x3_xx(matrix3x3), (double)Matrix3x3_xz(matrix3x3)) * 57.29578f);
	return pitch_2;
}

/* Returns the heading angle in degrees of a matrix, computed as atan2 of the x and z components of one
   of its basis vectors. */
double MatrixGetBasisHeading(uint32_t matrix)
{
	double f0 = 0;

	f0 = x87_round(atan2((double)Matrix3x3_xx(matrix), (double)Matrix3x3_xz(matrix)) * 57.29578f);
	return f0;
}

/* Rotates the x/y/z row pairs at +4/+8, +0x10/+0x14 and +0x1C/+0x20 of the 3x3 matrix at arg0 by the
   angle in arg1 using x87_sin and x87_cos. */
uint32_t MatrixRotateX(uint32_t matrix, uint32_t angle)
{
	uint32_t matrix3x3 = 0;
	uint32_t stack_1FFFFC = 0;
	double f0 = 0, f1 = 0, t1 = 0;

	stack_1FFFFC = angle;
	f0 = x87_float(stack_1FFFFC);
	matrix3x3 = matrix;
	stack_1FFFFC = float_to_bits((float)x87_sin(f0));
	f0 = x87_cos(f0);
	f1 = x87_round(x87_round(f0 * (double)Matrix3x3_xy(matrix3x3)) - x87_round(x87_float(stack_1FFFFC) * (double)Matrix3x3_xz(matrix3x3)));
	Matrix3x3_xz(matrix3x3) = (float)x87_round(x87_round(f0 * (double)Matrix3x3_xz(matrix3x3)) + x87_round(x87_float(stack_1FFFFC) * (double)Matrix3x3_xy(matrix3x3)));
	Matrix3x3_xy(matrix3x3) = (float)f1;
	f1 = x87_round(x87_round(f0 * (double)Matrix3x3_yy(matrix3x3)) - x87_round(x87_float(stack_1FFFFC) * (double)Matrix3x3_yz(matrix3x3)));
	Matrix3x3_yz(matrix3x3) = (float)x87_round(x87_round(f0 * (double)Matrix3x3_yz(matrix3x3)) + x87_round(x87_float(stack_1FFFFC) * (double)Matrix3x3_yy(matrix3x3)));
	Matrix3x3_yy(matrix3x3) = (float)f1;
	t1 = x87_round(x87_round(f0 * (double)Matrix3x3_zy(matrix3x3)) - x87_round(x87_float(stack_1FFFFC) * (double)Matrix3x3_zz(matrix3x3)));
	Matrix3x3_zz(matrix3x3) = (float)x87_round(x87_round(f0 * (double)Matrix3x3_zz(matrix3x3)) + x87_round(x87_float(stack_1FFFFC) * (double)Matrix3x3_zy(matrix3x3)));
	Matrix3x3_zy(matrix3x3) = (float)t1;
	return matrix3x3;
}

/* Rotates the x/z pairs at +0/+8, +0xC/+0x14 and +0x18/+0x20 of the 3x3 matrix at arg0 by the angle in
   arg1 using x87_sin and x87_cos. */
void MatrixRotateY(uint32_t matrix, uint32_t angle)
{
	uint32_t matrix3x3 = 0;
	uint32_t stack_1FFFFC = 0;
	double f0 = 0, f1 = 0, t1 = 0;

	stack_1FFFFC = angle;
	f0 = x87_float(stack_1FFFFC);
	matrix3x3 = matrix;
	stack_1FFFFC = float_to_bits((float)x87_sin(f0));
	f0 = x87_cos(f0);
	f1 = x87_round(x87_round(f0 * (double)Matrix3x3_xz(matrix3x3)) - x87_round(x87_float(stack_1FFFFC) * (double)Matrix3x3_xx(matrix3x3)));
	Matrix3x3_xx(matrix3x3) = (float)x87_round(x87_round(f0 * (double)Matrix3x3_xx(matrix3x3)) + x87_round(x87_float(stack_1FFFFC) * (double)Matrix3x3_xz(matrix3x3)));
	Matrix3x3_xz(matrix3x3) = (float)f1;
	f1 = x87_round(x87_round(f0 * (double)Matrix3x3_yz(matrix3x3)) - x87_round(x87_float(stack_1FFFFC) * (double)Matrix3x3_yx(matrix3x3)));
	Matrix3x3_yx(matrix3x3) = (float)x87_round(x87_round(f0 * (double)Matrix3x3_yx(matrix3x3)) + x87_round(x87_float(stack_1FFFFC) * (double)Matrix3x3_yz(matrix3x3)));
	Matrix3x3_yz(matrix3x3) = (float)f1;
	t1 = x87_round(x87_round(f0 * (double)Matrix3x3_zz(matrix3x3)) - x87_round(x87_float(stack_1FFFFC) * (double)Matrix3x3_zx(matrix3x3)));
	Matrix3x3_zx(matrix3x3) = (float)x87_round(x87_round(f0 * (double)Matrix3x3_zx(matrix3x3)) + x87_round(x87_float(stack_1FFFFC) * (double)Matrix3x3_zz(matrix3x3)));
	Matrix3x3_zz(matrix3x3) = (float)t1;
}

/* Rotates the x/y pairs at +0/+4, +0xC/+0x10 and +0x18/+0x1C of the 3x3 matrix at arg0 by the angle in
   arg1 using x87_sin and x87_cos, and returns arg0. */
uint32_t MatrixRotateZ(uint32_t matrix, uint32_t angle)
{
	uint32_t matrix3x3 = 0;
	uint32_t stack_1FFFFC = 0;
	double f0 = 0, f1 = 0, t1 = 0;

	stack_1FFFFC = angle;
	f0 = x87_float(stack_1FFFFC);
	matrix3x3 = matrix;
	stack_1FFFFC = float_to_bits((float)x87_sin(f0));
	f0 = x87_cos(f0);
	f1 = x87_round(x87_round(f0 * (double)Matrix3x3_xx(matrix3x3)) - x87_round(x87_float(stack_1FFFFC) * (double)Matrix3x3_xy(matrix3x3)));
	Matrix3x3_xy(matrix3x3) = (float)x87_round(x87_round(x87_float(stack_1FFFFC) * (double)Matrix3x3_xx(matrix3x3)) + x87_round(f0 * (double)Matrix3x3_xy(matrix3x3)));
	Matrix3x3_xx(matrix3x3) = (float)f1;
	f1 = x87_round(x87_round(f0 * (double)Matrix3x3_yx(matrix3x3)) - x87_round(x87_float(stack_1FFFFC) * (double)Matrix3x3_yy(matrix3x3)));
	Matrix3x3_yy(matrix3x3) = (float)x87_round(x87_round(f0 * (double)Matrix3x3_yy(matrix3x3)) + x87_round(x87_float(stack_1FFFFC) * (double)Matrix3x3_yx(matrix3x3)));
	Matrix3x3_yx(matrix3x3) = (float)f1;
	t1 = x87_round(x87_round(f0 * (double)Matrix3x3_zx(matrix3x3)) - x87_round(x87_float(stack_1FFFFC) * (double)Matrix3x3_zy(matrix3x3)));
	Matrix3x3_zy(matrix3x3) = (float)x87_round(x87_round(f0 * (double)Matrix3x3_zy(matrix3x3)) + x87_round(x87_float(stack_1FFFFC) * (double)Matrix3x3_zx(matrix3x3)));
	Matrix3x3_zx(matrix3x3) = (float)t1;
	return matrix3x3;
}

/* Builds a 3x3 rotation matrix from the quaternion (x,y,z,w) at arg1; called by MeshUpdateSkinning. */
void QuaternionToMatrix3x3(uint32_t matrix, uint32_t quaternion)
{
	uint32_t matrix3x3 = 0, quaternion_2 = 0;
	uint32_t stack = 0, stack_8 = 0, stack_C = 0, stack_10 = 0, stack_14 = 0, stack_18 = 0, stack_1C = 0, stack_1FFFFC = 0;
	double f0 = 0, f1 = 0, z = 0, t1 = 0;

	stack_1FFFFC = quaternion;
	quaternion_2 = stack_1FFFFC;
	f0 = (double)Quaternion_x(quaternion_2);
	f0 = x87_round(f0 + f0);
	f1 = (double)Quaternion_y(quaternion_2);
	f1 = x87_round(f1 + f1);
	z = (double)Quaternion_z(quaternion_2);
	stack_1FFFFC = float_to_bits((float)x87_round(z + z));
	stack = float_to_bits((float)x87_round(f0 * (double)Quaternion_x(quaternion_2)));
	stack_8 = float_to_bits((float)x87_round(f1 * (double)Quaternion_y(quaternion_2)));
	stack_18 = float_to_bits((float)x87_round(x87_float(stack_1FFFFC) * (double)Quaternion_z(quaternion_2)));
	stack_1C = float_to_bits((float)x87_round(f1 * (double)Quaternion_x(quaternion_2)));
	stack_14 = float_to_bits((float)x87_round(x87_float(stack_1FFFFC) * (double)Quaternion_x(quaternion_2)));
	stack_C = float_to_bits((float)x87_round(x87_float(stack_1FFFFC) * (double)Quaternion_y(quaternion_2)));
	t1 = f1;
	stack_10 = float_to_bits((float)x87_round(f0 * (double)Quaternion_w(quaternion_2)));
	f0 = x87_round(t1 * (double)Quaternion_w(quaternion_2));
	f1 = x87_round(x87_float(stack_1FFFFC) * (double)Quaternion_w(quaternion_2));
	matrix3x3 = matrix;
	Matrix3x3_xx(matrix3x3) = (float)x87_round(1.0 - x87_round(x87_float(stack_18) + x87_float(stack_8)));
	Matrix3x3_xy(matrix3x3) = (float)x87_round(x87_float(stack_1C) - f1);
	Matrix3x3_xz(matrix3x3) = (float)x87_round(f0 + x87_float(stack_14));
	Matrix3x3_yx(matrix3x3) = (float)x87_round(f1 + x87_float(stack_1C));
	Matrix3x3_yy(matrix3x3) = (float)x87_round(1.0 - x87_round(x87_float(stack_18) + x87_float(stack)));
	Matrix3x3_yz(matrix3x3) = (float)x87_round(x87_float(stack_C) - x87_float(stack_10));
	Matrix3x3_zx(matrix3x3) = (float)x87_round(x87_float(stack_14) - f0);
	Matrix3x3_zy(matrix3x3) = (float)x87_round(x87_float(stack_10) + x87_float(stack_C));
	Matrix3x3_zz(matrix3x3) = (float)x87_round(1.0 - x87_round(x87_float(stack_8) + x87_float(stack)));
}

/* Converts the 4x4 matrix at arg1 into the quaternion at arg0, taking the trace branch when the diagonal
   sum is positive and otherwise the largest-diagonal branch. */
void MatrixToQuaternion(uint32_t quaternion, uint32_t matrix)
{
	uint32_t edi = 0, edx = 0, esi = 0, matrix3x3 = 0, quaternion_2 = 0, quaternion_3 = 0;
	double f0 = 0;

	matrix3x3 = matrix;
	f0 = x87_round(x87_round((double)Matrix3x3_yy(matrix3x3) + (double)Matrix3x3_xx(matrix3x3)) + (double)Matrix3x3_zz(matrix3x3));
	if (!(f0 > 0.0f))
	{
		esi = 0u;
		if ((double)Matrix3x3_yy(matrix3x3) > (double)Matrix3x3_xx(matrix3x3))
			esi = 1u;
		if ((double)Matrix3x3_zz(matrix3x3) > FLOAT_AT((esi << 4) + matrix3x3))
			esi = 2u;
		edx = MatrixToQuaternionNextAxis(esi);
		edi = MatrixToQuaternionNextAxis(edx);
		quaternion_3 = quaternion;
		f0 = x87_round(sqrt(x87_round(x87_round(FLOAT_AT((esi << 4) + matrix3x3) - x87_round(FLOAT_AT((edi << 4) + matrix3x3) + FLOAT_AT(matrix3x3 + (edx << 4)))) + 1.0)));
		MEMF(quaternion_3 + esi * 4u) = (float)x87_round(0.5 * f0);
		if (!(-0.0001f < f0) || !(f0 < 0.0001f))
			f0 = x87_round(0.5 / f0);
		else
			f0 = 0.0f;
		Quaternion_w(quaternion_3) = (float)x87_round(x87_round(FLOAT_AT(matrix3x3 + (edi * 3u + edx) * 4u) - FLOAT_AT(matrix3x3 + (edx * 3u + edi) * 4u)) * f0);
		MEMF(quaternion_3 + edx * 4u) = (float)x87_round(x87_round(FLOAT_AT(matrix3x3 + (esi * 3u + edx) * 4u) + FLOAT_AT(matrix3x3 + (edx * 3u + esi) * 4u)) * f0);
		MEMF(quaternion_3 + edi * 4u) = (float)x87_round(x87_round(FLOAT_AT(matrix3x3 + (esi * 3u + edi) * 4u) + FLOAT_AT(matrix3x3 + (edi * 3u + esi) * 4u)) * f0);
		return;
	}
	quaternion_2 = quaternion;
	f0 = x87_round(sqrt(x87_round(f0 + 1.0)));
	Quaternion_w(quaternion_2) = (float)x87_round(0.5 * f0);
	f0 = x87_round(0.5 / f0);
	Quaternion_x(quaternion_2) = (float)x87_round(x87_round((double)Matrix3x3_zy(matrix3x3) - (double)Matrix3x3_yz(matrix3x3)) * f0);
	Quaternion_y(quaternion_2) = (float)x87_round(x87_round((double)Matrix3x3_xz(matrix3x3) - (double)Matrix3x3_zx(matrix3x3)) * f0);
	Quaternion_z(quaternion_2) = (float)x87_round(x87_round((double)Matrix3x3_yx(matrix3x3) - (double)Matrix3x3_xy(matrix3x3)) * f0);
}

/* Evaluates the blend curve QuaternionSlerp uses for its interpolation factor, from the parameter arg0
   and the quaternion dot product arg1. */
double QuaternionSlerpEase(uint32_t factor, uint32_t dot)
{
	double f0 = 0, f1 = 0;

	f0 = x87_round(1.0 - x87_round(x87_float(dot) * 0.8227969f));
	f1 = x87_float(factor);
	f0 = x87_round(x87_round(x87_round(x87_round(x87_round(x87_round(x87_round(f1 + f1) - 3.0) * x87_float(factor)) + 1.0) * x87_round(x87_round(f0 * f0) * 0.5854922f)) + 1.0) * x87_float(factor));
	return f0;
}

/* Copies the first element of each 12-byte row of the matrix at arg1 (offsets 0, 0xC, 0x18) into the
   three u32 slots at arg0. */
void MatrixGetColumnX(uint32_t vector, uint32_t matrix)
{
	uint32_t matrix3x3 = 0, vector3 = 0;

	matrix3x3 = matrix;
	vector3 = vector;
	Vector3_x_BITS(vector3) = Matrix3x3_xx_BITS(matrix3x3);
	Vector3_y_BITS(vector3) = Matrix3x3_yx_BITS(matrix3x3);
	Vector3_z_BITS(vector3) = Matrix3x3_zx_BITS(matrix3x3);
}

/* Copies the second element of each 12-byte row of the matrix at arg1 (offsets 4, 0x10, 0x1C) into the
   three u32 slots at arg0. */
uint32_t MatrixGetColumnY(uint32_t vector, uint32_t matrix)
{
	uint32_t matrix3x3 = 0, vector3 = 0;

	matrix3x3 = matrix;
	vector3 = vector;
	Vector3_x_BITS(vector3) = Matrix3x3_xy_BITS(matrix3x3);
	Vector3_y_BITS(vector3) = Matrix3x3_yy_BITS(matrix3x3);
	Vector3_z_BITS(vector3) = Matrix3x3_zy_BITS(matrix3x3);
	return vector3;
}

/* Copies the third element of each 12-byte row of the matrix at arg1 (offsets 8, 0x14, 0x20) into the
   three u32 slots at arg0. */
void MatrixGetColumnZ(uint32_t vector, uint32_t matrix)
{
	uint32_t matrix3x3 = 0, vector3 = 0;

	matrix3x3 = matrix;
	vector3 = vector;
	Vector3_x_BITS(vector3) = Matrix3x3_xz_BITS(matrix3x3);
	Vector3_y_BITS(vector3) = Matrix3x3_yz_BITS(matrix3x3);
	Vector3_z_BITS(vector3) = Matrix3x3_zz_BITS(matrix3x3);
}

/* Halves arg0 (after an initial shift by one) until it reaches zero and returns the number of halvings,
   i.e. the base-2 logarithm. */
uint32_t IntegerLog2(uint32_t value)
{
	uint32_t eax = 0, ecx = 0;

	ecx = (int32_t)value >> 1;
	eax = 0u;
	if (ecx != 0u)
	{
		do
		{
			ecx = (int32_t)ecx >> 1;
			eax++;
		} while (ecx != 0u);
	}
	return eax;
}

/* Reads arg2 triples of u32 values (arg2 times three) through vcFileReadU32s. */
void FileReadTriples(uint32_t file, uint32_t buffer, uint32_t count, uint32_t *p_eax, uint32_t *p_edx)
{
	count = count * 3u;
	x86_call(vcFileReadU32s_entry, 0x00000000u, 3, file, buffer, count);
	*p_eax = g_eax;
	*p_edx = g_edx;
}

/* Reads arg2 pairs of u32 values (arg2 times two) through vcFileReadU32s. */
void FileReadPairs(uint32_t file, uint32_t buffer, uint32_t count)
{
	uint32_t ignored = 0, ignored_2 = 0;

	count = count * 2u;
	x86_call(vcFileReadU32s_entry, 0x00000000u, 3, file, buffer, count);
	ignored = g_eax;
	ignored_2 = g_edx;
}

/* Reads arg2 groups of four u32 values through vcFileReadU32s. */
void FileReadQuads(uint32_t file, uint32_t buffer, uint32_t count)
{
	uint32_t ignored = 0, ignored_2 = 0;

	count = count * 4u;
	x86_call(vcFileReadU32s_entry, 0x00000000u, 3, file, buffer, count);
	ignored = g_eax;
	ignored_2 = g_edx;
}

/* Reads nine u32 values through vcFileReadU32s, enough for a 3x3 matrix. */
uint32_t FileReadMatrix(uint32_t file, uint32_t buffer)
{
	uint32_t count = 0, eax = 0, ignored = 0;

	count = 9u;
	x86_call(vcFileReadU32s_entry, 0x00115461u, 3, file, buffer, count);
	eax = g_eax;
	ignored = g_edx;
	return eax;
}

/* Reads 16 u32 values from the file arg0 into the buffer arg1 with vcFileReadU32s. MeshReadSubObjectList
   and vcMultiSub_Load use it. */
uint32_t FileReadU32Block(uint32_t file, uint32_t buffer)
{
	uint32_t count = 0, edx = 0, ignored = 0;

	count = 0x10u;
	x86_call(vcFileReadU32s_entry, 0x00115481u, 3, file, buffer, count);
	ignored = g_eax;
	edx = g_edx;
	return edx;
}

/* Returns a random float in the range starting at arg0 with width arg1 by calling vcRandomSpread and
   rounding the scaled result. */
void RandomSpreadRange(uint32_t center, uint32_t spread, uint32_t *p_ecx, double *p_f0)
{
	uint32_t saved_spread = 0, saved_center = 0;
	double f0 = 0;

	saved_center = center;
	saved_spread = spread;
	g_ecx = *p_ecx;
	x86_call(vcRandomSpread_entry, 0x00115495u, 0);
	*p_ecx = g_ecx;
	f0 = x87_pop();
	f0 = x87_round(x87_round(f0 * x87_float(saved_spread)) + x87_float(saved_center));
	*p_f0 = f0;
}

/* Normalizes the 3D vector at arg0 in place, returning early when its length is below 0.0001. */
void Vector3Normalize(uint32_t vector)
{
	uint32_t vector3 = 0, vector3_2 = 0, vector3_3 = 0;
	uint32_t stack = 0, stack_8 = 0;
	double f0 = 0, f1 = 0, t1 = 0, t2 = 0;

	vector3 = vector;
	vector3_2 = vector;
	t1 = x87_round((double)Vector3_z(vector3) * (double)Vector3_z(vector3_2));
	stack_8 = float_to_bits((float)x87_round(t1 + x87_round(x87_round((double)Vector3_y(vector3) * (double)Vector3_y(vector3_2)) + x87_round((double)Vector3_x(vector3) * (double)Vector3_x(vector3_2)))));
	f0 = x87_round(sqrt(x87_float(stack_8)));
	stack_8 = float_to_bits((float)f0);
	if (f0 < 0.0001f)
		return;
	stack = float_to_bits((float)x87_round(1.0 / x87_float(stack_8)));
	vector3 = vector;
	vector3_3 = vector;
	f1 = x87_round((double)Vector3_y(vector3) * x87_float(stack));
	t2 = x87_round((double)Vector3_z(vector3) * x87_float(stack));
	Vector3_x(vector3_3) = (float)x87_round((double)Vector3_x(vector3) * x87_float(stack));
	Vector3_y(vector3_3) = (float)f1;
	Vector3_z(vector3_3) = (float)t2;
}

/* Normalizes the 3-float vector at arg1 into arg0, writing zeros when the length is zero and otherwise
   returning the length. */
void Vector3NormalizeReturnLength(uint32_t result, uint32_t vector, uint32_t *p_ecx, double *p_f0)
{
	uint32_t ecx = 0, vector3 = 0, vector3_2 = 0, vector3_3 = 0;
	uint32_t stack = 0, stack_8 = 0;
	double f0 = 0, f1 = 0, t1 = 0, t2 = 0;

	vector3 = vector;
	vector3_2 = vector;
	t1 = x87_round((double)Vector3_z(vector3) * (double)Vector3_z(vector3_2));
	stack_8 = float_to_bits((float)x87_round(t1 + x87_round(x87_round((double)Vector3_y(vector3) * (double)Vector3_y(vector3_2)) + x87_round((double)Vector3_x(vector3) * (double)Vector3_x(vector3_2)))));
	f0 = x87_round(sqrt(x87_float(stack_8)));
	stack_8 = float_to_bits((float)f0);
	if (f0 != 0.0f)
	{
		stack = float_to_bits((float)x87_round(1.0 / x87_float(stack_8)));
		vector3 = vector;
		vector3_3 = result;
		f1 = x87_round((double)Vector3_y(vector3) * x87_float(stack));
		t2 = x87_round((double)Vector3_z(vector3) * x87_float(stack));
		Vector3_x(vector3_3) = (float)x87_round((double)Vector3_x(vector3) * x87_float(stack));
		Vector3_y(vector3_3) = (float)f1;
		Vector3_z(vector3_3) = (float)t2;
		f0 = x87_float(stack_8);
		*p_ecx = vector3_2;
		*p_f0 = f0;
		return;
	}
	vector3_3 = result;
	f0 = 0.0f;
	ecx = 0u;
	Vector3_x_BITS(vector3_3) = 0u;
	Vector3_y_BITS(vector3_3) = 0u;
	Vector3_z_BITS(vector3_3) = 0u;
	*p_ecx = ecx;
	*p_f0 = f0;
}

/* Returns the length of the difference between the two 3D vectors passed in registers; called by nobody
   in the decompiled C. */
void Vector3Distance(uint32_t point_a, uint32_t point_b, uint32_t *p_eax, uint32_t *p_ecx, double *p_f0)
{
	uint32_t eax = 0, ebx = 0, ecx = 0, point_a_2 = 0, point_b_2 = 0;
	uint32_t stack = 0, stack_14 = 0, stack_18 = 0;
	double f1 = 0, t1 = 0, t2 = 0;

	g_esp = g_esp - 0xCu;
	stack_18 = g_esp;
	point_a_2 = point_a;
	point_b_2 = point_b;
	eax = stack_18;
	f1 = x87_round(FLOAT_AT(point_a_2 + 4u) - FLOAT_AT(point_b_2 + 4u));
	t1 = x87_round(FLOAT_AT(point_a_2 + 8u) - FLOAT_AT(point_b_2 + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(point_a_2) - FLOAT_AT(point_b_2));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	stack_18 = g_esp;
	stack_14 = g_esp;
	ebx = stack_14;
	ecx = stack_18;
	t2 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
	stack = float_to_bits((float)x87_round(t2 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx)))));
	*p_f0 = x87_round(sqrt(x87_float(stack)));
	g_esp = g_esp + 0xCu;
	*p_eax = eax;
	*p_ecx = ecx;
}

/* Computes the squared distance between the two 3-float vectors it is given by subtracting them and
   dot-producting the difference, storing it through p_f0. */
double Vector3DistanceSquared(uint32_t point_a, uint32_t point_b)
{
	uint32_t eax = 0, ebx = 0, ecx = 0, point_a_2 = 0, point_b_2 = 0;
	uint32_t stack = 0, stack_14 = 0, stack_18 = 0;
	double f0 = 0, f1 = 0, t1 = 0, t2 = 0;

	g_esp = g_esp - 0xCu;
	stack_18 = g_esp;
	point_a_2 = point_a;
	point_b_2 = point_b;
	eax = stack_18;
	f1 = x87_round(FLOAT_AT(point_a_2 + 4u) - FLOAT_AT(point_b_2 + 4u));
	t1 = x87_round(FLOAT_AT(point_a_2 + 8u) - FLOAT_AT(point_b_2 + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(point_a_2) - FLOAT_AT(point_b_2));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	stack_18 = g_esp;
	stack_14 = g_esp;
	ebx = stack_14;
	ecx = stack_18;
	t2 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
	stack = float_to_bits((float)x87_round(t2 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx)))));
	f0 = x87_float(stack);
	g_esp = g_esp + 0xCu;
	return f0;
}

/* Returns the square root of the three floats at arg0 dotted with themselves, the dot rounded to a float
   first; vcShadowDraw uses it. */
double Vector3Length(uint32_t vector)
{
	uint32_t vector3 = 0, vector3_2 = 0;
	uint32_t stack = 0;
	double f0 = 0, t1 = 0;

	vector3 = vector;
	vector3_2 = vector;
	t1 = x87_round((double)Vector3_z(vector3) * (double)Vector3_z(vector3_2));
	stack = float_to_bits((float)x87_round(t1 + x87_round(x87_round((double)Vector3_y(vector3) * (double)Vector3_y(vector3_2)) + x87_round((double)Vector3_x(vector3) * (double)Vector3_x(vector3_2)))));
	f0 = x87_round(sqrt(x87_float(stack)));
	return f0;
}

/* Builds two perpendicular unit vectors into arg1 and arg2 from the unit vector at arg0 by crossing it
   with an axis chosen from the sign of its Y component and normalizing with Vector3Normalize. */
void Vector3BuildBasis(uint32_t direction, uint32_t tangent, uint32_t bitangent)
{
	uint32_t vector3 = 0, vector3_2 = 0, vector3_3 = 0, vector3_4 = 0;
	double y = 0;

	vector3 = direction;
	if (0.9999f < (double)Vector3_y(vector3) && (double)Vector3_y(vector3) < 1.0001f)
	{
		vector3_2 = tangent;
		Vector3_y_BITS(vector3_2) = 0u;
		Vector3_z_BITS(vector3_2) = 0xBF800000u;
		y = (double)Vector3_y(vector3_2);
		vector3_3 = bitangent;
		Vector3_x_BITS(vector3_2) = 0u;
		vector3_4 = vector3_3;
		Vector3_x(vector3_3) = (float)x87_round(x87_round(y * (double)Vector3_z(vector3)) - x87_round((double)Vector3_z(vector3_2) * (double)Vector3_y(vector3)));
		Vector3_y(vector3_3) = (float)x87_round(x87_round((double)Vector3_x(vector3) * (double)Vector3_z(vector3_2)) - x87_round((double)Vector3_z(vector3) * (double)Vector3_x(vector3_2)));
		Vector3_z(vector3_3) = (float)x87_round(x87_round((double)Vector3_x(vector3_2) * (double)Vector3_y(vector3)) - x87_round((double)Vector3_y(vector3_2) * (double)Vector3_x(vector3)));
		Vector3Normalize(vector3_4);
		vector3_4 = vector3_2;
		Vector3_x(vector3_2) = (float)x87_round(x87_round((double)Vector3_z(vector3_3) * (double)Vector3_y(vector3)) - x87_round((double)Vector3_z(vector3) * (double)Vector3_y(vector3_3)));
		Vector3_y(vector3_2) = (float)x87_round(x87_round((double)Vector3_z(vector3) * (double)Vector3_x(vector3_3)) - x87_round((double)Vector3_x(vector3) * (double)Vector3_z(vector3_3)));
		Vector3_z(vector3_2) = (float)x87_round(x87_round((double)Vector3_x(vector3) * (double)Vector3_y(vector3_3)) - x87_round((double)Vector3_x(vector3_3) * (double)Vector3_y(vector3)));
		Vector3Normalize(vector3_4);
		return;
	}
	if (!(-1.0001f < (double)Vector3_y(vector3)) || !((double)Vector3_y(vector3) < -0.9999f))
	{
		vector3_2 = tangent;
		Vector3_y_BITS(vector3_2) = 0x3F800000u;
		Vector3_z_BITS(vector3_2) = 0u;
		y = (double)Vector3_y(vector3_2);
		vector3_3 = bitangent;
		Vector3_x_BITS(vector3_2) = 0u;
		vector3_4 = vector3_3;
		Vector3_x(vector3_3) = (float)x87_round(x87_round(y * (double)Vector3_z(vector3)) - x87_round((double)Vector3_z(vector3_2) * (double)Vector3_y(vector3)));
		Vector3_y(vector3_3) = (float)x87_round(x87_round((double)Vector3_x(vector3) * (double)Vector3_z(vector3_2)) - x87_round((double)Vector3_z(vector3) * (double)Vector3_x(vector3_2)));
		Vector3_z(vector3_3) = (float)x87_round(x87_round((double)Vector3_x(vector3_2) * (double)Vector3_y(vector3)) - x87_round((double)Vector3_y(vector3_2) * (double)Vector3_x(vector3)));
		Vector3Normalize(vector3_4);
		vector3_4 = vector3_2;
		Vector3_x(vector3_2) = (float)x87_round(x87_round((double)Vector3_z(vector3_3) * (double)Vector3_y(vector3)) - x87_round((double)Vector3_z(vector3) * (double)Vector3_y(vector3_3)));
		Vector3_y(vector3_2) = (float)x87_round(x87_round((double)Vector3_z(vector3) * (double)Vector3_x(vector3_3)) - x87_round((double)Vector3_x(vector3) * (double)Vector3_z(vector3_3)));
		Vector3_z(vector3_2) = (float)x87_round(x87_round((double)Vector3_x(vector3) * (double)Vector3_y(vector3_3)) - x87_round((double)Vector3_x(vector3_3) * (double)Vector3_y(vector3)));
		Vector3Normalize(vector3_4);
		return;
	}
	vector3_2 = tangent;
	Vector3_y_BITS(vector3_2) = 0u;
	Vector3_z_BITS(vector3_2) = 0x3F800000u;
	y = (double)Vector3_y(vector3_2);
	vector3_3 = bitangent;
	Vector3_x_BITS(vector3_2) = 0u;
	vector3_4 = vector3_3;
	Vector3_x(vector3_3) = (float)x87_round(x87_round(y * (double)Vector3_z(vector3)) - x87_round((double)Vector3_z(vector3_2) * (double)Vector3_y(vector3)));
	Vector3_y(vector3_3) = (float)x87_round(x87_round((double)Vector3_x(vector3) * (double)Vector3_z(vector3_2)) - x87_round((double)Vector3_z(vector3) * (double)Vector3_x(vector3_2)));
	Vector3_z(vector3_3) = (float)x87_round(x87_round((double)Vector3_x(vector3_2) * (double)Vector3_y(vector3)) - x87_round((double)Vector3_y(vector3_2) * (double)Vector3_x(vector3)));
	Vector3Normalize(vector3_4);
	vector3_4 = vector3_2;
	Vector3_x(vector3_2) = (float)x87_round(x87_round((double)Vector3_z(vector3_3) * (double)Vector3_y(vector3)) - x87_round((double)Vector3_z(vector3) * (double)Vector3_y(vector3_3)));
	Vector3_y(vector3_2) = (float)x87_round(x87_round((double)Vector3_z(vector3) * (double)Vector3_x(vector3_3)) - x87_round((double)Vector3_x(vector3) * (double)Vector3_z(vector3_3)));
	Vector3_z(vector3_2) = (float)x87_round(x87_round((double)Vector3_x(vector3) * (double)Vector3_y(vector3_3)) - x87_round((double)Vector3_x(vector3_3) * (double)Vector3_y(vector3)));
	Vector3Normalize(vector3_4);
}

/* Builds a rotation matrix from a direction vector (its +0/+4/+8 floats), choosing a reference axis from
   the direction's y component and filling the other columns with the cross products of the direction and
   that axis, passing each through VectorNormalize. */
void OrthonormalBasisBuildFromDirection(uint32_t matrix, uint32_t direction, uint32_t *p_eax, uint32_t *p_ecx, uint32_t *p_ebp)
{
	uint32_t direction_2 = 0, direction_3 = 0, eax = 0, ebx = 0, ecx = 0, edx = 0, ignored = 0, vector = 0;
	uint32_t stack_1C = 0, stack = 0, saved_direction = 0, saved_matrix = 0;
	double f0 = 0, f1 = 0, ignored64 = 0;

	g_esp = g_esp - 0x18u;
	saved_matrix = matrix;
	saved_direction = direction;
	direction_2 = direction;
	if (!(0.9999f < FLOAT_AT(direction_2 + 4u)) || !(FLOAT_AT(direction_2 + 4u) < 1.0001f))
	{
		if (!(-1.0001f < FLOAT_AT(direction_2 + 4u)) || !(FLOAT_AT(direction_2 + 4u) < -0.9999f))
		{
			MEM32(g_esp + 4u) = 0x3F800000u;
			MEM32(g_esp + 8u) = 0u;
		}
		else
		{
			MEM32(g_esp + 4u) = 0u;
			MEM32(g_esp + 8u) = 0x3F800000u;
		}
	}
	else
	{
		MEM32(g_esp + 4u) = 0u;
		MEM32(g_esp + 8u) = 0xBF800000u;
	}
	MEM32(g_esp) = 0u;
	stack_1C = g_esp;
	stack = g_esp + 0xCu;
	ebx = stack_1C;
	direction_3 = direction;
	eax = stack;
	f0 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(direction_3 + 8u)) - x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(direction_3 + 4u)));
	f1 = x87_round(x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(direction_3)) - x87_round(FLOAT_AT(ebx) * FLOAT_AT(direction_3 + 8u)));
	MEMF(eax + 8u) = (float)x87_round(x87_round(FLOAT_AT(ebx) * FLOAT_AT(direction_3 + 4u)) - x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(direction_3)));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax) = (float)f0;
	vector = g_esp + 0xCu;
	VectorNormalize(direction_3, vector, &ignored, &ebx, p_ebp, &ignored64);
	stack = g_esp + 0xCu;
	stack_1C = g_esp;
	ebx = saved_direction;
	ecx = stack;
	eax = stack_1C;
	f0 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 8u)) - x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 4u)));
	f1 = x87_round(x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx)) - x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx + 8u)));
	MEMF(eax + 8u) = (float)x87_round(x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx + 4u)) - x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx)));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax) = (float)f0;
	vector = g_esp;
	VectorNormalize(ecx, vector, &ignored, &ebx, p_ebp, &ignored64);
	eax = saved_matrix;
	MEM32(eax + 8u) = MEM32(direction_2);
	MEM32(eax + 0x14u) = MEM32(direction_2 + 4u);
	edx = MEM32(g_esp);
	MEM32(eax + 0x20u) = MEM32(direction_2 + 8u);
	ecx = MEM32(g_esp + 4u);
	MEM32(eax + 4u) = edx;
	edx = MEM32(g_esp + 8u);
	MEM32(eax + 0x10u) = ecx;
	ecx = MEM32(g_esp + 0xCu);
	MEM32(eax + 0x1Cu) = edx;
	edx = MEM32(g_esp + 0x10u);
	MEM32(eax) = ecx;
	ecx = MEM32(g_esp + 0x14u);
	MEM32(eax + 0xCu) = edx;
	MEM32(eax + 0x18u) = ecx;
	g_esp = g_esp + 0x18u;
	*p_eax = eax;
	*p_ecx = ecx;
}

/* Spherically interpolates quaternions arg1 and arg2 by factor arg3 into arg0, using their dot product
   and falling back to linear blending (or QuaternionSlerpEase) when they are nearly parallel or
   opposite. */
void QuaternionSlerp(uint32_t result, uint32_t from, uint32_t to, uint32_t factor)
{
	uint32_t dot = 0, factor_2 = 0, quaternion = 0, quaternion_2 = 0, quaternion_3 = 0, quaternion_4 = 0;
	uint32_t stack = 0, stack_8 = 0, stack_C = 0, stack_10 = 0, stack_14 = 0, stack_18 = 0, saved_to = 0, saved_from = 0, saved_result = 0;
	double f0 = 0, f0_2 = 0, f1 = 0, x = 0, y = 0, z = 0, t1 = 0, t2 = 0, t3 = 0;

	saved_result = result;
	saved_from = from;
	saved_to = to;
	quaternion = from;
	quaternion_2 = to;
	t1 = x87_round((double)Quaternion_w(quaternion) * (double)Quaternion_w(quaternion_2));
	stack_18 = float_to_bits((float)x87_round(x87_round((double)Quaternion_x(quaternion) * (double)Quaternion_x(quaternion_2)) + x87_round(t1 + x87_round(x87_round((double)Quaternion_z(quaternion) * (double)Quaternion_z(quaternion_2)) + x87_round((double)Quaternion_y(quaternion) * (double)Quaternion_y(quaternion_2))))));
	stack_14 = stack_18;
	if (!(x87_float(stack_18) >= 1.0))
	{
		if (!(x87_float(stack_18) >= 0.70710677f))
		{
			quaternion_3 = to;
			if (!(x87_float(stack_18) < 0.0f))
			{
				stack_10 = Quaternion_x_BITS(quaternion_3);
				stack_C = Quaternion_y_BITS(quaternion_3);
				stack_8 = Quaternion_z_BITS(quaternion_3);
				stack = Quaternion_w_BITS(quaternion_3);
			}
			else
			{
				stack_14 = float_to_bits((float)-x87_float(stack_18));
				stack_10 = float_to_bits((float)-(double)Quaternion_x(quaternion_3));
				stack_C = float_to_bits((float)-(double)Quaternion_y(quaternion_3));
				stack_8 = float_to_bits((float)-(double)Quaternion_z(quaternion_3));
				stack = float_to_bits((float)-(double)Quaternion_w(quaternion_3));
			}
			if (!(x87_round(1.0 - x87_float(stack_14)) > 0.001f))
			{
				f0_2 = x87_round(1.0 - x87_float(factor));
				f1 = x87_float(factor);
			}
			else
			{
				f0_2 = x87_CIacos(0x115B3Au, x87_float(stack_14));
				stack_14 = float_to_bits((float)f0_2);
				stack_18 = float_to_bits((float)x87_round(1.0 / x87_sin(f0_2)));
				f0_2 = x87_round(x87_sin(x87_round(x87_round(1.0 - x87_float(factor)) * x87_float(stack_14))) * x87_float(stack_18));
				f1 = x87_round(x87_sin(x87_round(x87_float(stack_14) * x87_float(factor))) * x87_float(stack_18));
			}
			quaternion_3 = from;
			quaternion_2 = result;
			Quaternion_x(quaternion_2) = (float)x87_round(x87_round(f0_2 * (double)Quaternion_x(quaternion_3)) + x87_round(x87_float(stack_10) * f1));
			Quaternion_y(quaternion_2) = (float)x87_round(x87_round(f0_2 * (double)Quaternion_y(quaternion_3)) + x87_round(x87_float(stack_C) * f1));
			Quaternion_z(quaternion_2) = (float)x87_round(x87_round(f0_2 * (double)Quaternion_z(quaternion_3)) + x87_round(x87_float(stack_8) * f1));
			t2 = f1;
			Quaternion_w(quaternion_2) = (float)x87_round(x87_round(f0_2 * (double)Quaternion_w(quaternion_3)) + x87_round(x87_float(stack) * t2));
			return;
		}
		if (!(x87_float(factor) < 0.5))
		{
			dot = stack_18;
			factor_2 = float_to_bits((float)x87_round(1.0 - x87_float(factor)));
			f0 = QuaternionSlerpEase(factor_2, dot);
			f0 = x87_round(1.0 - f0);
		}
		else
		{
			dot = stack_18;
			factor_2 = factor;
			f0 = QuaternionSlerpEase(factor_2, dot);
		}
		quaternion_2 = saved_from;
		f1 = x87_round(1.0 - f0);
		quaternion_3 = saved_result;
		quaternion_4 = saved_to;
		Quaternion_x(quaternion_3) = (float)x87_round(x87_round(f1 * (double)Quaternion_x(quaternion_2)) + x87_round(f0 * (double)Quaternion_x(quaternion_4)));
		Quaternion_y(quaternion_3) = (float)x87_round(x87_round(f1 * (double)Quaternion_y(quaternion_2)) + x87_round(f0 * (double)Quaternion_y(quaternion_4)));
		Quaternion_z(quaternion_3) = (float)x87_round(x87_round(f1 * (double)Quaternion_z(quaternion_2)) + x87_round(f0 * (double)Quaternion_z(quaternion_4)));
		t3 = x87_round(f1 * (double)Quaternion_w(quaternion_2));
		f0 = x87_round(t3 + x87_round(f0 * (double)Quaternion_w(quaternion_4)));
		Quaternion_w(quaternion_3) = (float)f0;
		z = (double)Quaternion_z(quaternion_3);
		y = (double)Quaternion_y(quaternion_3);
		x = (double)Quaternion_x(quaternion_3);
		f0 = x87_round(1.0 / x87_round(sqrt(x87_round(x87_round(x87_round(x87_round(z * z) + x87_round(f0 * f0)) + x87_round(x * x)) + x87_round(y * y)))));
		Quaternion_x(quaternion_3) = (float)x87_round(f0 * (double)Quaternion_x(quaternion_3));
		Quaternion_y(quaternion_3) = (float)x87_round(f0 * (double)Quaternion_y(quaternion_3));
		Quaternion_z(quaternion_3) = (float)x87_round(f0 * (double)Quaternion_z(quaternion_3));
		Quaternion_w(quaternion_3) = (float)x87_round(f0 * (double)Quaternion_w(quaternion_3));
		return;
	}
	quaternion_3 = to;
	quaternion_2 = result;
	Quaternion_x_BITS(quaternion_2) = Quaternion_x_BITS(quaternion_3);
	Quaternion_y_BITS(quaternion_2) = Quaternion_y_BITS(quaternion_3);
	Quaternion_z_BITS(quaternion_2) = Quaternion_z_BITS(quaternion_3);
	Quaternion_w_BITS(quaternion_2) = Quaternion_w_BITS(quaternion_3);
}

/* Builds a spread direction from vcRandomSpread and vcRandomUnit angles and transforms it by the given
   matrix, passing it through VectorNormalize. */
uint32_t DirectionBuildRandomSpread(uint32_t ecx, uint32_t ebp, uint32_t direction, uint32_t matrix, uint32_t spread)
{
	uint32_t eax = 0, ebx = 0, ecx_2 = 0, ignored = 0, vector = 0;
	uint32_t stack_1FFFF8 = 0, saved_matrix = 0, saved_direction = 0;
	double f0 = 0, f0_2 = 0, f1 = 0, ignored64 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0;

	g_esp = g_esp - 0xCu;
	saved_direction = direction;
	saved_matrix = matrix;
	stack_1FFFF8 = spread;
	g_ecx = ecx;
	x86_call(vcRandomSpread_entry, 0x00115BD9u, 0);
	ecx = g_ecx;
	f0 = x87_pop();
	stack_1FFFF8 = float_to_bits((float)x87_round(x87_round(f0 * x87_float(stack_1FFFF8)) * 0.017453292f));
	x86_call(vcRandomUnit_entry, 0x00115BECu, 0);
	ecx = g_ecx;
	f0 = x87_pop();
	f0 = x87_round(x87_round(f0 * 3.6e+02) * 0.017453292f);
	f1 = x87_sin(x87_float(stack_1FFFF8));
	MEMF(g_esp) = (float)x87_round(x87_cos(f0) * f1);
	t1 = f1;
	MEMF(g_esp + 4u) = (float)x87_round(x87_sin(f0) * t1);
	f0_2 = x87_float(stack_1FFFF8);
	stack_1FFFF8 = g_esp;
	MEMF(g_esp + 8u) = (float)x87_cos(f0_2);
	eax = saved_direction;
	ebx = saved_matrix;
	ecx_2 = stack_1FFFF8;
	t2 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx_2 + 8u));
	t3 = x87_round(FLOAT_AT(ebx + 0x14u) * FLOAT_AT(ecx_2 + 8u));
	f1 = x87_round(t3 + x87_round(x87_round(FLOAT_AT(ebx + 0x10u) * FLOAT_AT(ecx_2 + 4u)) + x87_round(FLOAT_AT(ebx + 0xCu) * FLOAT_AT(ecx_2))));
	t4 = x87_round(FLOAT_AT(ebx + 0x20u) * FLOAT_AT(ecx_2 + 8u));
	t5 = x87_round(t4 + x87_round(x87_round(FLOAT_AT(ebx + 0x1Cu) * FLOAT_AT(ecx_2 + 4u)) + x87_round(FLOAT_AT(ebx + 0x18u) * FLOAT_AT(ecx_2))));
	MEMF(eax) = (float)x87_round(t2 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx_2 + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx_2))));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t5;
	ecx_2 = saved_direction;
	vector = ecx_2;
	VectorNormalize(ecx_2, vector, &ignored, &ebx, &ebp, &ignored64);
	g_esp = g_esp + 0xCu;
	return ebp;
}

/* Clamps the components ecx and edi of the vector at esi into the ranges given by ebx and arg0, writing
   the result to edx and returning 1 when the vector was already inside and 0 when it was clamped. */
uint32_t VectorClampToBounds(uint32_t ecx, uint32_t edx, uint32_t ebx, uint32_t esi, uint32_t edi, uint32_t maximum)
{
	uint32_t eax = 0, ebp = 0, maximum_2 = 0;

	Vector3_x_BITS(edx) = Vector3_x_BITS(esi);
	Vector3_y_BITS(edx) = Vector3_y_BITS(esi);
	Vector3_z_BITS(edx) = Vector3_z_BITS(esi);
	ebp = 1u;
	if (FLOAT_AT(esi + ecx * 4u) < FLOAT_AT(ebx + ecx * 4u))
	{
		eax = MEM32(ebx + ecx * 4u);
		ebp = 0u;
		MEM32(edx + ecx * 4u) = eax;
		if (FLOAT_AT(esi + edi * 4u) < FLOAT_AT(ebx + edi * 4u))
		{
			eax = 0u;
			MEM32(edx + edi * 4u) = MEM32(ebx + edi * 4u);
			return eax;
		}
		maximum_2 = maximum;
		if (!(FLOAT_AT(esi + edi * 4u) > FLOAT_AT(maximum_2 + edi * 4u)))
		{
			eax = ebp;
			return eax;
		}
		eax = 0u;
		MEM32(edx + edi * 4u) = MEM32(maximum_2 + edi * 4u);
		return eax;
	}
	if (FLOAT_AT(esi + ecx * 4u) > FLOAT_AT(maximum + ecx * 4u))
	{
		eax = MEM32(maximum + ecx * 4u);
		ebp = 0u;
		MEM32(edx + ecx * 4u) = eax;
	}
	if (FLOAT_AT(esi + edi * 4u) < FLOAT_AT(ebx + edi * 4u))
	{
		eax = 0u;
		MEM32(edx + edi * 4u) = MEM32(ebx + edi * 4u);
		return eax;
	}
	maximum_2 = maximum;
	if (!(FLOAT_AT(esi + edi * 4u) > FLOAT_AT(maximum_2 + edi * 4u)))
	{
		eax = ebp;
		return eax;
	}
	eax = 0u;
	MEM32(edx + edi * 4u) = MEM32(maximum_2 + edi * 4u);
	return eax;
}

/* Computes the point on the segment from arg1 to arg2 (direction arg3, length arg4) closest to point
   arg0 by projecting arg0-arg1 onto arg3, clamping the projection to arg1 when it is negative and to
   arg2 when it exceeds arg4, and stores it in the output arg5. */
void VectorClosestPointOnSegment(uint32_t point, uint32_t start, uint32_t end, uint32_t direction, uint32_t length, uint32_t closest)
{
	uint32_t closest_2 = 0, closest_3 = 0, direction_2 = 0, eax = 0, ecx = 0, end_2 = 0, point_2 = 0, start_2 = 0, start_3 = 0;
	uint32_t stack = 0, stack_14 = 0;
	double f1 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0;

	g_esp = g_esp - 0xCu;
	stack_14 = g_esp;
	point_2 = point;
	start_2 = start;
	eax = stack_14;
	f1 = x87_round(FLOAT_AT(point_2 + 4u) - FLOAT_AT(start_2 + 4u));
	t1 = x87_round(FLOAT_AT(point_2 + 8u) - FLOAT_AT(start_2 + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(point_2) - FLOAT_AT(start_2));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	stack = g_esp;
	direction_2 = direction;
	ecx = stack;
	t2 = x87_round(FLOAT_AT(direction_2 + 8u) * FLOAT_AT(ecx + 8u));
	stack_14 = float_to_bits((float)x87_round(t2 + x87_round(x87_round(FLOAT_AT(direction_2 + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(direction_2) * FLOAT_AT(ecx)))));
	stack = stack_14;
	if (!(x87_float(stack_14) < 0.0f))
	{
		if (!(x87_float(stack_14) > x87_float(length)))
		{
			direction_2 = direction;
			start_2 = start;
			closest_3 = closest;
			t3 = x87_round(FLOAT_AT(direction_2 + 8u) * x87_float(stack));
			t4 = x87_round(x87_round(FLOAT_AT(direction_2) * x87_float(stack)) + FLOAT_AT(start_2));
			t5 = x87_round(x87_round(FLOAT_AT(direction_2 + 4u) * x87_float(stack)) + FLOAT_AT(start_2 + 4u));
			MEMF(closest_3 + 8u) = (float)x87_round(t3 + FLOAT_AT(start_2 + 8u));
			MEMF(closest_3) = (float)t4;
			MEMF(closest_3 + 4u) = (float)t5;
			g_esp = g_esp + 0xCu;
			return;
		}
		end_2 = end;
		closest_2 = closest;
		MEM32(closest_2) = MEM32(end_2);
		MEM32(closest_2 + 4u) = MEM32(end_2 + 4u);
		MEM32(closest_2 + 8u) = MEM32(end_2 + 8u);
		g_esp = g_esp + 0xCu;
		return;
	}
	start_3 = start;
	closest_2 = closest;
	MEM32(closest_2) = MEM32(start_3);
	MEM32(closest_2 + 4u) = MEM32(start_3 + 4u);
	MEM32(closest_2 + 8u) = MEM32(start_3 + 8u);
	g_esp = g_esp + 0xCu;
}

/* Sets the 3x3 matrix at arg1 to identity with Matrix3x3Identity and zeroes the three floats at arg2. */
uint32_t Matrix3x3IdentityAndZeroVector(uint32_t matrix, uint32_t vector)
{
	uint32_t ignored = 0, ignored_2 = 0, matrix_2 = 0, vector3 = 0;
	uint32_t saved_vector = 0;

	saved_vector = vector;
	matrix_2 = matrix;
	Matrix3x3Identity(matrix_2, &ignored, &ignored_2);
	vector3 = saved_vector;
	Vector3_x_BITS(vector3) = 0u;
	Vector3_y_BITS(vector3) = 0u;
	Vector3_z_BITS(vector3) = 0u;
	return vector3;
}

/* Computes two vector differences, their cross product, calls VectorNormalize, and stores the dot
   product at offset 0xC of the object passed in esi_2. */
uint32_t VectorComputeCrossAndDot(uint32_t ebp, uint32_t plane, uint32_t point_a, uint32_t point_b, uint32_t point_c)
{
	uint32_t eax = 0, ebx = 0, ecx = 0, ignored = 0, plane_2 = 0, plane_3 = 0, point_a_2 = 0, point_b_2 = 0, point_b_3 = 0, point_c_2 = 0, vector = 0;
	uint32_t stack_1C = 0, stack = 0, saved_point_a = 0, saved_plane = 0;
	double f0 = 0, f1 = 0, ignored64 = 0, t1 = 0, t2 = 0, t3 = 0;

	g_esp = g_esp - 0x18u;
	saved_plane = plane;
	saved_point_a = point_a;
	plane_2 = plane;
	stack = g_esp + 0xCu;
	point_b_2 = point_b;
	point_a_2 = point_a;
	eax = stack;
	f1 = x87_round(FLOAT_AT(point_b_2 + 4u) - FLOAT_AT(point_a_2 + 4u));
	t1 = x87_round(FLOAT_AT(point_b_2 + 8u) - FLOAT_AT(point_a_2 + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(point_b_2) - FLOAT_AT(point_a_2));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	stack = g_esp;
	point_c_2 = point_c;
	point_b_3 = point_b;
	eax = stack;
	f1 = x87_round(FLOAT_AT(point_c_2 + 4u) - FLOAT_AT(point_b_3 + 4u));
	t2 = x87_round(FLOAT_AT(point_c_2 + 8u) - FLOAT_AT(point_b_3 + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(point_c_2) - FLOAT_AT(point_b_3));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t2;
	stack = g_esp;
	stack_1C = g_esp + 0xCu;
	ebx = stack_1C;
	ecx = stack;
	plane_3 = plane;
	f0 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 8u)) - x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 4u)));
	f1 = x87_round(x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx)) - x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx + 8u)));
	MEMF(plane_3 + 8u) = (float)x87_round(x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx + 4u)) - x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx)));
	MEMF(plane_3 + 4u) = (float)f1;
	MEMF(plane_3) = (float)f0;
	vector = plane_2;
	VectorNormalize(ecx, vector, &ignored, &ebx, &ebp, &ignored64);
	ebx = saved_plane;
	ecx = saved_point_a;
	t3 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
	stack_1C = float_to_bits((float)x87_round(t3 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx)))));
	MEM32(plane_2 + 0xCu) = stack_1C;
	g_esp = g_esp + 0x18u;
	return ebp;
}

void Vector3DotProduct_entry(void)
{
	x87_push(Vector3DotProduct(ARG32(0), ARG32(1)));
	g_esp += 4u;
}

void Vector3CrossProduct_entry(void)
{
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	Vector3CrossProduct(ARG32(0), ARG32(1), ARG32(2), &eax_out, &ecx_out);
	g_eax = eax_out;
	g_ecx = ecx_out;
	g_esp += 4u;
}

void VectorAdd_entry(void)
{
	VectorAdd(ARG32(0), ARG32(1), ARG32(2));
	g_esp += 4u;
}

void VectorSubtract_entry(void)
{
	g_ecx = VectorSubtract(ARG32(0), ARG32(1), ARG32(2));
	g_esp += 4u;
}

void VectorScale_entry(void)
{
	g_eax = VectorScale(ARG32(0), ARG32(1), ARG32(2));
	g_esp += 4u;
}

void VectorScaleReturn_entry(void)
{
	VectorScaleReturn();
	g_esp += 4u;
}

void VectorScaleAdd_entry(void)
{
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	VectorScaleAdd(ARG32(0), ARG32(1), ARG32(2), ARG32(3), &eax_out, &ecx_out);
	g_eax = eax_out;
	g_ecx = ecx_out;
	g_esp += 4u;
}

void VectorLerp_entry(void)
{
	g_eax = VectorLerp(ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_esp += 4u;
}

void VectorNormalize_entry(void)
{
	uint32_t eax_out = g_eax;
	uint32_t ebx_out = g_ebx;
	uint32_t ebp_out = g_ebp;
	double f0_out;
	VectorNormalize(g_ecx, ARG32(0), &eax_out, &ebx_out, &ebp_out, &f0_out);
	g_eax = eax_out;
	g_ebx = ebx_out;
	g_ebp = ebp_out;
	x87_push(f0_out);
	g_esp += 4u;
}

void VectorDistance_entry(void)
{
	x87_push(VectorDistance(ARG32(0), ARG32(1)));
	g_esp += 4u;
}

void Matrix3x3MultiplyVector_entry(void)
{
	g_eax = Matrix3x3MultiplyVector(ARG32(0), ARG32(1), ARG32(2));
	g_esp += 4u;
}

void Matrix3x3MultiplyVectorTransposed_entry(void)
{
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	Matrix3x3MultiplyVectorTransposed(ARG32(0), ARG32(1), ARG32(2), &eax_out, &ecx_out);
	g_eax = eax_out;
	g_ecx = ecx_out;
	g_esp += 4u;
}

void Matrix3x3Multiply_entry(void)
{
	g_eax = Matrix3x3Multiply(ARG32(0), ARG32(1), ARG32(2));
	g_esp += 4u;
}

void Matrix3x3MultiplyTransposeRight_entry(void)
{
	Matrix3x3MultiplyTransposeRight(ARG32(0), ARG32(1), ARG32(2));
	g_esp += 4u;
}

void Matrix3x3MultiplyTransposeLeft_entry(void)
{
	Matrix3x3MultiplyTransposeLeft(ARG32(0), ARG32(1), ARG32(2));
	g_esp += 4u;
}

void Matrix4x4Multiply_entry(void)
{
	Matrix4x4Multiply(ARG32(0), ARG32(1), ARG32(2));
	g_esp += 4u;
}

void MatrixMultiply4x4_entry(void)
{
	MatrixMultiply4x4(ARG32(0), ARG32(1), ARG32(2));
	g_esp += 4u;
}

void MatrixTransformPoint_entry(void)
{
	MatrixTransformPoint(ARG32(0), ARG32(1), ARG32(2));
	g_esp += 4u;
}

void VectorLength_entry(void)
{
	x87_push(VectorLength(ARG32(0)));
	g_esp += 4u;
}

void FloatFractionalPart_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t ecx_out = g_ecx;
	uint32_t edx_out = g_edx;
	double f0_out;
	FloatFractionalPart(ARG32(0), &ecx_out, &edx_out, &f0_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_ecx = ecx_out;
	g_edx = edx_out;
	x87_push(f0_out);
	g_esp += 4u;
}

void VectorAngleLessThan_entry(void)
{
	uint32_t eax_out = g_eax;
	uint32_t ebp_out = g_ebp;
	VectorAngleLessThan(ARG32(1), ARG32(2), ARG32(3), &eax_out, &ebp_out);
	g_eax = eax_out;
	g_ebp = ebp_out;
	g_esp += 4u;
}

void VectorListAddAverage_entry(void)
{
	VectorListAddAverage(g_eax, g_esi);
	g_esp += 4u;
}

void VectorSquaredLengthLessThanSquaredValue_entry(void)
{
	g_eax = VectorSquaredLengthLessThanSquaredValue(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void MatrixBuildOrthonormalBasis_entry(void)
{
	g_ebp = MatrixBuildOrthonormalBasis(g_ebp, ARG32(0), ARG32(1), ARG32(2));
	g_esp += 4u;
}

void Vector3ResolveAxisLimits_entry(void)
{
	Vector3ResolveAxisLimits(ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_esp += 4u;
}

void VectorHalfDistance_entry(void)
{
	x87_push(VectorHalfDistance(ARG32(0)));
	g_esp += 4u;
}

void VectorDiffersBeyondTolerance_entry(void)
{
	g_eax = VectorDiffersBeyondTolerance(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void Vector3Copy_entry(void)
{
	Vector3Copy(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void Vector3Set_entry(void)
{
	Vector3Set(ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_esp += 4u;
}

void Vector4Set_entry(void)
{
	Vector4Set(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_esp += 4u;
}

void Vector2Copy_entry(void)
{
	g_eax = Vector2Copy(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void Vector3Dot_entry(void)
{
	x87_push(Vector3Dot(ARG32(0), ARG32(1)));
	g_esp += 4u;
}

void Vector3Cross_entry(void)
{
	Vector3Cross(ARG32(0), ARG32(1), ARG32(2));
	g_esp += 4u;
}

void Vector3Add_entry(void)
{
	Vector3Add(ARG32(0), ARG32(1), ARG32(2));
	g_esp += 4u;
}

void Vector3Subtract_entry(void)
{
	Vector3Subtract(ARG32(0), ARG32(1), ARG32(2));
	g_esp += 4u;
}

void Vector3Scale_entry(void)
{
	Vector3Scale(ARG32(0), ARG32(1), ARG32(2));
	g_esp += 4u;
}

void Vector3AddScaled_entry(void)
{
	Vector3AddScaled(ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_esp += 4u;
}

void Vector3Clamp_entry(void)
{
	g_eax = Vector3Clamp(g_eax, ARG32(0), ARG32(1), ARG32(2));
	g_esp += 4u;
}

void Matrix4x4MultiplyInto_entry(void)
{
	g_ecx = Matrix4x4MultiplyInto(ARG32(0), ARG32(1), ARG32(2));
	g_esp += 4u;
}

void Matrix4MultiplyAffine_entry(void)
{
	Matrix4MultiplyAffine(ARG32(0), ARG32(1), ARG32(2));
	g_esp += 4u;
}

void Matrix4x4MultiplyTransposed_entry(void)
{
	Matrix4x4MultiplyTransposed(ARG32(0), ARG32(1), ARG32(2));
	g_esp += 4u;
}

void Matrix4x4TransformPointProjective_entry(void)
{
	Matrix4x4TransformPointProjective(ARG32(0), ARG32(1), ARG32(2));
	g_esp += 4u;
}

void Matrix4x4TransformPoint_entry(void)
{
	Matrix4x4TransformPoint(ARG32(0), ARG32(1), ARG32(2));
	g_esp += 4u;
}

void Matrix4x4TransformVector_entry(void)
{
	Matrix4x4TransformVector(ARG32(0), ARG32(1), ARG32(2));
	g_esp += 4u;
}

void Matrix3x3Identity_entry(void)
{
	uint32_t eax_out = g_eax;
	uint32_t edx_out = g_edx;
	Matrix3x3Identity(ARG32(0), &eax_out, &edx_out);
	g_eax = eax_out;
	g_edx = edx_out;
	g_esp += 4u;
}

void Matrix4x4Identity_entry(void)
{
	g_ecx = Matrix4x4Identity(ARG32(0));
	g_esp += 4u;
}

void Matrix4x4FromRotationAndTranslation_entry(void)
{
	Matrix4x4FromRotationAndTranslation(ARG32(0), ARG32(1), ARG32(2));
	g_esp += 4u;
}

void Matrix4x4Copy_entry(void)
{
	Matrix4x4Copy(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void Matrix3x3Transpose_entry(void)
{
	Matrix3x3Transpose(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void Matrix3x3Invert_entry(void)
{
	Matrix3x3Invert(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void Matrix4x4ExtractSubmatrix_entry(void)
{
	g_ecx = Matrix4x4ExtractSubmatrix(g_ecx, ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_esp += 4u;
}

void Matrix4x4Determinant_entry(void)
{
	x87_push(Matrix4x4Determinant(g_ecx, ARG32(0)));
	g_esp += 4u;
}

void Matrix4x4Invert_entry(void)
{
	Matrix4x4Invert(g_ecx, ARG32(0), ARG32(1));
	g_esp += 4u;
}

void MatrixSetHeadingPitch_entry(void)
{
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	MatrixSetHeadingPitch(ARG32(0), ARG32(1), ARG32(2), &eax_out, &ecx_out);
	g_eax = eax_out;
	g_ecx = ecx_out;
	g_esp += 4u;
}

void MatrixSetEulerAngles_entry(void)
{
	g_eax = MatrixSetEulerAngles(ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_esp += 4u;
}

void MatrixGetForwardHeading_entry(void)
{
	x87_push(MatrixGetForwardHeading(ARG32(0)));
	g_esp += 4u;
}

void MatrixGetHeadingPitch_entry(void)
{
	g_eax = MatrixGetHeadingPitch(ARG32(0), ARG32(1), ARG32(2));
	g_esp += 4u;
}

void MatrixGetHeadingPitchRoll_entry(void)
{
	g_eax = MatrixGetHeadingPitchRoll(ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_esp += 4u;
}

void VectorSetFromHeadingPitch_entry(void)
{
	g_eax = VectorSetFromHeadingPitch(ARG32(0), ARG32(1), ARG32(2));
	g_esp += 4u;
}

void MatrixGetPitchHeading_entry(void)
{
	g_eax = MatrixGetPitchHeading(ARG32(0), ARG32(1), ARG32(2));
	g_esp += 4u;
}

void MatrixGetBasisHeading_entry(void)
{
	x87_push(MatrixGetBasisHeading(ARG32(0)));
	g_esp += 4u;
}

void MatrixRotateX_entry(void)
{
	g_eax = MatrixRotateX(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void MatrixRotateY_entry(void)
{
	MatrixRotateY(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void MatrixRotateZ_entry(void)
{
	g_eax = MatrixRotateZ(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void QuaternionToMatrix3x3_entry(void)
{
	QuaternionToMatrix3x3(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void MatrixToQuaternion_entry(void)
{
	MatrixToQuaternion(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void QuaternionSlerpEase_entry(void)
{
	x87_push(QuaternionSlerpEase(ARG32(0), ARG32(1)));
	g_esp += 4u;
}

void MatrixGetColumnX_entry(void)
{
	MatrixGetColumnX(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void MatrixGetColumnY_entry(void)
{
	g_ecx = MatrixGetColumnY(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void MatrixGetColumnZ_entry(void)
{
	MatrixGetColumnZ(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void IntegerLog2_entry(void)
{
	g_eax = IntegerLog2(ARG32(0));
	g_esp += 4u;
}

void FileReadTriples_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t edx_out = g_edx;
	FileReadTriples(ARG32(0), ARG32(1), ARG32(2), &eax_out, &edx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_edx = edx_out;
	g_esp += 4u;
}

void FileReadPairs_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	FileReadPairs(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void FileReadQuads_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	FileReadQuads(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void FileReadMatrix_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = FileReadMatrix(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void FileReadU32Block_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_edx = FileReadU32Block(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void RandomSpreadRange_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t ecx_out = g_ecx;
	double f0_out;
	RandomSpreadRange(ARG32(0), ARG32(1), &ecx_out, &f0_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_ecx = ecx_out;
	x87_push(f0_out);
	g_esp += 4u;
}

void Vector3Normalize_entry(void)
{
	Vector3Normalize(ARG32(0));
	g_esp += 4u;
}

void Vector3NormalizeReturnLength_entry(void)
{
	uint32_t ecx_out = g_ecx;
	double f0_out;
	Vector3NormalizeReturnLength(ARG32(0), ARG32(1), &ecx_out, &f0_out);
	g_ecx = ecx_out;
	x87_push(f0_out);
	g_esp += 4u;
}

void Vector3Distance_entry(void)
{
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	double f0_out;
	Vector3Distance(ARG32(0), ARG32(1), &eax_out, &ecx_out, &f0_out);
	g_eax = eax_out;
	g_ecx = ecx_out;
	x87_push(f0_out);
	g_esp += 4u;
}

void Vector3DistanceSquared_entry(void)
{
	x87_push(Vector3DistanceSquared(ARG32(0), ARG32(1)));
	g_esp += 4u;
}

void Vector3Length_entry(void)
{
	x87_push(Vector3Length(ARG32(0)));
	g_esp += 4u;
}

void Vector3BuildBasis_entry(void)
{
	Vector3BuildBasis(ARG32(0), ARG32(1), ARG32(2));
	g_esp += 4u;
}

void OrthonormalBasisBuildFromDirection_entry(void)
{
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	uint32_t ebp_out = g_ebp;
	OrthonormalBasisBuildFromDirection(ARG32(0), ARG32(1), &eax_out, &ecx_out, &ebp_out);
	g_eax = eax_out;
	g_ecx = ecx_out;
	g_ebp = ebp_out;
	g_esp += 4u;
}

void QuaternionSlerp_entry(void)
{
	QuaternionSlerp(ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_esp += 4u;
}

void DirectionBuildRandomSpread_entry(void)
{
	uint32_t ebx_kept = g_ebx, esi_kept = g_esi, edi_kept = g_edi;
	g_ebp = DirectionBuildRandomSpread(g_ecx, g_ebp, ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void VectorClampToBounds_entry(void)
{
	g_eax = VectorClampToBounds(g_ecx, g_edx, g_ebx, g_esi, g_edi, ARG32(0));
	g_esp += 4u;
}

void VectorClosestPointOnSegment_entry(void)
{
	VectorClosestPointOnSegment(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5));
	g_esp += 4u;
}

void Matrix3x3IdentityAndZeroVector_entry(void)
{
	g_eax = Matrix3x3IdentityAndZeroVector(ARG32(1), ARG32(2));
	g_esp += 4u;
}

void VectorComputeCrossAndDot_entry(void)
{
	g_ebp = VectorComputeCrossAndDot(g_ebp, ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_esp += 4u;
}
