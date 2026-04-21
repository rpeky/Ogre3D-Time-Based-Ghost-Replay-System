#pragma once
#include "pch.h"
#include "PlayerAvatar.h"
#include "RoamingCamera.h"
#include "PickupManager.h"
#include "InputManager.h"
#include "OgreChrono.h"

using namespace Ogre;
using namespace OgreBites;

class MyEngine : public ApplicationContext, public InputListener
{
public:
	MyEngine();
	virtual ~MyEngine() {};
	void setup();
	void setupSceneManager();
	void setupCamera();
	void populateScene();
	void setupInputManager();
	void setupGUI();
	void updateGUI();

	bool keyPressed(const KeyboardEvent& evt);
	bool frameStarted(const FrameEvent& evt);

private:
	Ogre::Root* root_;
	Ogre::SceneManager* scene_manager_;
	
	//RoamingCamera::RoamingCamera* roaming_camera_;
	PlayerAvatar *player_;
	RoamingCamera *roaming_camera_;
	InputManager *input_manager_;
	OgreChrono *chrono_;

	// simple gui text to show chrono states
	OgreBites::TrayManager *tray_manager_;
	OgreBites::TextBox* chrono_status_text_;
};