#include "xface.h"
#include <array>

#include <numpy/ndarrayobject.h>
#include <pyboostcvconverter/pyboostcvconverter.hpp>

namespace xface
{

AlignXface::AlignXface() : imageBuffer(new xread::ImageBuffer) {}
AlignXface::AlignXface(const std::string &video_path,
                       const std::vector<std::string> &arg_strings)
    : imageBuffer(new xread::ImageBuffer) {}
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
cv::Mat AlignXface::read()
{
   std::cout << " --- buffered frames: " << imageBuffer->getSize() << "\n";
   return imageBuffer->pop();
   // return cv::Mat{};
}

void AlignXface::run()
{
   auto r_lambda = [&]() {
      bool status;
      cv::Mat img;
      do
      {
         status = video.read(img);

         // if (!status) {
         // std::cout << " --- run: couldn't read image " << cap_meta.current_frame
         // << "/" << cap_meta.frame_total<< "\n"; } else { std::cout << " --- run:
         // read image " << cap_meta.current_frame << "/" << cap_meta.frame_total <<
         // "\n";
         //};
         imageBuffer->push(img);
         cap_meta.current_frame++;
      } while (status /*&& cap_meta.current_frame++ <= cap_meta.frame_total*/);
   };
   read_thread = std::thread(r_lambda);

   // bool status;
   // cv::Mat img;
   // do {
   //	status = video.read(img);

   //	if (!status) {
   //              std::cout << " --- run: couldn't read image " <<
   //              cap_meta.current_frame << "/" << cap_meta.frame_total <<"\n";
   //	} else {
   //              std::cout << " --- run: read image " << cap_meta.current_frame
   //              << "/" << cap_meta.frame_total << "\n";
   //	}
   //	;
   //          imageBuffer->push(img);
   //          cap_meta.current_frame++;
   //} while (status /*&& cap_meta.current_frame++ <= cap_meta.frame_total*/);
}

}; // namespace xface
#include <boost/python.hpp>
#include <boost/python/numpy.hpp>
namespace py = boost::python;
namespace np = boost::python::numpy;

// define the python interface
namespace xface
{

py::object test()
{
   // return py::make_tuple(1,2,3,4);

   auto a = np::empty(py::make_tuple(3, 3), np::dtype::get_builtin<int>());
   return a;
}

xface::AlignXface *alignXface;

void open(const std::string &str)
{
   //np::initialize();
   alignXface = new AlignXface();
   alignXface->open(str);
}

void start()
{
   std::cout << " --- start entry\n";
   alignXface->run();
   std::cout << " --- start exit\n";
}

int k = 0;

// inline cv::Mat from_cv(cv::Mat &mat)
//{
//   cv::Mat data(200,200, CV_32S );
//   for (int i =0; i < 200*200 ; i+=1){
//      data.data[i] = 0x00FF00FF;
//   }
//   k++;
//      //  return np::from_data(mat.data,
//      //                       np::dtype::get_builtin<unsigned char>(),
//      //                       std::array<int, 3>{mat.rows, mat.cols, 3},
//      //                       std::array<int, 3>{1, 1, 1},
//      //                       py::object());
//
//      /*return np::from_data(data.data() ,
//                           np::dtype::get_builtin<unsigned char>(),
//                           std::array<int, 2>{mat.rows, mat.cols},
//                           std::array<int, 2>{3,1},
//                           py::object());*/
//   return data;
//}

PyObject *read()
{
   // std::cout << " --- read entry\n";

   cv::Mat mat = alignXface->read();
   PyObject *a = pbcvt::fromMatToNDArray(mat);

   // std::cout << " --- read exit\n";
   return a; //.copy(); // copy the object. numpy owns the copy now.
}

uint64_t size() { return alignXface->size(); }

uint64_t buffer_size() { return alignXface->buffer_size(); }

xface::CaptureMeta const &get_cap_meta(void)
{
   return alignXface->get_cap_meta();
}

void init()
{
   Py_Initialize();
   //np::initialize();
   [&]() { import_array();return NUMPY_IMPORT_ARRAY_RETVAL; }();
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
   //init_ar();
   // initialize converters
   py::to_python_converter<cv::Mat, pbcvt::matToNDArrayBoostConverter>();
   pbcvt::matFromNDArrayBoostConverter();

   //py::def("init", &xface::init);

   py::def("start", &xface::start);
   py::def("open", &xface::open);
   py::def("read", &xface::read /*, py::return_internal_reference<>()*/);
   py::def("size", &xface::size);
   py::def("buffer_size", &xface::size);
   py::def("test", &xface::test);

   py::class_<cv::Mat>(Mat)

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

   // py::class_<xface::AlignXface, boost::noncopyable>("AlignXface")
   //    .def(py::init<const std::string &, const std::vector<std::string> &>())
   //    //.def("open", &xface::AlignXface::open, o_overload())
   //    .def("open", &xface::AlignXface::open)
   //    .def("read", &xface::AlignXface::read,
   //    py::return_internal_reference<>()); .def("open",
   //    &xface::AlignXface::open)
   //	;
};
