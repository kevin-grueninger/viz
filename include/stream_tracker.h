#pragma once

#include <vector>
#include <memory>

namespace stream_tracker
{


class Image {
public:
	unsigned width, height;
    std::unique_ptr<std::vector<uint8_t>> data;
};


// return a a frame centered of the face in video_stream_rgb
Image track_stream(Image &video_stream_rgb);

} // namespace stream_tracker
