#pragma once

#include <mutex>
#include <unordered_map>

#include "../command.hpp"
#include "../../GE/Window.hpp"
#include "../../math/Vector.hpp"
#include "../../lua/lua.hpp"
#include "../../util.hpp"
#include "../command_state.hpp"


namespace skc::commands {
	namespace priv {
		using int64 = long long;
	}
	COMMAND_STATE create_texture(
		skc::command& command,
		skc::lua_engine& lua,
		SKC::GE::window& window,
		std::unordered_map<std::string, size_t>& tnames,
		const skc_Vect2i& window_size
	) {
		if (command.args() == 0 || command.args() > 3) return COMMAND_STATE::INVALID;
		auto name = command.consume();
		//NOTE(SKC) it is never not a bug to create two textures with the same name! 
		// since this is only ever done prior to loading, speed is not an issue.  
		if (tnames.contains(name)) return COMMAND_STATE::INVALID; 
		//NOTE(SKC) by the time we get here we know that command.args()
		// is one of 0,1 or 2 (because the call to consume "removed" one) 
		// if it is 1 that means that only a width is passed this is invalid so we return invalid
		if (command.args() == 1) return COMMAND_STATE::INVALID;
		if (command.args() == 0) {
			auto tid = window.create_texture(); 
			tnames[name] = tid; 
			return COMMAND_STATE::PARSED;
		}
		//NOTE(SKC) by the time that we are here we know command.args() is 2 because 
		//both the 0 and 1 cases have already been handled. so this is safe 
		auto x = skc::util::to_number<int>(command.consume());
		auto y = skc::util::to_number<int>(command.consume());
		auto tid = window.create_texture(x, y); 
		tnames[name] = tid; 
		return COMMAND_STATE::PARSED; 
	}
}
