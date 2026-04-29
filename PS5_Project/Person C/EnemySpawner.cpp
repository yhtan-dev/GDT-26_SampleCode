#include "EnemySpawner.hpp"
#include "graphics/renderer/model_renderer.hpp"
#include "physics/collider/sphere_collider.hpp"
#include "scene/scene_manager.hpp"
#include "scene/main_scene.hpp"
#include "scripts/radius_collider.hpp"
#include "scripts/health.hpp"
#include "scripts/pooled_object.hpp"

using namespace nypfw;

FRAMEWORK_NAMESPACE_BEGIN

COMPONENT_DEFINITION(Component, EnemySpawner)

EnemySpawner::EnemySpawner(GameObject& owner)
  : Component(owner), SingletonTemplate(this) {}

void EnemySpawner::Init(std::shared_ptr<GameObject> player) {
  this->player = player;

  currentWaveIndex = 0;
  //isSpawning = true;

  waves.push_back({ 1 , 1.0f });
  waves.push_back({ 5 , 1.0f });
  waves.push_back({ 5 , 0.3f });
  waves.push_back({ 10 , 0.8f });
  waves.push_back({ 15 , 0.7f });
  waves.push_back({ 20 , 0.1f });

  obj_pool.Init(20, std::bind(&EnemySpawner::CreateEnemy, this, std::placeholders::_1));
}

void EnemySpawner::Update(void) {

  if (!isSpawning || currentWaveIndex >= waves.size()) return;

  Wave& currentWave = waves[currentWaveIndex];

  //std::cout << "current wave:" << currentWave.spawnRate;
  //std::cout << "current wave:" << currentWave.enemyCount << std::endl;

  spawnTimer += utils::delta_time();

  if (spawnTimer >= currentWave.spawnRate && enemiesSpawnedThisWave < currentWave.enemyCount) {
    auto obj = obj_pool.Get();
    if (obj.has_value()) {
      auto enemy = obj.value()->GetComponent<Kamakaze_Enemy>();
      enemy->GetTransform().SetPosition({ 0,0,0 });
      AliveEnemies.push_back(enemy);
      enemy->Sethealth(100);
    }

    enemiesSpawnedThisWave++;
    spawnTimer = 0.0f;
  }

  // Untrack if disabled

  for (int i = AliveEnemies.size() - 1; i >= 0; i--) {
    if (!AliveEnemies[i]->IsEnabled()) {
      AliveEnemies.erase(AliveEnemies.begin() + i);
    }
  }

  if ((enemiesSpawnedThisWave >= currentWave.enemyCount) && AliveEnemies.size() ==  0 )
  {
      StartNextWave();
  }
}

void EnemySpawner::StartSpawning(bool isSpawning)
{
  this->isSpawning = isSpawning;
}

std::vector<std::shared_ptr<Enemy>> EnemySpawner::GetActiveEnemies() {
  return AliveEnemies;
}

void EnemySpawner::CreateEnemy(std::shared_ptr<GameObject> go) {
  go->AddComponent<nypfw::ModelRenderer>("Moon");
  go->GetTransform().SetLocalScale({ 5,5,5 });
  auto collider = go->AddComponent<SphereCollider>();
  collider->SetRadius(3);

  auto hp = go->AddComponent<Health>();
  hp->hp = 100;
  hp->max_hp = 100;
  
  auto radius_colider = go->AddComponent<RadiusCollider>();
  radius_colider->radius = 3;
  
  auto Enemy = go->AddComponent<nypfw::Kamakaze_Enemy>();
  auto rb = go->AddComponent<Rigidbody>(true);
  rb->SetBodyType(Rigidbody::RB_Type::DYNAMIC);
  rb->SetGravityScale(0.0001);
  Enemy->rb = rb;

  Enemy->Init(player);
}

void EnemySpawner::StartNextWave()
{
    isSpawning = true;
    currentWaveIndex++;
}

void EnemySpawner::Restart() {
  currentWaveIndex = 0;
  isSpawning = true;
  enemiesSpawnedThisWave = 0;
  spawnTimer = 0.f;

  std::vector<std::shared_ptr<Enemy>> list = AliveEnemies;

  for (int i = 0; i < list.size(); i++) {
    list[i]->GetGameObject().GetComponent<PooledObject>()->ReturnToPool();
  }


  for (int i = AliveEnemies.size() - 1; i >= 0; i--) {
    if (!AliveEnemies[i]->IsEnabled()) {
      AliveEnemies.erase(AliveEnemies.begin() + i);
    }
  }
}

void EnemySpawner::Stop() {
  currentWaveIndex = 0;
  isSpawning = false;
  enemiesSpawnedThisWave = 0;
  spawnTimer = 0.f;

  std::vector<std::shared_ptr<Enemy>> list = AliveEnemies;

  for (int i = 0; i < list.size(); i++) {
    list[i]->GetGameObject().GetComponent<PooledObject>()->ReturnToPool();
  }


  for (int i = AliveEnemies.size() - 1; i >= 0; i--) {
    if (!AliveEnemies[i]->IsEnabled()) {
      AliveEnemies.erase(AliveEnemies.begin() + i);
    }
  }

}

FRAMEWORK_NAMESPACE_END
