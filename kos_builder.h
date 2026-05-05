#pragma once
#include <vector>
#include <string>
#include <dcmtk/dcmdata/dctk.h>

#include "models.h"


class KOSBuilder {
public:
    /// <summary>
    /// Make KOS docuement
    /// </summary>
    /// <param name="instances">List of instances to be added to KOS doc</param>
    /// <param name="outputPath">KOS document path</param>
    void build(const std::vector<Instance>& instances, const std::string& outputPath);
private:
    /// <summary>
    /// Generate uid
    /// </summary>
    /// <returns>UID string</returns>
    std::string generate_uid();
};

/// <summary>
/// Makes study-series-instance hierarchy
/// </summary>
/// <param name="instances">Instances to be grouped</param>
/// <returns>Mapped study group map</returns>
std::map<std::string, StudyGroup> group_instances(const std::vector<Instance>& instances);