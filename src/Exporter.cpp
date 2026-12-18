#include "Exporter.hpp"
#include "Image.hpp"

#include <cmath>
#include <fstream>
#include <filesystem>
#include <stdexcept>

void IPNMExporter::save(const Image& image, const std::string& path) const {
    std::ofstream file(std::filesystem::u8path(path));

    if (!file) {
        throw std::runtime_error("Не удалось открыть файл " + path);
    }

    write(image, file);

    file.close();

    if (!file) {
        throw std::runtime_error("Ошибка записи в файл " + path);
    }
}

void P3Exporter::write(const Image& image, std::ostream& out) const {
    out << "P3\n" << image.getWidth() << ' ' << image.getHeight() << "\n255\n";

    for (int y = 0; y < image.getHeight(); ++y) {
        for (int x = 0; x < image.getWidth(); ++x) {

            const Color pixel = Color().blend(image.getPixel(x, y));

            out << std::lround(pixel.red() * 255.0f) << ' ' << std::lround(pixel.green() * 255.0f)
                << ' ' << std::lround(pixel.blue() * 255.0f) << '\n';
        }
    }
}

void P2Exporter::write(const Image& image, std::ostream& out) const {
    out << "P2\n" << image.getWidth() << ' ' << image.getHeight() << "\n255\n";

    for (int y = 0; y < image.getHeight(); ++y) {
        for (int x = 0; x < image.getWidth(); ++x) {

            const Color pixel = Color().blend(image.getPixel(x, y));

            out << static_cast<int>(pixel.to_grayscale()) << '\n';
        }
    }
}
