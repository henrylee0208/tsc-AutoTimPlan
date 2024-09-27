#include <iostream>
#include <vector>
#include <string>
#include <ctime>
#include <sstream>
#include <fstream>
#include <iomanip>
#include <map>

#include "DataType.hpp"

// DataParser class to parse CSV data and sum vehicles by specified time ranges.
class DataParser {
    public:
        // Function to add traffic data to the vector.
        void addData(const TrafficData& newData);

        // Function to retrieve all the parsed traffic data.
        const std::vector<TrafficData>& getAllData() const;

        // Function to parse the CSV file and load data.
        void parseCSV(const std::string& filePath);

        // Function to sum vehicles based on multiple time ranges, Dir, and Approach.
        std::vector<TrafficData> sumVehiclesByTimeRanges(
            const std::vector<std::pair<std::string, std::string>>& timeRanges);

    private:
        std::vector<TrafficData> data;  // Vector to store parsed traffic data.

        // Helper function to convert string to std::tm.
        std::tm parseTime(const std::string& timeStr);
};