#pragma once

#include <ostream>
#include <string>

class Image;

class IPNMExporter {
public:
    virtual ~IPNMExporter() = default;

    virtual void write(const Image& image, std::ostream& out) const = 0;

    void save(const Image& image, const std::string& path) const;
};

class P3Exporter : public IPNMExporter {
public:
    void write(const Image& image, std::ostream& out) const override;
};

class P2Exporter : public IPNMExporter {
public:
    void write(const Image& image, std::ostream& out) const override;
};
