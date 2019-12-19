#pragma once

#include <opencv/cv.hpp>
#include <string>
#include "xread.h"

void track(std::string write_path,
           const size_t start_index, size_t frame_count,
           const std::string &video_url, size_t backbuffer = 100);

#include <boost/python.hpp>

BOOST_PYTHON_MODULE(viz) {
	using namespace boost::python;
	def ("track", track);
}
