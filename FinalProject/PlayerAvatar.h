#pragma once
#include "pch.h"

using namespace Ogre;
using namespace OgreBites;

class PlayerAvatar
{
public:
	PlayerAvatar(SceneManager* scene_manager, String mesh_file_name);
	virtual ~PlayerAvatar() {};
	void Update(Ogre::Real delta_time, const Uint8* state);
	void Update(Ogre::Real delta_time, const Ogre::Vector2 camera_direction, const Ogre::Vector2 character_movement);
	void Move(Ogre::Vector3 translate_vector, float rotation, Ogre::Real delta_time);
	Ogre::Radian GetRotation(const Ogre::Vector3& vec);
	void SetIdleAnimationLoop();
	void SetWalkingAnimationLoop();
	void StopAnimationLoop() const;
	void StartAnimationLoop() const;
	SceneNode* getPlayerNode();

private:
	SceneManager* scene_manager_;
	Entity* entity_;
	SceneNode* entity_node_;
	AnimationState* animation_state_base_;
	AnimationState* animation_state_top_;
	float rotation_;
	float rotation_speed_;
	float walking_speed_;
};

