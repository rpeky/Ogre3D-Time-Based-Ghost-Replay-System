#pragma once
#include "pch.h"
#include "PlayerAvatar.h"

#define MAX_FRAMES 4096
// experimentally, it gives about >60s of recordin, should be dependent
// on the hardware though

#define MIN_PLAYBACK_SPEED_MULTIPLIER 0.25f
#define MAX_PLAYBACK_SPEED_MULTIPLIER 5.0f

using namespace Ogre;
using namespace OgreBites;

class OgreChrono
{
public:
	enum Movement {
		IDLE,
		WALKING,
	};

	// ngl idk how to order them to optimise the size
	struct FrameData {
		Vector3 position;
		Real rotation;
		Real time_stamp;
		Movement movement;
	};

	OgreChrono(SceneManager *scene_manager, PlayerAvatar *source_avatar,
		String mesh_file_name);

	void Update(Real delta_time);
	void StartRecording();
	void StopRecording();

	void StartPlayback();
	void StopPlayback();

	void TogglePause();

	bool IsRecording() const;
	bool IsPlaying() const;
	bool IsPaused() const;

	void IncreasePlaybackSpeed();
	void DecreasePlaybackSpeed();

	int GetFrameCount();
	int GetCurrentFrameIndex();
	Real GetPlaybackTime();
	Real GetPlaybackSpeedMultiplier();

private:

	void RecordFrame(Real delta_time);
	void PlayFrame();
	void PlayFrameInterpolated();
	void SetGhostVisible(bool visible);

	void SetGhostWalkomgAnimationLoop();
	void SetGhostIdleAnimationLoop();
	void StartGhostAnimationLoop() const;
	void StopGhostAnimationLoop() const;

	SceneManager* scene_manager_;
	PlayerAvatar* source_avatar_;

	// to spawn the replay entity
	Entity* GhostEntity_;
	SceneNode* GhostNode_;

	// array containing all the movement data for each frame
	// pre allocate MAX_FRAMES frames, 4096 is reasonably large
	FrameData frames_[MAX_FRAMES];
	int frame_count_;
	int current_frame_index_;

	// time tracking for recording and playback
	Real recording_time_;
	float playback_time_;
	float playback_speed_multiplier_;

	// flags
	bool is_recording_;
	bool is_playing_;
	bool is_paused_;

	// for animation
	AnimationState* animation_state_base_;
	AnimationState* animation_state_top_;
	Movement current_movement_;


};

