#pragma once

#include <numeric>
#include <vector>

#include <LandmarkCoreIncludes.h>
#include <ImageManipulationHelpers.h>

#include <dlib/image_transforms/interpolation.h>
#include <opencv2/opencv.hpp>

#include <utils/Arguments.hpp>
#include <utils/ConfigFile.hpp>
#include <utils/SignalManager.hpp>

namespace xface
{

extern LandmarkDetector::FaceModelParameters clmParameters; //TODO
extern LandmarkDetector::CLNF clmModel;

extern utils::Arguments args;

// Landmarks variables
extern float rescale;

// Align variables
extern std::array<uint64_t, 2> outputSize;
extern std::array<uint64_t, 4> offset; // { left, right, bottom, top }

extern double padding;

cv::Mat align(const cv::Mat &img);

void set_args(int argc, const char *argv[]);

} // namespace xface
