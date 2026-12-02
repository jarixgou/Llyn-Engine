#ifndef TRANSFORM__H
#define TRANSFORM__H

#include "Component.h"
#include "../../Math/Quaternion.h"
#include "../../Math/Vector/Vec3.h"

struct Mat4;

struct Transform : public IComponent
{
	Quaternion rotation = { 1.0f, 0.0f, 0.0f, 0.0f };
	Vec3f position = { 0.0f, 0.0f, 0.0f };
	Vec3f scale = { 1.0f, 1.0f, 1.0f };

	Mat4 GetMatrix() const;

	Transform operator+(const Transform& _other);
	Transform& operator+=(const Transform& _other);

	Transform operator*(const Transform& _other);
	Transform operator*=(const Transform& _other);
};

#endif