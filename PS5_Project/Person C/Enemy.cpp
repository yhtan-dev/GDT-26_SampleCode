#include "Enemy.hpp"
#include "scripts/calico_math.hpp"
#include "scripts/pooled_object.hpp"
#include "audio/audio_manager.hpp"

using namespace nypfw;
using namespace sce::Vectormath::Simd::Aos;
FRAMEWORK_NAMESPACE_BEGIN

COMPONENT_DEFINITION(Component, Enemy)

Enemy::Enemy(GameObject& owner) : Component(owner)
{
	speed = 2.0f;
}

void Enemy::Sethealth(float Health)
{
	health->hp = Health;
	health->max_hp = Health;
}

void Enemy::loseHealth(float damage)
{
	health->TakeDamage(damage);
}

void Enemy::OnCollisionEnter(nypfw::Collider* other)
{
	std::cout << other->GetGameObject().GetTag();

	if (other->GetGameObject().GetTag() == "shiba")
	{
		std::cout << "test";
	}
}

void Enemy::Update(void)
{
	if (marked_for_death) {
		auto po = GetGameObject().GetComponent<PooledObject>();
		po->ReturnToPool();
		marked_for_death = false;
	}
}

void Enemy::Death()
{
	marked_for_death = true;
	AudioManager::Get().PlayOneShot("death-splat");
}

void Enemy::MoveTowardsTarget(GameObject* GO)
{
	//sce::Vectormath::Simd::Aos::Vector3 targetPos = GO->GetTransform().GetPosition();
	//sce::Vectormath::Simd::Aos::Vector3 currentPos = GetTransform().GetPosition();

	//sce::Vectormath::Simd::Aos::Vector3 VectorInbetween = targetPos - currentPos;

	//float distance = sce::Vectormath::Simd::Aos::length(VectorInbetween);

	//// look at target

	////float yaw = atan2f(VectorInbetween.getX(), VectorInbetween.getZ());

	////float groundDist = sqrtf(VectorInbetween.getX() * VectorInbetween.getX() + VectorInbetween.getZ() * VectorInbetween.getZ());

	////float pitch = -atan2f(VectorInbetween.getY(), groundDist);

	////sce::Vectormath::Simd::Aos::Vector3 newRotation(pitch, yaw, 0.0f);
	//Vector3 dir = targetPos - currentPos;
	//dir = calico_math::Normalize(dir);

	//Quaternion targetRot = calico_math::LookRotation(dir, Vector3(0, 0, -1));
	//Quaternion currentRot = GetTransform().GetRotation();
	//Quaternion rotation = calico_math::Slerp(currentRot, targetRot, utils::delta_time() * 10);

	//GetTransform().SetRotation(rotation);

	//if (distance > 0.005f)
	//{
	//	float dt = nypfw::utils::delta_time();
	//	float moveSpeed = speed * dt;

	//	sce::Vectormath::Simd::Aos::Vector3 newPos = currentPos + (VectorInbetween /distance) * moveSpeed;
	//	
	//	GetTransform().SetPosition(newPos);
	//}
	//else
	//{
	//	GetTransform().SetPosition(targetPos);
	//}
}

FRAMEWORK_NAMESPACE_END