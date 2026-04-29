#include "lambda_monobehaviour.hpp"
COMPONENT_DEFINITION(Component, LambdaMonobehaviour)


LambdaMonobehaviour::LambdaMonobehaviour(GameObject& owner) 
  : Component(owner), fnUpdate(nullptr), fnFixedUpdate(nullptr) {
}

void LambdaMonobehaviour::Update(void) {
  if (fnUpdate != nullptr) fnUpdate();

}

void LambdaMonobehaviour::FixedUpdate(void) {
    if (fnFixedUpdate != nullptr) fnFixedUpdate();
}
