#include "models.h"
#include "kos_builder.h"


std::map<std::string, StudyGroup> group_instances(const std::vector<Instance>& instances) {
    std::map<std::string, StudyGroup> studies;

    for (const Instance& inst : instances) {
        // Create study if doesn't exist
        auto& study = studies[inst.studyUID];
        // Set study uid
        study.studyUID = inst.studyUID;

        // Create series if doesn't exist
        auto& series = study.seriesMap[inst.seriesUID];
        // Set series uid
        series.seriesUID = inst.seriesUID;

        series.instances.push_back(inst);
    }

    return studies;
}