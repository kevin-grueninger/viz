#include "xread.h"

#include <algorithm>
#include <iostream>

namespace xread {

	cv::Mat ImageBuffer::pop_front() {
		std::unique_lock<std::mutex> read_mutex(x_mutex);
		cv.wait(read_mutex, [&] { return m_read_ready && !buffer.empty(); });

		cv::Mat ret = buffer.front();
		buffer.pop();
		if (buffer.empty()) {
			m_read_ready = false;
			write_condition.notify_one();
		}
		return ret;
	}

	void ImageBuffer::push(const cv::Mat &a) {
		std::unique_lock<std::mutex> write_mutex(x_mutex);
		buffer.emplace(a);
		if (buffer.size() >= 5)
			m_read_ready = true;

		if (buffer.size() > 5000) {
			write_condition.wait(write_mutex, [&] { return buffer.size() < 10; });
		}
		cv.notify_one();

	}
}