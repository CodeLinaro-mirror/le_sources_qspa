/*
 * Copyright (c) 2024 Qualcomm Innovation Center, Inc. All rights reserved.
 * SPDX-License-Identifier: BSD-3-Clause-Clear
*/

#include <stdio.h>
#include <iostream>
#include <string>
#include <vector>

using namespace std;
struct PartInfo {
std::string part;
std::vector<int> subpart_data;
};

#define CPU_INFO_PATH "/sys/devices/system/cpu/possible"
#define CLUSTER_INFO_PATH "/sys/devices/system/cpu/cpufreq"
#define PHYCLUSTER_INFO_PATH "/proc/device-tree/cpus/cpu-map"
#define PART_INFO_PATH "/sys/devices/soc0/"

class Qspa
{
    public:
        int get_all_subparts(std::vector<PartInfo>* partinfo);
        int get_available_parts(std::vector<std::string>* parts);
        int get_subpart_info(const std::string& in_part, std::vector<int32_t>* subpart);
        int get_num_available_cpus(int32_t* cpus);
        int get_num_available_clusters(int32_t* clusters);
        int get_num_physical_clusters(int32_t* clusters);
        int get_cpus_of_physical_clusters(int32_t in_physical_cluster_number,std::vector<int32_t>* clusters);
    private:
        vector<string> defective_parts = {"gpu", "video", "camera", "display", "audio",
        "modem", "wlan", "comp", "sensors", "npu", "spss", "nav", "comp1", "display1",
        "nsp", "eva"};
};

