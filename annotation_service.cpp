#include "annotation_service.h"
#include "dicom_loader.h"
#include "dicom_tags.h"
#include "kos_builder.h"
#include "file_utils.h"


AnnotationService::AnnotationService()
    : db("dicom.db") {
    db.init();
}

void AnnotationService::scan_dir(const std::string& path) {
    std::vector<std::string> files = FileUtils::list_files(path);

    for (const std::string& file : files) {
        DcmFileFormat dcm = DicomLoader::load_file(file);
        auto ds = dcm.getDataset();

        // Create instance object
        Instance img;
        // Get data and put into instance object
        img.filePath = file;
        img.studyUID = DicomLoader::get_tag(ds, Tags::StudyUID);
        img.seriesUID = DicomLoader::get_tag(ds, Tags::SeriesUID);
        img.sopInstanceUID = DicomLoader::get_tag(ds, Tags::SOPInstanceUID);

        db.insert_instance(img);
    }
}

void AnnotationService::annotate_series(const std::string&, const std::string&) {
    // TODO proper annotation (KOS builder CNCS)
}

void AnnotationService::build_kos(const std::string&) {

    auto instances = db.get_selected_instances();

    KOSBuilder builder;
    builder.build(instances, "kos.dcm");
}