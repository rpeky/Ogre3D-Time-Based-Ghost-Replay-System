#include "pch.h"
#include "PickupObject.h"

PickupObject::PickupObject(SceneManager* scene_manager, const char* mesh_file_name,
	Vector3 position, Vector3 scale)
{
	scene_manager_ = scene_manager;
	entity_ = scene_manager_->createEntity(mesh_file_name);
	entity_node_ = scene_manager_->getRootSceneNode()->createChildSceneNode();
	entity_node_->attachObject(entity_);
	entity_node_->setPosition(position);
	entity_node_->setScale(scale);
	entity_->setCastShadows(true);
	pickup_effect_ = nullptr;
	picked_up_ = false;
}

PickupObject::~PickupObject()
{
	if (pickup_effect_ != nullptr) delete(pickup_effect_);
	pickup_effects_.clear();
}

SceneNode* PickupObject::getSceneNode() const
{
	return  entity_node_;
}

IPickupEffect* PickupObject::getPickupEffect() const
{
	return pickup_effect_;
}

std::list<IPickupEffect*> PickupObject::getPickupEffects() const
{
	return pickup_effects_;
}

Entity* PickupObject::getEntity() const
{
	return entity_;
}

bool PickupObject::isPickedUp() {
	return picked_up_;
}

bool PickupObject::collidesWith(SceneNode* other_node, float distance) {
	bool collision = false;
	// TODO: Assign true to "collision" if the pickup object collides with the "other_node"
	Vector3 pickup_pos = entity_node_->getPosition();
	Vector3 other_pos = other_node->getPosition();
	if (pickup_pos.distance(other_pos) <= distance) collision = true;
	return collision;
}

void PickupObject::runPickupEffect()
{
	// TODO: Instantiate and run the effect here (try velocity (5.0, -5, 50.0)
	picked_up_ = true;
	pickup_effect_ = new SwirlEffect(entity_node_, Vector3(5.0f, -5, 50.0f));
	if (pickup_effect_ != nullptr) pickup_effect_->run();
	if (pickup_effect_->isFinished()) {
		entity_node_->detachObject(entity_);
		scene_manager_->destroyEntity(entity_);
		scene_manager_->destroySceneNode(entity_node_);
	}

}

void PickupObject::runPickupEffects()
{
	picked_up_ = true;

	IPickupEffect* particleEffect = new ParticleEffect(scene_manager_, entity_node_);
	pickup_effects_.push_back(particleEffect);
	particleEffect->run();

	IPickupEffect* swirlEffect = new SwirlEffect(entity_node_, Ogre::Vector3(5.0, -5, 50.0));
	pickup_effects_.push_back(swirlEffect);
	swirlEffect->run();
}

void PickupObject::update(float delta_time) const
{
	for (auto i = pickup_effects_.begin(); i != pickup_effects_.end();)
	{
		IPickupEffect* pickupEffect = *i;
		if (pickupEffect->isRunning())
			pickupEffect->update(delta_time);

		++i;
	}
}
