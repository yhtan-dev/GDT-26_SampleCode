#include "Kamakaze_Enemy.hpp"

#include "scripts/calico_math.hpp"
#include "scene/russia_controller.hpp"
#include "scene/scene_manager.hpp"
#include "scripts/health.hpp"

using namespace sce::Vectormath::Simd::Aos;

FRAMEWORK_NAMESPACE_BEGIN

COMPONENT_DEFINITION(Component, Kamakaze_Enemy)

void Kamakaze_Enemy::Init(std::shared_ptr<GameObject> player)
{
	this->player = player;
	speed = 30.0f;
	health = GetGameObject().GetComponent<Health>();
	health->fnOnHealthChange = std::bind(&Kamakaze_Enemy::OnHealthChanged, this, std::placeholders::_1, std::placeholders::_2);
}

Kamakaze_Enemy::Kamakaze_Enemy(GameObject& owner) : Enemy(owner)
{

}

void Kamakaze_Enemy::OnCollisionEnter(nypfw::Collider* other)
{
	std::cout << other->GetGameObject().GetTag();


	auto player = other->GetGameObject().GetComponent<RussiaController>();
	if (player != nullptr) {
		Vector3 delta = other->GetTransform().GetPosition() - player->GetTransform().GetPosition();
		Vector3 knockback = calico_math::Normalize(delta) * 100;
		rb->AddForce(knockback, nypfw::Rigidbody::ForceMode::IMPULSE);
		std::cout << "erm" << std::endl;
	}
	std::cout << "explode" << std::endl;
}

void Kamakaze_Enemy::OnRadiusEnter(GameObject* other) {
	auto player = other->GetComponent<RussiaController>();
	if (player != nullptr) {
		auto playerHP = other->GetComponent<Health>();
		float ermThisIsPlaceholderForDamageCindyPlsFixLaterThankYouArigatoOzaimasuDesuNeNoAEIOU = 10;
		if (playerHP != nullptr) {
			playerHP->TakeDamage(ermThisIsPlaceholderForDamageCindyPlsFixLaterThankYouArigatoOzaimasuDesuNeNoAEIOU);
		}
	}


}

void Kamakaze_Enemy::Update(void)
{
	Enemy::Update();
	MoveTowardsTarget(player.get());
}

void Kamakaze_Enemy::OnHealthChanged(float hp, float delta) {
	if (hp <= 0) {
		Enemy::Death();
	}
}

void Kamakaze_Enemy::MoveTowardsTarget(GameObject* GO)
{
	sce::Vectormath::Simd::Aos::Vector3 targetPos = GO->GetTransform().GetPosition();
	auto playerRb = GO->GetComponent<Rigidbody>();
	if (playerRb != nullptr) {
		//targetPos += playerRb->GetVelocity();
	}


	sce::Vectormath::Simd::Aos::Vector3 currentPos = GetTransform().GetPosition();
	sce::Vectormath::Simd::Aos::Vector3 VectorInbetween = targetPos - currentPos;

	float distance = sce::Vectormath::Simd::Aos::length(VectorInbetween);

	Vector3 dir = targetPos - currentPos;
	dir = calico_math::Normalize(dir);

	Quaternion targetRot = calico_math::LookRotation(dir, Vector3(0, 0, -1));
	Quaternion currentRot = GetTransform().GetRotation();
	Quaternion rotation = calico_math::Slerp(currentRot, targetRot, utils::delta_time() * 100);

	GetTransform().SetRotation(rotation);

	if (distance > 0.005f)
	{
		float dt = utils::delta_time();
		float moveSpeed = speed * dt;
		//sce::Vectormath::Simd::Aos::Vector3 newPos = currentPos + (VectorInbetween / distance) * moveSpeed;
		//GetTransform().SetPosition(newPos);
		Vector3 accel = GetTransform().GetForward() * speed;
		rb->AddForce(accel, nypfw::Rigidbody::ForceMode::ACCELERATION);
	}
}

FRAMEWORK_NAMESPACE_END