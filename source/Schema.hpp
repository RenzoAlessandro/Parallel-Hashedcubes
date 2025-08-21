// Copyright
#ifndef SOURCE_SCHEMA_HPP_
#define SOURCE_SCHEMA_HPP_

#include <iostream>
#include <string>

#include <boost/property_tree/json_parser.hpp>
#include <boost/property_tree/ptree.hpp>
#include <boost/property_tree/xml_parser.hpp>

namespace pt = boost::property_tree;

struct  Schema {
  Schema() {}

  void read_json(const std::string &json_path) {
    pt::ptree root;

    try{
      pt::read_json(json_path, root);
      name = root.get<std::string>("name");
      bytes = root.get<uint8_t>("bytes");
      path = root.get<std::string>("path");

      for (auto &v : root.get_child("dimensions")) {

        std::string index = v.second.get<std::string>("index");
        uint32_t bin = v.second.get<uint32_t>("bin");
        uint32_t offset = v.second.get<uint32_t>("offset");

        if (v.first == "spatial") {
          dimension.emplace_back(DimensionSchema::Spatial, index, bin, offset);
        } else if (v.first == "categorical") {
          dimension.emplace_back(DimensionSchema::Categorical, index, bin, offset);
        } else if (v.first == "temporal") {
          dimension.emplace_back(DimensionSchema::Temporal, index, bin, offset);
        }
      }
    } catch(...){
      std::cerr << "error: invalid schema file [" + path + "]" << std::endl;
      std::abort();
    }
  }

  void read_xml(const std::string &xml_path) {
    boost::property_tree::ptree pt;

    try {
      boost::property_tree::read_xml(xml_path, pt);
      name = pt.get<std::string>("config.name");
      // bytes = pt.get<uint8_t>("config.bytes");
      path = std::string(std::getenv("NDS_DATA")) + "/" + pt.get<std::string>("config.file");
    } catch (...) {
      std::cerr << "error: invalid schema file [" + path + "]" << std::endl;
      std::abort();
    }
  }

  std::string name, path;
  uint8_t bytes;
  std::vector<DimensionSchema> dimension;
};

#endif  // SOURCE_SCHEMA_HPP_
