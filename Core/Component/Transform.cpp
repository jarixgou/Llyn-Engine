#include "Transform.h"

#include "../../Math/Matrix/Mat4.h"

Mat4 Transform::GetMatrix() const
{
	Mat4 model = Mat4::Identity();

	model = Mat4::Translate(model, position);
	model *= rotation.GetMatrix();
	model = Mat4::Scale(model, scale);

	return model;
}

Transform Transform::operator+(const Transform& _other)
{
	Transform transform;

	transform.position = position + _other.position;
	transform.rotation = rotation * _other.rotation;
	transform.scale = scale + _other.scale;

	return transform;
}

Transform& Transform::operator+=(const Transform& _other)
{
	Transform transform = *this + _other;
	*this = transform;
	return *this;
}

Transform Transform::operator*(const Transform& _other)
{
	Transform transform;

	transform.position = position * _other.position;
	transform.rotation = rotation * _other.rotation;
	transform.scale = scale * _other.scale;
	
	return transform;
}

Transform Transform::operator*=(const Transform& _other)
{
	Transform transform = *this * _other;
	*this = transform;
	return *this;
}
