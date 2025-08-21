class Pivot;

template <typename T>
struct Couple {
  T input, output;
};

struct DimensionSchema {
  enum Type { Spatial, Temporal, Categorical };

  DimensionSchema() = default;
  DimensionSchema(Type __type, const std::string &__index, uint32_t __bin,
                  uint32_t __offset)
      : type(__type), index(__index), bin(__bin), offset(__offset) {}

  Type type;
  uint32_t bin;
  uint32_t offset;
  std::string index;
};

using pivot_ctn = stde::dynarray<Pivot>;
using build_ctn = std::vector<Pivot>;
using link_ctn = std::vector<pivot_ctn *>;


typedef uint8_t categorical_t;
typedef uint32_t temporal_t;
struct coordinates_t {
  float lat, lon;
};


struct spatial_t {
  spatial_t() : spatial_t(0, 0, 0) {}

  spatial_t(uint32_t _x, uint32_t _y, uint8_t _z, uint8_t _l = 1)
      : type(1), x(_x), y(_y), z(_z), leaf(_l) {}

  union {
    struct {
      // TODO remove type hack
      uint64_t type : 2;
      uint64_t x : 25;
      uint64_t y : 25;
      uint64_t z : 5;
      uint64_t leaf : 1;
    };

    uint64_t data;
  };
};


