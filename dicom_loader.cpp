#include "dcmtk/dcmdata/dctk.h"

#include "database.h"


/// <summary>
/// Reads relevant metadata from .dcm file into a metadata structure
/// </summary>
/// <param name="path"></param>
/// <returns></returns>
DicomMetadata load_dcm(const std::string& path) {
	DcmFileFormat file;
	file.loadFile(path.c_str());
	DcmDataset* dataset = file.getDataset();
	
	DicomMetadata metadata;
	// get metadata from dcm file dataset
	dataset->findAndGetOFString(DCM_StudyInstanceUID, metadata.studyUID); // get study UID
	dataset->findAndGetOFString(DCM_SeriesInstanceUID, metadata.seriesUID); // get seried UID
	dataset->findAndGetOFString(DCM_SOPInstanceUID, metadata.sopInstanceUID); // get image UID
	dataset->findAndGetOFString(DCM_SOPClassUID, metadata.sopClassUID); // get image type UID

	return metadata;
}