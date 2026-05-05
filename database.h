#pragma once
#include <vector>
#include <string>
#include <sqlite3.h>

#include "models.h"


class Database {
public:
    /// <summary>
    /// Class constrctor. Opens database session
    /// </summary>
    /// <param name="path">SQLite database file path</param>
    Database(const std::string& path);
    /// <summary>
    /// Class destructor. Closes database session
    /// </summary>
    ~Database();

    /// <summary>
    /// Creates database tables
    /// </summary>
    void init();
    /// <summary>
    /// Adds DICOM instance to DB
    /// </summary>
    /// <param name="inst">DICOM instance object</param>
    void insert_instance(const Instance& inst);
    
    /// <summary>
    /// 
    /// </summary>
    /// <returns></returns>
    std::vector<Instance> get_all_instances();
    std::vector<Instance> get_selected_instances();

    /// <summary>
    /// Select instance
    /// </summary>
    /// <param name="sopInstanceUID">Instance uid</param>
    void select_instance(const std::string& sopInstanceUID);
    /// <summary>
    /// Deselect instance
    /// </summary>
    /// <param name="sopInstanceUID">Instance uid</param>
    void unselect_instance(const std::string& sopInstanceUID);

private:
    sqlite3* db;
};