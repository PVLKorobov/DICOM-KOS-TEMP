#pragma once
#include <sqlite3.h>
#include <string>
#include <vector>

#include "dicom.h"


class Database {
public:
	Database(const std::string& path);
	~Database();
	void init();
	void insert_instance(const DicomMetadata& record);
	std::vector<DicomMetadata> get_all_instances();
	
private:
	sqlite3* db;
	
	void execute(const std::string query);
};