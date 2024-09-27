#include <iostream>
#include <ctime>
#include <memory>
#include <fstream>
#include <stdexcept>

#include "param.hpp"
#include "DataType.hpp"
#include "Intersection.hpp"
#include "LaneGroup.hpp"
#include "DataParser.hpp"
#include "TrafficSignalControl.hpp"
#include "nlohmann/json.hpp"

int main()
{

    // check today's date
    std::time_t currentTime = std::time(nullptr);
    std::tm localTime;

    if (localtime_s(&localTime, &currentTime) != 0)
    {
        std::cerr << "Failed to get locak time" << std::endl;
        return 1;
    }

    std::cout << 1900 + localTime.tm_year << std::endl;
    std::cout << 1 + localTime.tm_mon << std::endl;
    std::cout << localTime.tm_mday << std::endl;

    //----------------------------------------------------------------
    //---setting intr : YanpingZhshan---------------------------------
    nlohmann::json network;

    std::ifstream file_net(PATH_NETWORK);
    if (!file_net.is_open()) {
            throw std::runtime_error("Could not open file");
        }
        file_net >> network; // Read and parse JSON from the file

    auto intr_YanpingZhshan = std::make_unique<Intersection>(network[0]);


    //----------------------------------------------------------------
    //---setting TSC--------------------------------------------------
    
    //read sigset.json file
    nlohmann::json sigset;
    std::ifstream file_sigset(PATH_SIGSET);
        if (!file_sigset.is_open()) {
            throw std::runtime_error("Could not open sigset.json file");
        }
        file_sigset >> sigset;
    
    //read segmentation.json file
    nlohmann::json segmentation;
    std::ifstream file_seg(PATH_SEGMENTATION);
        if (!file_seg.is_open()) {
            throw std::runtime_error("Could not open segmentation.json file");
        }
        file_seg >> segmentation; // Read and parse JSON from the file
    
    //read phaseorder.json file
    nlohmann::json phaseorder;
    std::ifstream file_phase(PATH_PHASEORDER);
        if (!file_phase.is_open()) {
            throw std::runtime_error("Could not open phaseorder.json file");
        }
        file_phase >> phaseorder; // Read and parse JSON from the file

    auto tsc_YanpingZhshan = std::make_unique<TrafficSignalControl>(sigset,segmentation,phaseorder);

    //read data
    DataParser* parser = new DataParser();
    std::string filename = PATH_DATAFOLDER + intr_YanpingZhshan->intr_name+"2024-09-19.csv";
    std::cout<<filename<<std::endl;
    parser->parseCSV(filename);

    // std::vector<std::pair<std::string, std::string>> customPeriods = {
    //     {"15:00", "16:00"},
    //     {"13:00", "14:00"}
    //     // {"01:00", "02:00"},
    // };

    // std::cout<<
    std::vector<std::pair<std::string, std::string>> customPeriods;
    
     for (const auto& entry : tsc_YanpingZhshan->getsegmentationData()) {
        std::string begTime = entry["beg_time"];
        std::string endTime = entry["end_time"];
        
        customPeriods.push_back({begTime,endTime});
    }

    // Output the summed data.
    std::vector<TrafficData> summedDataList = parser->sumVehiclesByTimeRanges(customPeriods);
    for (const auto& data : summedDataList) {
        std::cout << "Time range: " << std::put_time(&data.DataStartTime, "%H:%M")
                  << " - " << std::put_time(&data.DataEndTime, "%H:%M ");
        std::cout << "Approach: " << data.Approach << ", Direction: " << data.Dir << std::endl;
        std::cout << "Big Cars: " << data.BigCar << ", Cars: " << data.Car
                  << ", Motorcycles: " << data.Motor << std::endl;
    }

    return 0;
}
