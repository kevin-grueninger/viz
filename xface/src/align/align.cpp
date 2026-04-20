
#include "align/align.h"

#include <numeric>
#include <vector>

#if VIZ_ENABLE_SIMPLEALIGN
#include <dlib/image_transforms/interpolation.h>
#include <dlib/opencv/cv_image.h>
#include <opencv2/opencv.hpp>

#include <LandmarkCoreIncludes.h>
#include <ImageManipulationHelpers.h>
#endif

namespace xface
{

#if VIZ_ENABLE_SIMPLEALIGN
LandmarkDetector::FaceModelParameters clmParameters; //TODO
LandmarkDetector::CLNF clmModel;

utils::Arguments args;

// Landmarks variables
float rescale; //= args["rescale"].get<float>();

// Align variables
std::array<uint64_t, 2> outputSize = { 200, 200 };
std::array<uint64_t, 4> offset = { 0, 0, 0, 0 }; // { left, right, bottom, top }

double padding; //= args["padding"].get<double>();


void set_args(int argc, const char *argv[]) {
   args["rescale"] = utils::ArgFloat  ({"--rescale"}, "", 0.5);
   args["padding"] = utils::ArgDouble ({"--padding"}, "", 0.);

   const char **envp = new const char*[1];
   envp[0] = nullptr;
   args.checkArguments (argc, argv, envp);

   rescale = args["rescale"].get<float>();
   padding = args["padding"].get<double>();

   clmModel = { clmParameters.model_location };

}





std::array<long, 4> extract_bounding_box(std::vector<dlib::point> &parts, cv::Mat_<double>& landmarks)
{

   std::array<long, 4> bbox = {std::numeric_limits<long>::max(),
                               std::numeric_limits<long>::min(),
                               std::numeric_limits<long>::min(),
                               std::numeric_limits<long>::max()};

   parts.reserve(landmarks.rows);

   for (int32_t i = 0; i < landmarks.rows; ++i)
   {
      long x = landmarks.at<double>(i, 0);
      long y = landmarks.at<double>(i, 1);
      bbox[0] = std::min(bbox[0], x);
      bbox[1] = std::max(bbox[1], y);
      bbox[2] = std::max(bbox[2], x);
      bbox[3] = std::min(bbox[3], y);
      // parts.emplace_back (dlib::point (landmarks.at<double>(i,0), landmarks.at<double>(i,1) ) );
      parts.emplace_back(landmarks.at<double>(i, 0), landmarks.at<double>(i, 1));
   } //end for

   bbox[0] -= offset[0];
   bbox[1] -= offset[3];
   bbox[2] -= offset[1];
   bbox[3] -= offset[2];

   return bbox;
}





cv::Mat extract_chips(const cv::Mat &img, cv::Mat_<double> &landmarks)
{

   std::vector<dlib::point> parts;
   std::array<long, 4> bbox = extract_bounding_box(parts, landmarks);

   std::vector<dlib::full_object_detection> shapes;
   
   shapes.push_back(dlib::full_object_detection({bbox[0], bbox[1], bbox[2], bbox[3]}, parts));

   dlib::array<dlib::array2d<dlib::rgb_pixel>> faceChips;

   //cv::imshow("", img);
   //cv::waitKey(20);
   
   auto dimg = dlib::cv_image<dlib::bgr_pixel>(img);

   dlib::extract_image_chips(
       dimg,
       dlib::get_face_chip_details(shapes, outputSize[0], padding),
       faceChips);

   cv::Mat align = cv::Mat::zeros(outputSize[0], outputSize[0], CV_8UC3); //TODO grayscale images

   auto &faceChip = faceChips[0];

   for (uint32_t row = 0; row < outputSize[0]; ++row)
   {
      for (uint32_t count = 0; count < outputSize[0]; ++count)
      {
         faceChip.move_next();
         dlib::rgb_pixel &pix = faceChip.element();
         align.at<cv::Vec3b>(row, count) = {pix.blue, pix.green, pix.red};
      }
   }
   return align;
}





cv::Mat align(const cv::Mat &img)
{

   cv::Mat img_track = img;
   cv::Mat img_grayscale;
   cv::Mat_<double> landmarks;

   if (rescale != 1.0f)
      cv::resize(img, img_track, {}, rescale, rescale);

   bool landmark_status = LandmarkDetector::DetectLandmarksInVideo(img_track, clmModel, clmParameters, img_grayscale);

   //get the face's landmarks
   if (landmark_status)
   {
      landmarks = clmModel.detected_landmarks.reshape(0, 2).t();
      if (rescale != 1.0f)
         landmarks /= rescale;
   }
   if (landmarks.size().area() == 0)
      return img;
   cv::Mat align = extract_chips(img, landmarks);

   return align;
}

#else

void set_args(int argc, const char *argv[]) {
   (void)argc;
   (void)argv;
}

cv::Mat align(const cv::Mat &img)
{
   return img;
}

#endif

} //namespace xface
