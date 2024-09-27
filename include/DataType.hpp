#pragma once
#include <string>
#include <ctime>
enum class TurnType {
    L,
    T,
    R,
    LT,
    TR,
    LR,
    LTR,
    N
};

struct TrafficData {
    std::tm DataStartTime;
    std::tm DataEndTime;
    long ABStartTime;
    long ABEndTime;
    std::string Approach;
    std::string Dir;
    int BigCar;
    int Car;
    int Motor;
};
const char* turnTypeToString(TurnType turnType);
TurnType stringToTurnType(std::string s);