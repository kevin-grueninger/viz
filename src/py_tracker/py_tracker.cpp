#include "py_tracker/py_tracker.h"

#include <dlib/image_io.h>
#include <dlib/image_processing/frontal_face_detector.h>
#include <dlib/opencv/cv_image.h>
#include <opencv2/opencv.hpp>

#include <iostream>
#include <stdexcept>
#include <string>
#include <strstream>

#include <filesystem>

#include "util.hpp"

//! NOTICE ignore interpolation for the moment

namespace tracker_utils {
bool Tracker::image_convert_done() { return m_image_convert_done; }
void Tracker::open(const std::string &filename) {
  m_cap = cv::VideoCapture(filename);

  if (m_cap.isOpened()) {
    std::cout << " --- Successfully opened " << filename << "\n";
  }else
  {
    std::cout << " --- Failed to open " << filename << "\n";
  }

  m_fps = m_cap.get(cv::CAP_PROP_FPS);
  m_n_frames = m_cap.get(cv::CAP_PROP_FRAME_COUNT);
  m_image_width = m_cap.get(cv::CAP_PROP_FRAME_WIDTH);
  m_image_height = m_cap.get(cv::CAP_PROP_FRAME_HEIGHT);
  m_clip_length = (size_t)(m_fps * 6);
}

void Tracker::start(const std::string &vid_path,
                    const std::vector<size_t> &indices,
                    const std::string directory) {
  open(vid_path);

  if (!m_cap.isOpened()) {
    throw std::exception((std::strstream{} << "File error " << vid_path).str());
  }

  m_directory = std::filesystem::path(directory);

  if (!std::filesystem::exists(m_directory)) {
    std::cout << "Directory " << m_directory
              << " doesn't exist: creating the direcoty\n";
    std::filesystem::create_directories(m_directory);
  }
  m_running = true;

  for (auto &index : indices) {
    std::cout << " --- Index " << index << "\n";
    auto images = image_read(index);
    face_detect(images, index);
  }
}

void Tracker::stop() { m_running = false; }

std::vector<cv::Mat> *Tracker::image_read(const size_t index) {
  std::vector<cv::Mat> *ret = new std::vector<cv::Mat>(m_clip_length);

  dlib::array2d<dlib::bgr_pixel> dImg;

  for (size_t i = index; i < index + m_clip_length && m_running; ++i) {

	cv::Mat image;
    m_cap >> image;
    
    if (!image.empty()) break;

	dlib::assign_image(dImg, dlib::cv_image<dlib::bgr_pixel>(image));

    ret->emplace_back(std::move(image));

  }

  std::cout << " --- Read " << ret->size() << " images\n";
  //std::cout << " --- Image Depth: " << image.depth() << "\n";
  //std::cout << " --- Image Channels: " << image.channels() << "\n";
  return ret;
}

void Tracker::face_detect(std::vector<cv::Mat> *images, size_t index) {

  // std::vector<cv::Mat> tracked_images(m_clip_length);

  dlib::array2d<dlib::bgr_pixel> dImg;
  dlib::rectangle rect;

  cv::Mat m(200,200, 0);

  for (cv::Mat &image : *images) {
    if (!m_running)
      return;
    dlib::assign_image(dImg, dlib::cv_image<dlib::bgr_pixel>(image));

    /*std::vector<dlib::rectangle> rects = face_detector(dImg);

    cv::Rect face_rect{cv::Point{rect.left(), rect.top()},
                       cv::Point{rect.right(), rect.bottom()}};

    image = cv::Mat(image, face_rect);
    cv::resize(image, image, {200, 200});*/
  }

  //write_video(images, index);
}

void Tracker::write_video(std::vector<cv::Mat> *images, size_t index) {

  std::filesystem::path filepath =
      m_directory / std::to_string(index) / m_video_extension;
  int fourcc = cv::VideoWriter::fourcc('X', '2', '6', '4');
  cv::VideoWriter writer =
      cv::VideoWriter(filepath.string(), cv::CAP_FFMPEG, fourcc, m_fps,
                      cv::Size2l{m_image_width, m_image_height});

  for (auto &image : *images) {
    if (!m_running)
      return;
    writer.write(image);
  }
}

} // namespace tracker_utils
