#pragma once
#include "core/base.hpp"
#include "core/game_object.hpp"
#include "player/player_controller.hpp"
#include "scripts/virtual_camera.hpp"
#include "scripts/ui_creator.hpp"
#include "scripts/trail_emitter.hpp"
using namespace nypfw;

class RussiaAnimator : public Component {
	COMPONENT_DECLARATION()
public:
	RussiaAnimator(GameObject& owner);

	void UpdateAngle(float pitch, float roll);
	void UpdateBoost(float boost);

	void Awake(void) override;
	void Update(void) override;
	void FixedUpdate(void) override;
private:

	float rollTarget, smoothedRoll;
	float pitchTarget, smoothedPitch;
	float rotationRangeMult = 1.f;

	std::shared_ptr<GameObject> wings[2][2]; // Wing array
	std::shared_ptr<GameObject> wingHinges[2][2]; // WingHinge array
};

