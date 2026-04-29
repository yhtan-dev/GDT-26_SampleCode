#pragma once

#include "core/base.hpp"
#include "core/component.hpp"
#include "core/game_object.hpp"
#include "gameplay/interactable.hpp"
#include "physics/collider/model_collider.hpp" //when adding functionality, just make sure hpp is added
#include "physics/collider/collider.hpp"
#include "scripts/health.hpp"

FRAMEWORK_NAMESPACE_BEGIN

// Abstract base component for player movement, jumping, and other controls.
class Enemy : public Component
{
    COMPONENT_DECLARATION()

public:

    Enemy(GameObject& owner);

    void Sethealth(float Health);

    void loseHealth(float damage);

    virtual void MoveTowardsTarget(GameObject* GO);

    virtual void OnCollisionEnter(nypfw::Collider* other) override;

    void Update(void) override;

    void Death();

protected:

  std::shared_ptr<Health> health;

    float speed;
    bool marked_for_death{false};

    //float damage;

private:
};

FRAMEWORK_NAMESPACE_END

