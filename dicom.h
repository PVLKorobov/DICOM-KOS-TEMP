#pragma once
#include "dcmtk/dcmdata/dctk.h"


// DICOM image metadata structure
struct DicomMetadata {
	OFString studyUID; // Study UID the image is part of ??
	OFString seriesUID; // Series UID the image is part of ??
	OFString sopInstanceUID; // image UID
	OFString sopClassUID; // image type UID
};

DicomMetadata load_dcm(const std::string& path);