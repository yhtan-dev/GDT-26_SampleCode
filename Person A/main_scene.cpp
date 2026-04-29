#include "core/app.hpp"
#include "main_scene.hpp"

#include "graphics/renderer/model_renderer.hpp"
#include "physics/collider/model_collider.hpp"
#include "physics/rigidbody.hpp"
#include "player/third_person_player_controller.hpp"
#include "camera/third_person_camera_controller.hpp"
#include "controller/controller_manager.hpp"
#include "input/input_manager.hpp"
#include "trophies/trophy_manager.hpp"
#include "renderer/equipment_render.hpp"
#include "player/shiba_player_controller.hpp"
#include "audio/audio_source.hpp"
#include "audio/audio_manager.hpp"
#include "audio/audio.h"
#include "entity/boss_enemy.hpp"
#include "entity/ability_orb.hpp"
#include "entity/baldurgate_enemy.hpp"
#include "entity/enemy.hpp"
#include "entity/spike.hpp"
#include "entity/flag.hpp"
#include "entity/bouncepad.hpp"
#include "library/json.hpp"
#include <fstream>


#define Deg2Rad 0.0174532925199f
#define Rad2Deg 57.2957795131f

constexpr float attack_duration = 0.5f;

#define DebugLog(x) std::cout << x << std::endl

//Tutorial (Step 17): Adds a respawn sound function 
static void play_respawn_sfx()
{
	nypfw::audio_manager::get().play_one_shot("cartoonjump_sfx");
}

main_scene::main_scene() : scene("Main")
{
	counter = 0;
}

void main_scene::awake()
{
	using namespace nypfw;


	player = create_game_object({ 0.f, 10.f, 19.f });
	player->add_component<nypfw::model_renderer>("Hornet");
	player->add_component<nypfw::model_collider>();
	player->add_component<nypfw::rigidbody>(true);
	// Player component
	player->add_component<shiba_player_controller>();
	player->get_component<shiba_player_controller>()->set_spawnpoint({ 0.f, 10.f, 19.f });
	player->set_tag("player"); // you can set a tag so you can check identity later

	//{
	//	int max_health = 10;
	//	shiba->health = std::make_shared<player_health>(max_health);
	//	max_health *= 2;
	//	for (int i = max_health - 1; i >= 0; --i)
	//	{
	//		shiba->health->AddSprite(i, create_game_object());
	//	}
	//}



	// This adds an 'npc' goat
	//npc = create_game_object({ 0.f, 0.f, -4.f });
	//npc->add_component<nypfw::model_renderer>("tree-pine");
	//npc->add_component<nypfw::model_collider>();
	//npc->set_tag("goat"); //same for goat
	//Tutorial (Step 2): scaling object sizes (optional)
	// if an object is too small (or big) you can scale it accordingly
	//nypfw::transform& npc_transform = npc->get_transform();
	//npc_transform.set_local_scale({ 2.0f, 2.0f, 2.0f });

	// Tutorial (Step 1): populate game objects
	// this sets up one row of toiletpapers
	//float startingloc = 0.0f;
	//for (int i = 0; i < 10; ++i)
	//{
	//	itempickup[i] = create_game_object({ 1.f, -1.f,
	//   startingloc });
	//	startingloc += 0.6f;
	//	itempickup[i]->add_component<nypfw::model_renderer>("paper");
	//	itempickup[i]->add_component<nypfw::model_collider>();
	//	//itempickup[i]->get_component<nypfw::collider>()->set_enabled(true);
	//	itempickup[i]->get_component<nypfw::collider>()->enable_trigger(true);
	//	itempickup[i]->set_tag("toilet");
	//	nypfw::transform& item_transform = itempickup[i]->get_transform();
	//	item_transform.set_local_scale({ 0.1f, 0.1f, 0.1f });
	//}




	//auto orb2 = create_game_object(Vector3(5 , 2, 0));
	//orb2->get_transform().set_local_scale({ 1.f,1.f,1.f });
	//orb2->add_component<ability_orb>();
	//orb2->get_component<ability_orb>()->content(1);
	//orb2->add_component<nypfw::model_renderer>("outline_ico");
	//orb2->add_component<nypfw::model_collider>();
	//orb2->get_component<nypfw::model_collider>()->enable_trigger(true);
	//orb2->set_tag("orb");

	//auto orb3 = create_game_object(Vector3(-5, 2, 0));
	//orb3->get_transform().set_local_scale({ 1.f,1.f,1.f });
	//orb3->add_component<ability_orb>();
	//orb3->get_component<ability_orb>()->content(2);
	//orb3->add_component<nypfw::model_renderer>("outline_ico");
	//orb3->add_component<nypfw::model_collider>();
	//orb3->get_component<nypfw::model_collider>()->enable_trigger(true);
	//orb3->set_tag("orb");

	//boss = create_level_object("goat", Vector3(0, 2, 5), 2.f);
	//boss->get_component<model_collider>()->enable_trigger(false);
	//boss->add_component<boss_enemy>();

	boss = nullptr;
	baldur = nullptr;


	auto controller = player->
		add_component<nypfw::third_person_player_controller>();
	controller->set_jump(true);

	auto cam = create_third_person_camera(player);
	player->get_component<shiba_player_controller>()->set_camera(cam);
	auto cam_controller = cam->get_component<nypfw::third_person_camera_controller>();
	cam_controller->set_horizontal_panning_speed(4.7f);
	cam_controller->set_vertical_panning_speed(2.2f);
	cam_controller->set_rotate_x_range(-89.9f, 89.9f);
	cam_controller->set_follow_offset({ 0.f, 0.67f ,0.f });
	cam_controller->set_follow_transform(&player->get_transform());
	cam_controller->set_track_distance(3);

	create_skybox("blue_sunset_skybox");
	 //if you can find another biome model, you can try to replace this
	create_level();
	//Tutorial (Step 14): Adding Background Music

	// please let me convert hornet i cant stop the loneliness into an at9 file it would be hella funny
	audioThreadStart(1);

	// this starts the bgm. The number determines which track is played. Look for s_audioTrack[]
	nypfw::audio_manager::get().play_one_shot("cartoonjump_sfx");
	nypfw::audio_manager::get().play_one_shot("sword_sfx_0");
	nypfw::audio_manager::get().play_one_shot("sword_sfx_1");
	nypfw::audio_manager::get().play_one_shot("hornet_jump");
	nypfw::audio_manager::get().play_one_shot("hornet_deh");
	nypfw::audio_manager::get().play_one_shot("hornet_adino");
	nypfw::audio_manager::get().play_one_shot("hornet_hekare");
	nypfw::audio_manager::get().play_one_shot("hornet_shaw");
	nypfw::audio_manager::get().play_one_shot("spell_sfx");
	nypfw::audio_manager::get().play_one_shot("wind");													
	nypfw::audio_manager::get().play_one_shot("zipline");													
	nypfw::audio_manager::get().play_one_shot("spider_die");
	nypfw::audio_manager::get().play_one_shot("spider_hurt_0");
	nypfw::audio_manager::get().play_one_shot("spider_hurt_1");
	nypfw::audio_manager::get().play_one_shot("spider_hurt_2");
	nypfw::audio_manager::get().play_one_shot("spider_hurt_3");
}

void main_scene::update()
{
	using namespace nypfw;


	float dt = nypfw::utils::delta_time();
	// This resets 
	nypfw::transform& player_transform = player->get_transform();
	if (player_transform.get_position().getY() < -20.f)
	{
		player->get_component<shiba_player_controller>()->respawn();

		get_main_camera_object()->get_component<
			nypfw::third_person_camera_controller>()->
			reset_to_original_rotation();



		// this triggers the respawn trophy but sometimes it is buggy. Try restarting again if it doesn't work first time

		//Tutorial (Step 18): Plays a respawn sound
		play_respawn_sfx();
	}
	for (auto& e : enemies)
	{
		if (e->get_tag() == "boss")
		{
			e->get_component<boss_enemy>()->on_detect_player(player);
		}
		else if (e->get_tag() == "baldur")
		{
		}
		else
		{
			e->get_component<enemy>()->on_detect_player(player);
		}
	}



	if (sword_hitbox == nullptr)
	{
		sword_hitbox = player->get_component<shiba_player_controller>()->sword_hitbox;
		//return;
	}
	if (sword_hitbox->active_self())
	{
		for (auto& e : enemies)
		{
			float distanceSqr = lengthSqr(sword_hitbox->get_transform().get_position() - e->get_transform().get_position());

			float compareSqr;
			if (e->get_tag() == "boss")
			{
				compareSqr = 2.5 + e->get_component<boss_enemy>()->size;
			} 
			else if (e->get_tag() == "baldur")
			{
				compareSqr = 2.5 + e->get_component<baldurgate_enemy>()->size;
			} 
			else
			{
				compareSqr = 2.5 + e->get_component<enemy>()->size;
			} 

			compareSqr *= compareSqr;

			if (distanceSqr <= compareSqr)
			{
				if (e->get_tag() == "boss")
				{
					e->get_component<boss_enemy>()->on_attacked();
				}
				else if (e->get_tag() == "baldur")
				{
					e->get_component<baldurgate_enemy>()->on_attacked();
				}
				else
				{
					e->get_component<enemy>()->on_attacked();
				}
			}
		}
	}
	// SPELL
	if (spell_hitbox == nullptr)
	{
		spell_hitbox = player->get_component<shiba_player_controller>()->spell_hitbox;
		//return;
	}
	if (spell_hitbox->active_self())
	{
		for (auto& e : enemies)
		{
			float distanceSqr = lengthSqr(sword_hitbox->get_transform().get_position() - e->get_transform().get_position());

			float compareSqr;
			if (e->get_tag() == "boss")
			{
				compareSqr = 2.5 + e->get_component<boss_enemy>()->size;
			}
			else if (e->get_tag() == "baldur")
			{
				compareSqr = 2.5 + e->get_component<baldurgate_enemy>()->size;
			}
			else
			{
				compareSqr = 2.5 + e->get_component<enemy>()->size;
			}

			compareSqr *= compareSqr;

			if (distanceSqr <= compareSqr)
			{
				if (e->get_tag() == "boss")
				{
					e->get_component<boss_enemy>()->on_attacked_spell();
				}
				else if (e->get_tag() == "baldur")
				{
					e->get_component<baldurgate_enemy>()->on_attacked_spell();
				}
				else
				{
					e->get_component<enemy>()->on_attacked_spell();
				}
			}
		}
	}
	//Tutorial (Step 8): adds a respawn mechanism for goat and toilet papers
	//if (counter >= 2.f) // just a way to periodically check for respawns
	//{
	//	counter = 0.f;
	//	if (!npc->get_component<nypfw::model_renderer>()->is_enabled())
	//	{
	//		//so reset the goat
	//		npc->get_component<nypfw::model_renderer>()->set_enabled(true);
	//		npc->get_component<nypfw::collider>()->set_enabled(true);
	//		npc->get_component<nypfw::collider>()->enable_trigger(true);
	//		npc->set_active(true);
	//	}
	//	for (int i = 0; i < 10; ++i)
	//	{
	//		if (!itempickup[i]->get_component<nypfw::model_renderer>()->is_enabled())
	//		{
	//			itempickup[i]->get_component<nypfw::model_renderer>()->set_enabled(true);
	//			itempickup[i]->get_component<nypfw::collider>()->set_enabled(true);
	//			itempickup[i]->get_component<nypfw::collider>()->enable_trigger(true);
	//			itempickup[i]->set_active(true);
	//		}
	//	}
	//}
	//counter += dt;
}

void main_scene::create_level()
{
	using namespace nypfw;

	auto water = create_model("water", false);
	water->get_transform().set_position({ 0,-20,0 });
	water->get_transform().set_local_scale({1000,1000,1000});


	load_level(asset_locator::get().resolve_full_path("LevelData.json"));

	//boss = create_level_object("goat", Vector3(-0, 0, 0), 2.5f);
	//boss->get_component<model_collider>()->enable_trigger(true);
	//boss->add_component<boss_enemy>();

}

std::shared_ptr<nypfw::game_object> main_scene::create_level_object(std::string name, nypfw::vector3 pos, float sca, float yRotate, nypfw::vector3 pivot, bool enableCollider)
{
	if (name == "enemy" || name == "baldur" || name == "boss" || name == "dash" || name == "magic" || name == "zipline")
	{
		return create_entity(name, pos, sca, yRotate, pivot, enableCollider);
	}

	auto object = create_model(name);
	auto newPos = nypfw::vector3{ pos.getX() * -1, pos.getY(), pos.getZ() };
	float newRotate = yRotate *= -1;

	object->set_tag("Level");
	object->get_transform().set_position(newPos);
	object->get_transform().set_rotation(nypfw::quat::rotationY(newRotate * Deg2Rad));
	object->get_transform().set_local_scale({ sca , sca, sca });
	object->get_component<model_collider>()->enable_trigger(!enableCollider);

	if (name.compare("spike-block-wide") == 0)
	{
		object->add_component<spike>();
	}
	if (name.compare("saw") == 0)
	{
		object->add_component<spike>();
		object->get_component<spike>()->isSaw = true;
	}
	if (name.compare("flag") == 0)
	{
		object->add_component<flag>();
	}
	if (name.compare("rocks") == 0)
	{
		object->set_tag("environment");
	}
	if (name.compare("Bouncepad") == 0)
	{
		object->add_component<bouncepad>();
		object->get_component<bouncepad>()->strength = 35.f;
	}
	if (name.compare("Bouncepad-strong") == 0)
	{
		object->add_component<bouncepad>();
		object->get_component<bouncepad>()->strength = 67.f;
	}
	if (name.compare("Bouncepad-sibei-strong") == 0)
	{
		object->add_component<bouncepad>();
		object->get_component<bouncepad>()->strength = 250.f;
	}

	return object;
}

std::shared_ptr<nypfw::game_object> main_scene::create_entity(std::string name, nypfw::vector3 pos, float sca, float yRotate, nypfw::vector3 pivot, bool enableCollider)
{
	std::shared_ptr<nypfw::game_object> object;

	if (name == "dash")
	{
		object = create_game_object(Vector3(0.f, 2.f, 0.f));
		object->get_transform().set_local_scale({ 1.f,1.f,1.f });
		object->add_component<ability_orb>();
		object->get_component<ability_orb>()->content(0);
		object->add_component<nypfw::model_renderer>("outline_ico");
		object->add_component<nypfw::model_collider>();
		object->get_component<nypfw::model_collider>()->enable_trigger(true);
		object->set_tag("orb");
	}
	else if (name == "magic")
	{
		object = create_game_object(Vector3(0.f, 2.f, 0.f));
		object->get_transform().set_local_scale({ 1.f,1.f,1.f });
		object->add_component<ability_orb>();
		object->get_component<ability_orb>()->content(1);
		object->add_component<nypfw::model_renderer>("outline_ico");
		object->add_component<nypfw::model_collider>();
		object->get_component<nypfw::model_collider>()->enable_trigger(true);
		object->set_tag("spell");
	}
	else if (name == "zipline")
	{
		object = create_game_object(Vector3(0.f, 2.f, 0.f));
		object->get_transform().set_local_scale({ 1.f,1.f,1.f });
		object->add_component<ability_orb>();
		object->get_component<ability_orb>()->content(2);
		object->add_component<nypfw::model_renderer>("outline_ico");
		object->add_component<nypfw::model_collider>();
		object->get_component<nypfw::model_collider>()->enable_trigger(true);
		object->set_tag("zipline");
	}
	else if (name == "enemy")
	{
		object = create_level_object("goat", Vector3(-0, 0, 0), 2.5f);
		object->get_component<model_collider>()->set_enabled(true);
		object->add_component<enemy>();
		object->get_component<enemy>()->player = player;
		object->set_tag("enemy");

		enemies.push_back(object);
	}
	else if (name == "baldur")
	{
		baldur = create_level_object("beetle", Vector3(-0, 0, 0), 2.5f);
		baldur->get_component<model_collider>()->enable_trigger(false);
		baldur->add_component<baldurgate_enemy>();

		baldur->set_tag("baldur");

		enemies.push_back(baldur);
		object = baldur;
	}
	else if (name == "boss")
	{
		boss = create_level_object("shiba", Vector3(-0, 0, 0), 2.5f);
		boss->get_component<model_collider>()->enable_trigger(false);
		boss->add_component<boss_enemy>();
		boss->get_component<boss_enemy>()->player = player;

		boss->set_tag("boss");

		enemies.push_back(boss);
		object = boss;
	}
	else return nullptr;
	

	nypfw::vector3 newPos = nypfw::vector3{ pos.getX() * -1, pos.getY(), pos.getZ() };
	float newRotate = yRotate *= -1;

	object->get_transform().set_position(newPos);
		object->get_transform().set_rotation(nypfw::quat::rotationY(newRotate * Deg2Rad));
	object->get_transform().set_local_scale({ sca , sca, sca });
	object->get_component<model_collider>()->enable_trigger(!enableCollider);

	return object;
}

nypfw::vector3 main_scene::Vector3(float x, float y, float z)
{
	return { x, y, z };
}

nypfw::vector3 parse_vec3(const std::vector<simple_json::Token>& t, size_t& i)
{
	nypfw::vector3 v{};

	NYPFW_ASSERT(i < t.size() && t[i].type == simple_json::Token::LBrace, "Expected { for vector3");
	i++; // skip {

	while (i < t.size() && t[i].type != simple_json::Token::RBrace)
	{
		NYPFW_ASSERT(i < t.size(), "Unexpected end of tokens while parsing vector3");
		std::string key = t[i++].text; // x, y, z
		NYPFW_ASSERT(i < t.size() && t[i].type == simple_json::Token::Colon, "Expected : after key in vector3");
		i++; // skip :

		NYPFW_ASSERT(i < t.size(), "Unexpected end of tokens while reading vector3 value");
		float val = static_cast<float>(std::stod(t[i].text));

		if (key == "x") v.setX(val);
		else if (key == "y") v.setY(val);
		else if (key == "z") v.setZ(val);
		else NYPFW_ASSERT(false, "Unknown key in vector3: " + key);

		i++; // move past value

		if (i < t.size() && t[i].type == simple_json::Token::Comma)
			i++; // skip comma
	}

	NYPFW_ASSERT(i < t.size() && t[i].type == simple_json::Token::RBrace, "Expected } at end of vector3");
	i++; // skip }

	return v;
}



void main_scene::load_level(const std::string& path)
{
	std::ifstream f(path);
	NYPFW_ASSERT(f.is_open(), "Failed to open level JSON");

	std::stringstream buffer;
	buffer << f.rdbuf();

	auto tokens = simple_json::tokenize(buffer.str());
	size_t i = 0;
	NYPFW_ASSERT(tokens[i].type == simple_json::Token::LBracket, "Expected root [");
	i++; // skip [

	while (i < tokens.size() && tokens[i].type != simple_json::Token::RBracket)
	{
		if (tokens[i].type == simple_json::Token::Comma)
		{
			i++;
			continue;
		}

		NYPFW_ASSERT(tokens[i].type == simple_json::Token::LBrace, "Expected { for object");
		i++; // skip {

		LevelObject obj{};

		while (i < tokens.size() && tokens[i].type != simple_json::Token::RBrace)
		{
			std::string key = tokens[i++].text;
			i++; // skip :

			if (key == "name") obj.name = tokens[i].text;
			else if (key == "rotation") obj.rotation = static_cast<float>(std::stod(tokens[i].text));
			else if (key == "scale") obj.scale = static_cast<float>(std::stod(tokens[i].text));
			else if (key == "enableCollider") obj.enableCollider = tokens[i].text == "true";
			else if (key == "position") obj.position = parse_vec3(tokens, i);
			else if (key == "pivot") obj.pivot = parse_vec3(tokens, i);
			else if (key == "id") obj.id = std::stoi(tokens[i].text);

			i++; // move past value

			if (i < tokens.size() && tokens[i].type == simple_json::Token::Comma)
				i++;
		}
		create_level_object(obj.name, obj.position, obj.scale, obj.rotation, obj.pivot, obj.enableCollider);


		NYPFW_ASSERT(i < tokens.size() && tokens[i].type == simple_json::Token::RBrace, "Expected }");
		i++; // skip }

	}
}

