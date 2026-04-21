#include "pch.h"
#include "SwirlEffect.h"
#include "IPickupEffect.h"

SwirlEffect::SwirlEffect(SceneNode* scene_node, Ogre::Vector3 cylindrical_velocity_vector)
{
	scene_node_ = scene_node;
	cylindrical_velocity_vector_ = cylindrical_velocity_vector;
	current_cylindrical_pos_ = Ogre::Vector3(0, 0, 0);
	effect_running_ = false;
	effect_finished_ = false;
}

Ogre::Vector3 SwirlEffect::getCartesian() const
{
	float height = current_cylindrical_pos_.x;
	float radius = current_cylindrical_pos_.y;
	float angle = current_cylindrical_pos_.z;

	float x = radius * cos(angle);
	float y = height;
	float z = radius * sin(angle);

	return Ogre::Vector3(x, y, z);
}

void SwirlEffect::run() {
	effect_running_ = true;
}

void SwirlEffect::update(float delta_time) {
	if (!effect_running_ || effect_finished_) return;

	current_cylindrical_pos_.x += cylindrical_velocity_vector_.x * delta_time * 0.95;
	current_cylindrical_pos_.y += cylindrical_velocity_vector_.y * delta_time * 0.95;
	current_cylindrical_pos_.z += cylindrical_velocity_vector_.z * delta_time * 0.95;

	Ogre::Vector3 new_cartesian_pos = getCartesian();
	scene_node_->setPosition(new_cartesian_pos);

	if (current_cylindrical_pos_.x > 25.0f) {
		effect_finished_ = true;
	}
}

bool SwirlEffect::isRunning() {
	return effect_running_;
}

bool SwirlEffect::isFinished() {
	return effect_finished_;
}