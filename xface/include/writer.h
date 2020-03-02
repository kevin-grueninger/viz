#pragma once

#include <string>

#include <boost/python.hpp>

namespace xface {
namespace writer {

namespace py = boost::python;

void open_write_indices(const std::string &str, py::list& indices_list, const std::string &dir);


}//namespace writer
}//namespace xface