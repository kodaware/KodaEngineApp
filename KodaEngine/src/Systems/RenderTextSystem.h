#pragma once

#include <SDL.h>

#include "../AssetManager/AssetManager.h"
#include "../ECS/ECS.h"
#include "../Components/TextLabelComponent.h"


class RenderTextSystem: public System
{
	public:
		RenderTextSystem() {
			RequireComponent<TextLabelComponent>();
		}

		void Update(SDL_Renderer* renderer, std::unique_ptr<AssetManager>& assetManager, const SDL_Rect& camera) {
			for (auto entity : GetSystemEntities())
			{
				const auto textlabel = entity.GetComponent<TextLabelComponent>();

				// Create a surface to render the text
				SDL_Surface* surface = TTF_RenderText_Blended(assetManager->GetFont(textlabel.assetId), textlabel.text.c_str(), textlabel.color);

				// Create a texture from the surface
				SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);

				// Free the surface
				SDL_FreeSurface(surface);

				int labelWidth = 0;
				int labelHeight = 0;

				// Automagically get the width and height of the texture using SDL_QueryTexture
				SDL_QueryTexture(texture, NULL, NULL, &labelWidth, &labelHeight);

				SDL_Rect dstRect = {
					static_cast<int>(textlabel.position.x - (textlabel.isFixed ? 0 : camera.x)),
					static_cast<int>(textlabel.position.y - (textlabel.isFixed ? 0 : camera.y)),
					labelWidth,
					labelHeight
				};

				SDL_RenderCopy(renderer, texture, NULL, &dstRect);

				SDL_DestroyTexture(texture);
			}
		}
};
