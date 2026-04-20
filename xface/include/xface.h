#pragma once
//#ifdef MAKEDLL
//#  define EXPORT __declspec(dllexport)
//#else
//#  define EXPORT __declspec(dllimport)
//#endif

#if LLVM_VERSION_MAJOR >= 7 || _MSC_VER >= 1900 || _GNUG_ >= 8
#include <filesystem>
namespace fs = std::filesystem;
#else
#include <experimental/filesystem>
namespace fs = std::experimental::filesystem;
#endif

#include <string>
#include <thread>
#include <mutex>
#include <condition_variable>

#include <opencv2/opencv.hpp>
// #include <boost/python.hpp>
// namespace py = boost::python;

#include <boost/python.hpp>
#if defined(VIZ_HAVE_NUMPY) && VIZ_HAVE_NUMPY
#define NPY_NO_DEPRECATED_API NPY_1_7_API_VERSION
#include <numpy/arrayobject.h>
#endif
namespace py = boost::python;

#include "xread.h"

//#define BOOST_PYTHON_STATIC_LIB
//#define BOOST_NUMPY_STATIC_LIB
//#include <boost/python.hpp>
//#include "xface_python.hpp"

namespace xface
{
// using namespace xread;

//TODO implememnt later
// template<T... t_args>
// std::vector<T> &t_varglist(T... t_args){
//     return
// }

class CaptureMeta
{
public:
   cv::VideoCapture *cap;
   double fps;
   uint64_t frame_total;
   uint64_t starting_frame;
   uint64_t current_frame;
   unsigned frame_width;
   unsigned frame_height;
   bool opened;
   bool valid = false;

   CaptureMeta() {}
   CaptureMeta(cv::VideoCapture cap) : cap(&cap)
   {
      if (cap.isOpened())
      {
         valid = false;
         return;
      }

      fps = cap.get(cv::CAP_PROP_FPS);
      frame_total = cap.get(cv::CAP_PROP_FRAME_COUNT);
      starting_frame = cap.get(cv::CAP_PROP_POS_FRAMES);
      frame_width = cap.get(cv::CAP_PROP_FRAME_WIDTH);
      frame_height = cap.get(cv::CAP_PROP_FRAME_HEIGHT);
      opened = cap.isOpened();
      valid = true;
      current_frame = 0;
   }
};

class AlignXface
{

public://helper objects

public://constructors
   //TODO Create python wrapper for Arguments object
   AlignXface();
   AlignXface(const std::string &video_path, std::shared_ptr<std::vector<double>> indices);
   AlignXface(const AlignXface &other) = default;
   ~AlignXface();


private:// private members
   //TODO: IMPLEMENT
   //utils::Arguments alignArguments;
   xread::ImageBuffer  *imageBuffer;
   CaptureMeta          cap_meta;
   cv::VideoCapture     video;

   std::shared_ptr< std::mutex> mtx;

   typedef std::vector<cv::Mat> clip;
   typedef std::vector<std::shared_ptr<clip>> clip_vec;


   std::shared_ptr<std::thread> read_thread;
   bool read_multiple_finished;


   std::shared_ptr<clip_vec> clips;

public:// public members
   std::shared_ptr<std::vector<double>> indices;

private:// private functions

public:// public functions
   //Open the video capture from either a video stream (device) or file
   //void open(const int dev_id);
   //TODO: void open(const fs::path& file_url){video = cv::VideoCapture(file_url);}
   void open(const std::string path);

   // read a single frame from the image buffer
   py::object read();

   void cache_single_clip();

   void cache_clips();

   void run();

   uint64_t size() { return imageBuffer->getSize(); }
   uint64_t buffer_size() { return imageBuffer->buffer_size(); }
   const xface::CaptureMeta &get_cap_meta() { return cap_meta; }

   py::list get_clips();

public:// Operator overloads
   operator bool() { return cap_meta.valid; }

   cv::Mat &operator>>(cv::Mat &other) { return other = imageBuffer->pop(); }
};

//#include "xface_python.hpp"

}; // namespace xface
