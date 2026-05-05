#pragma once
#include <dcmtk/dcmdata/dctk.h>


/// <summary>
/// Namespace for constant keys used to get the values from dcm metadata dict
/// </summary>
namespace Tags {
    /// <summary>
    /// Study uid key in dcm header
    /// </summary>
    extern const DcmTagKey StudyUID;
    /// <summary>
    /// Series uid key in dcm header
    /// </summary>
    extern const DcmTagKey SeriesUID;
    /// <summary>
    /// Instance uid key in dcm header
    /// </summary>
    extern const DcmTagKey SOPInstanceUID;
}