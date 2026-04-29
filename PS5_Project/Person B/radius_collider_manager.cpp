#include "radius_collider_manager.hpp"
#include "scripts/calico_math.hpp"


#include "scripts/bullet.hpp"

COMPONENT_DEFINITION(Component, RadiusColliderManager)
RadiusColliderManager::RadiusColliderManager(GameObject& owner) 
  : Component(owner), SingletonTemplate(this) {
  
}

void RadiusColliderManager::Update(void) {

}

void RadiusColliderManager::FixedUpdate(void) {

  // TODO: optimise to reduce double pass. currently O(n^2)
  for (auto& kvp1 : colliders) {
    RadiusCollider* lhs = kvp1.first;
    if (lhs == nullptr || !lhs->IsEnabled() || !lhs->GetGameObject().ActiveSelf()) continue;

    for (auto& kvp2 : colliders) {
      if (kvp2 == kvp1) continue;
      // get rhs
      RadiusCollider* rhs = kvp2.first;
      if (rhs == nullptr || !rhs->IsEnabled() || !rhs->GetGameObject().ActiveSelf()) continue;
      // try to find it inside
      auto iter = kvp1.second.find(rhs);
      Vector3 delta = lhs->GetTransform().GetPosition() - rhs->GetTransform().GetPosition();
      float dist = calico_math::Magnitude(delta);
      
      // if distance check fails
      if (dist > lhs->radius + rhs->radius) {
        //std::cout << "dist out: " << dist << std::endl;
        if (iter != kvp1.second.end()) {
          lhs->GetGameObject().OnRadiusExit(&rhs->GetGameObject());
          kvp1.second.erase(rhs);
        }

        continue;
      }

      // if check succeeds
      //std::cout << "dist in: " << dist << std::endl;
      if (iter != kvp1.second.end()) {
        lhs->GetGameObject().OnRadiusStay(&rhs->GetGameObject());
      }
      else {
        lhs->GetGameObject().OnRadiusEnter(&rhs->GetGameObject());

        kvp1.second.emplace(rhs);
      }

    }




  }
}

void RadiusColliderManager::Subscribe(RadiusCollider* collider) {
  if (collider == nullptr)
    return;

  std::unordered_set<RadiusCollider*> set;
  colliders.emplace(collider, set);
}

void RadiusColliderManager::Unsubscribe(RadiusCollider* collider) {
  auto iter = colliders.find(collider);

  if (iter != colliders.end()) {
    colliders.erase(iter);
  }
}
