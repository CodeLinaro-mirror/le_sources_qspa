/*
 * Copyright (c) 2024 Qualcomm Innovation Center, Inc. All rights reserved.
 * SPDX-License-Identifier: BSD-3-Clause-Clear
*/

#include <stdio.h>
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <dlfcn.h>
#include <unistd.h>

#define LELIBPATH "/usr/lib/libqspainterface.so"
#define LALIBPATH "/vendor/lib64/libqspainterface.so"

using namespace std;

struct partInfo {
std::string part;
std::vector<int> subpart_data;
};

class QspaWrapper
{
   public:
        virtual ~QspaWrapper() { }
        virtual int getallsubparts(std::vector<struct partInfo>* partinfo) = 0;
        virtual int getavailableparts(std::vector<std::string> *ret) = 0;
        virtual int getsubpartinfo(const std::string in_part,std::vector<int32_t> *info) = 0;
        virtual int getnumavailablecpus(int *n) = 0;
        virtual int getnumavailableclusters(int *n) = 0;
        virtual int getnumphysicalclusters(int *n) = 0;
        virtual int getcpusofphysicalclusters(int32_t in_physical_cluster_number,std::vector<int32_t> *info) = 0;
};

typedef QspaWrapper *(*CreateInterface_t)();
typedef void (*DestroyInterface_t)(QspaWrapper *interface);

static QspaWrapper *qspaClientobj;

class QspaClient {
   public:
        ~QspaClient(){
                std::cout << "\nClosing library...\n";
                if (qspaClientobj) {
                        destroyInstance(qspaClientobj);
                }
                if (qspaLibHandle) {
                        dlclose(qspaLibHandle);
                }
        }

        CreateInterface_t createInstance;
        DestroyInterface_t destroyInstance;
        void *qspaLibHandle;

        int init(void);
        int get_all_subparts(std::vector<struct partInfo>* partinfo);
        int get_available_parts(std::vector<std::string> *ret);
        int get_subpart_info(const std::string in_part,std::vector<int32_t> *info);
        int get_num_available_cpus(int *n);
        int get_num_available_clusters(int *n);
        int get_num_physical_clusters(int *n);
        int get_cpus_of_physical_clusters(int32_t in_physical_cluster_number,std::vector<int32_t> *info);

private:
        int checkLAorLE();
};
