// Copyright
#ifndef SOURCE_DATA_HPP_
#define SOURCE_DATA_HPP_

#include <cstdint>
#include <fstream>
#include <string>
#include <vector>

struct BinaryHeader {
  uint32_t bytes;
  uint32_t records;
};

class Data {
  struct DataElement {
    uint32_t hash, index;
    inline bool operator<(const DataElement& e1) const {
      return hash < e1.hash;
    }
  };

 public:
  explicit Data(const std::string& path) : path_(path) {
    // ifstream: clase orientada para la lectura
    // (la direccion, se abre en modo binario)
    std::ifstream infile(path_, std::ios::binary);

    // Lee o extrae caracteres y los almacena en la matriz a la que apunta el primer parametro 
    // (puntero a una matriz, tamaño en numero de bytes)
    // reinterpret_cast: operador para convertir un puntero de algún tipo de datos 
    // en un puntero de otro tipo de datos
    infile.read(reinterpret_cast<char*>(&header_), sizeof(BinaryHeader));
    
    // El archivo se cierra explícitamente
    infile.close();

    // Cambia el tamaño del contenedor para que contenga n elementos.
    element_.resize(header_.records);
    // Se inicializa de 0 a size el index
    for (size_t i = 0; i < element_.size(); i++) {
      element_[i].index = (uint32_t)i;
    }

    data_.resize(sizeof(uint8_t) * header_.records);
  }

  void sort(size_t fromIndex, size_t toIndex);
  void setHash(size_t id, uint32_t value);

  template <typename T>
  T *record(size_t id);

  template <typename T>
  void read_split_data(uint8_t offset, uint32_t begin, uint32_t end);
  template <typename T>
  void read_data(uint8_t offset);
  template <typename T>
  void print(uint8_t size);


  uint32_t size() const { return header_.records; }

  BinaryHeader header_;  // Encabezado en Json
  std::string path_;     // Ruta de la dataset

  std::vector<uint8_t> data_;
  std::vector<DataElement> element_;  // index = [0, 1, 2, 3, 4, ..., size]
};

void Data::sort(size_t fromIndex, size_t toIndex) {
  std::sort(element_.begin() + fromIndex, element_.begin() + toIndex);
}

void Data::setHash(size_t id, uint32_t value) { 
  element_[id].hash = value; 
}

template <typename T>
T *Data::record(size_t id) {
  //std::cout<<element_[id].index<<std::endl;

  //std::cout<<element_[id].index << " -- " << element_[id].index * sizeof(T) << " -- " << &data_[element_[id].index * sizeof(T)] <<std::endl;
  return ((T *)&data_[element_[id].index * sizeof(T)]);
}

template <typename T>
void Data::read_split_data(uint8_t offset, uint32_t begin, uint32_t end) {
  //std::cout <<"begin: "<< unsigned(begin) << " - end: " << unsigned(end) << " - records: " << header_.records << std::endl;
  // Abrimos el file
  std::ifstream infile(path_, std::ios::binary);

  // Extraemos y descartamos n caracteres
  // ingnoramos el header + los datos de otras dimensiones
  infile.ignore(sizeof(BinaryHeader) + (header_.records * offset));
  
  infile.read(reinterpret_cast<char *>(&data_[begin * sizeof(T)]), sizeof(T) * (end-begin));

  infile.close();
}

template <typename T>
void Data::read_data(uint8_t offset) {
  // Eliminamos todos los elementos del vector<int>, tamaño = 0
  data_.clear();

  // Abrimos el file
  std::ifstream infile(path_, std::ios::binary);

  // Extraemos y descartamos n caracteres
  // ingnoramos el header + los datos de otras dimensiones
  infile.ignore(sizeof(BinaryHeader) + (header_.records * offset));

  // preparamos el tamaño de los datos
  data_.resize(sizeof(T) * header_.records);
  infile.read(reinterpret_cast<char *>(&data_[0]), sizeof(T) * header_.records);

  infile.close();
}

template <typename T>
void Data::print(uint8_t size){
  for (int i = 0; i < size; ++i) {
    T entry = (*record<T>(i));
    std::cout << unsigned(entry) << ";";
  }
  std::cout << std::endl;

}

#endif  // SOURCE_DATA_HPP_

/**/
/**/