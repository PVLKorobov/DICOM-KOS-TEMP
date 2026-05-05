#pragma once
#include <string>
#include "database.h"

class AnnotationService {
public:
    /// <summary>
    /// Class constructor. Crates database class object.
    /// </summary>
    AnnotationService();

    /// <summary>
    /// Gets metadata of all dcm files in directory to database
    /// </summary>
    /// <param name="path">Target directory path</param>
    void scan_dir(const std::string& path);
    /// <summary>
    /// TODO
    /// </summary>
    /// <param name="seriesUID">Series uid</param>
    /// <param name="label">Tag label</param>
    void annotate_series(const std::string& seriesUID, const std::string& label);
    /// <summary>
    /// Create KOS document for series
    /// </summary>
    /// <param name="seriesUID">Series uid</param>
    void build_kos(const std::string& seriesUID);

private:
    Database db;
};