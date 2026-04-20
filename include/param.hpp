#pragma once

#define MINOFDAY 1440
#define MINOFHOUR 60
#define CHARBUFFERSIZE 80
#define SUNDAYINDEX 7

#define PATH_DATAFOLDER "../data/"
#define PATH_SIGSET "../config/sigset.json"
#define PATH_PHASEORDER "../config/phaseorder.json"
#define PATH_SEGMENTATION "../config/segmentation.json"
#define PATH_NETWORK "../config/network.json"
#define PATH_5F15DEFAULT "../config/5f15_default.json"
#define PATH_5F16DEFAULT "../config/5f16_default.json"
#define PATH_LOGFILE "../logfile.txt"
#define PATH_OUTPUTFOLDER "../output/"
#define PATH_OUTPUT_TIMINGPLAN_CSV "_TimingPlan.csv"
#define PATH_OUTPUT_TIMINGPLAN_JSON "_TimingPlan.json"

#define FIXED_TIMESEGMENTATION true
#define FIXED_CYCLE true
#define FIXED_PHF true


#define PCU_CAR 1
#define PCU_MOTOR 0.3
#define PCU_BIGCAR 1.5

#define PHF_MAX 1.0
#define PHF_MIN 0.85
#define PHF_VALUE 1.0

#define SETDAYAFTERTODAY 1 // 0 means today in localtime.
#define DAYSOFDATA 4
#define DAYBACKWARD 7
#define DATADISCOUNT 0.9
#define SIGSETID_BEG 21
#define SIGSETID_END 30
#define PEDTIME_INCLUDED true








