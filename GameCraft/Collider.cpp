#include "Collider.h"

RECT Collider::GetWorldBounds(const VEC2& position) const
{
	long x = static_cast<LONG>(position.x);
	long y = static_cast<LONG>(position.y);

	RECT collider = { x + bounds.left
					, y + bounds.top
					, x + bounds.right
					, y + bounds.bottom };

	return collider;
}
