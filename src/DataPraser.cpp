#include "DataParser.hpp"


// extract only the time part when get intput data.
std::string extractTime(const std::string& dateTimeStr) {
    std::stringstream ss(dateTimeStr);
    std::string datePart, timePart;

    // Split the dateTimeStr by space
    std::getline(ss, datePart, ' ');  // Get the date part
    std::getline(ss, timePart, ' ');  // Get the time part

    return timePart;  // Return the time part
}

// Adds a new TrafficData entry to the data vector.
void DataParser::addData(const TrafficData& newData) {
    data.push_back(newData);
}

// Returns all the parsed traffic data stored in the class.
const std::vector<TrafficData>& DataParser::getAllData() const {
    return data;
}

// Helper function to parse a time string into std::tm format (time without date).
std::tm DataParser::parseTime(const std::string& timeStr) {
    std::tm time = {};
    std::istringstream ss(timeStr);
    ss >> std::get_time(&time, "%H:%M");
    if (ss.fail()) {
        std::cerr << "Failed to parse time: " << timeStr << std::endl;
    }
    return time;
}

// Parses the CSV file and loads data into the parser.
void DataParser::parseCSV(const std::string& filePath) {
    std::ifstream file(filePath);
    if (!file.is_open()) {
        std::cerr << "Could not open file: " << filePath << std::endl;
        return;
    }
    
    std::string line;
    
    // Skip the header line of the CSV file.
    std::getline(file, line);
    
    // Read each line from the CSV.
    while (std::getline(file, line)) {
        std::stringstream ss(line);
        TrafficData trafficData;

        // Parse the CSV columns and convert time to std::tm format.
        std::string dateStartTime, dateEndTime;
        std::getline(ss, dateStartTime, ',');
        trafficData.DataStartTime = parseTime(extractTime(dateStartTime));  // Only pass the time part.
        std::getline(ss, dateEndTime, ',');
        trafficData.DataEndTime = parseTime(extractTime(dateEndTime));  // Only pass the time part.
        ss >> trafficData.ABStartTime;
        ss.ignore(1);
        ss >> trafficData.ABEndTime;
        ss.ignore(1);
        std::getline(ss, trafficData.Approach, ',');
        std::getline(ss, trafficData.Dir, ',');
        ss >> trafficData.BigCar;
        ss.ignore(1);
        ss >> trafficData.Car;
        ss.ignore(1);
        ss >> trafficData.Motor;

        // Add the parsed data to the parser.
        addData(trafficData);
    }
    file.close();
}
// Sums the vehicle counts for each time range and for each unique Dir and Approach combination using a map.
// Sums the vehicle counts for each time range and for each unique Dir and Approach combination using a map.
std::vector<TrafficData> DataParser::sumVehiclesByTimeRanges(
    const std::vector<std::pair<std::string, std::string>>& timeRanges) {

    std::vector<TrafficData> summedDataList;

    std::vector<TrafficData> tmp_data = data;

    // Iterate through each time range.
    for (const auto& timeRange : timeRanges) {
        std::tm startTime = parseTime(timeRange.first);
        std::tm endTime = parseTime(timeRange.second);

        int rangeStartT = startTime.tm_hour*60+startTime.tm_min;
        int rangeEndT = endTime.tm_hour*60+endTime.tm_min;

        // Create a map to store the summed results for each unique Dir and Approach combination.
        std::map<std::pair<std::string, std::string>, TrafficData> dirApproachMap;

        int car=0;
        int bigcar=0;
        int motor=0;
        int data_cnt=0;

        // Sum vehicle counts for each unique Dir and Approach.

        // for (const auto& entry : tmp_data) {
        for (auto entry = tmp_data.begin(); entry != tmp_data.end(); ) {
            
            int dataTime = entry->DataStartTime.tm_hour*60+entry->DataStartTime.tm_min;
            // std::cout<<entry.DataStartTime.tm_hour<<entry.DataStartTime.tm_min<<std::endl;     
            // Check if the entry is within the specified time range
            if (dataTime >= rangeStartT && dataTime < rangeEndT) {
                // Key for the map: a pair of Dir and Approach
                std::pair<std::string, std::string> dirApproachKey = {entry->Dir, entry->Approach};

                // If the combination does not exist in the map, initialize it.
                if (dirApproachMap.find(dirApproachKey) == dirApproachMap.end()) {
                    TrafficData summedData;
                    summedData.DataStartTime = startTime;
                    summedData.DataEndTime = endTime;
                    summedData.ABStartTime = 0;
                    summedData.ABEndTime = 0;
                    summedData.Approach = entry->Approach;
                    summedData.Dir = entry->Dir;
                    summedData.BigCar = 0;
                    summedData.Car = 0;
                    summedData.Motor = 0;
                    dirApproachMap[dirApproachKey] = summedData;
                }

                // Add the current entry's vehicle counts to the corresponding Dir and Approach.
                dirApproachMap[dirApproachKey].BigCar += entry->BigCar;
                dirApproachMap[dirApproachKey].Car += entry->Car;
                dirApproachMap[dirApproachKey].Motor += entry->Motor;

                car+=entry->Car;
                bigcar+=entry->BigCar;
                motor+=entry->Motor;

                entry = tmp_data.erase(entry);
                
            }
            else{
                ++entry; 
            }

            data_cnt++;
        }
        std::cout<<startTime.tm_hour<<":"<<startTime.tm_min<<"--"<<endTime.tm_hour<<":"<<endTime.tm_min<<" "<<bigcar<<"-"<<car<<"-"<<motor<<"-"<<data_cnt<<std::endl;

        

        // Add the results from the map to the summed data list.
        for (const auto& entry : dirApproachMap) {
            summedDataList.push_back(entry.second);
        }
    }

    tmp_data.clear(); 

    return summedDataList;
}

