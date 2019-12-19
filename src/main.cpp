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

//
//
//
 R"t(vid.mp4)t"

xread::ImageBuffer image_buffer(32000);
xread::ImageBuffer track_buffer(4000);

auto fmt = "F:/CodeRepo/Bachelor/viz/faces/face_%d%d.jpg";

void read_images(cv::VideoCapture &cap) {
  cv::Mat frame;

  for (;;) {
    cap >> frame;
    if (frame.empty()) {
      break;
    }
    // cv::resize(frame, frame, {600, 400});
    image_buffer.push(frame);
  }

  cap.release();
  cv::destroyAllWindows();
}

void track_faces(xread::ImageBuffer &buff) {
  dlib::frontal_face_detector detector = dlib::get_frontal_face_detector();
  cv::Mat img, face;
  for (;;) {
    cv::Mat frame = buff.pop_front();

    dlib::assign_image(img, dlib::cv_image<dlib::bgr_pixel>(frame));
    auto rects = detector(img);

	if (rects.size() == 0)
      continue;

	auto rect = rects[0];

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
    track_buffer.push(face);
  }
}

int main(int argc, char **argv) {
  const size_t buffer_size = 20000;
  std::vector<cv::Mat> video_buffer(buffer_size);
  dlib::frontal_face_detector detector = dlib::get_frontal_face_detector();

  // cv::startWindowThread();
  // cv::namedWindow("viz", cv::WINDOW_AUTOSIZE);

  cv::VideoCapture cap = cv::VideoCapture(VID_URL);

  dlib::array2d<dlib::bgr_pixel> img;
  cv::Mat frame, face;

  if (!cap.isOpened()) {
    std::cout << "Error opening video stream or file\n";
    return EXIT_FAILURE;
  }

  int codec = cv::VideoWriter::fourcc('X', '2', '6', '4');
  // int codec = cap.get(cv::CAP_PROP_FOURCC);
  double fps = cap.get(cv::CAP_PROP_FPS);
  cv::VideoWriter writer =
      cv::VideoWriter("out.mp4", codec, fps, cv::Size2i{200, 200});

  std::thread t(read_images, std::ref(cap));
  char path[512] = "";
  for (int i = 0;; ++i) {
    frame = image_buffer.pop_front();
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
      video_buffer.push_back(face);
      // cv::imshow("track " + track_no, face);
      // cv::moveWindow("track " + track_no, track_no * 200, 100);
      cv::rectangle(frame, face_rect, {0, 0, 0});

      // sprintf(path, fmt, i, track_no);
      // std::cout << "writing into " << path << std::endl;

      // cv::imwrite(path, face);
      ++track_no;
      if ((track_no % buffer_size) == 0) {
        for (const cv::Mat &f : video_buffer) {
          writer.write(f);
        }
      }
    }
    std::cout << i << "\n";

    // cv::imshow("viz", frame);
    // if (cv::waitKey(1) == 27) {
    //  std::cout << "quit!\n";
    //  break;
    //}
  }

  return 0;
}
