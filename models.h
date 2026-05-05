#pragma once
#include <string>
#include <map>
#include <vector>

/// <summary>
/// DICOM instance object structure
/// </summary>
struct Instance {
    std::string studyUID;
    std::string seriesUID;
    std::string sopInstanceUID;
    std::string sopClassUID;
    std::string filePath;
};

/// <summary>
/// DICOM instance group inside series structure
/// </summary>
struct SeriesGroup {
    std::string seriesUID;
    std::vector<Instance> instances;
};

/// <summary>
/// DICOM study object structure for sequences
/// </summary>
struct StudyGroup {
    std::string studyUID;
    std::map<std::string, SeriesGroup> seriesMap;
};