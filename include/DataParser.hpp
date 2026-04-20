#include <iostream>
#include <vector>
#include <string>
#include <ctime>
#include <sstream>
#include <fstream>
#include <iomanip>
#include <map>
#include <memory>
#include <algorithm> 


#include "DataType.hpp"
#include "LaneGroup.hpp"
#include "param.hpp"

// DataParser class to parse CSV data and sum vehicles by specified time ranges.
class DataParser {
    public:
        DataParser(std::tm date);

        // Function to parse the CSV file and load data.
        void parseCSV(const std::string& filePath);

        //Function to sum vehicles based on lanegroup with turn ratio

        // Function to sum vehicles based on multiple time ranges, Dir, and Approach.
        void sumVehiclesByTimeRanges(
            const std::vector<std::pair<std::string, std::string>>& timeRanges);
        
        // Function to sum vehicles based on multiple time ranges and lanegroup
        void sumVehiclesByTimeRangesBylanegroup(
            const std::vector<std::pair<std::string, std::string>>& timeRanges,
            std::vector<std::shared_ptr<LaneGroup>> lanegroups);
        

        void calcPHF_sumvehbytimebylg(); //calculates the Peak Hour Factor for each Time Period

        // Helper function to convert string to std::tm.
        // std::tm parseTime(const std::string& timeStr);
        // Function to retrieve all the parsed traffic data.
        const std::vector<TrafficData>& getdata_ori() const;
        const std::vector<TrafficData>& getsumvehbytime() const;
        const std::vector<TrafficData>& getsumvehbytimebylg() const;
        const std::tm& getfiledate();
    private:
        std::tm filedate;
        std::vector<TrafficData> data_ori;  // Vector to store parsed traffic data
        std::vector<TrafficData> sumvehbytime;
        std::vector<TrafficData> sumvehbytimebylg;


       
        
};