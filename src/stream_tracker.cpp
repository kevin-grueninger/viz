#include <memory>
#include <vector>
#include <stdint.h>

#include <opencv2/opencv.hpp>
#include <dlib/image_io.h>
#include <dlib/opencv/cv_image.h>
#include <dlib/image_processing/frontal_face_detector.h>

#include "stream_tracker.h"


namespace stream_tracker
{

struct facetracker
{
private:
	bool created = false;
	dlib::frontal_face_detector detector;

public:
	dlib::frontal_face_detector &getFaceDetector()
	{
		if (!created)
		{
			detector = dlib::get_frontal_face_detector();
		}
		return detector;
	}

} facetracker;

Image track_stream(Image &video_stream_rgb)
{

	unsigned width = video_stream_rgb.width;
	unsigned height = video_stream_rgb.height;
	unsigned size = width * height * sizeof(uint8_t);

	cv::Mat img_mat(static_cast<int>(height), static_cast<int>(width), CV_8UC1);
	memcpy(img_mat.data, video_stream_rgb.data->data(), size);

	dlib::array2d<dlib::bgr_pixel> img;
	dlib::assign_image(img, dlib::cv_image<dlib::bgr_pixel>(img_mat));

	auto rects = facetracker.getFaceDetector()(img);

    if (rects.size() == 0)
       return Image{ 0, 0, nullptr };

	dlib::rectangle rect = rects[0];
	cv::Rect face_rect{cv::Point{rect.left(), rect.top()}, cv::Point{rect.right(), rect.bottom()}};

	img_mat = cv::Mat(img_mat, face_rect);
	cv::resize(img_mat, img_mat, {200, 200});

	const size_t resized_size = img_mat.total() * img_mat.elemSize();
	video_stream_rgb.data->resize(resized_size);
	memcpy(video_stream_rgb.data->data(), img_mat.data, resized_size);

	return video_stream_rgb;
}
} // namespace stream_tracker