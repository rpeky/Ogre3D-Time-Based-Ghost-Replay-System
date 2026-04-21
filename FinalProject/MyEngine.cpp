#include "pch.h"
#include "MyEngine.h"


MyEngine::MyEngine() : ApplicationContext("T-637-GEDE Final Project - Replay Control Mechanics")
{
}

void MyEngine::setup() {
	ApplicationContext::setup();
	addInputListener(this);
	setupSceneManager();
	setupCamera();
	populateScene();
	setupInputManager();
	setupGUI();
}

void MyEngine::setupInputManager() {
	input_manager_ = new InputManager();
}

bool MyEngine::keyPressed(const KeyboardEvent& evt)
{
	if (evt.keysym.sym == OgreBites::SDLK_ESCAPE)
	{
		getRoot()->queueEndRendering();
	}

	// engine should handle the chrono controls, check for chrono keys
	// will try to map to the controller via inputmanager as well
	if (chrono_ != nullptr) {
		switch (evt.keysym.sym) {
		case SDLK_r:
			if (!chrono_->IsRecording()) chrono_->StartRecording();
			else chrono_->StopRecording();
			break;
		case SDLK_p:
			if (!chrono_->IsPlaying()) chrono_->StartPlayback();
			else chrono_->StopPlayback();
			break;
		case SDLK_t:
			chrono_->TogglePause();
			break;
		case SDLK_EQUALS: // + key
			chrono_->IncreasePlaybackSpeed();
			break;
		case SDLK_MINUS: // - key
			chrono_->DecreasePlaybackSpeed();
			break;
		default:
			break;
		}
	}
	return true;
}

void MyEngine::setupSceneManager()
{
	// Get pointers to root and create scene manager
	root_ = getRoot();
	scene_manager_ = root_->createSceneManager();

	// attach overlay for tray
	scene_manager_->addRenderQueueListener(getOverlaySystem());

	// Register scene with the RTSS
	RTShader::ShaderGenerator* shaderGenerator = RTShader::ShaderGenerator::getSingletonPtr();
	shaderGenerator->addSceneManager(scene_manager_);

}


void MyEngine::setupCamera()
{
	roaming_camera_ = new RoamingCamera(scene_manager_, getRenderWindow(), Vector3(0, 0, 50));
	/*
	// Add camera
	camera_node_ = scene_manager_->getRootSceneNode()->createChildSceneNode();
	camera_ = scene_manager_->createCamera("MainCamera");

	camera_->setNearClipDistance(5);
	camera_->setAutoAspectRatio(true);

	camera_node_->setPosition(0, 10, 50);
	camera_node_->lookAt(Ogre::Vector3(0, 0, 0), Node::TransformSpace::TS_WORLD);
	camera_node_->attachObject(camera_);

	Viewport* vp = getRenderWindow()->addViewport(camera_);
	camera_->setAspectRatio(Ogre::Real(vp->getActualWidth()) / Ogre::Real(vp->getActualHeight()));

	// To match the BG color with the fog
	Ogre::ColourValue fadeColour(0.9, 0.9, 0.9);
	vp->setBackgroundColour(fadeColour);

	// Add fog that starts 50 units away from the camera, ends at 300 units, and increases in a linear fashion
	scene_manager_->setFog(Ogre::FOG_LINEAR, fadeColour, 0, 50, 300);
	*/
}


void MyEngine::populateScene()
{
	// Add Sinbad Model
	player_ = new PlayerAvatar(scene_manager_, "Sinbad.mesh");

	// add chrono
	chrono_ = new OgreChrono(scene_manager_, player_, "Sinbad.mesh");

	// Add Ground
	Plane plane(Ogre::Vector3::UNIT_Y, -5);
	MeshPtr groundMesh = MeshManager::getSingleton()
		.createPlane("MainGround", Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME,
			plane, 1000, 1000, 100, 100, true, 1, 50, 50, Ogre::Vector3::UNIT_Z);

	groundMesh->buildTangentVectors();

	Entity* groundEntity = scene_manager_->createEntity("LightPlaneEntity", "MainGround");
	scene_manager_->getRootSceneNode()->createChildSceneNode()->attachObject(groundEntity);
	groundEntity->setCastShadows(false);

	// Specify the material that is going to be used to render the floor tiles
	groundEntity->setMaterialName("Custom/BrickTiles");

	// Set Shadow Technique
	scene_manager_->setShadowTechnique(Ogre::ShadowTechnique::SHADOWTYPE_STENCIL_MODULATIVE);

	// Add Directional Light
	scene_manager_->setAmbientLight(Ogre::ColourValue(0.2f, 0.5f, 0.8f));
	Light* directionalLight = scene_manager_->createLight("DirectionalLight");
	directionalLight->setType(Ogre::Light::LT_DIRECTIONAL);
	directionalLight->setDiffuseColour(1, 1, 1);
	directionalLight->setSpecularColour(.4, .4, .4);
	SceneNode* directionalLightNode = scene_manager_->getRootSceneNode()->createChildSceneNode();
	directionalLightNode->attachObject(directionalLight);
	directionalLightNode->setDirection(Ogre::Vector3(0, -1, -1));

	// comment out the particles, distracting
	/*
	PickupManager::initialize(scene_manager_, player_->getPlayerNode());
	for (int i = 0; i < 10; i++) {
		PickupManager::addPickupObject("notcube.mesh");
	}
	*/
	
}

bool MyEngine::frameStarted(const Ogre::FrameEvent& evt)
{
	/*
	ApplicationContext::frameStarted(evt);
	player_->Update(evt.timeSinceLastFrame);
	//camera_node_->setAutoTracking(true, player_->getPlayerNode());
	//camera_node_->setFixedYawAxis(true);

	return true;
	*/

	// Main "game loop" of the application
	// Let parent handle this callback as well
	ApplicationContext::frameStarted(evt);
	// Store the time that has passed since last time we got the callback
	const Ogre::Real delta_time = evt.timeSinceLastFrame;
	// Check what keys of the keyboard are being pressed
	const Uint8* state = SDL_GetKeyboardState(nullptr);

	// Update any subsystems
	if (input_manager_ != nullptr) input_manager_->update();
	if (chrono_ != nullptr && input_manager_ != nullptr) {
		if (input_manager_->getChronoRecordPressed()) {
			if (!chrono_->IsRecording()) 
				chrono_->StartRecording();
			else 
				chrono_->StopRecording();
		}
		if (input_manager_->getChronoPlayPressed()) {
			if (!chrono_->IsPlaying())
				chrono_->StartPlayback();
			else
				chrono_->StopPlayback();
		}
		if (input_manager_->getChronoPausePressed()) {
			chrono_->TogglePause();
		}
		if (input_manager_->getChronoSpeedUpPressed()) {
			chrono_->IncreasePlaybackSpeed();
		}
		if (input_manager_->getChronoSlowDownPressed()) {
			chrono_->DecreasePlaybackSpeed();
		}
	}
	if (roaming_camera_ != nullptr)	roaming_camera_->update(delta_time, input_manager_->getCameraMovement(), player_->getPlayerNode()->getPosition());
	if (player_ != nullptr) player_->Update(delta_time, roaming_camera_->getDirection(), input_manager_->getCharacterMovement());
	if (chrono_ != nullptr) chrono_->Update(delta_time);
	
	// Update all the managed pickup objects
	//PickupManager::Update(delta_time, state);

	// update GUI text
	updateGUI();

	return true;
}

void MyEngine::setupGUI() {
	tray_manager_ = new TrayManager("ChronoTray", getRenderWindow());
	addInputListener(tray_manager_);
	tray_manager_->showAll();

	chrono_status_text_= tray_manager_->createTextBox(
		TL_TOPRIGHT, 
		"ChronoState", 
		"Chrono State: Idle",
		260,
		120
	);
	chrono_status_text_->show();
}

void MyEngine::updateGUI() {
	if (chrono_ == nullptr || chrono_status_text_ == nullptr) return;

	// had to ask gpt how to make the strings nicer, it gave me ostringstream
	std::ostringstream ss;
	ss << "\n\nChrono State: ";	
	if (chrono_->IsRecording()) 
		ss << "Recording\n";
	else if (chrono_->IsPlaying() && chrono_->IsPaused()) 
		ss << "Playing (Paused)\n";
	else if (chrono_->IsPlaying()) 
		ss << "Playing\n";
	else ss << "Idle\n";

	ss << "Frame: " 
		<< chrono_->GetCurrentFrameIndex() << " / " 
		<< chrono_->GetFrameCount() << "\n";

	ss << "Playback Time: " << chrono_->GetPlaybackTime() << "s\n";
	ss << "Playback Speed: " << chrono_->GetPlaybackSpeedMultiplier() << "x\n";

	chrono_status_text_->setCaption(ss.str());
}