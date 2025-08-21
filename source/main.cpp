#include <fstream>
#include <iostream>
#include <thread>

#include <boost/program_options.hpp>
#include <robbepop/dynarray.hpp>

#include "Data.hpp"
#include "Pivot.hpp"
#include "types.h"
#include "Schema.hpp"
#include "Utils.cpp"
#include "mercator_util.h"

#define DEBUG_TIMES
std::string archivo_0 = "0thread.csv";
std::string archivo_1 = "1thread.csv";
std::string archivo_2 = "2thread.csv";
std::string archivo_3 = "3thread.csv";
std::string archivo_4 = "4thread.csv";
std::string archivo_5 = "5thread.csv";
std::string archivo_6 = "6thread.csv";
std::string archivo_7 = "7thread.csv";
std::string archivo_8 = "8thread.csv";

namespace po = boost::program_options;

inline stde::dynarray<Pivot> *create_link(Data &data, bined_pivot_t &binned,
                                          const build_ctn &ctn,
                                          const link_ctn &links) {
  pivot_ctn *link = new pivot_ctn(ctn.size());
  std::memcpy(&(*link)[0], &ctn[0], ctn.size() * sizeof(Pivot));
  return link;
}

inline pivot_ctn *get_link(Data &data, bined_pivot_t &binned,
                           const build_ctn &ctn, const link_ctn &links) {
  pivot_ctn *link = nullptr;

  for (auto &ptr : links) {
    if (ptr->size() == ctn.size() &&
        std::equal(ctn.begin(), ctn.end(), (*ptr).begin())) {
      link = ptr;
      break;
    }
  }

  if (link == nullptr) {
    return create_link(data, binned, ctn, links);
  } else {
    return link;
  }
}

inline void share(Data &data, bined_pivot_t &binned, const build_ctn &ctn,
                  Couple<link_ctn> &links) {
  auto *link = get_link(data, binned, ctn, links.input);
  binned.pivots = link;
  links.output.emplace_back(link);
}

template <typename Container>
inline static void swap_and_clear(Container &left_hand_side,
                                  Container &right_hand_side) {
  left_hand_side.swap(right_hand_side);
  right_hand_side.clear();
}

void print_range_input(Couple<std::vector<Pivot>> &range) {
  for (const auto &pivote : range.input) {
    std::cout << "[" << pivote.front() << " - " << pivote.back() << "]"
              << std::endl;
    // for (auto i = pivote.front(); i < pivote.back(); ++i)
    //{
    //   categorical_t value = (*data.record<categorical_t>(i));
    //   std::cout <<unsigned(value) << std::endl;
    // }
  }
}

void function_CategoricalBuild(
    Data &data, uint32_t begin, uint32_t end, uint8_t schema_bin,
    uint8_t schema_offset, Couple<std::vector<Pivot>> &range,
    Couple<std::vector<stde::dynarray<Pivot> *>> &links,
    uint32_t &build_pivots_count_categorical, uint8_t this_id,
    std::ofstream &OutputFile,
    std::chrono::time_point<std::chrono::high_resolution_clock> tiempo_now) {

  // TODO: read from schema (bin, offset)
  stde::dynarray<bined_pivot_t> container(
      schema_bin); // [binP<*[value, &Pivot]>, ...]
  data.read_split_data<categorical_t>(schema_offset, begin,
                                      end); // [int, int, int, .... , int]
  // data.print<categorical_t>(5);
  std::vector<std::vector<Pivot>> tmp_ctn(
      schema_bin); // [[], [], [], [], [], [], []]

#ifdef DEBUG_TIMES
  std::chrono::time_point<std::chrono::high_resolution_clock> start_for =
      std::chrono::high_resolution_clock::now();
#endif // DEBUG_TIMES

  // Recoremos por todos los pivotes dentro del vector range de entrada
  for (const auto &pivote : range.input) {
    std::vector<uint32_t> used(schema_bin, 0); // used = [0, 0, 0, 0, 0, 0, 0]
    // Por cada pivote - realiza la lectura del vector de datos
    for (auto i = pivote.front(); i < pivote.back(); ++i) {
      categorical_t value = (*data.record<categorical_t>(i));
      data.setHash(i, value);
      ++used[value];
    }

    data.sort(pivote.front(), pivote.back());

    uint32_t accum = pivote.front();
    for (uint32_t i = 0; i < schema_bin; ++i) {
      if (used[i] == 0)
        continue;

      uint32_t first = accum;
      accum += used[i];
      uint32_t second = accum;

      range.output.emplace_back(first, second);
      tmp_ctn[i].emplace_back(range.output.back());

      ++build_pivots_count_categorical;
    }
  }
#ifdef DEBUG_TIMES
  std::chrono::time_point<std::chrono::high_resolution_clock> end_for =
      std::chrono::high_resolution_clock::now();
  OutputFile << "thread " + std::to_string(unsigned(this_id)) + " For:\t" +
                    resta_tiempos(tiempo_now, start_for);
  OutputFile << "\t" + resta_tiempos(tiempo_now, end_for) + "\n";
#endif // DEBUG_TIMES

  for (uint32_t index = 0; index < schema_bin; ++index) {
    container[index].value = index;
    share(data, container[index], tmp_ctn[index], links);
  }

  swap_and_clear<std::vector<stde::dynarray<Pivot> *>>(links.input, links.output);
  swap_and_clear<std::vector<Pivot>>(range.input, range.output);
}

uint32_t parallel_call(
    Data data, uint32_t begin, uint32_t end, Couple<std::vector<Pivot>> range,
    Couple<std::vector<stde::dynarray<Pivot> *>> links, 
    uint8_t this_id = 0,
    std::string fileName = "",
    std::chrono::time_point<std::chrono::high_resolution_clock> tiempo_now = std::chrono::time_point<std::chrono::high_resolution_clock>(std::chrono::milliseconds(0))) {

#ifdef DEBUG_TIMES
  std::ofstream OutputFile;
  OutputFile.open(fileName, std::fstream::out);
  std::chrono::time_point<std::chrono::high_resolution_clock> start_execution =
      std::chrono::high_resolution_clock::now();
#endif // DEBUG_TIMES

  // print_range_input(range);
  uint8_t numero_de_bins_ = 10;
  uint8_t numero_de_offset = 1;
  uint32_t pivots_count_categorical_2 = 0;
  function_CategoricalBuild(data, begin, end, numero_de_bins_, numero_de_offset,
                            range, links, pivots_count_categorical_2,
                            this_id, OutputFile, tiempo_now);
  
  numero_de_bins_ = 10;
  numero_de_offset = 2;
  uint32_t pivots_count_categorical_3 = 0;
  function_CategoricalBuild(data, begin, end, numero_de_bins_, numero_de_offset,
                            range, links, pivots_count_categorical_3,
                            this_id, OutputFile, tiempo_now);

                            
  numero_de_bins_ = 10;
  numero_de_offset = 3;
  uint32_t pivots_count_categorical_4 = 0;
  function_CategoricalBuild(data, begin, end, numero_de_bins_, numero_de_offset,
                            range, links, pivots_count_categorical_4,
                            this_id, OutputFile, tiempo_now);

                
  numero_de_bins_ = 10;
  numero_de_offset = 4;
  uint32_t pivots_count_categorical_5 = 0;
  function_CategoricalBuild(data, begin, end, numero_de_bins_, numero_de_offset,
                            range, links, pivots_count_categorical_5,
                            this_id, OutputFile, tiempo_now);


  uint32_t pivots_count_thread = pivots_count_categorical_2 + pivots_count_categorical_3 + pivots_count_categorical_4 + pivots_count_categorical_5;
  std::cout << "\t\tThread " + std::to_string(unsigned(this_id)) + " Number of Pivots: " + std::to_string(pivots_count_thread) << std::endl;

#ifdef DEBUG_TIMES
  std::chrono::time_point<std::chrono::high_resolution_clock> finish_execution = std::chrono::high_resolution_clock::now();
  OutputFile << "thread " + std::to_string(unsigned(this_id)) + "Execution :\t" + resta_tiempos(tiempo_now, start_execution);
  OutputFile << "\t" + resta_tiempos(tiempo_now, finish_execution) + "\n";
  OutputFile.close();
#endif // DEBUG_TIMES

  return pivots_count_thread;
}

uint32_t g_Quadtree_Depth{18};
class SpatialElement {
 public:
  SpatialElement(Data &data, Couple<build_ctn> &range, Couple<link_ctn> &links, const spatial_t &tile){
    _el.value = tile.data;
    share(data, _el, range.input, links);
  };

  SpatialElement(Data &data, const build_ctn &container, const link_ctn &links, const spatial_t &tile){
    _el.value = tile.data;
    _el.pivots = get_link(data, _el, container, links);
  }

  ~SpatialElement() = default;


  bool count_expand(uint32_t bin) const {
    if (_el.ptr().size() > bin) return true;

    uint32_t count = 0;
    for (auto &ptr : _el.ptr()) {
      count += ptr.size();
    }
    
    return (count > bin) ? true : false;
  }

  inline static spatial_t get_tile(uint32_t x, uint32_t y, uint32_t z, uint32_t index) {
    if (index == 1) {
      ++y;
    } else if (index == 2) {
      ++x;
    } else if (index == 3) {
      ++y;
      ++x;
    }
    return spatial_t(x, y, z);
  }

  uint32_t expand(Data &data, Couple<build_ctn> &range, Couple<link_ctn> &links, uint32_t bin){
      spatial_t &value = (*reinterpret_cast<spatial_t *>(&_el.value));

  uint8_t next_level = value.z + 1;
  uint32_t pivots_count = static_cast<uint32_t>(_el.ptr().size());

  if (next_level < g_Quadtree_Depth && count_expand(bin)) {
    std::array<build_ctn, 4> tmp_ctn{};

    // node will be expanded
    value.leaf = 0;

    for (const auto &ptr : _el.ptr()) {
      std::array<uint32_t, 4> used{};

      for (auto i = ptr.front(); i < ptr.back(); ++i) {
        auto coords = data.record<coordinates_t>(i);

        auto y = mercator_util::lat2tiley(coords->lat, next_level);
        auto x = mercator_util::lon2tilex(coords->lon, next_level);
        auto index = mercator_util::index(x, y);

        data.setHash(i, index);
        ++used[index];
      }

      // sorting
      data.sort(ptr.front(), ptr.back());

      uint32_t accum = ptr.front();
      for (int i = 0; i < 4; ++i) {
        if (used[i] == 0) continue;

        uint32_t first = accum;
        accum += used[i];
        uint32_t second = accum;

        tmp_ctn[i].emplace_back(first, second);
      }
    }

    link_ctn parent{_el.pivots};

    for (uint32_t i = 0; i < 4; ++i) {
      if (tmp_ctn[i].size() == 0) {
        continue;
      }

      auto tile = get_tile(value.x * 2, value.y * 2, next_level, i);

      // share pivot between child and parent
      _container[i] =
          std::make_unique<SpatialElement>(data, tmp_ctn[i], parent, tile);

      pivots_count += _container[i]->expand(data, range, links, bin);
    }

  } else {
    links.output.emplace_back(_el.pivots);
    range.output.insert(range.output.end(), _el.ptr().begin(), _el.ptr().end());
  }

  return pivots_count;
  }



  bined_pivot_t _el;
  std::array<std::unique_ptr<SpatialElement>, 4> _container;
};


void function_SpatialBuild(
    Data &data, uint32_t begin, uint32_t end, uint8_t schema_bin,
    uint8_t schema_offset, Couple<std::vector<Pivot>> &range,
    Couple<std::vector<stde::dynarray<Pivot> *>> &links, 
    uint32_t &build_pivots_count_espacial) {

  //data.read_split_data<coordinates_t>(schema_offset, begin, end);
  data.read_data<coordinates_t>(schema_offset);

  std::unique_ptr<SpatialElement> tree = std::make_unique<SpatialElement>(data, range, links, spatial_t(0, 0, 0));

  build_pivots_count_espacial = tree->expand(data, range, links, schema_bin);

  swap_and_clear<std::vector<stde::dynarray<Pivot> *>>(links.input, links.output);
  swap_and_clear<std::vector<Pivot>>(range.input, range.output);

}



int main(int argc, char *argv[]) {
#ifdef DEBUG_TIMES
  std::ofstream OutputFile_0;
  OutputFile_0.open(archivo_0, std::fstream::out);
#endif

  std::string input_json;

  // * BOOST: Describe las opciones de linea de comandos
  po::options_description description("Options");
  description.add_options()("help,h", "produce help message");
  description.add_options()(
      "json,j",
      po::value<std::string>(&input_json)
          ->default_value("../schemas/SPLOM10-Billion.json"),
      "json file schema descriptor");
  po::variables_map variables_map;
  po::store(po::parse_command_line(argc, argv, description), variables_map);
  po::notify(variables_map);
  if (variables_map.count("help")) {
    std::cout << description << std::endl;
    return 0;
  }

  // * Schema.h
  Schema hashed_schema;
  hashed_schema.read_json(input_json);

  // * NDS.cpp
  uint32_t pivots_count = 0;

#ifdef DEBUG_TIMES
  OutputFile_0 << "Data Reading :\t" + time_now();
  std::chrono::time_point<std::chrono::high_resolution_clock> start_reading =
      std::chrono::high_resolution_clock::now();
#endif

  Data data(hashed_schema.path); // [ {hash , index=0}, {hash , index=1}, ... ,
                                 // {hash , index=size} ]

#ifdef DEBUG_TIMES
  std::chrono::time_point<std::chrono::high_resolution_clock> finish_reading =
      std::chrono::high_resolution_clock::now();
  OutputFile_0 << "\t" + resta_tiempos(start_reading, finish_reading) + "\n";
#endif

  std::cout << "NDS: " << std::endl;
  std::cout << "\tName : " << hashed_schema.name << std::endl;
  std::cout << "\tBytes: " << hashed_schema.bytes << std::endl;
  std::cout << "\tPath : " << hashed_schema.path << std::endl;
  std::cout << "\tSize : " << data.size() << std::endl;
  std::cout << std::endl;

  stde::dynarray<Pivot> root_;      // root = [ {first , second} ]
  root_[0] = Pivot(0, data.size()); // root = [ {first=0 , second=size} ]

  Couple<std::vector<stde::dynarray<Pivot> *>>
      links;                        // input=[*[Pivot]]; output=[*[Pivot]]
  links.input.emplace_back(&root_); // input=[[&Pivot<0, size>]; output=[]]

  Couple<std::vector<Pivot>> range; // input=[Pivot]; output=[Pivot]
  range.input.emplace_back(0,
                           data.size()); // input=[[Pivot<0, size>, ]; ouput=[]]

  
  /*
    ! Imprimir la info de json

  for (const auto &info : hashed_schema.dimension) {
    switch (info.type) {
      case DimensionSchema::Spatial: {
        std::cout << "\tSpatial Dimension: \n\t\t" << "Index: [" << info.index << "] Bin: [" << info.bin << "] Offset: [" << info.offset << "]" << std::endl;
      } break;
      case DimensionSchema::Temporal: {
        std::cout << "\tTemporal Dimension: \n\t\t" << "Index: [" << info.index << "] Bin: [" << info.bin << "] Offset: [" << info.offset << "]" << std::endl;
      } break;
      case DimensionSchema::Categorical: {
        std::cout << "\tCategorical Dimension: \n\t\t" << "Index: [" << info.index << "] Bin: [" << info.bin << "] Offset: [" << info.offset << "]" << std::endl;
      } break;
      default:
        std::cerr << "error: invalid NDS" << std::endl;
        std::abort();
        break;
    }
  }

  */

  // * --------------- DIMENSIÓN CATEGÓRICA (10) ---------------

#ifdef DEBUG_TIMES
  std::chrono::time_point<std::chrono::high_resolution_clock> start, end;
  start = std::chrono::high_resolution_clock::now();
#endif // DEBUG_TIMES


  uint8_t numero_de_bins = 10;
  uint8_t numero_de_offset = 0;
  uint32_t pivots_count_categorical = 0;

  function_CategoricalBuild(
      data, 0, data.size(), numero_de_bins, numero_de_offset, range, links,
      pivots_count_categorical, 0, OutputFile_0, start_reading);

  std::cout << "\t\tThread 0 Number of Pivots: " + std::to_string(pivots_count_categorical) << std::endl;

  std::vector<Pivot> &input = range.input;
  Couple<std::vector<Pivot>> range_1, range_2, range_3, range_4, range_5, range_6, range_7, range_8;

  for (int i = 0; i < 2; i++) {
    range_1.input.emplace_back(input[i].front(), input[i].back());
  }
  for (int i = 2; i < 4; i++) {
    range_2.input.emplace_back(input[i].front(), input[i].back());
  }
  for (int i = 4; i < 5; i++) {
    range_3.input.emplace_back(input[i].front(), input[i].back());
  }
  for (int i = 5; i < 6; i++) {
    range_4.input.emplace_back(input[i].front(), input[i].back());
  }
  for (int i = 6; i < 7; i++) {
    range_5.input.emplace_back(input[i].front(), input[i].back());
  }
  for (int i = 7; i < 8; i++) {
    range_6.input.emplace_back(input[i].front(), input[i].back());
  }
  for (int i = 8; i < 9; i++) {
    range_7.input.emplace_back(input[i].front(), input[i].back());
  }
  for (int i = 9; i < 10; i++) {
    range_8.input.emplace_back(input[i].front(), input[i].back());
  }

#ifdef DEBUG_TIMES
  OutputFile_0 << "thread 1 call: \t" + time_now() + "\n";
  std::thread first(parallel_call, std::ref(data), 0, 125000000, range_1, std::ref(links), 1, archivo_1, start_reading);
  OutputFile_0 << "thread 2 call: \t" + time_now() + "\n";
  std::thread second(parallel_call, std::ref(data), 125000000, 250000000, range_2, std::ref(links), 2, archivo_2, start_reading);
  OutputFile_0 << "thread 3 call: \t" + time_now() + "\n";
  std::thread third(parallel_call, std::ref(data), 250000000, 375000000, range_3, std::ref(links), 3, archivo_3, start_reading);
  OutputFile_0 << "thread 4 call: \t" + time_now() + "\n";
  std::thread fourth(parallel_call, std::ref(data), 375000000, 500000000, range_4, std::ref(links), 4, archivo_4, start_reading);
  OutputFile_0 << "thread 5 call: \t" + time_now() + "\n";
  std::thread fifth(parallel_call, std::ref(data), 500000000, 625000000, range_5, std::ref(links), 5, archivo_5, start_reading);
  OutputFile_0 << "thread 6 call: \t" + time_now() + "\n";
  std::thread sixth(parallel_call, std::ref(data), 625000000, 750000000, range_6, std::ref(links), 6, archivo_6, start_reading);
  OutputFile_0 << "thread 7 call: \t" + time_now() + "\n";
  std::thread seventh(parallel_call, std::ref(data), 750000000, 875000000, range_7, std::ref(links), 7, archivo_7, start_reading);
  OutputFile_0 << "thread 8 call: \t" + time_now() + "\n";
  std::thread eighth(parallel_call, std::ref(data), 875000000, 1000000000, range_8, std::ref(links), 8, archivo_8, start_reading);
#else
  std::thread first(parallel_call, std::ref(data), 0, 125000000, range_1, std::ref(links));
  std::thread second(parallel_call, std::ref(data), 125000000, 250000000, range_2, std::ref(links));
  std::thread third(parallel_call, std::ref(data), 250000000, 375000000, range_3, std::ref(links));
  std::thread fourth(parallel_call, std::ref(data), 375000000, 500000000, range_4, std::ref(links));
  std::thread fifth(parallel_call, std::ref(data), 500000000, 625000000, range_5, std::ref(links));
  std::thread sixth(parallel_call, std::ref(data), 625000000, 750000000, range_6, std::ref(links));
  std::thread seventh(parallel_call, std::ref(data), 750000000, 875000000, range_7, std::ref(links));
  std::thread eighth(parallel_call, std::ref(data), 875000000, 1000000000, range_8, std::ref(links));
#endif // DEBUG_TIMES

#ifdef DEBUG_TIMES
  std::chrono::time_point<std::chrono::high_resolution_clock> start_join =
      std::chrono::high_resolution_clock::now();
#endif // DEBUG_TIMES

  first.join();
  second.join();
  third.join();
  fourth.join();
  fifth.join();
  sixth.join();
  seventh.join();
  eighth.join();

#ifdef DEBUG_TIMES
  std::chrono::time_point<std::chrono::high_resolution_clock> finish_join =
      std::chrono::high_resolution_clock::now();
  OutputFile_0 << "Join() Duration:\t" +
                      resta_tiempos(start_reading, start_join);
  OutputFile_0 << "\t" + resta_tiempos(start_reading, finish_join) + "\n";
#endif // DEBUG_TIMES

std::cout << "\t\tNumber of Pivots: " + std::to_string(pivots_count_categorical) << std::endl;


// * --------------- DIMENSIÓN ESPACIAL (10) ---------------


/*
uint8_t numero_de_bins = 10;
uint8_t numero_de_offset = 0;
uint32_t pivots_count_espacial = 0;
function_SpatialBuild(data, 0, data.size(), numero_de_bins, numero_de_offset, range, links, pivots_count_espacial);

std::cout << "\t\tNumber of Pivots: " + std::to_string(pivots_count_espacial) << std::endl;


  std::cout << "\t\tRange.input: " << std::endl;
  print_range_input(range);

*/

//pivots_count += pivots_count_categorical;

std::cout << "\n\tTotal Number of Pivots: " << pivots_count << std::endl;


#ifdef DEBUG_TIMES
  end = std::chrono::high_resolution_clock::now();
  long long duration =
      std::chrono::duration_cast<std::chrono::seconds>(end - start).count();
  OutputFile_0 << "Total Duration:\t" + std::to_string(duration) + "\n";
  std::cout << "\tTotal Duracion: " + std::to_string(duration) + "s\n"
            << std::endl;
  OutputFile_0.close();
#endif

  return 0;
}
