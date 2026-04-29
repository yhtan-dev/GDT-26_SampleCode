#include "shiba_player_controller.hpp"
#include "core/app.hpp"

#include <vectormath.h>
#include <map>

#include "asset/asset_locator.hpp"
#include "scene/scene_manager.hpp"
#include "input/input_manager.hpp"
#include "audio/audio_source.hpp"
#include "audio/audio_manager.hpp"
#include "audio/audio.h"
#include "graphics/renderer/model_renderer.hpp" //when adding functionality, just make sure hpp is added
#include "physics/collider/model_collider.hpp" //when adding functionality, just make sure hpp is added
#include "camera/first_person_camera_controller.hpp"
#include "camera/third_person_camera_controller.hpp"
#include "graphics/sprite/sprite_manager.hpp"
#include "graphics/renderer/sprite_renderer.hpp"
#include "controller/light_bar_color.hpp"
#include "controller/controller_manager.hpp"
#include "physics/collider/capsule_collider.hpp"
#include "physics/rigidbody.hpp"
#include "trophies/trophy_manager.hpp"
#include "utils/time_utils.hpp"
#include "utils/physics_utils.hpp"
#include "ui/text.hpp" 
#include "menu\create_ui_helper.hpp"
#include "entity/ability_orb.hpp"

#include "renderer/equipment_render.hpp"

#define Rad2Deg 57.2957795131f


COMPONENT_DEFINITION(player_controller, shiba_player_controller)

constexpr float dash_duration = 0.5f;
constexpr float dash_refresh_time = 1.f;
constexpr float attack_duration = 0.5f;
constexpr float attack_spell_duration = 0.4f;
constexpr float invulnerable_duration = 0.5f;
constexpr float capsule_height = 2.f;
constexpr float capsule_radius = 0.2f;
constexpr float jump_cooldown_duration = 0.5f;
static bool change_color = false;

//Tutorial : adding sound sfx functions

//Tutorial (Step 5): add a sword sound effect
static void play_sword_sfx()
{
    std::string sword_sfx = "sword_sfx_";
    int version = std::rand() % 2;
    sword_sfx.append(std::to_string(version));
    nypfw::audio_manager::get().play_one_shot(sword_sfx);
    nypfw::audio_manager::get().play_one_shot_controller(sword_sfx, sword_sfx);
}

static void play_spell_sfx()
{
    std::string spell_sfx = "spell_sfx";
    //int version = std::rand() % 2;
    //spell_sfx.append(std::to_string(version));
    std::string spell_sfx_vibe = "spell_sfx_vibration";
    nypfw::audio_manager::get().play_one_shot(spell_sfx);
    nypfw::audio_manager::get().play_one_shot_controller(spell_sfx, spell_sfx_vibe);
}

//Tutorial (Step 11) : add a pickup sound effect & milestone score (wow) sound effect
static void play_pickup_sfx()
{
    // this plays the sound via the main audio output
    nypfw::audio_manager::get().play_one_shot("bling_sfx");
    // this plays the same sound via the controller
    nypfw::audio_manager::get().play_one_shot_controller("bling_sfx"
        ,
        "bling_sfx");
}
static void play_wow_sfx()
{
    nypfw::audio_manager::get().play_one_shot("wow_sfx");
}

static void play_zipline_sfx_hornet()
{
    std::map<int, std::string> sfxList = { {0, "hornet_adino"}, {1, "hornet_hekare"}, {2, "hornet_shaw"} };

    int rand = std::rand() % 3;

    nypfw::audio_manager::get().play_one_shot(sfxList[rand]);
    nypfw::audio_manager::get().play_one_shot_controller("zipline", "zipline");
}

static float LerpQuint(float t)
{
    return 1 - pow(1 - t, 5);
}

static float LerpEaseOutExpo(float t)
{
    return t == 1 ? 1 : 1 - pow(2, -10 * t);
}

static std::string DebugVector3(nypfw::vector3 v)
{
    return "X: " + std::to_string(v.getX()) + "Y: " + std::to_string(v.getY()) + "Z: " + std::to_string(v.getZ());
}

static quat FromBasis(
    const vector3& right,
    const vector3& up,
    const vector3& forward
)
{
    float m00 = right.getX();
    float m01 = up.getX();
    float m02 = forward.getX();

    float m10 = right.getY();
    float m11 = up.getY();
    float m12 = forward.getY();

    float m20 = right.getZ();
    float m21 = up.getZ();
    float m22 = forward.getZ();

    float trace = m00 + m11 + m22;
    quat q;

    if (trace > 0.0f)
    {
        float s = sqrt(trace + 1.0f) * 2.0f;
        q.setW(0.25f * s);
        q.setX((m21 - m12) / s);
        q.setY((m02 - m20) / s);
        q.setZ((m10 - m01) / s);
    }
    else if (m00 > m11 && m00 > m22)
    {
        float s = sqrt(1.0f + m00 - m11 - m22) * 2.0f;
        q.setW((m21 - m12) / s);
        q.setX(0.25f * s);
        q.setY((m01 + m10) / s);
        q.setZ((m02 + m20) / s);
    }
    else if (m11 > m22)
    {
        float s = sqrt(1.0f + m11 - m00 - m22) * 2.0f;
        q.setW((m02 - m20) / s);
        q.setX((m01 + m10) / s);
        q.setY(0.25f * s);
        q.setZ((m12 + m21) / s);
    }
    else
    {
        float s = sqrt(1.0f + m22 - m00 - m11) * 2.0f;
        q.setW((m10 - m01) / s);
        q.setX((m02 + m20) / s);
        q.setY((m12 + m21) / s);
        q.setZ(0.25f * s);
    }

    return q;
}

static bool isValidQuat(const quat& q)
{
    return std::isfinite(q.getX()) &&
        std::isfinite(q.getY()) &&
        std::isfinite(q.getZ()) &&
        std::isfinite(q.getW());
}

static quat inverse(const quat q)
{
    float lenSq = lengthSqr(q);

    if (lenSq < 1e-6f || !isValidQuat(q))
        return quat::identity();

    float invLenSq = 1.0f / lenSq;

    return quat(
        -q.getX() * invLenSq,
        -q.getY() * invLenSq,
        -q.getZ() * invLenSq,
        q.getW() * invLenSq
    );
}



static quat safeNormalize(const quat& q)
{
    float lenSq = lengthSqr(q);

    if (lenSq < 1e-6f || !isValidQuat(q))
        return quat::identity();

    return q * (1.0f / sqrtf(lenSq));
}

static void toAxisAngle(const quat& q, vector3& axis, float& angle)
{
    // Ensure the quaternion is normalized enough
    float qw = q.getW();

    // Clamp to avoid acos NaNs from tiny drift
    qw = std::clamp(qw, -1.0f, 1.0f);

    // Angle in radians
    angle = 2.0f * acosf(qw);

    // sin(theta / 2)
    float sinHalfAngle = sqrtf(1.0f - qw * qw);

    // If angle is very small, axis doesn't matter
    if (sinHalfAngle < 1e-6f || !std::isfinite(sinHalfAngle))
    {
        axis = vector3(0.0f, 0.0f, 0.0f);
        angle = 0.0f;
        return;
    }

    float invSin = 1.0f / sinHalfAngle;

    axis = vector3(
        q.getX() * invSin,
        q.getY() * invSin,
        q.getZ() * invSin
    );
}



std::shared_ptr<nypfw::text> shiba_player_controller::CreateUI(float x, float y, std::string text)
{
    auto text_go = create_text(text, copper_plate_gothic_bold_font,
        nypfw::vector3{ x, y, 0 });

    return text_go->get_component<nypfw::text>();
}

static std::shared_ptr<nypfw::game_object> CreateImage(std::string spritefilepath, float xPos01, float yPos01, float xPixelSize, float yPixelSize, float scale = 1)
{
    float width01 = xPixelSize / nypfw::app::get().get_graphics_context()->m_width;
    float height01 = yPixelSize / nypfw::app::get().get_graphics_context()->m_height;

    auto image = create_image(spritefilepath, {0,0,0}, nypfw::sprite_renderer::scale_mode::SPRITE_SIZE_RELATIVE);
    image->get_transform().set_local_scale({ scale, scale, scale });
    image->get_transform().set_local_position({ xPos01 - width01 / 2 * scale, yPos01 - height01 / 2 * scale, 0 });
    return image;
}

shiba_player_controller::shiba_player_controller(
    nypfw::game_object& owner) : third_person_player_controller{ owner },
    lower_ray_origin{ 0.f, 0.f, 0.f }
{
    jump_force = 3.f;
    toilet_score = 0;
    absorbing_orb = nullptr;
    currentQuat = Quat::identity();
    deltaQuat = Quat::identity();
}

void shiba_player_controller::awake()
{
    copper_plate_gothic_bold_font = font::create_ttf(
        nypfw::asset_locator::get().resolve_full_path(
            "copper_plate_gothic_bold.ttf"), 64);

    auto scene = nypfw::scene_manager::get().get_active_scene();
    static auto gfx_ctx = nypfw::app::get().get_graphics_context();

    sword = scene->create_game_object()->add_component<equipment_render>(
        "sword_steel", &get_game_object().get_transform(),
        nypfw::vector3{ 0.4f, -0.1f, -0.55f }, nypfw::vector3{ 0.0f, 180.f, 0.f });
    sword->set_animation_data(
        attack_duration * 0.5f, { 0.f, 0.f, 0.f }, { -90.f, 0.f, 0.f });

    spell = scene->create_game_object()->add_component<equipment_render>(
        "outline_ico", &get_game_object().get_transform(),
        nypfw::vector3{ 0.f, 0.5f, 0.f }, nypfw::vector3{ 0.0f, 180.f, 0.f });
    spell->set_animation_data(attack_spell_duration, { 0.f, 0.f, -15.f }, { 00.f, 0.f, 0.f });
    spell->set_visibility(false);

    sword_hitbox = scene->create_game_object();
    sword_hitbox->get_transform().set_parent(get_game_object());
    sword_hitbox->get_transform().set_local_position({ 0, 2.5f, 5 });
    // debug
    sword_hitbox->set_active(false);

    spell_hitbox = scene->create_game_object();
    spell_hitbox->get_transform().set_parent(get_game_object());
    spell_hitbox->get_transform().set_local_position({ 0, 2.5f, 0 });
    // debug
    spell_hitbox->set_active(false);


    player_controller::awake();
    rb = get_game_object().get_component<nypfw::rigidbody>();
    

    default_movement_speed = movement_speed;

    //Tutorial (Step 9): Adding a UI simple counter at bottom right
    copper_plate_gothic_bold_font = font::create_ttf(
        nypfw::asset_locator::get().resolve_full_path(
            "copper_plate_gothic_bold.ttf"), 64);




    absorb_text = CreateUI(gfx_ctx->m_width / 4.f, gfx_ctx->m_height * 0.75f, "");
    dash_text = CreateUI(0, 64, "Dash not obtained!");
    zipline_text = CreateUI(0, 128, "Zipline Distance: ");

    health = std::make_shared<player_health>(10);
    health->player = std::make_shared<nypfw::game_object>(owner);
    ability_absorb = std::make_shared<ability_absorb_ui>(
        std::make_shared<ui_sprite>(scene->create_game_object({ 0, 0, 0 })),
		std::make_shared<ui_sprite>(scene->create_game_object({ 0, 0, 0 })),
        std::make_shared<ui_sprite>(scene->create_game_object({ 0, 0, 0 })),
        std::make_shared<ui_sprite>(scene->create_game_object({ 0, 0, 0 })),
        std::make_shared<ui_sprite>(scene->create_game_object({ 0, 0, 0 })),
        std::make_shared<ui_sprite>(scene->create_game_object({ 0, 0, 0 }))
    );
    debug_text = CreateUI(0, 256, "e");
    debug_text->set_enabled(false);

    dash_text->set_enabled(false);
    zipline_text->set_enabled(false);
    
    
    shiftlock_ui = CreateImage("roblox_shiftlock.png", 0.5f, 0.5f, 755.f, 755.f, .1f);
    shiftlock_ui->set_active(false);

    CreateImage("funny_roblox_ui.png", 0, 0, 0,0, 2.f);
}


void shiba_player_controller::update()
{
    auto dt = nypfw::utils::delta_time();

    handle_coroutines(dt);
    handle_zipline(dt);
    handle_states(dt);

    handle_inputs(rb);

    health->update();
    ability_absorb->update();
    if (isShiftLock)
    {
        vector3 worldUp = vector3(0.0f, 1.0f, 0.0f);

        // Camera directions
        vector3 camForward = cam
            ->get_component<nypfw::third_person_camera_controller>()
            ->get_transform()
            .get_forward();

        // Project forward onto ground plane
        vector3 forward = camForward - worldUp * dot(camForward, worldUp);
        forward = normalize(forward);

        // Recompute right to keep basis orthonormal
        vector3 right = cross(worldUp, forward);
        right = normalize(right);

        // Build rotation from basis
        quat rotation = FromBasis(right, worldUp, forward);

        // Apply to owner
        owner.get_transform().set_rotation(rotation);
    }

}

void shiba_player_controller::fixed_update()
{
    player_controller::fixed_update();

    float fixedDT = nypfw::utils::fixed_delta_time();
}

void shiba_player_controller::handle_coroutines(float dt)
{
    // timer coroutines
    ziplineTimer += dt;
    attack_cooldown -= dt;
    attack_spell_cooldown -=dt;
    dash_timer += dt;

    // conditions
    if (ziplineTimerFlag)
    {
        ziplineCoroutineTimer += dt;

        nypfw::vector3 lerpVector = lerp(ziplineCoroutineTimer, initialTeleportPoint, teleportPoint);

        owner.get_transform().set_position(lerpVector);

        if (ziplineCoroutineTimer >= 1.0f)
        {
            
            rb->set_velocity({ 0, 6.7f ,0 });
            owner.get_component<nypfw::rigidbody>()->set_enabled(true);
            ziplineTimerFlag = false;
            owner.get_transform().set_position(teleportPoint);
            current_state = player_state::NORMAL;
        }
    }

    if (attackFlag)
    {
        sword_hitbox->set_active(true);
        if (attack_cooldown <= 0.f)
        {
            sword_hitbox->set_active(false);
            attackFlag = false;
            printf("Can attack again!");
        }
    }

    if (attackspellFlag)
    {
        spell_hitbox->set_active(true);
        attack_spell_Z += 15 * dt;
        spell_hitbox->get_transform().set_local_position({ 0, 2.5f, -attack_spell_Z });
        //forward add to spell yadda yadda
        if (attack_spell_cooldown <= 5.f - attack_spell_duration)
        {
            //can_move = true;
            spell_hitbox->set_active(false);
            spell->set_visibility(false);
            attackspellFlag = false;
            spell_hitbox->get_transform().set_local_position({ 0, 2.5f, 0 });
            attack_spell_Z = 0;
            //printf("Can attack again!");
        }
    }

    if (use_dash)
    {
        nypfw::vector3 lerpVector = slerp(dash_timer / 0.3f, initialDashPos, targetDashPos);
        owner.get_transform().set_position(lerpVector);

        if (dash_timer >= 0.3f || lengthSqr(lerpVector - dashStopPoint) <= 0.5f)
        {
            rb->set_velocity({ 0, 0 ,0 });
            use_dash = false;
        }
    }

    if (dash_timer >= 1.0f)
    {
        dash_text->set_text("Dash Available");
        dash_text->set_color({ 255,255,255,255 });
    }

}

void shiba_player_controller::handle_inputs(
    std::shared_ptr<nypfw::rigidbody> rb)
{
    int ret;
    nypfw::input_manager& inputmanager = nypfw::input_manager::get();
    nypfw::controller_manager& controllermanager = nypfw::controller_manager::get();
    sce::SampleUtil::Input::PadContext* padContext = controllermanager.getPadContext();

    //Tutorial (Step 6): this adds resistive trigger to shiba sword swings!
    ScePadTriggerEffectParam triggerEffectParam;
    memset(&triggerEffectParam, 0x00, sizeof(ScePadTriggerEffectParam));
    triggerEffectParam.triggerMask =
        SCE_PAD_TRIGGER_EFFECT_TRIGGER_MASK_R2;
    triggerEffectParam.command[SCE_PAD_TRIGGER_EFFECT_PARAM_INDEX_FOR_R2].
        mode = SCE_PAD_TRIGGER_EFFECT_MODE_WEAPON;
    triggerEffectParam.command[SCE_PAD_TRIGGER_EFFECT_PARAM_INDEX_FOR_R2].
        commandData.feedbackParam.position = 9;
    triggerEffectParam.command[SCE_PAD_TRIGGER_EFFECT_PARAM_INDEX_FOR_R2].
        commandData.feedbackParam.strength = 8;
    ret = scePadSetTriggerEffect(nypfw::controller_manager::get().getPadContext()->getPadHandle(),
        &triggerEffectParam);

    if (inputmanager.get_button_clicked(nypfw::button_type::SQUARE))
    {
        float angle = get_game_object().get_transform().get_euler_angles().getY() * Rad2Deg;
        std::cout << angle << std::endl;

        cam->get_component<nypfw::third_person_camera_controller>()->reset_to_player_forward(-angle);
    }

    if (inputmanager.get_button_clicked(nypfw::button_type::CROSS) && ability_absorb->is_showing())
    {
        ability_absorb->skip();
    }

    //Tutorial (Step 4): This makes shiba swing the sword and play the sword sounds
    if (inputmanager.get_right_trigger_value() == 255 && attack_cooldown < 0.0f)
    {
        sword->animate();
        //Tutorial 5a : This makes a sword 'shing' sound as it swings
        play_sword_sfx();
          attackFlag = true;
        attack_cooldown = 0.5f;
    }

    if (inputmanager.get_button_clicked(nypfw::button_type::R1) && attack_spell_cooldown < 0.0f && has_spell)
    {

        spell->set_visibility(true);
        spell->animate();
        play_spell_sfx();
        //can_move = false;
        attackspellFlag = true;
        attack_spell_cooldown = 5.f;
    }

    if (inputmanager.get_left_trigger_value() == 255 && dash_timer >= 1.f && has_dash)
    {
        dash_timer = 0;
        initialDashPos = get_transform().get_position();
        targetDashPos = initialDashPos + -get_transform().get_forward() * 10.f;

        nypfw::physics::ray ray;
        auto transform = owner.get_transform();

        if (cam == nullptr) return;
        if (ziplineTimerFlag) return;

        ray.origin = transform.get_position();
        ray.direction = -transform.get_forward();

        nypfw::physics::raycast_hit hit;
        if (nypfw::physics::raycast_ignore_group(ray, hit, 0, 10.f))
        {
            dashStopPoint = hit.point;
            canTeleport = true;
        }
        else {
            dashStopPoint = { 1000000,1000000,1000000 };
            canTeleport = false;
        }

        std::cout << "Dashed" << std::endl;
        dash_text->set_text("Dash Used");
        dash_text->set_color({ 125,0,0,255 });
        use_dash = true;
    }


    if (inputmanager.get_button_clicked(nypfw::button_type::CIRCLE) && canTeleport  && has_zipline)
    {
        float distanceSqr = lengthSqr(teleportPoint - owner.get_transform().get_position());
        zipline_text->set_text("Zipline Distance: " + std::to_string(sqrt(distanceSqr)));

        if (distanceSqr >= 60.f * 60.f)
        {
            //nypfw::trophy_manager::get().try_unlock_trophy(2);
        }
        //owner.get_transform().set_position(teleportPoint);

        if (distanceSqr < 9.f) return;

        ziplineTimerFlag = true;
        ziplineCoroutineTimer = 0.f;
        initialTeleportPoint = owner.get_transform().get_position();
        owner.get_component<nypfw::rigidbody>()->set_enabled(false);
        play_zipline_sfx_hornet();
        canTeleport = false;

        set_player_state(player_state::ZIPLINING);
    }

    if (inputmanager.get_button_clicked(nypfw::button_type::TRIANGLE))
    {
        isShiftLock = cam->get_component<nypfw::third_person_camera_controller>()->change_camera_mode();
        shiftlock_ui->set_active(isShiftLock);
        owner.get_component<third_person_player_controller>()->isShiftLock = isShiftLock;
    }




    sce::SampleUtil::Input::PadData data;
    padContext->getData(&data, 1);



    handle_gyroscopic_camera(utils::delta_time());

    //cam->get_component<nypfw::third_person_camera_controller>()->add_view_rotate(
    //    deltaQuat.getX() * Rad2Deg * 2.5f, deltaQuat.getY() * Rad2Deg * 2.5f);
    
    if (current_state == player_state::ABSORBING_ABILITY)
    {
        if (data.touchNumber <= 0) return;

        sce::SampleUtil::Input::TouchPadData prevTouch = currTouch;
        currTouch = data.touchPadData[0];
        absorb_progress += abs(length(Vector2(prevTouch.x, prevTouch.y) - Vector2(currTouch.x, currTouch.y)))
            * 6.7f;
        absorb_progress = absorb_progress >= 100 ? 100 : absorb_progress;
        absorb_text->set_text("Rub Touchpad to Absorb Ability: " + std::to_string(absorb_progress) + "%");

        if (absorbing_orb != nullptr)
        {
            absorbing_orb->get_transform().set_local_scale({ LerpQuint((100 - absorb_progress) / 100.f), LerpQuint((100 - absorb_progress) / 100.f), LerpQuint((100 - absorb_progress) / 100.f) });
        }
        else {
            absorb_progress = 0;
            return;
        }

        if (absorb_progress >= 100.f)
        {
            set_player_state(player_state::NORMAL);
            absorb_progress = 0.f;
            printf("finished progress\n");

            //nypfw::trophy_manager::get().try_unlock_trophy(1);
            absorbing_orb->get_component<nypfw::model_collider>()->set_enabled(false);
            absorbing_orb->get_component<nypfw::model_renderer>()->set_enabled(false);
            absorbing_orb->set_active(false);


            switch (absorbing_orb->get_component<ability_orb>()->ability_type)
            {
            case ability_orb::ABILITY_TYPE::DASH:
            {
                ability_absorb->absorb_ability(ability_orb::ABILITY_TYPE::DASH);
                has_dash = true;
                std::cout << "Got Dash!" << std::endl;
                absorb_text->set_text("");
                dash_text->set_text("Dash Obtained!");
                break;
            }
            case ability_orb::ABILITY_TYPE::SPELL:
            {
                ability_absorb->absorb_ability(ability_orb::ABILITY_TYPE::SPELL);
                has_spell = true;
                //std::cout << "Got Spell!" << std::endl;
                absorb_text->set_text("");
                //dash_text->set_text("Dash Obtained!");
                break;
            }
            case ability_orb::ABILITY_TYPE::ZIPLINE:
            {
                ability_absorb->absorb_ability(ability_orb::ABILITY_TYPE::ZIPLINE);
                has_zipline = true;
                //std::cout << "Got Spell!" << std::endl;
                absorb_text->set_text("");
                //dash_text->set_text("Dash Obtained!");
                break;
            }
            }

            absorbing_orb = nullptr;
        }
    }
}

void shiba_player_controller::handle_states(float dt)
{

    switch (current_state)
    {
    case player_state::JUMPING:
    {
        break;
    }
    case player_state::ATTACKING:
    {
        break;
    }
    case player_state::ZIPLINING:
    {
        break;
    }
    case player_state::AIMING_ZIPLINE:
    {
        break;
    }
    case player_state::ABSORBING_ABILITY:
    {
        absorb_text->set_text("Rub Touchpad to Absorb Ability: 0");
        break;
    }
    }
}

void shiba_player_controller::handle_zipline(float dt)
{
    nypfw::physics::ray ray;
    auto transform = owner.get_transform();

    if (cam == nullptr) return;
    if (ziplineTimerFlag) return;

    ray.origin = transform.get_position();
    ray.direction = cam->get_transform().get_forward();
    //ray.origin = transform.get_position();
    //ray.direction = -transform.get_forward();
    nypfw::physics::raycast_hit hit;
    if (nypfw::physics::raycast_ignore_group(ray, hit, 0, 1000.f))
    {
        teleportPoint = hit.point;
        canTeleport = true;
    }
    else {
        canTeleport = false;
    }


    if (ziplineTimer >= 5.f && canTeleport && !ziplineTimerFlag)
    {
        ziplineTimer = 0;
        //std::cout << hit.collider->get_game_object().get_tag() << std::endl;

    }
}

void shiba_player_controller::on_collision_enter(nypfw::collider* other)
{

}

void shiba_player_controller::set_player_state(player_state state)
{
	current_state = state;
	switch (current_state)
	{
	case player_state::NORMAL:
	{
		nypfw::controller_manager::get().set_light_bar_color(
			nypfw::light_bar_color::NONE);
		break;
	}
	case player_state::JUMPING:
	{
		break;
	}
	case player_state::ATTACKING:
	{
		break;
	}
	case player_state::ZIPLINING:
	{
		break;
	}
	case player_state::AIMING_ZIPLINE:
	{
		break;
	}
	case player_state::ABSORBING_ABILITY:
	{
		nypfw::audio_manager::get().play_one_shot("wind");
		nypfw::audio_manager::get().play_one_shot_controller("wind", "wind");
		nypfw::controller_manager::get().set_light_bar_color(
			nypfw::light_bar_color::WHITE);
		break;
	}
	}
}

void shiba_player_controller::handle_ui(float dt)
{
}

void shiba_player_controller::set_spawnpoint(nypfw::vector3 point)
{
    spawnpoint = point;
}

void shiba_player_controller::respawn()
{
    owner.get_transform().set_position(spawnpoint);

    std::cout << "Respawned" << std::endl;
}

void shiba_player_controller::handle_gyroscopic_camera(float dt)
{
    nypfw::controller_manager& controllermanager = nypfw::controller_manager::get();
    sce::SampleUtil::Input::PadContext* padContext = controllermanager.getPadContext();
    sce::SampleUtil::Input::PadData data;
    padContext->getData(&data, 1);

    vector3 gyroRate = data.motionData.angularVelocity; // radians/sec

    if (!std::isfinite(gyroRate.getX()) ||
        !std::isfinite(gyroRate.getY()) ||
        !std::isfinite(gyroRate.getZ()))
    {
        gyroRate = vector3(0, 0, 0);
    }

    float gyroYaw = gyroRate.getY() * dt * Rad2Deg * 2.0f;
    float gyroPitch = gyroRate.getX() * dt * Rad2Deg * 2.0f;

    gyroYaw = std::clamp(gyroYaw, -10.0f, 10.0f);
    gyroPitch = std::clamp(gyroPitch, -10.0f, 10.0f);

    if (fabsf(gyroYaw) < 0.01f) gyroYaw = 0.0f;
    if (fabsf(gyroPitch) < 0.01f) gyroPitch = 0.0f;

    static float smoothedYaw = 0.0f;
    static float smoothedPitch = 0.0f;
    smoothedYaw = smoothedYaw * 0.5f + gyroYaw * (1.0f - 0.5f);
    smoothedPitch = smoothedPitch * 0.5f + gyroPitch * (1.0f - 0.5f);
    gyroYaw = smoothedYaw;
    gyroPitch = smoothedPitch;

    cam->get_component<nypfw::third_person_camera_controller>()
        ->add_view_rotate(gyroPitch, gyroYaw);
}
