#include "stdafx.h"
#include "GameObject.h"

GameObject::GameObject(GameWorld* owner, const String& tag)
	: m_owner(owner), m_tag(tag)
{
}

const String& GameObject::getTag() const
{
	return m_tag;
}

const Vec2& GameObject::getPos() const
{
	return m_pos;
}

void GameObject::setPos(const Vec2& pos)
{
	m_pos = pos;
}

void GameObject::destroy()
{
	m_isDead = true;
}

bool GameObject::isDead() const
{
	return m_isDead;
}

Circle GameObject::getCollision() const
{
	return Circle{ m_pos, m_collisionRadius };
}

void GameObject::setCollisionRadius(double r)
{
	m_collisionRadius = r;
}
