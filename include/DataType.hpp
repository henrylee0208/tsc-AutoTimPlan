#pragma once
#include <string>
#include <vector>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <fstream>

#include "nlohmann/json.hpp"
#include "param.hpp"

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

enum class LogMSG{
    INFO,
    ERR,
    WARNING
};

struct TrafficData {
    bool isVaild=true;
    std::tm DataStartTime ={};
    std::tm DataEndTime ={};
    long ABStartTime=0;
    long ABEndTime=0;
    std::string Approach ="";
    std::string lgname="";
    TurnType Dir = TurnType::N;
    double BigCar = 0;
    double Car = 0;
    double Motor = 0;
    double PHF = 1;
    double total_PCU=0;
    double sfr = 0;
    
};

struct TimmingPlan{

    int daygroup=-1;
    int seq_index=-1;
    std::string sigsetid="";
    std::string phaseorderid="";

    std::string planid=""; // for setting in controller
    std::tm DataStartTime ={};
    std::tm DataEndTime ={};

    nlohmann::json sig;
    nlohmann::json phorder;
    int num_phase=0;
    int cycle =0;
    int offset=0;
    int min_G = 0;
    int max_G = 0;
    std::vector<int> green;
    std::vector<int> yellow;
    std::vector<int> allred;
    std::vector<int> pedflash;
    std::vector<int> pedred;

    bool is_pedtimeincluded=PEDTIME_INCLUDED;
};

std::vector<TurnType> getTurnTypeLetters(TurnType type);
std::string turnTypeToString(std::vector<TurnType>);
std::string turnTypeToString(TurnType turnType);
TurnType stringToTurnType(std::string s);
bool isTurnTypeExists(std::vector<TurnType>, TurnType);
std::string dateToString(const std::tm& time);
std::tm parseTime(const std::string& timeStr);

std::string currentDateTime();
void writeLog(const std::string& message,LogMSG ltype);
std::string timeToString_hhmm(const std::tm& timeStruct);