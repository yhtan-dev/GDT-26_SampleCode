#pragma once
#include "core/base.hpp"
#include "core/game_object.hpp"
#include "player/player_controller.hpp"
#include "scripts/virtual_camera.hpp"
#include "scripts/ui_creator.hpp"
#include "scripts/trail_emitter.hpp"

#include "scripts/object_pooler.hpp"
using namespace nypfw;
#define MAXASTEROIDS 25

class EnvironmentSpawner : public Component
{
	COMPONENT_DECLARATION()
public:
	EnvironmentSpawner(GameObject& owner, std::shared_ptr<GameObject> player);

	void Init(std::shared_ptr<GameObject> player);

	void Awake(void) override;
	void Update(void) override;
	void FixedUpdate(void) override;
private:
	std::shared_ptr<GameObject> SpawnObject(bool);

	ObjectPooler asteroidPool;
	std::shared_ptr<GameObject>asteroidRefs[MAXASTEROIDS];

	std::shared_ptr<GameObject> playerRef;
};

