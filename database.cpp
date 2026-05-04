#include <iostream>
#include <stdexcept>

#include "database.h"


/// <summary>
/// Database class contructor.
/// </summary>
/// <param name="path"></param>
Database::Database(const std::string& path) {
	// Create database connection
	int requestRes = sqlite3_open(path.c_str(), &db);
	if (requestRes != SQLITE_OK) {
		throw std::runtime_error("Cannot open database.");
	}
}

/// <summary>
/// Databse class destructor.
/// </summary>
Database::~Database() {
	if (db) {
		// Close database connection and free up the variable
		sqlite3_close(db);
	}
}

/// <summary>
/// Executes SQL queries.
/// </summary>
/// <param name="query"></param>
void Database::execute(const std::string query) {
	char* errMsg = nullptr;
	int resultCode = sqlite3_exec(db, query.c_str(), nullptr, nullptr, &errMsg);
	if (resultCode != SQLITE_OK) {
		std::cerr << "SQL Error: " << errMsg << std::endl;
		sqlite3_free(errMsg);
	}
}

/// <summary>
/// Creates image table in the database.
/// </summary>
void Database::init() {
	std::string query = R"(
	CREATE TABLE IF NOT EXISTS instances(
		id INTEGER PRIMARY KEY AUTOINCREMENT,
		study_uid TEXT,
		series_uid TEXT,
		sop_instance_uid TEXT,
		sop_class_uid TEXT
		);
	)";

	execute(query);
}

/// <summary>
/// Adds row to database image table.
/// </summary>
/// <param name="record"></param>
void Database::insert_instance(const DicomMetadata& record) {
	// SQL query without values
	const char* query = R"(
	INSERT OR IGNORE INTO instances
	(study_uid, series_uid, sop_instance_uid, sop_class_uid)
	VALUES (?, ?, ?, ?);
	)";

	// Create new sqlite request
	sqlite3_stmt* stmt;
	sqlite3_prepare_v2(db, query, -1, &stmt, nullptr);
	// Replace "?" with a value
	// - sqlite request
	// - replacable parameter position
	// - the value
	// - value string length (-1 for dynamic)
	// - copy value flag ?
	sqlite3_bind_text(stmt, 1, record.studyUID.c_str(), -1, SQLITE_TRANSIENT);
	sqlite3_bind_text(stmt, 2, record.seriesUID.c_str(), -1, SQLITE_TRANSIENT);
	sqlite3_bind_text(stmt, 3, record.sopInstanceUID.c_str(), -1, SQLITE_TRANSIENT);
	sqlite3_bind_text(stmt, 4, record.studyUID.c_str(), -1, SQLITE_TRANSIENT);

	// Execute request
	int resultCode = sqlite3_step(stmt);
	if (resultCode != SQLITE_DONE) {
		std::cerr << "Insert error: " << sqlite3_errmsg(db) << std::endl;
	}

	// Free up request object
	sqlite3_finalize(stmt);
}

/// <summary>
/// Gets all rows from images table
/// </summary>
/// <returns></returns>
std::vector<DicomMetadata> Database::get_all_instances() {
	std::vector<DicomMetadata> res;

	const char* query = R"(
	SELECT study_uid, series_uid, sop_instance_uid, sop_class_uid FROM instances;
	)";

	// Create new sqlite request
	sqlite3_stmt* stmt;
	sqlite3_prepare_v2(db, query, -1, &stmt, nullptr);

	while (sqlite3_step(stmt) == SQLITE_ROW) {
		DicomMetadata record;
		// Get uid text from column
		// - sqlite request
		// - column index
		record.studyUID = (const char*)sqlite3_column_text(stmt, 0);
		record.seriesUID = (const char*)sqlite3_column_text(stmt, 1);
		record.sopInstanceUID = (const char*)sqlite3_column_text(stmt, 2);
		record.sopClassUID = (const char*)sqlite3_column_text(stmt, 3);

		res.push_back(record);
	}

	sqlite3_finalize(stmt);

	return res;
}