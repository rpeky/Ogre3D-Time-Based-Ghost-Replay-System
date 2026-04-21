#include "pch.h"
#include "InputManager.h"

const int JOYSTICK_DEAD_ZONE = 5000; // TODO: Adjust
const int TRIGGER_DEAD_ZONE = 8000;

InputManager::InputManager()
{
	joystick_ = nullptr;
	player_axis_x_ = 0;
	player_axis_y_ = 0;
	camera_x_ = 0;

	controller_ = nullptr;
	chrono_play_pressed_ = false;
	chrono_record_pressed_ = false;
	chrono_pause_pressed_ = false;
	chrono_speed_up_pressed_ = false;
	chrono_slow_down_pressed_ = false;

	prev_button0_pressed_ = false;
	prev_button1_pressed_ = false;
	prev_button2_pressed_ = false;
	prev_trigger_left_pressed_ = false;
	prev_trigger_right_pressed_ = false;

	// Initialize the joystick subsystem
	//SDL_InitSubSystem(SDL_INIT_JOYSTICK);

	// added SDL_gamecontroller for the buttons
	SDL_InitSubSystem(SDL_INIT_GAMECONTROLLER);

	// Check for joystick
	if (SDL_NumJoysticks() > 0) {
		if (SDL_IsGameController(0)){
			// Open joystick
			//joystick_ = SDL_JoystickOpen(0);
			// open controller instead of joystick, since it has button support
			controller_ = SDL_GameControllerOpen(0);


			if (controller_) {
				// joystick_ = SDL_JoystickOpen(0);
				joystick_ = SDL_GameControllerGetJoystick(controller_);
				printf("Opened GameController0\n");
				printf("Name: %s\n", SDL_GameControllerName(controller_));
				/*
				if (joystick_) {
					printf("Opened Joystick 0\n");
					printf("Name: %s\n", SDL_JoystickNameForIndex(0));
					printf("Number of Axes: %d\n", SDL_JoystickNumAxes(joystick_));
					printf("Number of Buttons: %d\n", SDL_JoystickNumButtons(joystick_));
					printf("Number of Balls: %d\n", SDL_JoystickNumBalls(joystick_));
				}
				else {
					printf("Couldn't open Joystick 0\n");
				}
				*/
			}
			else {
				printf("Couldn't open GameController 0\n");
			}

		}
	}
}

InputManager::~InputManager()
{
	/*
	// Close if opened
	if (SDL_JoystickGetAttached(joystick_)) {
		SDL_JoystickClose(joystick_);
	}
	*/
	if(controller_){
		SDL_GameControllerClose(controller_);
		controller_ = nullptr;
		joystick_ = nullptr;
	}
}

float InputManager::getCameraMovement() const
{
	return Ogre::Math::Abs(camera_x_) > JOYSTICK_DEAD_ZONE ? camera_x_ / 32767.0 : 0;
}

Ogre::Vector2 InputManager::getCharacterMovement() const
{
	Ogre::Real x = Ogre::Math::Abs(player_axis_x_) > JOYSTICK_DEAD_ZONE ? player_axis_x_ / 32767.0 : 0.0;
	Ogre::Real y = Ogre::Math::Abs(player_axis_y_) > JOYSTICK_DEAD_ZONE ? player_axis_y_ / 32767.0 : 0.0;

	return Ogre::Vector2(x, y);
}

void InputManager::update()
{
	// reset button states on update
	chrono_play_pressed_ = false;
	chrono_record_pressed_ = false;
	chrono_pause_pressed_ = false;
	chrono_speed_up_pressed_ = false;
	chrono_slow_down_pressed_ = false;

	if (!controller_) {
		player_axis_x_ = 0;
		player_axis_y_ = 0;
		camera_x_ = 0;
		return;
	}

	SDL_GameControllerUpdate();

	/*
	player_axis_x_ = SDL_JoystickGetAxis(joystick_, 0);
	player_axis_y_ = SDL_JoystickGetAxis(joystick_, 1);

	// TODO: Get Camera Axis, and update
	camera_x_ = SDL_JoystickGetAxis(joystick_, 2);
	*/

	// consume directly from controller
	player_axis_x_ = SDL_GameControllerGetAxis(controller_, SDL_CONTROLLER_AXIS_LEFTX);
	player_axis_y_ = SDL_GameControllerGetAxis(controller_, SDL_CONTROLLER_AXIS_LEFTY);
	camera_x_ = SDL_GameControllerGetAxis(controller_, SDL_CONTROLLER_AXIS_RIGHTX);

	// y - pause (x on my controller)
	// b - record (a on my controller)
	// a - play (b on my controller)
	bool buttony_pressed = SDL_GameControllerGetButton(controller_, SDL_CONTROLLER_BUTTON_Y) != 0;	
	bool buttona_pressed = SDL_GameControllerGetButton(controller_, SDL_CONTROLLER_BUTTON_A) != 0;	
	bool buttonb_pressed = SDL_GameControllerGetButton(controller_, SDL_CONTROLLER_BUTTON_B) != 0;	

	if (buttona_pressed && !prev_button0_pressed_) {
		chrono_play_pressed_ = true;
	}
	if (buttonb_pressed && !prev_button1_pressed_) {
		chrono_record_pressed_ = true;
	}
	if (buttony_pressed && !prev_button2_pressed_) {
		chrono_pause_pressed_ = true;
	}

	prev_button0_pressed_ = buttona_pressed;
	prev_button1_pressed_ = buttonb_pressed;
	prev_button2_pressed_ = buttony_pressed;

	Sint16 trigger_left = SDL_GameControllerGetAxis(controller_, SDL_CONTROLLER_AXIS_TRIGGERLEFT);
	Sint16 trigger_right = SDL_GameControllerGetAxis(controller_, SDL_CONTROLLER_AXIS_TRIGGERRIGHT);	

	bool trigger_left_pressed = trigger_left > TRIGGER_DEAD_ZONE;
	bool trigger_right_pressed = trigger_right > TRIGGER_DEAD_ZONE;

	if (trigger_left_pressed && !prev_trigger_left_pressed_) {
		chrono_slow_down_pressed_ = true;
	}
	if (trigger_right_pressed && !prev_trigger_right_pressed_) {
		chrono_speed_up_pressed_ = true;
	}

	prev_trigger_left_pressed_ = trigger_left_pressed;
	prev_trigger_right_pressed_ = trigger_right_pressed;

	/*
	SDL_Event event;
	while (SDL_PollEvent(&event) != 0)
	{
		if (event.type == SDL_JOYAXISMOTION)
		{
			if (event.jaxis.which == 0)
			{
				if (event.jaxis.axis == 0)
				{
					const auto value = event.jaxis.value;
					player_axis_x_ = value > player_axis_x_ ? value : player_axis_x_;
				}
				if (event.jaxis.axis == 1)
				{
					const auto value = event.jaxis.value;
					player_axis_y_ = value > player_axis_y_ ? value : player_axis_y_;
				}
			}
		}
	}
	*/
}

bool InputManager::getChronoRecordPressed() const
{
	return chrono_record_pressed_;
}

bool InputManager::getChronoPlayPressed() const
{
	return chrono_play_pressed_;
}

bool InputManager::getChronoPausePressed() const
{
	return chrono_pause_pressed_;
}

bool InputManager::getChronoSpeedUpPressed() const
{
	return chrono_speed_up_pressed_;
}

bool InputManager::getChronoSlowDownPressed() const
{
	return chrono_slow_down_pressed_;
}
