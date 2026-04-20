#include "xface.h"
#include <array>
#include <vector>
#include <memory>
#include <algorithm>
#include <cstring>
#include <condition_variable>
#include <mutex>
#include <stdexcept>


#include <opencv2/opencv.hpp>
#include "align/align.h"
#include "writer.h"

#include <boost/python.hpp>

namespace py = boost::python;



typedef std::vector<cv::Mat> clip;
typedef std::vector<std::shared_ptr<clip>> clip_vec;





namespace xface
{



py::object from_cv(const cv::Mat &mat);





AlignXface::AlignXface() :
   imageBuffer(new xread::ImageBuffer),
   mtx(std::make_shared<std::mutex>()),
   indices(std::make_shared<std::vector<double>>(std::vector<double>{})),
   clips( std::make_shared<clip_vec>() )
{}


AlignXface::AlignXface(const std::string &video_path, std::shared_ptr<std::vector<double>> indices) :
      imageBuffer(new xread::ImageBuffer),
      mtx(std::make_shared<std::mutex>()),
      indices(indices),
      clips(std::make_shared<clip_vec>())

{
   clips->reserve(indices->size());
}


AlignXface::~AlignXface() { delete imageBuffer; }


// Open the video capture from either a video stream (device) or file
// void AlignXface::open(const int dev_id){video = cv::VideoCapture(dev_id);}
// TODO: void open(const fs::path& file_url){video =
// cv::VideoCapture(file_url);}
void AlignXface::open(const std::string path)
{
   video = cv::VideoCapture(path);
   cap_meta = CaptureMeta(video);
}

// read a single frame from the image buffer
py::object AlignXface::read()
{
   std::cout << " --- buffered frames: " << imageBuffer->getSize() << "\n";
   auto mat = imageBuffer->pop();

   return from_cv(mat);
}



void AlignXface::cache_single_clip() {
   bool status = true;
   cv::Mat img;

   while (status = video.read(img))
   {
      img = align(img);
      // if (!status) {
      // std::cout << " --- run: couldn't read image " << cap_meta.current_frame
      // << "/" << cap_meta.frame_total<< "\n"; } else { std::cout << " --- run:
      // read image " << cap_meta.current_frame << "/" << cap_meta.frame_total <<
      // "\n";
      //};
      imageBuffer->push(img);
      cap_meta.current_frame++;
   }
}




void AlignXface::cache_clips() {

      bool status = true;

      mtx->try_lock();



      cv::Mat img;

      double fps = video.get(cv::CAP_PROP_FPS);
      if (fps == 0.0) fps = 30;

      for (double index : *indices) {
         clips->push_back(std::make_shared<clip>());


         auto& buffer = *(clips->back());

         //video.set(cv::CAP_PROP_POS_MSEC, index);
         video.set(cv::CAP_PROP_POS_FRAMES, index * fps);

         double start = std::max(index - 2.0, 0.0);
         double end = std::min(index + 4.0/*s*/, video.get(cv::CAP_PROP_FRAME_COUNT) / fps); // should be 6s = 6000ms

         int steps = (end - start) * fps;     // should be 180@30fps

         std::cout << " --- AlignXface::run(): index:" << index << " clip length:" << end - start << " number of frames: " << steps << std::endl;

         for (int i = 0; i < steps; ++i) {
            if (!video.read(img)) {
               std::cout << " --- run: couldn't read image " << cap_meta.current_frame;
               break;
            }
            img = align(img);
            if (!status) {

               //std::cout << " --- AlignXface::run(): couldn't read image " << cap_meta.current_frame << "/" << cap_meta.frame_total << "\n";

            }
            else {
               //std::cout << " --- AlignXface::run(): read image " << cap_meta.current_frame << "/" << cap_meta.frame_total << "\n";
            };
            buffer.push_back(img);
            //cv::imshow("align", img);
            //cv::waitKey(5);
            //imageBuffer->push(img);
         }
      }
      mtx->unlock();

}



void AlignXface::run()
{

   if (indices->size() > 0) {
      std::cout << " --- AlignXface::run(): caching multiple clips" << std::endl;
      read_thread = std::make_shared<std::thread>(std::thread(&AlignXface::cache_clips, this));
   }
   else {
      std::cout << " --- AlignXface::run(): caching single clip" << std::endl;
      read_thread = std::make_shared<std::thread>(std::thread(&AlignXface::cache_single_clip, this));
   }



}

py::list AlignXface::get_clips()
{
   mtx->lock();

   py::list list;

   for (auto clip : *clips) {

      py::list frames;
      for (auto frame : *clip) {

         frames.append(from_cv(frame));

      }
      list.append(frames);

   }
   mtx->unlock();
   return list;
}










AlignXface* open(const std::string &str)
{
   auto alignXface = new AlignXface();

   std::cout << " --- AlignXface::open(): opening \"" << str << "\"" << std::endl;
   alignXface->open(str);

   std::cout << " --- AlignXface::open(): starting alignXface" << std::endl;
   alignXface->run();

   return alignXface;
}





AlignXface* open_indices(const std::string &str, py::list& indices_list)
{
   std::shared_ptr<std::vector<double>> indices = std::make_shared<std::vector<double>>(std::vector<double>{});


   for (int i = 0; i < py::len(indices_list); ++i) {

      indices->push_back(py::extract<double>(indices_list[i]));

   }

   auto alignXface = new AlignXface(str, indices);



   std::cout << " AlignXface::open_indices(): --- opening \"" << str << "\"" << " with " << indices->size() << " indices" << std::endl;
   alignXface->open(str);

   std::cout << " --- AlignXface::open_indices(): starting alignXface" << std::endl;
   alignXface->run();

   return alignXface;
}








void start()
{
   std::cout << " --- start entry\n";
   //alignXface->run();
   std::cout << " --- start exit\n";
}

int k = 0;




inline py::object from_cv(const cv::Mat &mat)
{
#if defined(VIZ_HAVE_NUMPY) && VIZ_HAVE_NUMPY
   if (mat.empty()) {
      return py::object();
   }

   cv::Mat contiguous = mat.isContinuous() ? mat : mat.clone();
   int channels = contiguous.channels();

   npy_intp dims[3] = {
      static_cast<npy_intp>(contiguous.rows),
      static_cast<npy_intp>(contiguous.cols),
      static_cast<npy_intp>(channels)
   };

   int ndims = channels > 1 ? 3 : 2;
   PyObject* array = PyArray_SimpleNew(ndims, dims, NPY_UINT8);
   if (array == nullptr) {
      throw py::error_already_set();
   }

   std::memcpy(PyArray_DATA(reinterpret_cast<PyArrayObject*>(array)),
               contiguous.data,
               contiguous.total() * contiguous.elemSize());

   return py::object(py::handle<>(array));
#else
   py::list rows;
   for (int r = 0; r < mat.rows; ++r)
   {
      py::list cols;
      for (int c = 0; c < mat.cols; ++c)
      {
         if (mat.channels() == 1)
         {
            cols.append(static_cast<int>(mat.at<uint8_t>(r, c)));
         }
         else
         {
            const cv::Vec3b pixel = mat.at<cv::Vec3b>(r, c);
            cols.append(py::make_tuple(pixel[0], pixel[1], pixel[2]));
         }
      }
      rows.append(cols);
   }
   return rows;
#endif
}





//np::ndarray read()
void read(cv::Mat &mat) {
   //std::cout << " --- read entry\n";
   //return from_cv(mat);
}


//uint64_t buffer_size() { return alignXface->buffer_size(); }
uint64_t buffer_size() { return 0; }

xface::CaptureMeta const &get_cap_meta(void)
{
   //return alignXface->get_cap_meta();
   static xface::CaptureMeta empty_meta;
   return empty_meta;
}

void init()
{
   Py_Initialize();
#if defined(VIZ_HAVE_NUMPY) && VIZ_HAVE_NUMPY
   if (_import_array() < 0)
   {
      throw std::runtime_error("Failed to initialize NumPy C API");
   }
#endif
}



} // namespace xface










//#if (PY_VERSION_HEX >= 0x03000000)
//
//static void *init_ar() {
//#else
//static void init_ar() {
//#endif
//  Py_Initialize();
//
//  import_array();
//  return NUMPY_IMPORT_ARRAY_RETVAL;
//
//}










BOOST_PYTHON_MODULE(xface)
{

   xface::init();

   const char **argv = new const char*[1];
   argv[0] = nullptr;

   xface::set_args(0, argv);
   //init_ar();
   // initialize converters
   //py::to_python_converter<cv::Mat, xface::matToNDArray>();
   //pbcvt::matFromNDArrayBoostConverter();

   //py::def("init", &xface::init);

   py::def("start", &xface::start);
   py::def("open", &xface::open, py::return_internal_reference<>());
   py::def("open_indices", &xface::open_indices, py::return_internal_reference<>());
   py::def("open_write_indices", &xface::writer::open_write_indices);

   py::class_<xface::CaptureMeta>("CaptureMeta", py::no_init)
       .def_readonly("fps", &xface::CaptureMeta::fps)
       .def_readonly("frame_total", &xface::CaptureMeta::frame_total)
       .def_readonly("starting_frame", &xface::CaptureMeta::starting_frame)
       .def_readonly("frame_width", &xface::CaptureMeta::frame_width)
       .def_readonly("frame_height", &xface::CaptureMeta::frame_height)
       .def_readonly("opened", &xface::CaptureMeta::opened)
       .def_readonly("valid", &xface::CaptureMeta::valid)
       .def_readonly("current_frame", &xface::CaptureMeta::current_frame);


   py::def("get_cap_meta", &xface::get_cap_meta,
           py::return_internal_reference<>());

   py::class_<xface::AlignXface>("AlignXface", py::no_init)
      .def("read", &xface::AlignXface::read)
      .def("get_clips", &xface::AlignXface::get_clips)
   ;

   // py::class_<xface::AlignXface, boost::noncopyable>("AlignXface")
   //    .def(py::init<const std::string &, const std::vector<std::string> &>())
   //    //.def("open", &xface::AlignXface::open, o_overload())
   //    .def("open", &xface::AlignXface::open)
   //    .def("read", &xface::AlignXface::read,
   //    py::return_internal_reference<>()); .def("open",
   //    &xface::AlignXface::open)
   //	;
};
