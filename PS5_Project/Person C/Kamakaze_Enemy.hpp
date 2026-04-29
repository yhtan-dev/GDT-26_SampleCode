#pragma once
#include "Enemy.hpp"
#include "core/base.hpp"
#include "core/component.hpp"
#include "core/game_object.hpp"
#include "gameplay/interactable.hpp"
#include "scripts/health.hpp"
#include "physics/collider/model_collider.hpp" //when adding functionality, just make sure hpp is added
#include "physics/collider/collider.hpp"

FRAMEWORK_NAMESPACE_BEGIN

// Abstract base component for player movement, jumping, and other controls.
class Kamakaze_Enemy : public Enemy
{
    COMPONENT_DECLARATION()

public:

    void Init(std::shared_ptr<GameObject> player);

    Kamakaze_Enemy(GameObject& owner);

    virtual void MoveTowardsTarget(GameObject* GO) override;

    virtual void OnCollisionEnter(nypfw::Collider* other) override;
    virtual void OnRadiusEnter(GameObject* other) override;

    void Update(void) override;

    void OnHealthChanged(float hp, float delta);

    std::shared_ptr<Rigidbody> rb;
protected:


private:

    std::shared_ptr<GameObject> player;


};

FRAMEWORK_NAMESPACE_END

