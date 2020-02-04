#pragma once

#include "xread.h"
#include <opencv/cv.hpp>
#include <string>

#include "py_tracker/py_tracker.h"

void track(std::string write_path, const size_t start_index, size_t frame_count,
           const std::string &video_url, size_t backbuffer = 100);

// void read_buffer(const std::string &video_url, xread::ImageBuffer*
// image_buffer, size_t backbuffer = 100);

//  
 R"t(F:\CodeRepo\Bachelor\20160211_11_m.mp4)t"

#define BOOST_PYTHON_STATIC_LIB
#include <boost/python.hpp>


namespace py = boost::python;

template <typename T>
std::vector<T> to_std_vec(const py::object& iterable){
    return std::vector<T>(
        py::stl_input_iterator<T>(iterable), py::stl_input_iterator<T>());

}


void test(py::list list) {

    using namespace tracker_utils;

    std::cout << " --- Starting\n";

    Tracker a;
    // a.start("../vid.mp4", {0,1000,2000,3000}, "./test");
    a.start(VID_URL, to_std_vec<size_t>(list), "./test");

    std::cout << " --- Ending\n";

}

std::vector<cv::Mat>  *py_read_buffer(const std::string &video_url);

BOOST_PYTHON_MODULE(viz) {
  using namespace boost::python;
  class_<xread::ImageBuffer, boost::noncopyable>("ImageBuffer")
      .def("pop", &xread::ImageBuffer::pop)
      .def("size", &xread::ImageBuffer::getSize);
  def("track", track);
  def("read_buffer", py_read_buffer,return_internal_reference<1>());
  class_<tracker_utils::Tracker>("Tracker")
      .def("start", &tracker_utils::Tracker::start)
      .def("stop", &tracker_utils::Tracker::stop)
      .add_property("image_convert_done",
                    &tracker_utils::Tracker::image_convert_done)
      ;
  def("test", &test);
}
