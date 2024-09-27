#pragma once

#include <string>
#include <fstream>
#include <iostream>

#include "nlohmann/json.hpp"

class TrafficSignalControl{
    public:
        TrafficSignalControl(nlohmann::json sig,nlohmann::json seg,nlohmann::json phase);
        ~TrafficSignalControl();
        nlohmann::json getsigsetData() const;
        nlohmann::json getphaseordeerData() const;
        nlohmann::json getsegmentationData() const;


    //     std::optional<json> findBySigset(const std::string& sigsetNum) const;
    
    private:
        nlohmann::json sigset;
        nlohmann::json phaseorder;
        nlohmann::json segmentation;

};