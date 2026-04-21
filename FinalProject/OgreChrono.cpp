#include "pch.h"
#include "OgreChrono.h"

OgreChrono::OgreChrono( SceneManager *scene_manager, 
						PlayerAvatar *source_avatar,
						String mesh_file_name) {
	scene_manager_ = scene_manager;
	source_avatar_ = source_avatar;

	GhostEntity_ = scene_manager_->createEntity(mesh_file_name);
	GhostEntity_->setCastShadows(false);

	GhostNode_ = scene_manager_->getRootSceneNode()->createChildSceneNode();
	GhostNode_->attachObject(GhostEntity_);
	GhostEntity_->setMaterialName("Examples/Green");

	// set array tracking
	frame_count_ = 0;
	current_frame_index_ = 0;

	// set time tracking
	recording_time_ = 0.0f;
	playback_time_ = 0.0f;
	playback_speed_multiplier_ = 1.0f;

	// set flags
	is_recording_ = false;
	is_playing_ = false;
	is_paused_ = false;

	// animation pointers
	animation_state_base_ = nullptr;
	animation_state_top_ = nullptr;
	current_movement_ = IDLE;

	SetGhostVisible(false);
}

void OgreChrono::RecordFrame(Real delta_time) {
	(void)delta_time;
	// chgeck if exceeded buffer
	if (frame_count_ >= MAX_FRAMES) {
		std::cout << "Max frames reached, stopping recording." << std::endl;
		StopRecording();
		return;
	}

	std::cout << "Recording frame " << frame_count_ << " at time " << recording_time_ << std::endl;
	// get the node, capture the position and yaw in the current frame
	Ogre::SceneNode* PlayerNode = source_avatar_->getPlayerNode();
	frames_[frame_count_].position = PlayerNode->getPosition();
	frames_[frame_count_].rotation = PlayerNode->getOrientation().getYaw().valueDegrees();
	frames_[frame_count_].time_stamp = recording_time_;

	// check if moving
	if (frame_count_ > 0) {
		Vector3 movement = frames_[frame_count_].position - frames_[frame_count_ - 1].position;
		if (movement.squaredLength() > 0.0001f) {
			frames_[frame_count_].movement = WALKING;
		}
		else {
			frames_[frame_count_].movement = IDLE;
		}
	}
	else {
		frames_[frame_count_].movement = IDLE;
	}
	frame_count_++;
}


void OgreChrono::PlayFrame() {
	// check within bounds, if not reset and return
	if (current_frame_index_ >= frame_count_) {
		std::cout << "Playback finished, resetting to start." << std::endl;
		StopPlayback();
		return;
	}
	std::cout << "Playing frame " << current_frame_index_ << " at time " << frames_[current_frame_index_].time_stamp << std::endl;

	GhostNode_->setPosition(frames_[current_frame_index_].position);
	// only rotate around the y axis, so we can just use the yaw value to construct the quaternion
	// the copilot autofill recommended quaternion, and i tested it w the 3 axis and it works with y
	// should be fine, i dont think writing my own quaternion makes sense
	GhostNode_->setOrientation(Quaternion(Degree(frames_[current_frame_index_].rotation), Vector3::UNIT_Y));
	SetGhostVisible(true);

	current_frame_index_++;
}

void OgreChrono::PlayFrameInterpolated() {
	// not enough frames to interpolate
	if (frame_count_ < 2) {
		std::cout << "Not enough frames to interpolate, stopping playback." << std::endl;
		StopPlayback();
		return;
	}

	// find the next frame index
	while(current_frame_index_ < frame_count_ - 1 &&
		frames_[current_frame_index_ + 1].time_stamp < playback_time_) {
		current_frame_index_++;
	}

	// check outof bounds
	if (current_frame_index_ + 1 >= frame_count_) {
		std::cout << "Playback finished, resetting to start." << std::endl;
		StopPlayback();
		return;
	}

	// calculate interpolation
	FrameData& a = frames_[current_frame_index_];
	FrameData& b = frames_[current_frame_index_ + 1];

	float t = b.time_stamp - a.time_stamp;
	float alpha = 0.0f;

	// there is a chance t is zero or truncated to zero
	if (t > 0.0001f) {
		alpha = (playback_time_ - a.time_stamp) / t;
	}

	alpha = Math::Clamp(alpha, 0.0f, 1.0f);

	// interpolate position and rotation, should make the playback more smooth if there are less frames
	Vector3 calc_pos = a.position + alpha * (b.position - a.position);
	Real calc_rot = a.rotation + alpha * (b.rotation - a.rotation);

	std::cout << "Playing frame " << current_frame_index_ << " at time " << playback_time_ << " with alpha " << alpha << std::endl;	
	GhostNode_->setPosition(calc_pos);
	GhostNode_->setOrientation(Quaternion(Degree(calc_rot), Vector3::UNIT_Y));

	if (a.movement == WALKING || b.movement == WALKING) {
		SetGhostWalkomgAnimationLoop();
	}
	else {
		SetGhostIdleAnimationLoop();
	}
}

void OgreChrono::Update(Real delta_time) {
	if (is_recording_) {
		recording_time_ += delta_time;
		RecordFrame(delta_time);
	}
	else if (is_playing_ && !is_paused_) {
		playback_time_ += delta_time * playback_speed_multiplier_;
		//PlayFrame();
		PlayFrameInterpolated();
	}

	if (animation_state_base_ != nullptr && animation_state_base_->getEnabled())
	{
		animation_state_base_->addTime(delta_time * playback_speed_multiplier_);
	}

	if (animation_state_top_ != nullptr && animation_state_top_->getEnabled())
	{
		animation_state_top_->addTime(delta_time * playback_speed_multiplier_);
	}

}

// Record the current position and rotation of the source avatar
void OgreChrono::StartRecording() {
	is_recording_ = true;
	is_playing_ = false;
	is_paused_ = false;

	frame_count_ = 0;
	current_frame_index_ = 0;
	recording_time_ = 0.0f;

	SetGhostVisible(false);
}

void OgreChrono::StopRecording() {
	is_recording_ = false;
}

void OgreChrono::StartPlayback() {
	if (frame_count_ <= 1) {
		return;
	}

	is_recording_ = false;
	is_playing_ = true;
	is_paused_ = false;

	current_frame_index_ = 0;
	playback_time_ = 0.0f;
	playback_speed_multiplier_ = 1.0f;
	SetGhostVisible(true);
}

// stop usually means cancel the playback completely
void OgreChrono::StopPlayback() {
	is_playing_ = false;
	is_paused_ = false;
	current_frame_index_ = 0;
	StopGhostAnimationLoop();
	SetGhostVisible(false);
}

// pause means we can continue from the paused position
void OgreChrono::TogglePause() {
	if (is_playing_) {
		is_paused_ = !is_paused_;
	}
}

// helper functions
bool OgreChrono::IsRecording() const {
	return is_recording_;
}

bool OgreChrono::IsPlaying() const {
	return is_playing_;
}

bool OgreChrono::IsPaused() const {
	return is_paused_;
}

void OgreChrono::SetGhostVisible(bool visible) {
	GhostNode_->setVisible(visible);
}

void OgreChrono::IncreasePlaybackSpeed() {
	std::cout << "Increasing playback speed from " << playback_speed_multiplier_ << " to ";
	if (playback_speed_multiplier_ < MAX_PLAYBACK_SPEED_MULTIPLIER) {
		playback_speed_multiplier_ += 0.25f;
	}
	std::cout << playback_speed_multiplier_ << std::endl;
}

void OgreChrono::DecreasePlaybackSpeed() {
	std::cout << "Decreasing playback speed from " << playback_speed_multiplier_ << " to ";
	if (playback_speed_multiplier_ > MIN_PLAYBACK_SPEED_MULTIPLIER) {
		playback_speed_multiplier_ -= 0.25f;
	}
	std::cout << playback_speed_multiplier_ << std::endl;
}

// getter functions for engine display
int OgreChrono::GetFrameCount() {
	return frame_count_;
}

int OgreChrono::GetCurrentFrameIndex() {
	return current_frame_index_;
}

float OgreChrono::GetPlaybackTime() {
	return playback_time_;
}

float OgreChrono::GetPlaybackSpeedMultiplier() {
	return playback_speed_multiplier_;
}


// animation, same as in playeravatar
void OgreChrono::SetGhostWalkomgAnimationLoop() {
	if (animation_state_top_ == nullptr)
	{
		animation_state_base_ = GhostEntity_->getAnimationState("RunBase");
		animation_state_top_ = GhostEntity_->getAnimationState("RunTop");
		StartGhostAnimationLoop();
	}
	// Stop other animation if there is any already running
	else if (animation_state_top_->getAnimationName() != "RunTop")
	{
		StopGhostAnimationLoop();
		animation_state_base_ = GhostEntity_->getAnimationState("RunBase");
		animation_state_top_ = GhostEntity_->getAnimationState("RunTop");
		StartGhostAnimationLoop();
	}
}

void OgreChrono::SetGhostIdleAnimationLoop() {
	if (animation_state_top_ == nullptr)
	{
		animation_state_base_ = GhostEntity_->getAnimationState("IdleBase");
		animation_state_top_ = GhostEntity_->getAnimationState("IdleTop");
		StartGhostAnimationLoop();
	}
	// Stop other animation if there is any already running
	else if (animation_state_top_->getAnimationName() != "IdleTop")
	{
		StopGhostAnimationLoop();
		animation_state_base_ = GhostEntity_->getAnimationState("IdleBase");
		animation_state_top_ = GhostEntity_->getAnimationState("IdleTop");
		StartGhostAnimationLoop();
	}
}

void OgreChrono::StartGhostAnimationLoop() const {
	if (animation_state_base_ != nullptr &&
		!animation_state_base_->getEnabled())
	{
		animation_state_base_->setTimePosition(0.0f);
		animation_state_base_->setEnabled(true);
	}
	if (animation_state_top_ != nullptr &&
		!animation_state_top_->getEnabled())
	{
		animation_state_top_->setTimePosition(0.0f);
		animation_state_top_->setEnabled(true);
	}
}

void OgreChrono::StopGhostAnimationLoop() const {
	if (animation_state_base_ != nullptr &&
		animation_state_base_->getEnabled())
	{
		animation_state_base_->setTimePosition(0.0f);
		animation_state_base_->setEnabled(false);
	}
	if (animation_state_top_ != nullptr &&
		animation_state_top_->getEnabled())
	{
		animation_state_top_->setTimePosition(0.0f);
		animation_state_top_->setEnabled(false);
	}
}	
