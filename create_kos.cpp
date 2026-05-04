#include <dcmtk/dcmdata/dctk.h>
#include <dcmtk/dcmdata/dcuid.h>
#include <dcmtk/ofstd/ofstd.h>
#include <dcmtk/ofstd/ofvector.h>

#include <iostream>
#include <map>
#include <string>


// Image references structure
struct InstanceRef {
	// OFString type required by DCMTK
	OFString sopClassUID; // ??
	OFString sopInstanceUID; // ??
};

using SeriesMap = std::map(OFString, OFVector<InstanceRef>);
using StudyMap = std::map(OFString, SeriesMap);

bool load_instance(const std::string & path, OFString& studyUID, OFString& seriesUID, InstanceRef& instance) {
	DcmFileFormat file;
	if (file.loadFile(path.c_str()).bad()) { return false; }
	DcmDataset* ds
}