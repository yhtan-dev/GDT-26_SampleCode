#include "environment_spawner.h"
#include <graphics/renderer/model_renderer.hpp>
#include "scripts/asteroid_controller.h"
#include "scripts/calico_math.hpp"

COMPONENT_DEFINITION(Component, EnvironmentSpawner)
EnvironmentSpawner::EnvironmentSpawner(GameObject& owner, std::shared_ptr<GameObject> player)
	: Component(owner) {
	Init(player);
}

void EnvironmentSpawner::Init(std::shared_ptr<GameObject> player)
{
	playerRef = player;

	asteroidPool.Init(MAXASTEROIDS, [&](std::shared_ptr<GameObject> go)
		{
			go->AddComponent<ModelRenderer>("Asteroid_1a");
			std::shared_ptr<AsteroidController> asteroidController = go->AddComponent<AsteroidController>();

			asteroidController->Init(player);
		});
	for (int i = 0; i < MAXASTEROIDS; i++)
	{
		asteroidRefs[i] = SpawnObject(true);
	}
}

void EnvironmentSpawner::Awake(void)
{


}

void EnvironmentSpawner::Update(void)
{
	if (asteroidPool.HasReserves())
	{
		SpawnObject(false);
	}

}

void EnvironmentSpawner::FixedUpdate(void)
{

}

std::shared_ptr<GameObject> EnvironmentSpawner::SpawnObject(bool randomPosition = true)
{
	auto gameObject = asteroidPool.Get();
	if (gameObject == std::nullopt)
		return nullptr;

	gameObject.value()->GetComponent<AsteroidController>()->InitMovement();
	if (randomPosition)
	{
		Vector3 randomUnitVec = calico_math::random::VectorRange(Vector3(-1), Vector3(1));
		randomUnitVec = normalize(randomUnitVec);

		float randomDistanceScalar = (rand() % 500) + 200;
		Vector3 spawnPosition = randomUnitVec * randomDistanceScalar;
		gameObject.value()->GetTransform().SetPosition(playerRef->GetTransform().GetPosition() + spawnPosition);
	}
	else
	{
		//int randInt = rand() % 20;
		//Vector3 randPos = asteroidRefs[randInt]->GetTransform().GetPosition();
		//Vector3 offset = calico_math::Normalize(randPos - playerRef->GetTransform().GetPosition()) * 100.f;
		//gameObject.value()->GetTransform().SetPosition(randPos + offset);

		Vector3 randomUnitVec = calico_math::random::VectorRange(Vector3(-1), Vector3(1));
		randomUnitVec = normalize(randomUnitVec);

		float distanceScalar = 650.f;
		Vector3 spawnPosition = randomUnitVec * distanceScalar;
		gameObject.value()->GetTransform().SetPosition(playerRef->GetTransform().GetPosition() + spawnPosition);
	}
	return gameObject.value();
}
