#include <dcmtk/dcmdata/dcuid.h>
#include <dcmtk/dcmdata/dcdeftag.h>
#include <iostream>
#include <map>

#include "kos_builder.h"
#include "database.h"


std::string KOSBuilder::generate_uid() {
    char uid[100];
    // Get uid into the variable with size limit
    dcmGenerateUniqueIdentifier(uid, SITE_INSTANCE_UID_ROOT);
    return std::string(uid);
}

void KOSBuilder::build(const std::vector<Instance>& instances, const std::string& outputPath) {

    if (instances.empty()) {
        throw std::runtime_error("No instances");
    }

    // Get hierarchy
    auto studies = group_instances(instances);

    // Create new DICOM file
    DcmFileFormat file;
    // Get DICOM file dataset
    DcmDataset* ds = file.getDataset();

    // Document header

    // Set document type uid to KOS class uid
    ds->putAndInsertString(DCM_SOPClassUID, UID_KeyObjectSelectionDocumentStorage);
    // Generate document uid
    ds->putAndInsertString(DCM_SOPInstanceUID, generate_uid().c_str());
    // Set document modality to key-object
    ds->putAndInsertString(DCM_Modality, "KO");
    // Set document study uid to the related instance study
    ds->putAndInsertString(DCM_StudyInstanceUID, instances[0].studyUID.c_str());
    // Generate document series uid
    ds->putAndInsertString(DCM_SeriesInstanceUID, generate_uid().c_str());
    // Set any series and instance numbers
    ds->putAndInsertString(DCM_SeriesNumber, "999");
    ds->putAndInsertString(DCM_InstanceNumber, "1");
    // Set any document datetime
    ds->putAndInsertString(DCM_ContentDate, "20260505");
    ds->putAndInsertString(DCM_ContentTime, "120000");


    // Concept name code sequence
    // TEMP Test annotation item

    // Create DICOM sequence
    DcmSequenceOfItems* conceptSeq = new DcmSequenceOfItems(DCM_ConceptNameCodeSequence);

    // Create sequence item
    DcmItem* conceptItem = new DcmItem();
    // Set sequence item code
    conceptItem->putAndInsertString(DCM_CodeValue, "113000");
    // Set code scheme to DICOM format
    conceptItem->putAndInsertString(DCM_CodingSchemeDesignator, "DCM");
    // Set code meaning
    conceptItem->putAndInsertString(DCM_CodeMeaning, "Of Interest");

    // Insert item into sequence
    conceptSeq->insert(conceptItem);
    // Insert sequence into datastructure
    ds->insert(conceptSeq, true);


    // Evidence sequence

    // Create new evidence sequence
    DcmSequenceOfItems* evidenceSeq = new DcmSequenceOfItems(DCM_CurrentRequestedProcedureEvidenceSequence);

    // Loop over studies
    for (const auto& studyPair : studies) {

        // Get study uid and group
        const std::string& studyUID = studyPair.first;
        const StudyGroup& study = studyPair.second;

        // Crate study dcm item
        DcmItem* studyItem = new DcmItem();
        // Set study item uid
        studyItem->putAndInsertString(DCM_StudyInstanceUID, studyUID.c_str());

        // Create sequence of study series
        DcmSequenceOfItems* seriesSeq = new DcmSequenceOfItems(DCM_ReferencedSeriesSequence);
        // Loop over series in the study
        for (const auto& seriesPair : study.seriesMap) {
            // Get series uid and group
            const std::string& seriesUID = seriesPair.first;
            const SeriesGroup& series = seriesPair.second;

            // Create series dcm item
            DcmItem* seriesItem = new DcmItem();
            // Set series item uid
            seriesItem->putAndInsertString(DCM_SeriesInstanceUID, seriesUID.c_str());

            // Create sequence of series instances
            DcmSequenceOfItems* sopSeq = new DcmSequenceOfItems(DCM_ReferencedSOPSequence);
            // Loop over instances in the series
            for (const auto& inst : series.instances) {
                // Crate instance dcm item
                DcmItem* sopItem = new DcmItem();
                // Set instance uid and instance class uid
                sopItem->putAndInsertString(DCM_ReferencedSOPClassUID, inst.sopClassUID.c_str());
                sopItem->putAndInsertString(DCM_ReferencedSOPInstanceUID, inst.sopInstanceUID.c_str());
                // Add instance to instance sequence
                sopSeq->insert(sopItem);
            }
            // Add instance sequence to series
            seriesItem->insert(sopSeq, true);
            // Add series to series sequence
            seriesSeq->insert(seriesItem);
        }
        // Add series sequence to study
        studyItem->insert(seriesSeq, true);
        // Add study to evidence sequence
        evidenceSeq->insert(studyItem);
    }
    // Add evidence sequence to dataset
    ds->insert(evidenceSeq, true);

    // Save KOS document
    
    // Save DICOM KOS file
    OFCondition status = file.saveFile(outputPath.c_str(), EXS_LittleEndianExplicit);

    if (!status.good()) {
        throw std::runtime_error(status.text());
    }
}