#include <stdexcept>

#include "dicom_loader.h"


DcmFileFormat DicomLoader::load_file(const std::string& path) {
    DcmFileFormat file;

    OFCondition status = file.loadFile(path.c_str());
    if (!status.good()) {
        throw std::runtime_error("Failed to load DICOM file");
    }

    return file;
}

std::string DicomLoader::get_tag(DcmDataset* ds, const DcmTagKey& tag) {
    OFString value;
    if (ds->findAndGetOFString(tag, value).good()) {
        return value.c_str();
    }
    return "";
}