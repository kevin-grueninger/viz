#pragma once

#include <string>
#include <filesystem>

#include <dlib/image_processing/frontal_face_detector.h>
#include <opencv2/opencv.hpp>

namespace tracker_utils{

/* Tracks several clips of 6s in a specified video */
class Tracker{

/* private vars */
private:
/* member */
cv::VideoCapture m_cap;

/* metadata */
double m_fps;
double m_n_frames;
unsigned m_image_width;
unsigned m_image_height;
size_t m_clip_length;

std::string m_video_extension = ".mp4";

std::filesystem::path m_directory;

/* status */
bool m_running;
bool m_image_convert_done;

/* private functions */

std::vector<cv::Mat>* image_read(const size_t index);
void face_detect(std::vector<cv::Mat>* images, size_t index);
void write_video(std::vector<cv::Mat>* images, size_t index);

/* public vars */
public:
dlib::frontal_face_detector face_detector = dlib::get_frontal_face_detector();


/* status functions */
public:
bool image_convert_done();

/* private functions */
private:
void open(const std::string& filename);

public:
/* public funtions */
void start(const std::string& vid_path, const std::vector<size_t>& indices, const std::string directory);
void stop();

};

}
