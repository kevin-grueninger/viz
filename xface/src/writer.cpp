#include "writer.h"
#include "xread.h"
#include "align/align.h"

#include <string>
#include <vector>
#include <thread>
#include <sstream>

#include <opencv2/opencv.hpp>

#include <boost/python.hpp>


namespace py = boost::python;



namespace xface {
namespace writer {

typedef std::vector<cv::Mat> clip;


void read_into_buffer(cv::VideoCapture* video, xread::ImageBuffer* buffer, int steps) {

   cv::Mat img;

   for (int i = 0; i < steps; ++i) {
      if (!video->read(img)) {
         break;
      }
      // img = align(img);

      buffer->push(img);
   }

}

void write_all(const std::string path, const double fps, int codec, const std::vector<clip>* clips){

   std::stringstream sstream(path);

   for (int i = 0; i < clips->size(); ++i) {

      const clip& _clip = (*clips)[i];

      std::string p = path + std::to_string(i) + std::string(".avi");
      cv::VideoWriter writer = cv::VideoWriter(p, codec, fps, cv::Size2i{ 200, 200 });
      for (const auto& img : _clip) {
         std::cout << img.size[0] << ", " << img.size[1] << std::endl;
         writer.write(img);
      }
   }
}

void open_write_indices(const std::string &path, py::list& indices_list, const std::string& dir){

   cv::VideoCapture video{ path };

   std::vector<double> indices{};
   for (int i = 0; i < py::len(indices_list); ++i) {

      indices.push_back(py::extract<double>(indices_list[i]));

   }


   double fps = video.get(cv::CAP_PROP_FPS);
   if (fps == 0.0) fps = 30;



   std::vector<clip> aligned_clips{indices.size()};
   for (double index : indices) {
   
      std::cout << " --- xface::writer::open_write_indices(): " << index << " / " << indices.size() << std::endl;

      double start = std::max(index - 2.0, 0.0);
      double end = std::min(index + 4.0/*s*/, video.get(cv::CAP_PROP_FRAME_COUNT) / fps); // should be 6s = 6000ms

      int steps = (end - start) * fps;     // should be 180@30fps


      video.set(cv::CAP_PROP_POS_MSEC, index);
      xread::ImageBuffer buffer{};

      std::thread t1{read_into_buffer, &video, &buffer, steps};
      std::this_thread::sleep_for(std::chrono::milliseconds(10));

      aligned_clips.emplace_back(clip{});
      auto& _clip = aligned_clips.back();

      for (int i = 0; i < steps; ++i){
         _clip.push_back(align(buffer.pop()));
      }

      t1.join();
   }
   //int codec = cv::VideoWriter::fourcc('X', '2', '6', '4');
   int codec = cv::VideoWriter::fourcc('M', 'J', 'P', 'G');
   //int codec = video.get(cv::CAP_PROP_FOURCC);
   write_all(dir, fps, codec, &aligned_clips);

}


}//namespace writer
}//namespace xface