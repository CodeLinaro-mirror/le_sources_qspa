/*
 * Copyright (c) 2024 Qualcomm Innovation Center, Inc. All rights reserved.
 * SPDX-License-Identifier: BSD-3-Clause-Clear
*/

#include <stdio.h>
#include <fstream>
#include <iostream>
#include <string>
#include <regex>
#include "Qspa.h"
#include <dirent.h>
#include <netinet/in.h>

#define FNAME_SIZE 100
#define FDT_BASE_PATH "/proc/device-tree/firmware/qcom,platform-parts-info"

using namespace std;

int Qspa::get_all_subparts(vector<PartInfo>* PartInfo_return)
{
    for (int i = 0; i < defective_parts.size(); i++) {
        //find part count
        string property = "subset-"+defective_parts[i]+"/part-count";
        char filename[FNAME_SIZE] = "";
        FILE *file = NULL;
        int part_count = 0, ret = 0;

        snprintf(filename, sizeof(filename), FDT_BASE_PATH "/%s", property.c_str());
        file = fopen(filename, "rb");
        if (!file) {
            cout<<"Unable to open FDT property "<<property.c_str()<<" error:"<<errno<<endl;
            cout<<"No subpart found with name:"<<defective_parts[i]<<endl;
            continue;
        }
        if ((ret = fread(&part_count, 1, sizeof(part_count), file) != sizeof(part_count))) {
            cout<<"Unable to read FDT property "<<property.c_str()<<" error:"<<errno<<endl;
            fclose(file);
            return -1;
        }
        part_count = ntohl(part_count); /* FDT is network byte order */
        cout<<"Output of "<<property.c_str()<<" is: "<<part_count<<endl;
        fclose(file);

        //fetch info based on part count
        string info_property = "subset-"+defective_parts[i]+"/part-info";
        char info_filename[FNAME_SIZE] = "";
        FILE *info_file = NULL;
        int data = 0, ret_val = 0;

        snprintf(info_filename, sizeof(info_filename), FDT_BASE_PATH "/%s", info_property.c_str());
        info_file = fopen(info_filename, "rb");
        if (!info_file) {
            cout<<"Unable to open FDT property "<<info_property<<" error:"<<errno<<endl;
            return -1;
        }
        PartInfo part_info;
        part_info.part = defective_parts[i];
        vector<int32_t>info;
        while (part_count--) {
            if ((ret_val = fread(&data, 1, sizeof(data), info_file) != sizeof(data))) {
                cout<<"Unable to open FDT property "<<info_property<<" error:"<<errno<<endl;
                fclose(info_file);
                return -1;
            }
            data = ntohl(data); /* FDT is network byte order */
            cout<<"Output of "<<info_property<<" is "<<data<<endl;
            info.push_back(data);
        }
        fclose(info_file);
        part_info.subpart_data = info;
        PartInfo_return->push_back(part_info);
    }
    return 0;
}

int Qspa::get_available_parts(vector<string>* parts_return)
{
    vector<string> parts;
    for (int i = 0; i < defective_parts.size(); i++) {
        string info_property = "subset-"+defective_parts[i]+"/part-info";
        char info_filename[FNAME_SIZE] = "";
        FILE *info_file = NULL;
        int data = 0, ret_val = 0;

        snprintf(info_filename, sizeof(info_filename), FDT_BASE_PATH "/%s", info_property.c_str());
        info_file = fopen(info_filename, "rb");
        if (!info_file) {
            cout<<"Unable to open FDT property "<<info_property<<" error:"<<errno<<endl;
            continue;
        }
        if ((ret_val = fread(&data, 1, sizeof(data), info_file) != sizeof(data))) {
            cout<<"Unable to read FDT property "<<info_property<<" error:"<<errno<<endl;
            fclose(info_file);
            return -1;
        }

        parts.push_back(defective_parts[i]);
        fclose(info_file);
    }
    *parts_return = parts;
    return 0;
}

int Qspa::get_subpart_info(const string& in_part, vector<int32_t>* subpart_info_return)
{
    //fetch part count
    string property = "subset-"+in_part+"/part-count";
    char filename[FNAME_SIZE] = "";
    FILE *file = NULL;
    int part_count = 0, ret = 0;

    snprintf(filename, sizeof(filename), FDT_BASE_PATH "/%s", property.c_str());
    file = fopen(filename, "rb");
    if (!file) {
        cout<<"Unable to open FDT property "<<property.c_str()<<" error:"<<errno<<endl;
        return -1;
    }
    if ((ret = fread(&part_count, 1, sizeof(part_count), file) != sizeof(part_count))) {
        cout<<"Unable to read FDT property "<<property.c_str()<<" error:"<<errno<<endl;
        fclose(file);
        return -1;
    }
    part_count = ntohl(part_count); /* FDT is network byte order */
    cout<<"Output of "<<property.c_str()<<" is: "<<part_count<<endl;
    fclose(file);

    //fetch info based on part count
    string info_property = "subset-"+in_part+"/part-info";
    char info_filename[FNAME_SIZE] = "";
    FILE *info_file = NULL;
    int data = 0, ret_val = 0;

    snprintf(info_filename, sizeof(info_filename), FDT_BASE_PATH "/%s", info_property.c_str());
    info_file = fopen(info_filename, "rb");
    if (!info_file) {
        cout<<"Unable to open FDT property "<<info_property<<" error:"<<errno<<endl;
        return -1;
    }

    vector<int32_t>info;
    while (part_count--) {
        if ((ret_val = fread(&data, 1, sizeof(data), info_file) != sizeof(data))) {
            cout<<"Unable to open FDT property "<<info_property<<" error:"<<errno<<endl;
            fclose(info_file);
            return -1;
        }
        data = ntohl(data); /* FDT is network byte order */
        cout<<"Output of "<<info_property<<" is "<<data<<endl;
        info.push_back(data);
    }
    *subpart_info_return = info;
    fclose(info_file);
    return 0;
}

int Qspa::get_num_available_cpus(int32_t* cpus_return)
{
    fstream fin;
    fin.open(CPU_INFO_PATH, ios::in);
    string line;
    if (!fin || !getline(fin, line)) {
        cout << "Unable to open or read file:" <<  CPU_INFO_PATH << endl;
        fin.close();
        return -1;
    }
    cout <<"cpus Range:" << line.c_str() << endl;
    int32_t cpu = 0;
    cpu = stoi(regex_replace(line, regex("0-"), ""));
    cout <<"Number of cpus: " << cpu+1 << endl;
    *cpus_return = cpu+1;
    return 0;
}

int Qspa::get_num_available_clusters(int32_t* clusters_return)
{
    DIR *clusters_dir = opendir(CLUSTER_INFO_PATH);
    struct dirent *clusters_entry;
    if (clusters_dir == NULL) {
        cout<<"Could not open directory: %s"<<CLUSTER_INFO_PATH<<endl;
        return -1;
    }
    int32_t clusters_count = 0;
    while ((clusters_entry = readdir(clusters_dir))) {
        string policyname = clusters_entry -> d_name;
        regex str_expr ("policy[0-9]*");
        if (regex_match(policyname.begin(), policyname.end(), str_expr)) {
            cout<<"policyname is "<<policyname.c_str()<<endl;
            clusters_count++;
        }
    }
    *clusters_return = clusters_count;
    cout<<"Clusters count is: "<<*clusters_return<<endl;
    return 0;
}

int Qspa::get_num_physical_clusters(int32_t* clusters)
{
    //UNSUPPORTED API
    return -2;
}

int Qspa::get_cpus_of_physical_clusters(int32_t in_physical_cluster_number,vector<int32_t>* clusters)
{
    //UNSUPPORTED API
    return -2;
}
