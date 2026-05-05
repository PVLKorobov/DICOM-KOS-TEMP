#include <stdexcept>

#include "database.h"


Database::Database(const std::string& path) {
    if (sqlite3_open(path.c_str(), &db)) {
        throw std::runtime_error("Cannot open database");
    }
}

Database::~Database() {
    sqlite3_close(db);
}

void Database::init() {

    const char* sql1 =
        "CREATE TABLE IF NOT EXISTS instances ("
        "sop_instance_uid TEXT PRIMARY KEY,"
        "series_instance_uid TEXT,"
        "study_instance_uid TEXT,"
        "sop_class_uid TEXT,"
        "file_path TEXT);";

    const char* sql2 =
        "CREATE TABLE IF NOT EXISTS selected_instances ("
        "sop_instance_uid TEXT PRIMARY KEY);";

    sqlite3_exec(db, sql1, nullptr, nullptr, nullptr);
    sqlite3_exec(db, sql2, nullptr, nullptr, nullptr);
}

void Database::insert_instance(const Instance& inst) {

    std::string sql =
        "INSERT OR REPLACE INTO instances VALUES ('" +
        inst.sopInstanceUID + "','" +
        inst.seriesUID + "','" +
        inst.studyUID + "','" +
        inst.sopClassUID + "','" +
        inst.filePath + "');";

    sqlite3_exec(db, sql.c_str(), nullptr, nullptr, nullptr);
}

void Database::select_instance(const std::string& sopInstanceUID) {

    std::string sql =
        "INSERT OR REPLACE INTO selected_instances VALUES ('" +
        sopInstanceUID + "');";

    sqlite3_exec(db, sql.c_str(), nullptr, nullptr, nullptr);
}

void Database::unselect_instance(const std::string& sopInstanceUID) {

    std::string sql =
        "DELETE FROM selected_instances WHERE sop_instance_uid='" +
        sopInstanceUID + "';";

    sqlite3_exec(db, sql.c_str(), nullptr, nullptr, nullptr);
}

std::vector<Instance> Database::get_all_instances() {

    std::vector<Instance> result;

    const char* sql =
        "SELECT sop_instance_uid, series_instance_uid, study_instance_uid, sop_class_uid FROM instances;";

    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        Instance inst;

        inst.sopInstanceUID = (const char*)sqlite3_column_text(stmt, 0);
        inst.seriesUID = (const char*)sqlite3_column_text(stmt, 1);
        inst.studyUID = (const char*)sqlite3_column_text(stmt, 2);
        inst.sopClassUID = (const char*)sqlite3_column_text(stmt, 3);

        result.push_back(inst);
    }

    sqlite3_finalize(stmt);
    return result;
}

std::vector<Instance> Database::get_selected_instances() {

    std::vector<Instance> result;

    const char* sql =
        "SELECT "
        "i.study_instance_uid, "
        "i.series_instance_uid, "
        "i.sop_instance_uid, "
        "i.sop_class_uid "
        "FROM instances i "
        "JOIN selected_instances s "
        "ON i.sop_instance_uid = s.sop_instance_uid;";

    sqlite3_stmt* stmt;
    sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);

    while (sqlite3_step(stmt) == SQLITE_ROW) {

        Instance inst;

        inst.studyUID = (const char*)sqlite3_column_text(stmt, 0);
        inst.seriesUID = (const char*)sqlite3_column_text(stmt, 1);
        inst.sopInstanceUID = (const char*)sqlite3_column_text(stmt, 2);
        inst.sopClassUID = (const char*)sqlite3_column_text(stmt, 3);

        result.push_back(inst);
    }

    sqlite3_finalize(stmt);
    return result;
}