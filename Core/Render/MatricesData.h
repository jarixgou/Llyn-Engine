#ifndef MATRICES_DATA__H
#define MATRICES_DATA__H

#include "../../Math/Matrix/Mat4.h"

struct MatricesData
{
	Mat4 mvp;
	Mat4 localPos;
	Mat4 normal;
};

#endif // !MATRICES_DATA__H