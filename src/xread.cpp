#include "xread.h"

#include <algorithm>
#include <iostream>

#include <chrono>

namespace xread
{

ImageBuffer::ImageBuffer() {

}

cv::Mat& ImageBuffer::pop()
{
  //std::cout << "reading..." << std::endl;
  if (cnt == 0)
  {
    std::unique_lock<std::mutex> rc(read_mutex);
    cv.wait(rc);
  }
  std::unique_lock<std::mutex> rg(x_mutex);
  cv::Mat& ret = buffer.front();
  buffer.pop();
  --cnt;
  cv.notify_one();
  //std::cout << "finished reading: " << cnt << std::endl;
  return ret;
}

void ImageBuffer::push(const cv::Mat &a)
{
  //std::cout << "writing..." << std::endl;

  if (cnt > m_backbuffer) {
    std::unique_lock<std::mutex> wc(write_mutex);
    
    cv.wait_for(wc, std::chrono::milliseconds(10), [&] { return cnt < 10; });
  }

  std::unique_lock<std::mutex> wg(x_mutex);
  buffer.emplace(a);
  cv.notify_one();
  ++cnt;

  //std::cout << "finished writing: " << cnt << std::endl;
}
	size_t ImageBuffer::getSize() { return buffer.size(); }


cv::Mat& ImageBuffer::peek(){
  return buffer.front();
}

bool ImageBuffer::read_ready(){
  return cnt > 0;
}

} // namespace xread
