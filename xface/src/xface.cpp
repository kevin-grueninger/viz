#include "xface.h"
#include <array>

#include <opencv2/opencv.hpp>
#include <numpy/ndarrayobject.h>

#include "align/align.h"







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
np::ndarray AlignXface::read()
{
   std::cout << " --- buffered frames: " << imageBuffer->getSize() << "\n";
   auto mat = imageBuffer->pop();

   py::tuple shape = py::make_tuple(mat.rows, mat.cols, 3);
   py::tuple stride = py::make_tuple(mat.cols * 3, 3, 1);

   return np::from_data(
      mat.data,
      np::dtype::get_builtin<unsigned char>(),
      shape,
      stride,
      py::object()
   );
}

   // return cv::Mat{};


void AlignXface::run()
{
   auto r_lambda = [&]() {
      bool status = true;
      cv::Mat img;

      while (status = video.read(img) )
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
   };
   read_thread = std::make_shared<std::thread>(r_lambda);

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










AlignXface* open(const std::string &str)
{
   auto alignXface = new AlignXface();

   std::cout << " --- opening \"" << str << "\"" << std::endl;
   alignXface->open(str);

   std::cout << " --- starting alignXface" << std::endl;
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

 inline np::ndarray from_cv(const cv::Mat &mat)
{
   py::tuple shape  = py::make_tuple(mat.rows, mat.cols, 3);
   py::tuple stride = py::make_tuple(mat.cols * 3, 3, 1);

   return np::from_data (
      mat.data,
      np::dtype::get_builtin<unsigned char>(),
      shape,
      stride,
      py::object()
   );
}

//np::ndarray read()
void read(cv::Mat &mat) {
   //std::cout << " --- read entry\n";
   //return from_cv(mat);
}

//uint64_t size() { return alignXface->size(); }
uint64_t size() { return 0; }

//uint64_t buffer_size() { return alignXface->buffer_size(); }
uint64_t buffer_size() { return 0; }

xface::CaptureMeta const &get_cap_meta(void)
{
   //return alignXface->get_cap_meta();
   return {};
}

void init()
{
   Py_Initialize();
   np::initialize();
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
   py::def("read", &xface::read /*, py::return_internal_reference<>()*/);
   py::def("size", &xface::size);
   py::def("buffer_size", &xface::size);
   //py::def("test", &xface::test);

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
