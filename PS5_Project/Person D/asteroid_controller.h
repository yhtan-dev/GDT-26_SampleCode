#pragma once
#include "core/base.hpp"
#include "core/game_object.hpp"
#include "player/player_controller.hpp"
#include "scripts/virtual_camera.hpp"
#include "scripts/ui_creator.hpp"
#include "scripts/trail_emitter.hpp"
#include "physics/rigidbody.hpp"
#include "scripts/radius_collider.hpp"
#include "scripts/Kamakaze_Enemy.hpp"

class AsteroidController : public Component
{
	COMPONENT_DECLARATION()
public:
	AsteroidController(GameObject& owner);

	void Init(std::shared_ptr<GameObject> playerRef);
	void InitMovement();
	void Awake(void) override;
	void Update(void) override;
	void FixedUpdate(void) override;
	void OnRadiusEnter(GameObject*) override;
	void OnRadiusStay(GameObject*) override;
private:
	std::shared_ptr<Rigidbody> rigidbody;
	
	std::shared_ptr<GameObject> playerRef;

	Vector3 moveDirection;

	const float maxDistance = 700.f;
	const float nearbyThreshold = 500.f;

	float baseSize = 10.f;
	std::shared_ptr<RadiusCollider> radiusCollider;

};

