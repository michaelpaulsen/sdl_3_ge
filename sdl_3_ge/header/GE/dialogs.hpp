#pragma once 
#ifndef MAX_OD_PATH_SIZE
#define MAX_OD_PATH_SIZE 1024
#endif
#include <string>
#include <string.h>
#include <SDL3/SDL_dialog.h>
#include <chrono>
#include <thread>
#include <mutex>
#include <print>
namespace skc::ge {
	namespace priv {
		static constexpr SDL_DialogFileFilter default_filter[] = {
		{ .name = "all", .pattern = "*" },
		{ .name = "Skeleton Game Engine Tile Map Data", .pattern = "tmap" },
		{ .name = "Skeleton Game Engine Map Data", .pattern = "vmap" },
		};
		struct diolge_data {
			std::mutex mutex;
			int filter = 0; 
			bool should_start = false;
			char path[MAX_OD_PATH_SIZE] = { 0 };
		};
		
		void on_file_diolge(void* udata, const char* const* files, int filter) {
			auto* path = static_cast<diolge_data*>(udata);
			{
				auto lg = std::lock_guard(path->mutex); 
				path->should_start = (true);
			}
			if (!files) {
				std::println("ERROR {}\n", SDL_GetError());
				return;
			}
			int i = 0;
			std::string fl;
			while (files[i]) {
				fl += files[i];
				fl += ';';
				++i;
			}
			{
				auto lg = std::lock_guard(path->mutex);
				path->filter = filter; 
				memcpy_s(path->path, MAX_OD_PATH_SIZE, fl.c_str(), fl.size());
				path->path[MAX_OD_PATH_SIZE - 1] = 0;
			}
			//memcpy_s(path, 1024, fl.c_str(), fl.size());
			//std::print("fl : {}", fl); 
		}
	}
	
	//TODO(skc): make this use std::optional!
	
	//NOTE(skc) : this returns a semicolon (;) seperated string of the paths to load from / save to.
	// the actual loading and saving is up to the consumer. 
	// 
	// when is_open is false allow_multi is ignored.
	std::string show_file_dialog(
		const char* defualtpth = NULL,
		bool is_open = false,
		bool allow_multi = false,
		const SDL_DialogFileFilter filters[] = priv::default_filter
	) {
		priv::diolge_data path;
		//SDL_ShowSaveFileDialog(on_save_diolge, NULL, NULL, NULL,0, std::filesystem::current_path().string().c_str());
		if (is_open) {
			SDL_ShowOpenFileDialog(
				priv::on_file_diolge,
				&path,
				NULL,
				filters,
				SDL_arraysize(filters),
				defualtpth,
				allow_multi
			);

		}
		else {
			SDL_ShowSaveFileDialog(
				priv::on_file_diolge,
				&path,
				NULL,
				priv::default_filter,
				SDL_arraysize(priv::default_filter),
				defualtpth
			);
		}
		//NOTE(skc) : this genreates a needless 10ms of latency,
		//however I doubt that it is important because of how un-often loading/saving is. 
		bool ext = false; 
		while (!ext) {
			{
				auto lg = std::lock_guard(path.mutex);
				ext = path.should_start; 
			}
				using namespace std::chrono_literals;
				std::this_thread::sleep_for(10ms);
		}
		return path.path; 
	}
}