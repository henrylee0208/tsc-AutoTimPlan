#pragma once

#include <string>
#include <fstream>
#include <iostream>
#include <algorithm>
#include <sstream>

#include "nlohmann/json.hpp"
#include "DataType.hpp"
#include "param.hpp"

class TrafficSignalControl{
    public:
        // TrafficSignalControl(nlohmann::json sig,nlohmann::json seg,nlohmann::json phase,std::tm date);
        TrafficSignalControl(std::tm date);
        ~TrafficSignalControl();

        void processTrafficData(const std::vector<TrafficData>& dataVec);
        void createTimingPlan();

        void calc_timing_plan();
        void calc_greenratio(TimmingPlan&);
        void set_Ped_Y_ARtime(TimmingPlan&);

        void printTimingPlan() const;
        void outputTimingPlantoCSV()const;
        void outputTimingPlantoJSON(std::string intr_name)const;


        std::string getphaseorderbysigset(std::string sigid);
        nlohmann::json getphaseorderbyphid(std::string phid);
        nlohmann::json getsigsetbysigid(std::string sigid);
        
        nlohmann::json getsigsetData() const;
        nlohmann::json getphaseordeerData() const;
        nlohmann::json getsegmentationData() const;

        const std::vector<TrafficData>& getweightedvehbytimebylg() const;
        std::vector<TimmingPlan>& gettimingplan();
        const std::tm& getfiledate();




    //     std::optional<json> findBySigset(const std::string& sigsetNum) const;
    
    private:
        std::tm date;
        int daygroup=1;
        nlohmann::json sigset;
        nlohmann::json phaseorder;
        nlohmann::json segmentation;


        nlohmann::json output5f16_default;
        nlohmann::json output5f15_default;

        double weightedveh=1.0;
        std::vector<TrafficData> weightedvehbytimebylg;

        std::vector<TimmingPlan> timingplan;
        



};