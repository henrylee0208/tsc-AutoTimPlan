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
        writeLog("Failed to get local time",LogMSG::ERR);
        return 1;
    }
    std::tm tm_today = localTime;

    tm_today.tm_year = 2024 - 1900;  
    tm_today.tm_mon  = 10 - 1; 
    tm_today.tm_mday = 15;
    

    tm_today.tm_mday+=SETDAYAFTERTODAY;
    std::mktime(&tm_today);
    std::string s_start="SettingDate:"+std::to_string(1 + tm_today.tm_mon )+"/"+ std::to_string(tm_today.tm_mday);
    writeLog(s_start,LogMSG::INFO);

    //----------------------------------------------------------------
    //---setting intr : YanpingZhshan---------------------------------
    // nlohmann::json network;

    // std::ifstream file_net(PATH_NETWORK);
    // if (!file_net.is_open()) {
    //         throw std::runtime_error("Could not open file");
    //     }
    //     file_net >> network; // Read and parse JSON from the file

    // auto intr_YanpingZhshan = std::make_unique<Intersection>(network[0]);
    auto intr_YanpingZhshan = std::make_unique<Intersection>();
    writeLog("Network Setting Done!",LogMSG::INFO);

    //----------------------------------------------------------------
    //---setting TSC--------------------------------------------------
    
    // //read sigset.json file
    // nlohmann::json sigset;
    // std::ifstream file_sigset(PATH_SIGSET);
    //     if (!file_sigset.is_open()) {
    //         throw std::runtime_error("Could not open sigset.json file");
    //     }
    //     file_sigset >> sigset;

    // //read segmentation.json file
    // nlohmann::json segmentation;
    // std::ifstream file_seg(PATH_SEGMENTATION);
    //     if (!file_seg.is_open()) {
    //         throw std::runtime_error("Could not open segmentation.json file");
    //     }
    //     file_seg >> segmentation; // Read and parse JSON from the file
    

    // //read phaseorder.json file
    // nlohmann::json phaseorder;
    // std::ifstream file_phase(PATH_PHASEORDER);
    //     if (!file_phase.is_open()) {
    //         throw std::runtime_error("Could not open phaseorder.json file");
    //     }
    //     file_phase >> phaseorder; // Read and parse JSON from the file

    // auto tsc_YanpingZhshan = std::make_unique<TrafficSignalControl>(sigset,segmentation,phaseorder,tm_today);
    auto tsc_YanpingZhshan = std::make_unique<TrafficSignalControl>(tm_today);
    writeLog("TSC Setting Done!",LogMSG::INFO);

    //Create and read data from csv
    std::vector<std::unique_ptr<DataParser>> parser; //save the input data
    for (int i=0;i<DAYSOFDATA;i++){
        int backdate = (i+1)*DAYBACKWARD;
        std::tm tm_filedate = tm_today;
        tm_filedate.tm_mday -= backdate;
        std::mktime(&tm_filedate);

        std::string filedate=dateToString(tm_filedate);
        // std::cout<<filedate<<std::endl;
        std::string filename = PATH_DATAFOLDER + intr_YanpingZhshan->intr_name+"_"+filedate+".csv";
        // std::cout<<"Checking filename:"<<filename<<std::endl;

        std::ifstream file(filename);

        if (file) {
            // std::cerr << "File exists: " << filename << std::endl;
            parser.push_back(std::make_unique<DataParser>(tm_filedate));
            parser.back()->parseCSV(filename);

        }
        else{
            std::string log = "File not exists: "+filename;
            writeLog(log,LogMSG::WARNING);
        }
    }
    if(parser.empty()) {
        writeLog("Data is empty!",LogMSG::ERR);
        exit(1);
        }
    
    // find the timing segmentation of the daygroup
    std::vector<std::pair<std::string, std::string>> customPeriods;
    
    for (const auto& entry : tsc_YanpingZhshan->getsegmentationData()) {

        //find the weekday 
        int weekday = tm_today.tm_wday;
        if (weekday ==0) weekday=SUNDAYINDEX; //setting Sunday daygroup from 0 to 7
        if(entry["daygroup"]!=weekday) continue;

        std::string begTime = entry["beg_time"];
        std::string endTime = entry["end_time"];
        customPeriods.push_back({begTime,endTime});
    }
    

    for (auto& date : parser) {
        date->sumVehiclesByTimeRangesBylanegroup(customPeriods,intr_YanpingZhshan->getLaneGroups());
        // date->sumVehiclesByTimeRanges(customPeriods);
        date->calcPHF_sumvehbytimebylg();
    }
    
    // for (auto date = &parser.rbegin(); date != &parser.rend(); ++date){
    for (auto& date : parser) {
        // std::cout<<date->getfiledate().tm_mon+1<<" "<<date->getfiledate().tm_mday<<" "<<date->getdata_ori().size()<<std::endl;
        tsc_YanpingZhshan->processTrafficData(date->getsumvehbytimebylg());
    }

    tsc_YanpingZhshan->calc_timing_plan();
    // tsc_YanpingZhshan->printTimingPlan();
    tsc_YanpingZhshan->outputTimingPlantoCSV();
    tsc_YanpingZhshan->outputTimingPlantoJSON(intr_YanpingZhshan->intr_name);

    writeLog("Done!",LogMSG::INFO);
    return 0;
}
