#pragma once

#include <vector>
#include <string>
#include <memory>
#include <iostream>
#include "DataType.hpp"
#include "nlohmann/json.hpp"
#include "param.hpp"
#include "LaneGroup.hpp"

// #include "Direction.hpp"

class Intersection {
public:
    Intersection(nlohmann::json itr);
    // Intersection(int numDirections);

    ~Intersection();

    void addLaneGroup(std::unique_ptr<LaneGroup> laneGroup);
    void printIntersectionInfo() const;

    // get  findSaturationFlowRate by number of LaneNumber
    // double findSaturationFlowRate(int laneNumber) const;
    
    // set Direction
    // void setDirection(int, const std::string& , int);
    
    // Set Lane
    // void setLane(int, int, int, double, TurnType);
    std::string intr_name;
private:
    // Direction** directions;  // the direction
    // int numDirections;       // num of directions
    // int numLaneGroup;
    
    
    std::vector<std::unique_ptr<LaneGroup>> laneGroups;
    nlohmann::json intr;
};