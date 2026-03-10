#pragma once
#include <string>

class GeneralException {
public:
    std::string filename, info;
    GeneralException(const std::string& fname, const std::string& info)
        : filename(fname), info(info) {
    }
    virtual explicit operator std::string() {
        return "Error at " + filename + ": " + info;
    }
};

class AccurateException : public GeneralException {
    size_t line, column;

public:
    AccurateException(const std::string& fname, const std::string& info,
                      size_t line, size_t column)
        : GeneralException(fname, info), line(line), column(column) {
    }
    explicit operator std::string() override {
        return "Error at " + filename + ":" + std::to_string(line) + ":" +
               std::to_string(column) + ": " + info;
    }
};
