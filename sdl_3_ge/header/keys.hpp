#pragma once
#include <string>
#include <format>
#include "./GE/types.hpp"
namespace skc::keys {
	std::string keyname_from_code(size_t kcode) {
		namespace skcGE_types = SKC::GE::types;
		if (kcode >= ' ' and kcode < (size_t)skcGE_types::special_keys::FIRST_UPPER) {
			//NOTE(skc): if this is in the range of typable chars then just return the char 
			return std::string(1, kcode);
		}
		if ((kcode >= (size_t)skcGE_types::special_keys::F1) and kcode <= (size_t)skcGE_types::special_keys::F12) {
			auto fk = (kcode - (size_t)skcGE_types::special_keys::F1) + 1;
			return std::format("f{}", fk);
		}
		switch (kcode) {
			case (size_t)skcGE_types::special_keys::BACKSPACE: {return "bsp";} 
			case (size_t)skcGE_types::special_keys::PAGEDOWN : {return "pgd";} 
			case (size_t)skcGE_types::special_keys::PAGEUP   : {return "pgu";} 
			case (size_t)skcGE_types::special_keys::RETURN   : {return "rtn";}
			case (size_t)skcGE_types::special_keys::INSERT   : {return "isr";} 
			case (size_t)skcGE_types::special_keys::RIGHT    : {return "rgt";} 
			case (size_t)skcGE_types::special_keys::LEFT     : {return "lft";} 
			case (size_t)skcGE_types::special_keys::DOWN     : {return "dwn";} 
			case (size_t)skcGE_types::special_keys::HOME     : {return "hme";} 
			case (size_t)skcGE_types::special_keys::END      : {return "end";} 
			case (size_t)skcGE_types::special_keys::ESC      : {return "esc";} 
			case (size_t)skcGE_types::special_keys::UP       : {return "pgu";} 
			default: return "inv"; 
		}
	}
}