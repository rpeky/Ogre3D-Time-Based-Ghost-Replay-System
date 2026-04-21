#pragma once
#include "pch.h"
#include <SDL_gamecontroller.h>

class InputManager
{
public:
	InputManager();
	~InputManager();
	float getCameraMovement() const;
	Ogre::Vector2 getCharacterMovement() const;
	void update();

	bool getChronoRecordPressed() const;
	bool getChronoPlayPressed() const;
	bool getChronoPausePressed() const;
	bool getChronoSpeedUpPressed() const;
	bool getChronoSlowDownPressed() const;

private:
	SDL_Joystick* joystick_;
	Sint16 player_axis_x_;
	Sint16 player_axis_y_;
	Sint16 camera_x_;

	// for controller buttons
	SDL_GameController* controller_;

	// x,a,b,left trig, right trig
	bool chrono_record_pressed_;
	bool chrono_play_pressed_;
	bool chrono_pause_pressed_;
	bool chrono_speed_up_pressed_;
	bool chrono_slow_down_pressed_;

	// 0 - play
	// 1 - record
	// 2 - pause
	// left trigger - slow down
	// right trigger - speed up
	bool prev_button0_pressed_;
	bool prev_button1_pressed_;
	bool prev_button2_pressed_;
	bool prev_trigger_left_pressed_;
	bool prev_trigger_right_pressed_;

};

