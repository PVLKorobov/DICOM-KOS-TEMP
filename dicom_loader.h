#pragma once
#include <string>
#include <dcmtk/dcmdata/dctk.h>


class DicomLoader {
public:
    /// <summary>
    /// Load dcm DICOM file
    /// </summary>
    /// <param name="path">DICOM file path</param>
    /// <returns>DCM File object</returns>
    static DcmFileFormat load_file(const std::string& path);
    /// <summary>
    /// Get tag from dataset
    /// </summary>
    /// <param name="ds">Dataset</param>
    /// <param name="tag">Tag key</param>
    /// <returns>Tag string</returns>
    static std::string get_tag(DcmDataset* ds, const DcmTagKey& tag);
};