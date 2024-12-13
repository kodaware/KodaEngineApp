#pragma once

#include <map>
#include <SDL.h>
#include <string>
#include <SDL_ttf.h>

class AssetManager
{
	private:
		std::map<std::string, SDL_Texture*> textures;
		std::map<std::string, TTF_Font*> fonts;

	public:
		AssetManager();
		~AssetManager();

		void ClearAssets();
		void AddTexture(SDL_Renderer* renderer, const std::string& assetId, const std::string& filePath);
		SDL_Texture* GetTexture(const std::string& assetId);

		void AddFont(const std::string& assetId, const std::string& filePath, int fontSize);
		TTF_Font* GetFont(const std::string& assetId);
};