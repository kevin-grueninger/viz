#include "vizshared.h"

#include "xread.h"
#include <dlib/image_io.h>
#include <dlib/image_processing/frontal_face_detector.h>
#include <dlib/opencv/cv_image.h>
#include <string>
#include <thread>

#include <boost/python.hpp>

void init() { Py_Initialize(); }

bool read_finished = false;

void read_images(cv::VideoCapture &cap, xread::ImageBuffer& image_buffer,
                 const size_t frame_count)
{
    cv::Mat frame;

    for (size_t i = frame_count; i > 0; --i)
    {
        cap >> frame;
        if (frame.empty())
        {
            break;
        }
        image_buffer.push(frame);
    }
    read_finished = true;
}

void track(std::string write_path, const size_t start_index, size_t frame_count,
           const std::string &video_url, size_t backbuffer)
{
    cv::VideoCapture cap = cv::VideoCapture(video_url);

    if (!cap.isOpened())
    {
        std::cout << "Error opening video stream or file\n";
        return;
    }

    cap.set(cv::CAP_PROP_POS_FRAMES, start_index);

    xread::ImageBuffer image_buffer;
    dlib::frontal_face_detector detector = dlib::get_frontal_face_detector();

    dlib::array2d<dlib::bgr_pixel> img;
    cv::Mat face;

    int codec = cv::VideoWriter::fourcc('X', '2', '6', '4');
    //int codec = cap.get(cv::CAP_PROP_FOURCC);
    double fps = cap.get(cv::CAP_PROP_FPS);

    cv::VideoWriter writer = cv::VideoWriter(write_path, codec, fps, cv::Size2i{200, 200});

    if (!writer.isOpened())
    {
        std::cout << "Output file could not be created" << std::endl;
        return;
    }

    std::thread t{read_images, std::ref(cap), std::ref(image_buffer), frame_count};
    cv::Mat frame;

    for (int i = 0; i < frame_count; ++i)
    {

        frame = image_buffer.pop();
        dlib::assign_image(img, dlib::cv_image<dlib::bgr_pixel>(frame));

        auto rects = detector(img);
        std::cout << " Tracking image " << i << std::endl;

        for (auto &rect : rects)
        {

            cv::Rect face_rect{cv::Point{rect.left(), rect.top()},
                               cv::Point{rect.right(), rect.bottom()}};

            if (face_rect.x + face_rect.width >= frame.cols || face_rect.x < 0 ||
                frame.rows < face_rect.y + face_rect.height || face_rect.y < 0)
            {
                continue;
            }

            face = cv::Mat(frame, face_rect);
            cv::resize(face, face, {200, 200});

            writer.write(face);
        }
        //writer.write(face);
    }

    writer.release();
    cap.release();
    t.join();
}

void read_buffer(const std::string video_url, std::vector<cv::Mat> *track_buffer)
{

	xread::ImageBuffer image_buffer;
    cv::VideoCapture cap = cv::VideoCapture(video_url);

    if (!cap.isOpened())
    {
        std::cout << "Error opening video stream or file\n";
        return;
    }

    dlib::frontal_face_detector detector = dlib::get_frontal_face_detector();

    dlib::array2d<dlib::bgr_pixel> img;
    cv::Mat face;
		
    size_t frame_count = cap.get(cv::CAP_PROP_FRAME_COUNT);
    std::thread t{read_images, std::ref(cap), std::ref(image_buffer), frame_count};
    cv::Mat frame;

	std::cout << "Reading video with " << frame_count << " frames\n";

    for (int i = 0; i < frame_count; ++i)
    {
        std::cout << " --- Tracking image " << i << "\r";

		if (read_finished) {
          if (image_buffer.getSize() == 0)
            break;
		}

        frame = image_buffer.pop();
        dlib::assign_image(img, dlib::cv_image<dlib::bgr_pixel>(frame));

        auto rects = detector(img);

        for (auto &rect : rects)
        {

            cv::Rect face_rect{cv::Point{rect.left(), rect.top()},
                               cv::Point{rect.right(), rect.bottom()}};

            if (face_rect.x + face_rect.width >= frame.cols || face_rect.x < 0 ||
                frame.rows < face_rect.y + face_rect.height || face_rect.y < 0)
            {
                continue;
            }

            face = cv::Mat(frame, face_rect);
            cv::resize(face, face, {200, 200});
            track_buffer->push_back(face);
        }
    }
    std::cout << "\n ... finished" << std::endl;
}

std::vector<cv::Mat> *py_read_buffer(const std::string& video_url) {
	
  Py_Initialize();

  std::vector<cv::Mat> *buffer = new std::vector<cv::Mat>();
  read_buffer(video_url, buffer);
  return buffer;
}
