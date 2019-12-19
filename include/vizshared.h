#pragma once

#include <opencv/cv.hpp>
#include <string>
#include "xread.h"

void track(std::string write_path,
           const size_t start_index, size_t frame_count,
           const std::string &video_url, size_t backbuffer = 100);

void read_buffer(const std::string &video_url, xread::ImageBuffer& image_buffer, size_t backbuffer = 100);

#define BOOST_PYTHON_STATIC_LIB
#include <boost/python.hpp>

BOOST_PYTHON_MODULE(viz) {
	using namespace boost::python;
	def ("track", track);
	def ("read_buffer", read_buffer);
	class_<xread::ImageBuffer, boost::noncopyable>("ImageBuffer", init<size_t>())
		.def("pop", &xread::ImageBuffer::pop)
		.def("size", &xread::ImageBuffer::getSize)
		;
}
