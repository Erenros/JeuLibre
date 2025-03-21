#include "pch.h"
#include "Rigidbody.h"

RigidBody::RigidBody()
    : position({ 0.0f, 0.0f }), velocity({ 0.0f, 0.0f }), mass(1.0f) {
}

void RigidBody::setPosition(const Vector2& pos) {
    position = pos;
}

Vector2 RigidBody::getPosition() const {
    return position;
}

void RigidBody::setVelocity(const Vector2& vel) {
    velocity = vel;
}

Vector2 RigidBody::getVelocity() const {
    return velocity;
}

void RigidBody::setMass(float m) {
    mass = m;
}

float RigidBody::getMass() const {
    return mass;
}

std::string RigidBody::GetComponentName() const {
    return "RigidBody";
}

