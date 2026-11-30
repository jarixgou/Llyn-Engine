#ifndef MAT_4__H
#define MAT_4__H

#include "../Vector/FwdVec3.h"
#include "../Vector/FwdVec4.h"

struct Mat4
{
	alignas(16) float m[4][4];

	Mat4();
	Mat4(const Vec4f& _a, const Vec4f& _b, const Vec4f& _c, const Vec4f& _d);

	Mat4& operator*=(const Mat4& _a);
	Mat4 operator*(const Mat4& _a) const;

	bool operator==(const Mat4& _a) const;
	bool operator!=(const Mat4& _a) const;

	Mat4& operator*=(const float& _a);
	Mat4 operator*(const float& _a) const;

	float Determinant();
	Mat4 Inverse();
	Mat4 Transpose();

	static Mat4 Inverse(const Mat4& _a);
	static Mat4 Transpose(const Mat4& _a);

	static Mat4 Identity();

	static Mat4 Perspective(const float& _fov, const float& _ratio, const float& _near, const float& _far);
	static Mat4 View(const Vec3f& _position, const Vec3f& _target, const Vec3f& _worldUp);

	static Mat4 Translate(const Mat4& _m, const Vec3f& _v);
	static Mat4 Scale(const Mat4& _m, const Vec3f& _v);
};

#endif