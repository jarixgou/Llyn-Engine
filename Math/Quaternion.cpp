#include "Quaternion.h"

#include <intrin.h>

#include "Vector/Vec3.h"
#include "Vector/Vec4.h"
#include "Matrix/Mat4.h"

#include "SSEHelper.h"

Quaternion::Quaternion()
{
	w = 1.0f;
	x = 0.0f;
	y = 0.0f;
	z = 0.0f;
}

Quaternion::Quaternion(const float& _x, const float& _y, const float& _z)
{
	w = 1.0f;
	x = _x;
	y = _y;
	z = _z;
}

Quaternion::Quaternion(const float& _w, const float& _x, const float& _y, const float& _z)
{
	w = _w;
	x = _x;
	y = _y;
	z = _z;
}

Quaternion& Quaternion::operator*=(const Quaternion& _a)
{
	const __m128 qA = _mm_load_ps(&w);
	const __m128 qB = _mm_load_ps(&_a.w);

	const __m128 t0 = _mm_mul_ps(SWZ(qA, 0, 0, 0, 0), qB);
	const __m128 t1 = _mm_mul_ps(SWZ(qA, 1, 1, 1, 1), SWZ(qB, 1, 0, 3, 2));
	const __m128 t2 = _mm_mul_ps(SWZ(qA, 2, 2, 2, 2), SWZ(qB, 2, 3, 0, 1));
	const __m128 t3 = _mm_mul_ps(SWZ(qA, 3, 3, 3, 3), SWZ(qB, 3, 2, 1, 0));

	const __m128 t1Sign = _mm_xor_ps(t1, _mm_setr_ps(-0.0f, 0.0f, -0.0f, 0.0f));
	const __m128 t2Sign = _mm_xor_ps(t2, _mm_setr_ps(-0.0f, 0.0f, 0.0f, -0.0f));
	const __m128 t3Sign = _mm_xor_ps(t3, _mm_setr_ps(-0.0f, -0.0f, 0.0f, 0.0f));

	_mm_store_ps(&w, _mm_add_ps(_mm_add_ps(t0, t1Sign), _mm_add_ps(t2Sign, t3Sign)));

	return *this;
}

Quaternion Quaternion::operator*(const Quaternion& _a) const
{
	Quaternion tmp = *this;
	tmp *= _a;
	return tmp;
}


Vec3f Quaternion::operator*(const Vec3f& _a) const
{
	const Vec3f q = { x, y, z };

	return 2.0f * Vec3f::Dot(q, _a) * q
		+ (w * w - Vec3f::Dot(q, q)) * _a
		+ 2.0f * w * Vec3f::Cross(q, _a);
}

bool Quaternion::operator==(const Quaternion& _a) const
{
	return !(w > _a.w || w < _a.w) && !(x > _a.x || x < _a.x) && !(y > _a.y || y < _a.y) && !(z > _a.z || z < _a.z);
}

bool Quaternion::operator!=(const Quaternion& _a) const
{
	return !(*this == _a);
}

Vec3f Quaternion::GetEuler() const
{
	const __m128 q = _mm_load_ps(&w);

	const __m128 t0 = _mm_mul_ps(q, SWZ_1(q, 0));
	__m128 t1 = _mm_mul_ps(SWZ(q, 0, 2, 3, 1), SWZ(q, 0, 3, 1, 2));

	const __m128 signMask = _mm_setr_ps(0.0f, 0.0f, -0.0f, 0.0f);
	t1 = _mm_xor_ps(t1, signMask);

	const __m128 mul = _mm_mul_ps(_mm_set1_ps(2.0f), _mm_add_ps(t0, t1));

	const __m128 square = _mm_mul_ps(q, q);

	Vec4f r0{};
	Vec4f r1{};

	_mm_store_ps(&r0.x, mul);
	_mm_store_ps(&r1.x, square);

	if (r0.z > 1.0f)
	{
		r0.z = 1.0f;
	}
	else if (r0.z < -1.0f)
	{
		r0.z = -1.0f;
	}

	const Vec4f euler =
	{
		atan2f(r0.y, 1.0f - 2.0f * (r1.y + r1.z)),
		asinf(r0.z),
		atan2f(r0.w, 1.0f - 2.0f * (r1.z + r1.w)),
		0.0f
	};

	const Vec4f deg = RadToDeg(euler);

	return { deg.x, deg.y, deg.z };
}

void Quaternion::SetEuler(const Vec3f& _angle)
{
	const Vec3f halfAngle = DegToRad(_angle) / 2;

	const Vec3f cos = {
		cosf(halfAngle.x),
		cosf(halfAngle.y),
		cosf(halfAngle.z)
	};

	const Vec3f sin = {
		sinf(halfAngle.x),
		sinf(halfAngle.y),
		sinf(halfAngle.z)
	};

	w = cos.x * cos.y * cos.z + sin.x * sin.y * sin.z;
	x = sin.x * cos.y * cos.z - cos.x * sin.y * sin.z;
	y = cos.x * sin.y * cos.z + sin.x * cos.y * sin.z;
	z = cos.x * cos.y * sin.z - sin.x * sin.y * cos.z;
}

float Quaternion::Length() const
{
	return sqrtf(w * w + x * x + y * y + z * z);
}

float Quaternion::Length(const Quaternion& _a)
{
	return _a.Length();
}

void Quaternion::Normalize()
{
	const float l = sqrtf(w * w + x * x + y * y + z * z);
	w /= l;
	x /= l;
	y /= l;
	z /= l;
}

Quaternion Quaternion::Normalize(const Quaternion& _a)
{
	const float l = _a.Length();

	Quaternion quat = _a;
	quat.w /= l;
	quat.x /= l;
	quat.y /= l;
	quat.z /= l;

	return quat;
}

Quaternion Quaternion::Identity()
{
	Quaternion quat{};
	return quat;
}

void Quaternion::SetFromToRotation(const Vec3f& _fromDirection, const Vec3f& _toDirection)
{
	const Vec3f u = Vec3f::Normalize(_fromDirection);
	const Vec3f v = Vec3f::Normalize(_toDirection);

	const float d = Vec3f::Dot(u, v);

	// Same vector
	if (d > 0.999999f)
	{
		*this = Identity();
		return;
	}

	// Opposite vector
	if (d < -0.999999f)
	{
		Vec3f axis = { 1.0f, 0.0f, 0.0f };
		if (abs(u.x) > 0.9f)
		{
			axis.x = 0.0f;
			axis.y = 1.0f;
		}

		const Vec3f ortho = Vec3f::Normalize(Vec3f::Cross(u, axis));
		*this = { 0.0f, ortho.x, ortho.y, ortho.z };
	}

	const Vec3f c = Vec3f::Cross(u, v);
	const Quaternion q = { 1.0f + d, c.x, c.y, c.z };
	*this = Normalize(q);
}

void Quaternion::SetLookRotation(const Vec3f& _forward, const Vec3f& _up)
{
	const Vec3f f = Vec3f::Normalize(_forward);
	const Vec3f r = Vec3f::Cross(_up, f);
	const Vec3f u = Vec3f::Cross(f, r);

	const float trace = r.x + u.y + f.z;

	if (trace > 0.0f)
	{
		float s = sqrtf(trace + 1.0f) * 2.0f;
		w = 0.25f * s;
		x = (u.z - f.y) / s;
		y = (f.x - r.z) / s;
		z = (r.y - u.x) / s;
	}
	else if (r.x > u.y && r.x > f.z)
	{
		const float s = sqrtf(1.0f + r.x - u.y - f.z) * 2.0f;
		w = (u.z - f.y) / s;
		x = 0.25f * s;
		y = (u.x + r.y) / s;
		z = (f.x + r.z) / s;
	}
	else if (u.y > f.z)
	{
		const float s = sqrtf(1.0f + u.y - r.x - f.z) * 2.0f;
		w = (f.x - r.z) / s;
		x = (u.x + r.y) / s;
		y = 0.25f * s;
		z = (f.y + u.z) / s;
	}
	else
	{
		const float s = sqrtf(1.0f + f.z - r.x - u.y);
		w = (r.y - u.x) / s;
		x = (f.x + r.x) / s;
		y = (f.y + u.z) / s;
		z = 0.25f * s;
	}
}

void Quaternion::ToAngleAxis(const float& _angle, const Vec3f& _axis)
{
	const float halfAngle = _angle / 2;

	const float c = cosf(halfAngle);
	const float s = sinf(halfAngle);

	w = c;
	x = _axis.x * s;
	y = _axis.y * s;
	z = _axis.z * s;
}

Mat4 Quaternion::GetMatrix() const
{
	const float xSqr = x * x;
	const float ySqr = y * y;
	const float zSqr = z * z;

	const float xy = x * y;
	const float xz = x * z;
	const float yz = y * z;

	const float wx = w * x;
	const float wy = w * y;
	const float wz = w * z;

	Mat4 mat{};

	mat.m[0][0] = 1.0f - 2.0f * (ySqr + zSqr);
	mat.m[0][1] = 2.0f * (xy + wz);
	mat.m[0][2] = 2.0f * (xz - wy);
	mat.m[0][3] = 0.0f;

	mat.m[1][0] = 2.0f * (xy - wz);
	mat.m[1][1] = 1.0f - 2.0f * (xSqr + zSqr);
	mat.m[1][2] = 2.0f * (yz + wx);
	mat.m[1][3] = 0.0f;

	mat.m[2][0] = 2.0f * (xz + wy);
	mat.m[2][1] = 2.0f * (yz - wx);
	mat.m[2][2] = 1.0f - 2.0f * (xSqr + ySqr);
	mat.m[2][3] = 0.0f;

	mat.m[3][0] = 0.0f;
	mat.m[3][1] = 0.0f;
	mat.m[3][2] = 0.0f;
	mat.m[3][3] = 1.0f;

	return mat;
}

float Quaternion::Angle(const Quaternion& _a, const Quaternion& _b)
{
	return 2 * acosf(Dot(Normalize(_a), _b.Normalize(_b)));
}

Quaternion Quaternion::AngleAxis(const float& _angle, const Vec3f& _axis)
{
	Quaternion quat{};
	quat.ToAngleAxis(_angle, _axis);

	return quat;
}

float Quaternion::Dot(const Quaternion& _a, const Quaternion& _b)
{
	return _a.w * _b.w + _a.x * _b.x + _a.y * _b.y + _a.z * _b.z;
}

Quaternion Quaternion::Euler(const Vec3f& _angle)
{
	Quaternion quat{};
	quat.SetEuler(_angle);
	return quat;
}

Quaternion Quaternion::FromToRotation(const Vec3f& _fromDirection, const Vec3f& _toDirection)
{
	Quaternion quat{};
	quat.SetFromToRotation(_fromDirection, _toDirection);
	return quat;
}

Quaternion Quaternion::Inverse(const Quaternion& _a)
{
	const float l = _a.Length();
	const float lSqr = l * l;

	return { _a.w / lSqr, -_a.x / lSqr, -_a.y / lSqr, -_a.z / lSqr };
}

Quaternion Quaternion::Lerp(const Quaternion& _a, const Quaternion& _b, const float& _t)
{
	Quaternion q{
		_a.w + (_b.w - _a.w) * _t,
		_a.x + (_b.x - _a.x) * _t,
		_a.y + (_b.y - _a.y) * _t,
		_a.z + (_b.z - _a.z) * _t,
	};

	return Normalize(q);
}

Quaternion Quaternion::LookRotation(const Vec3f& _forward, const Vec3f& _up)
{
	Quaternion q{};
	q.SetLookRotation(_forward, _up);
	return q;
}

Quaternion Quaternion::RotateTowards(const Quaternion& _from, const Quaternion& _to, const float& _maxDegreesDelta)
{
	Quaternion target = _to;

	float d = Dot(_from, _to);
	if (d < 0.0f)
	{
		target = -target;
		d = -d;
	}

	d = Clamp(d, 1.0f, -1.0f);
	const float angle = acosf(d) * 2.0f;

	const float maxRadDelta = DegToRad(_maxDegreesDelta);

	if (angle <= _maxDegreesDelta || angle < 1e-6f)
	{
		return target;
	}

	const float t = maxRadDelta / angle;
	return Slerp(_from, target, t);
}

Quaternion Quaternion::Slerp(const Quaternion& _a, const Quaternion& _b, const float& _t)
{
	Quaternion b = _b;
	
	float d = Dot(_a, _b);

	if (d < 0.0f)
	{
		b = -b;
		d = -d;
	}

	if (d > 0.999999f)
	{
		return Lerp(_a, b, _t);
	}

	d = Clamp(d, 1.0f, -1.0f);

	const float theta0 = acosf(d);
	const float theta = theta0 * _t;

	const float sinTheta = sinf(theta);
	const float sinTheta0 = sinf(theta0);

	const float s0 = cosf(theta) - d * sinTheta / sinTheta0;
	const float s1 = sinTheta / sinTheta0;

	return {
		s0 * _a.w + s1 * _b.w,
		s0 * _a.x + s1 * _b.x,
		s0 * _a.y + s1 * _b.y,
		s0 * _a.z + s1 * _b.z,
	};
}

Quaternion operator-(const Quaternion& _a)
{
	return { -_a.w, -_a.x, -_a.y, -_a.z };
}