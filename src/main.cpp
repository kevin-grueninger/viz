#include <iostream>
#include <string>

#include <opencv2/highgui/highgui.hpp>
#include <opencv2/opencv.hpp>
#include <opencv2/shape/shape.hpp>

#include <dlib/gui_widgets.h>
#include <dlib/image_io.h>
#include <dlib/image_processing/frontal_face_detector.h>
#include <dlib/opencv/cv_image.h>

#include "xread.h"
#include <thread>



xread::ImageBuffer image_buffer;

void read_images() {
  cv::VideoCapture cap = cv::VideoCapture(VID_URL);

  if (!cap.isOpened()) {
    std::cout << "Error opening video stream or file\n";
    return;
  }
  cv::Mat frame;

  for (;;) {
    cap >> frame;
    if (frame.empty()) {
      break;
    }
    cv::resize(frame, frame, {600, 400});
    image_buffer.push(frame);
  }
}

int main(int argc, char **argv) {

  dlib::frontal_face_detector detector = dlib::get_frontal_face_detector();

  cv::namedWindow("viz", cv::WINDOW_AUTOSIZE);
  cv::VideoCapture cap = cv::VideoCapture(VID_URL);

  // Check if camera opened successfully
  /*
  if (!cap.isOpened()) {
    std::cout << "Error opening video stream or file\n";
    return -1;
  }

  cv::Mat frame;
  cv::Mat face;

  dlib::rectangle rect;
  dlib::array2d<dlib::bgr_pixel> img;

  for (int i = 0;; ++i) {
    cap >> frame;
    if (frame.empty()) {
      std::cout << "read " << i << " frames\n";
      break;
    }

    cv::resize(frame, frame, {600, 400});

    dlib::assign_image(img, dlib::cv_image<dlib::bgr_pixel>(frame));
    auto rects = detector(img);

    int track_no = 0;
    for (auto &rect : rects) {

      cv::Rect face_rect{cv::Point{rect.left(), rect.top()},
                         cv::Point{rect.right(), rect.bottom()}};
      std::cout << face_rect.x << " " << face_rect.y << " " << face_rect.width
                << " " << face_rect.height << std::endl;

      if (face_rect.x + face_rect.width >= frame.cols || face_rect.x < 0 ||
          frame.rows < face_rect.y + face_rect.height || face_rect.y < 0) {
        continue;
      }

      face = cv::Mat(frame, face_rect);
      cv::imshow("track " + track_no, face);
      cv::moveWindow("track " + track_no, track_no * 200, 100);
      cv::rectangle(frame, face_rect, {0, 0, 0});
      ++track_no;
    }

    cv::imshow("viz", frame);
    if (cv::waitKey(25) == 27) {
      std::cout << "quit!\n";
      break;
    }
  }
  cap.release();
  cv::destroyAllWindows();
  */
  std::thread t(read_images);

  dlib::array2d<dlib::bgr_pixel> img;
  cv::Mat face;
  for (int i = 0;; ++i) {
    cv::Mat frame = image_buffer.pop_front();
    dlib::assign_image(img, dlib::cv_image<dlib::bgr_pixel>(frame));
    auto rects = detector(img);

    int track_no = 0;
    for (auto &rect : rects) {

      cv::Rect face_rect{cv::Point{rect.left(), rect.top()},
                         cv::Point{rect.right(), rect.bottom()}};
      std::cout << face_rect.x << " " << face_rect.y << " " << face_rect.width
                << " " << face_rect.height << std::endl;

      if (face_rect.x + face_rect.width >= frame.cols || face_rect.x < 0 ||
          frame.rows < face_rect.y + face_rect.height || face_rect.y < 0) {
        continue;
      }

      face = cv::Mat(frame, face_rect);
      cv::resize(face, face, {200, 200});
      cv::imshow("track " + track_no, face);
      cv::moveWindow("track " + track_no, track_no * 200, 100);
      cv::rectangle(frame, face_rect, {0, 0, 0});
      ++track_no;
    }

    cv::imshow("viz", frame);
    if (cv::waitKey(25) == 27) {
      std::cout << "quit!\n";
      break;
    }
  }

  cap.release();
  cv::destroyAllWindows();
  return 0;
}
