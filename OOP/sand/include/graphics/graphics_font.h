#pragma once
#include"graphics/graphics_core.h"
#include<string>

namespace Graphics::Font {

  bool InitFont();
  bool LoadFont( Graphics::Context& ctx, const std::string& path_to_ttf );
  void CleanUp( Graphics::Context& ctx );

}