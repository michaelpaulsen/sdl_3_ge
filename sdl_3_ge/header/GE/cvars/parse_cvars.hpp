#pragma once 
#include "CVar.hpp"
#ifndef skc_ARG_SEP 
#define skc_ARG_SEP "-"
#endif
#include <vector>
#include <string>
namespace SKC::GE {
	C_var_list parse_c_vars(int argc, char* argv[]) {
		C_var_list args;
		static constexpr auto opt_del = std::string_view(skc_ARG_SEP);
		args.emplace_back("exe_path", std::string(argv[0]));
		if (argc == 0){ return args;}
		std::vector<std::string> s_args; 
		for (int x = 1; x < argc; ++x) {
			s_args.push_back(argv[x]);
		}
		std::string key; 
		for (size_t x = 0; x < s_args.size();++x) {
			auto carg = s_args.at(x);
			if (carg.starts_with(opt_del)) {
				auto opt = carg.substr(opt_del.length());
				if (!key.empty()) {
					args.emplace_back(key); 
				}
				key = opt;
				continue; 
			}
			args.emplace_back(key, carg); 
			key.clear(); 
			//std::println("{}", );
		}
		auto str = std::string(argv[argc - 1]); 
		if (str.starts_with(opt_del)) {
			args.emplace_back(str.substr(opt_del.length())); 
		}
        return args; 
	}
}