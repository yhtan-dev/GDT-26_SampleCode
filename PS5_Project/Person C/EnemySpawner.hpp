#include "core/component.hpp"
#include "scripts/object_pooler.hpp"
#include "scripts/Kamakaze_Enemy.hpp"
#include "Enemy.hpp"
#include "scripts/singleton_template.hpp"

FRAMEWORK_NAMESPACE_BEGIN

struct Wave
{
	int enemyCount;
	float spawnRate;

	Wave(int count, float rate) : enemyCount(count), spawnRate(rate) {}
};

#pragma once
class EnemySpawner 
	: public Component,public SingletonTemplate<EnemySpawner>
{
	COMPONENT_DECLARATION()

public:

	EnemySpawner(GameObject& owner);
	void Init(std::shared_ptr<GameObject> player);
	void CreateEnemy(std::shared_ptr<GameObject> go);
	void StartNextWave();
	void StartSpawning(bool isSpawning);

	void Restart();
	void Stop();
	void Update(void) override;

	std::vector<std::shared_ptr<Enemy>> GetActiveEnemies();

private:
	std::shared_ptr<GameObject> player;
	ObjectPooler obj_pool;

	std::vector<Wave> waves;
	std::vector<std::shared_ptr<Enemy>> AliveEnemies;

	int currentWaveIndex = 0;
	int enemiesSpawnedThisWave = 0;
	float spawnTimer = 0.0f;
	bool isSpawning = false;
};

FRAMEWORK_NAMESPACE_END