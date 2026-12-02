#pragma once
#include <unordered_map>


#include "../math/Vector.hpp"
#include "./parsers/create_command.hpp"
#include "./command_state.hpp"
#include "../lua/lua.hpp"
#include "../GE/Window.hpp"
#include "command.hpp"
#include "types.hpp"
namespace skc::commands {
	//NOTE(skc): The count of required params for the ``load font ...``
	// command the params are : 
	// font_name, font_path, font_size. 
	constexpr uint32_t FONT_PARAMS = 3; 

	COMMAND_STATE parse_init(
		lua_engine& lua,
		SKC::GE::window& window,
		command& command,
		types::tmap_t& tnames,
		types::fmap_t& font_map, 
		const skc_Vect2i& window_size
	) {

		auto cmd = command.cmd();
		if (cmd == "create") {
			auto subcommand = command.consume();
			if (subcommand == "texture") {
				return commands::create_texture(command, lua, window, tnames, window_size);
			}
		}
		if (cmd == "pixlize") {
			if (command.args() != 1) return COMMAND_STATE::INVALID; 
			try{
				auto name = command.consume(); 
				auto tid = tnames.at(name); 
				std::println("pixelizing {} (tid: {})", name, tid); 
				window.set_texture_scale_mode(tid, SDL_SCALEMODE_PIXELART);
				return COMMAND_STATE::PARSED;
			}
			catch (...) {
				//NOTE(SKC): no texture found
				return COMMAND_STATE::INVALID; 
			}
		}
		if (cmd == "load") {
			if (command.args() == 0) return COMMAND_STATE::INVALID; 
			//NOTE(SKC): we know that there's at least an arg here. 
			auto mode = command.consume();
			if (mode == "texture") {
				auto tx_path = command.consume();
				auto tx_name = command.consume();
				SKC::GE::color color = { 0,0,0 };
				long long tid = 1;
				if (command.args() >= 3) {
					color.r = skc::util::to_number<uint8_t>(command.consume());
					color.g = skc::util::to_number<uint8_t>(command.consume());
					color.b = skc::util::to_number<uint8_t>(command.consume());
					tid = window.create_texture(tx_path, color);

				}
				else {
					tid = window.create_texture(tx_path);
				}
				tnames[tx_name] = tid; 
				return COMMAND_STATE::PARSED;
			}
			if (mode == "font") {
				if (command.args() != FONT_PARAMS) return COMMAND_STATE::INVALID;
				auto name = command.consume();
				if (font_map.contains(name)) return COMMAND_STATE::INVALID; 
				auto path = command.consume(); 
				//TODO (skc): make this actually check if the file is a Font file. 
				if(!std::filesystem::is_regular_file(path)) return COMMAND_STATE::INVALID;
				if(!util::is_num(command.peek())) return COMMAND_STATE::INVALID;
				//TODO(skc): make a wrapper around this. 
				font_map.emplace(std::make_pair(name, SKC::GE::font(path, util::to_number<float>(command.consume()))));
				return COMMAND_STATE::PARSED; 
			}
			return COMMAND_STATE::INVALID;
		}
		return COMMAND_STATE::CONTINUE;
	}
}

