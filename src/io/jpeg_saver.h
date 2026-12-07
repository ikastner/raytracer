#pragma once

#include <string>

#include "io/image_saver.h"

class JpegSaver : public ImageSaver {
private:
    std::string filename_;
    int quality_ = 90;

public:
    explicit JpegSaver(const std::string& filename, int quality = 90);

    void save(const Image& img) const override;
};
