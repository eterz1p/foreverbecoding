void Graphics::Canvas::InitCells()
{
  const auto& canvas = getDimensions();

  assert( canvas.width > 0 && "CELLS_WIDTH TO SMOL" );
  assert( canvas.height > 0 && "CELLS_HEIGHT TO SMOL" );

  CELLS.resize( static_cast<std::size_t>(canvas.width * canvas.height) ); // STD::FILL!  
}

Graphics::Canvas::CellData& Graphics::Canvas::getCell( std::vector<CellData>& CELLS, int x, int y )
{ 
  const auto& canvas = getDimensions();

  assert( (x >= 0 && x < canvas.width) && "X VALUE NOT IN RANGE" );
  assert( (y >= 0 && y < canvas.height) && "Y VALUE NOT IN RANGE" );

  std::size_t index = static_cast<std::size_t>(y * canvas.width + x);
  return CELLS[index];
}

bool Graphics::Canvas::setCell( std::vector<CellData>& CELLS, const CellData& data, int x, int y )
{

  const auto& canvas = getDimensions();

  assert( (x >= 0 && x < canvas.width) && "X VALUE NOT IN RANGE" );
  assert( (y >= 0 && y < canvas.height) && "Y VALUE NOT IN RANGE" );

  if ( x < 0 || x >= canvas.width || y < 0 || y >= canvas.height)
  {
    return false;
  }

  std::size_t index = static_cast<std::size_t>(y * canvas.width + x);
  CELLS[index] = data;
  return true;
}

// header part 


    struct Dimensions
    {
      int width{ 53 };
      int height{ 30 };
    };

    inline Dimensions& getDimensions() 
    {
      static Dimensions dims;
      return dims;
    }

    struct CellData
    {
      SDL_Color bg{};
      SDL_Color fg{}; // default fully transparent black;
      int width{ Config::FONT_SIZE };
      int height{ Config::FONT_SIZE };
      char character{ ' ' };
      // shoudlberedrawned?
    };

    inline std::vector<CellData> CELLS;

    void InitCells();
    CellData& getCell( std::vector<CellData>& CELLS, int x, int y );