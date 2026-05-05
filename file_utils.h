#pragma once
#include <vector>
#include <string>
#include <filesystem>


class FileUtils {
public:
    static std::vector<std::string> list_files(const std::string& path) {
        std::vector<std::string> files;

        for (const auto& entry : std::filesystem::directory_iterator(path)) {
            if (entry.path().extension() == ".dcm") {
                files.push_back(entry.path().string());
            }
        }

        return files;
    }
};