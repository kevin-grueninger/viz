#pragma once
//Use the static boost python library instead of a dll


#define BOOST_PYTHON_STATIC_LIB
#include <boost/python.hpp>
namespace py = boost::python;

#include "xface.h"

__declspec(dllexport) void init() {Py_Initialize();}

//BOOST_PYTHON_MEMBER_FUNCTION_OVERLOADS(o_overload, xface::AlignXface, 1, 1);

//NOTICE! the module has to have the same name as the exported library

void test() {}

BOOST_PYTHON_MODULE(test){

    py::class_<xface::AlignXface, boost::noncopyable>("AlignXface")
      .def(py::init<const std::string&, const std::vector<std::string>&>())
        //.def("open", &xface::AlignXface::open, o_overload())
        .def("open", &xface::AlignXface::open)
        .def("pop", &xface::AlignXface::read, py::return_internal_reference<>())
		;
	py::def("test",test);


};
