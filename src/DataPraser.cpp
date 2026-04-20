#include "DataParser.hpp"


// extract only the time part when get intput data.
// std::string extractTime(const std::string& dateTimeStr) {
//     std::stringstream ss(dateTimeStr);
//     std::string datePart, timePart;

//     // Split the dateTimeStr by space
//     std::getline(ss, datePart, ' ');  // Get the date part
//     std::getline(ss, timePart, ' ');  // Get the time part

//     return timePart;  // Return the time part
// }
DataParser::DataParser(std::tm date): filedate(date){

}


// Parses the CSV file and loads data into the parser.
void DataParser::parseCSV(const std::string& filePath) {

    data_ori.clear();
    std::ifstream file(filePath);
    if (!file.is_open()) {
        std::string slog="Could not open file:" + filePath; 
        writeLog(slog,LogMSG::ERR);
        // std::cerr << "Could not open file: " << filePath << std::endl;
        return;
    }
    
    std::string line;
    
    // Skip the header line of the CSV file.
    std::getline(file, line);
    
    // Read each line from the CSV.
    while (std::getline(file, line)) {
        std::stringstream ss(line);


        TrafficData trafficData;
        std::tm tm_day={};
        // Parse the CSV columns and convert time to std::tm format.
        std::string dateStartTime, dateEndTime;

        std::getline(ss, dateStartTime, ',');
        // trafficData.DataStartTime = parseTime(extractTime(dateStartTime));  // Only pass the time part.
        std::istringstream ss_day_s(dateStartTime);
        // ss_day_s >> std::get_time(&tm_day, "%Y/%m/%d %H:%M");
        ss_day_s >> std::get_time(&tm_day, "%Y-%m-%d %H:%M:%S");
        trafficData.DataStartTime =tm_day;
        if(tm_day.tm_mday != filedate.tm_mday || tm_day.tm_mon != filedate.tm_mon) trafficData.isVaild = false;

        std::getline(ss, dateEndTime, ',');
        // trafficData.DataEndTime = parseTime(extractTime(dateEndTime));  // Only pass the time part.
        std::istringstream ss_day_e(dateEndTime);
        // ss_day_e >> std::get_time(&tm_day, "%Y/%m/%d %H:%M");
        ss_day_e >> std::get_time(&tm_day, "%Y-%m-%d %H:%M:%S");
        trafficData.DataEndTime =tm_day;
        // if(tm_day.tm_mday != filedate.tm_mday || tm_day.tm_mon != filedate.tm_mon) trafficData.isVaild = false;

        ss >> trafficData.ABStartTime;
        ss.ignore(1);
        ss >> trafficData.ABEndTime;
        ss.ignore(1);
        std::getline(ss, trafficData.Approach, ',');

        // Dir transfer string  to Turntype
        std::string dir;
        std::getline(ss, dir, ',');
        trafficData.Dir=stringToTurnType(dir);

        ss >> trafficData.BigCar;
        ss.ignore(1);
        ss >> trafficData.Car;
        ss.ignore(1);
        ss >> trafficData.Motor;

        trafficData.total_PCU=trafficData.BigCar*PCU_BIGCAR+trafficData.Car*PCU_CAR+trafficData.Motor*PCU_MOTOR;

        // Add the parsed data to the parser.
        if (trafficData.isVaild ==true) this->data_ori.push_back(trafficData);
    }
    file.close();
}
// Sums the vehicle counts for each time range and for each unique Dir and Approach combination using a map.
// Sums the vehicle counts for each time range and for each unique Dir and Approach combination using a map.
void DataParser::sumVehiclesByTimeRanges(
    const std::vector<std::pair<std::string, std::string>>& timeRanges) {

    // std::vector<TrafficData> summedDataList;
    sumvehbytime.clear();

    std::vector<TrafficData> tmp_data = data_ori;

    // Iterate through each time range.
    for (const auto& timeRange : timeRanges) {
        std::tm startTime = parseTime(timeRange.first);
        std::tm endTime = parseTime(timeRange.second);

        int rangeStartT = startTime.tm_hour*MINOFHOUR+startTime.tm_min;
        int rangeEndT = endTime.tm_hour*MINOFHOUR+endTime.tm_min;


        // if the 'rangeEndT' time period is 0:00 set as 1440
        if (rangeEndT==0){
            rangeEndT = MINOFDAY;//24*60 means next day
        }

        // Create a map to store the summed results for each unique Dir and Approach combination.
        std::map<std::pair<TurnType,std::string>, TrafficData> dirApproachMap;

        // float car=0;
        // float bigcar=0;
        // float motor=0;
        // int data_cnt=0;

        // Sum vehicle counts for each unique Dir and Approach.

        for (const auto& entry : tmp_data) {
            
            int dataTime = entry.DataStartTime.tm_hour*SUNDAYINDEX+entry.DataStartTime.tm_min;
            // std::cout<<entry.DataStartTime.tm_hour<<entry.DataStartTime.tm_min<<std::endl;     
            // Check if the entry is within the specified time range
            if (dataTime >= rangeStartT && dataTime < rangeEndT) {
                // Key for the map: a pair of Dir and Approach
                std::pair<TurnType, std::string> dirApproachKey = {entry.Dir, entry.Approach};

                // If the combination does not exist in the map, initialize it.
                if (dirApproachMap.find(dirApproachKey) == dirApproachMap.end()) {
                    TrafficData summedData;
                    summedData.DataStartTime = startTime;
                    summedData.DataEndTime = endTime;
                    summedData.Approach = entry.Approach;
                    summedData.Dir = entry.Dir;
                    dirApproachMap[dirApproachKey] = summedData;
                }

                // Add the current entry's vehicle counts to the corresponding Dir and Approach.
                dirApproachMap[dirApproachKey].BigCar += entry.BigCar;
                dirApproachMap[dirApproachKey].Car += entry.Car;
                dirApproachMap[dirApproachKey].Motor += entry.Motor;

                // car+=(float)entry.Car;
                // bigcar+=(float)entry.BigCar;
                // motor+=(float)entry.Motor;

                
            }

            // data_cnt++;
        }
        // std::cout<<startTime.tm_hour<<":"<<startTime.tm_min<<"--"<<endTime.tm_hour<<":"<<endTime.tm_min<<" "<<bigcar<<"-"<<car<<"-"<<motor<<"-"<<data_cnt<<std::endl;

        for (auto& entry : dirApproachMap) {
            entry.second.total_PCU = entry.second.BigCar*PCU_BIGCAR+entry.second.Car*PCU_CAR+entry.second.Motor*PCU_MOTOR;
        }

        // Add the results from the map to the summed data list.
        for (const auto& entry : dirApproachMap) {
            sumvehbytime.push_back(entry.second);
        }
    }

    tmp_data.clear(); 
}

void DataParser::sumVehiclesByTimeRangesBylanegroup(
    const std::vector<std::pair<std::string, std::string>>& timeRanges,
    std::vector<std::shared_ptr<LaneGroup>> lanegroups){

    //clear data sumvehbytimebylg
    sumvehbytimebylg.clear();

    //copy data
    std::vector<TrafficData> tmp_data = data_ori;


    for (const auto& timeRange : timeRanges) {
        std::tm startTime = parseTime(timeRange.first);
        std::tm endTime = parseTime(timeRange.second);

        int rangeStartT = startTime.tm_hour*MINOFHOUR+startTime.tm_min;
        int rangeEndT = endTime.tm_hour*MINOFHOUR+endTime.tm_min;


        // if the 'rangeEndT' time period is 0:00 set as 1440
        if (rangeEndT==0){
            rangeEndT = MINOFDAY;//24*60 means next day
        }
        // std::cout<<startTime.tm_hour<<":"<<startTime.tm_min<<"--"<<endTime.tm_hour<<":"<<endTime.tm_min<<std::endl;
        
        // Create a map to store the summed results for each unique Dir and Approach combination.
        std::map<std::pair<std::string,std::string>, TrafficData> dirApproachMap;

        //create all lanegroups TrafficData
        for (const auto& lg : lanegroups){

            std::string allturn = turnTypeToString(lg->getlgturntype());
            std::pair<std::string, std::string> dirApproachKey = {allturn, lg->getdApproachName()};

            TrafficData summedData;
            summedData.DataStartTime = startTime;
            summedData.DataEndTime = endTime;
            summedData.Approach = lg->getdApproachName();
            summedData.lgname = lg->getlgName();
            summedData.Dir = stringToTurnType(allturn);
            summedData.sfr = lg->getsaturationflowrate();
            dirApproachMap[dirApproachKey] = summedData;
        }


        //add data  if data is in the time period range and also find its lanegroup
        for (const auto& entry : tmp_data) {
            int dataTime = entry.DataStartTime.tm_hour*MINOFHOUR+entry.DataStartTime.tm_min;
            std::string s_dir = turnTypeToString(entry.Dir);

            if (dataTime >= rangeStartT && dataTime < rangeEndT) {  
                for (const auto& lg : lanegroups){      
                    if(isTurnTypeExists(lg->getlgturntype(),entry.Dir)&& lg->getdApproachName()==entry.Approach){
  
                        std::string s_lg_dir=turnTypeToString(lg->getlgturntype());
                        std::pair<std::string, std::string> dirApproachKey = {s_lg_dir, entry.Approach};
                        dirApproachMap[dirApproachKey].BigCar += entry.BigCar;
                        dirApproachMap[dirApproachKey].Car += entry.Car;
                        dirApproachMap[dirApproachKey].Motor += entry.Motor;
                    }
                }
                

            }
        } // end all data

        // calc PCU
        for (auto& entry : dirApproachMap) {
            entry.second.total_PCU = entry.second.BigCar*PCU_BIGCAR+entry.second.Car*PCU_CAR+entry.second.Motor*PCU_MOTOR;
        }
        
        //push data to sumvehbytimebylg
        for (const auto& entry : dirApproachMap) {
            sumvehbytimebylg.push_back(entry.second);
        }

        // for (const auto& entry : dirApproachMap){
        //     std::cout<<entry.first.second<<"-"<<entry.first.first<<":"<<entry.second.BigCar<<"-"<<entry.second.Car<<"-"<<entry.second.Motor<<std::endl;
        // }
        // std::cout<<"--------------------------------"<<std::endl;
    }

    

    tmp_data.clear(); 
}

void DataParser:: calcPHF_sumvehbytimebylg(){

    if(FIXED_PHF){
        for (auto& sumdata : sumvehbytimebylg){
            // std::cout<<sumdata.DataStartTime.tm_hour<<":"<<sumdata.DataStartTime.tm_min<<std::endl;
            sumdata.PHF = PHF_VALUE;
        }
    }
    else{
        // tmp not to do this
    }
}



// Returns all the parsed traffic data stored in the class.
const std::vector<TrafficData>& DataParser::getdata_ori() const {
    return data_ori;
}

// Returns all the parsed traffic data stored in the class.
const std::vector<TrafficData>& DataParser::getsumvehbytime() const {
    return sumvehbytime;
}

// Returns all the parsed traffic data stored in the class.
const std::vector<TrafficData>& DataParser::getsumvehbytimebylg() const {
    return sumvehbytimebylg;
}

const std::tm& DataParser::getfiledate(){
    return filedate;
}