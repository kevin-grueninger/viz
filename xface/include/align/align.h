#pragma once

#include <numeric>
#include <vector>

#include <dlib/image_transforms/interpolation.h>
#include <opencv2/opencv.hpp>

namespace xface
{

LandmarkDetector::FaceModelParameters clmParameters; //TODO
LandmarkDetector::CLNF clmModel;

// Landmarks variables
float rescale = args["rescale"].get<float>();

// Align variables
std::array<uint64_t, 2> outputSize = {200, 200};
std::array<uint64_t, 4> offset = {0, 0, 0, 0}; // { left, right, bottom, top }

double padding = args["padding"].get<double>();

cv::Mat align(const cv::Mat &img);

} // namespace xface
