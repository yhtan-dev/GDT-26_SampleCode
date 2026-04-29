#include "asteroid_controller.h"
#include "physics_effects/base_level/base/pfx_vectormath_include.h"
#include "physics/collider/sphere_collider.hpp"
#include "scripts/calico_math.hpp"
#include "scripts/pooled_object.hpp"
#include "scripts/health.hpp"


using namespace sce::Vectormath::Simd::Aos;

COMPONENT_DEFINITION(Component, AsteroidController)
AsteroidController::AsteroidController(GameObject& owner)
	: Component(owner) {

}

void AsteroidController::Init(std::shared_ptr<GameObject> playerRef)
{
	this->playerRef = playerRef;

	GetTransform().SetRotation(calico_math::Normalize(calico_math::random::VectorRange(Vector3(-1), Vector3(1))));

	std::shared_ptr<SphereCollider> collider = GetGameObject().AddComponent<SphereCollider>();
	collider->enable_trigger(false);
	radiusCollider = GetGameObject().AddComponent<RadiusCollider>();
	
	rigidbody = GetGameObject().AddComponent<Rigidbody>(true);
	rigidbody->SetBodyType(Rigidbody::RB_Type::DYNAMIC);
	rigidbody->SetGravityScale(0.00001f);
	//rigidbody->set_friction(0.000001f);

	InitMovement();
}

void AsteroidController::InitMovement()
{
	this->baseSize = (rand() % 140) + 20;

	Vector3 randomUnitVec = calico_math::random::VectorRange(Vector3(-1), Vector3(1));
	randomUnitVec = normalize(randomUnitVec);

	float randomForceScalar = (rand() % 5) + 2;
	Vector3 resultantForce = randomUnitVec * randomForceScalar;
	moveDirection = resultantForce;

	//rigidbody->SetVelocity(Vector3(0));
	rigidbody->AddForce(-rigidbody->GetVelocity(), Rigidbody::ForceMode::VELOCITY_CHANGE);
	rigidbody->AddForce(resultantForce, Rigidbody::ForceMode::IMPULSE);
}

void AsteroidController::Awake(void)
{

}

void AsteroidController::Update(void)
{
	float distanceFromPlayer = calico_math::Magnitude((GetTransform().GetPosition() - playerRef->GetTransform().GetPosition()));
	float activeSize = baseSize * (1 - (std::max(distanceFromPlayer - nearbyThreshold, 0.f) / (maxDistance - nearbyThreshold)));
	radiusCollider->radius = activeSize * 0.8f;
	GetTransform().SetLocalScale(Vector3(activeSize));

	// Too far
	if (distanceFromPlayer > maxDistance)
	{
		GetGameObject().GetComponent<PooledObject>()->ReturnToPool();
	}

}

void AsteroidController::FixedUpdate(void)
{
}

void AsteroidController::OnRadiusEnter(GameObject* obj)
{
	std::shared_ptr<RadiusCollider> otherCollider = obj->GetComponent<RadiusCollider>();
	std::shared_ptr<Health> health = obj->GetComponent<Health>();
	std::shared_ptr<Kamakaze_Enemy> kamakazeEnemy = obj->GetComponent<Kamakaze_Enemy>();
	if (health != nullptr && kamakazeEnemy == nullptr)
	{
		health->TakeDamage(10);
	}
	std::shared_ptr<AsteroidController> asteroidController = obj->GetComponent<AsteroidController>();
	if (asteroidController != nullptr)
	{
		std::shared_ptr<Rigidbody> otherRB = obj->GetComponent<Rigidbody>();
		Vector3 dir = calico_math::Normalize(obj->GetTransform().GetPosition() - GetTransform().GetPosition());
		float speed = calico_math::Magnitude(rigidbody->GetVelocity()) * 0.3f;
		otherRB->AddForce(dir * speed, Rigidbody::ForceMode::IMPULSE);
		rigidbody->AddForce(-dir * speed, Rigidbody::ForceMode::IMPULSE);
	}


}

void AsteroidController::OnRadiusStay(GameObject* obj)
{
	std::shared_ptr<RadiusCollider> otherCollider = obj->GetComponent<RadiusCollider>();
	std::shared_ptr<Health> health = obj->GetComponent<Health>();
	if (health != nullptr)
	{
		Vector3 disp = calico_math::Normalize(obj->GetTransform().GetPosition() - GetTransform().GetPosition());
		float radiusSum = radiusCollider->radius + otherCollider->radius;

		obj->GetTransform().SetPosition(GetTransform().GetPosition() + (disp * radiusSum));
	}
}
