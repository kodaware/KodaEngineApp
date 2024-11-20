#pragma once

#include <map>
#include <SDL.h>
#include <string>

class AssetManager
{
	private:
		std::map<std::string, SDL_Texture*> textures;

	public:
		AssetManager();
		~AssetManager();

		void ClearAssets();
		void AddTexture(SDL_Renderer* renderer, const std::string& assetId, const std::string& filePath);
		SDL_Texture* GetTexture(const std::string& assetId);
};