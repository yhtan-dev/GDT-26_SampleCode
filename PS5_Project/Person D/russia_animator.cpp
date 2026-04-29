#include "russia_animator.h"
#include "input/input_manager.hpp"

#include "scripts/calico_math.hpp"
#include <string>
#include "physics/rigidbody.hpp"
#include "scripts/lerp.hpp"
#include "asset/asset_locator.hpp"
#include <sstream>

#include "controller/light_bar_color.hpp"
#include "controller/controller_manager.hpp"
#include "trophies/trophy_manager.hpp"
#include "scripts/bullet_emitter.hpp"
#include "core/app.hpp"

#include "controller/controller_manager.hpp"
#include <graphics/renderer/model_renderer.hpp>
#include "math/quat.hpp"

COMPONENT_DEFINITION(Component, RussiaAnimator)
RussiaAnimator::RussiaAnimator(GameObject& owner)
	: Component(owner) {

}

void RussiaAnimator::UpdateAngle(float pitch, float roll)
{
	rollTarget = roll;
	pitchTarget = pitch;
}

void RussiaAnimator::UpdateBoost(float boost)
{
	rotationRangeMult = std::max(boost, 0.5f);
}

void RussiaAnimator::Awake(void)
{
	for (int x = 0; x < 2; x++)
		for (int y = 0; y < 2; y++)
		{
			wingHinges[x][y] = SceneManager::Get().GetActiveScene()->CreateGameObject();
			wingHinges[x][y]->GetTransform().SetParent(GetGameObject());

			wings[x][y] = SceneManager::Get().GetActiveScene()->CreateGameObject();
			wings[x][y]->GetTransform().SetParent(wingHinges[x][y]);
		}

	wings[0][0]->AddComponent<ModelRenderer>("SpaceshipLBot");
	wings[1][0]->AddComponent<ModelRenderer>("SpaceshipRBot");
	wings[0][1]->AddComponent<ModelRenderer>("SpaceshipLTop");
	wings[1][1]->AddComponent<ModelRenderer>("SpaceshipRTop");

	float fwdOffset = 0.48328;
	float sideOffset = 2.084;
	float topOffset = -0.64637 * 0.73;

	wingHinges[0][0]->GetTransform().SetLocalPosition(Vector3(sideOffset, topOffset, fwdOffset));
	wingHinges[1][0]->GetTransform().SetLocalPosition(Vector3(-sideOffset, topOffset, fwdOffset));
	wingHinges[0][1]->GetTransform().SetLocalPosition(Vector3(sideOffset, topOffset, fwdOffset));
	wingHinges[1][1]->GetTransform().SetLocalPosition(Vector3(-sideOffset, topOffset, fwdOffset));
}

void RussiaAnimator::Update(void)
{
	smoothedRoll = math::lerp(smoothedRoll, rollTarget, utils::delta_time() * 12.f);
	smoothedPitch = math::lerp(smoothedPitch, pitchTarget, utils::delta_time() * 12.f);

	float rotationRange = 61.f * math::degree_to_radian;
	float rollExtension = 2.f;
	float pitchExtension = 4.f;

	float normalisedRoll = (smoothedRoll / 180) * rollExtension;
	normalisedRoll = math::clamp_float(normalisedRoll, -1, 1);
	float rangedRoll = normalisedRoll * rotationRange;

	float normalisedPitch = (smoothedPitch / 180) * pitchExtension;
	normalisedPitch = math::clamp_float(normalisedPitch, -1, 1);
	float rangedPitch = std::max(normalisedPitch, -0.2f) * rotationRange;
	float reversedRangedPitch = std::max(-normalisedPitch, -0.2f) * rotationRange;

	// Average
	//wingHinges[0][0]->GetTransform().SetLocalRotation(Quaternion::rotation(Vector3(0,0, (-reversedRangedPitch + -rangedRoll) / 2.f), sce::Vectormath::Simd::kXYZ));
	//wingHinges[0][1]->GetTransform().SetLocalRotation(Quaternion::rotation(Vector3(0,0, (rangedPitch + -rangedRoll) / 2.f), sce::Vectormath::Simd::kXYZ));

	//wingHinges[1][0]->GetTransform().SetLocalRotation(Quaternion::rotation(Vector3(0, 0, (reversedRangedPitch + -rangedRoll) / 2.f), sce::Vectormath::Simd::kXYZ));
	//wingHinges[1][1]->GetTransform().SetLocalRotation(Quaternion::rotation(Vector3(0, 0, (-rangedPitch + -rangedRoll) / 2.f), sce::Vectormath::Simd::kXYZ));

	// Clamped
	//wingHinges[0][0]->GetTransform().SetLocalRotation(Quaternion::rotation(Vector3(0, 0, std::min((-reversedRangedPitch + -rangedRoll), rotationRange)), sce::Vectormath::Simd::kXYZ));
	//wingHinges[0][1]->GetTransform().SetLocalRotation(Quaternion::rotation(Vector3(0, 0, std::min((rangedPitch + -rangedRoll), rotationRange)), sce::Vectormath::Simd::kXYZ));

	//wingHinges[1][0]->GetTransform().SetLocalRotation(Quaternion::rotation(Vector3(0, 0, std::min((reversedRangedPitch + -rangedRoll), rotationRange)), sce::Vectormath::Simd::kXYZ));
	//wingHinges[1][1]->GetTransform().SetLocalRotation(Quaternion::rotation(Vector3(0, 0, std::min((-rangedPitch + -rangedRoll), rotationRange)), sce::Vectormath::Simd::kXYZ));

	// min
	wingHinges[0][0]->GetTransform().SetLocalRotation(Quaternion::rotation(Vector3(0, 0, std::min(-reversedRangedPitch, -rangedRoll)) * rotationRangeMult, sce::Vectormath::Simd::kXYZ));
	wingHinges[0][1]->GetTransform().SetLocalRotation(Quaternion::rotation(Vector3(0, 0, std::max(rangedPitch, -rangedRoll)) * rotationRangeMult, sce::Vectormath::Simd::kXYZ));

	wingHinges[1][0]->GetTransform().SetLocalRotation(Quaternion::rotation(Vector3(0, 0, std::max(reversedRangedPitch, -rangedRoll)) * rotationRangeMult, sce::Vectormath::Simd::kXYZ));
	wingHinges[1][1]->GetTransform().SetLocalRotation(Quaternion::rotation(Vector3(0, 0, std::min(-rangedPitch, -rangedRoll)) * rotationRangeMult, sce::Vectormath::Simd::kXYZ));

}

void RussiaAnimator::FixedUpdate(void)
{
}


