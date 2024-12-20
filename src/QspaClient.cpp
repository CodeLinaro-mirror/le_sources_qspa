/*
 * Copyright (c) 2024 Qualcomm Innovation Center, Inc. All rights reserved.
 * SPDX-License-Identifier: BSD-3-Clause-Clear
*/

#include <iostream>
#include <vector>
#include "QspaClient.h"

static int enableLogging = 0;

#define DBG_ERR(fmt, ...)  fprintf(stderr, fmt, ##__VA_ARGS__)
#define DBG_INFO(fmt, ...) if (enableLogging) fprintf(stdout, fmt, ##__VA_ARGS__)

using namespace std;
int ret =-1;


int QspaClient::init(void) {
    int rvalue = 0;
    int ret = checkLAorLE();
    if (ret == 1) {
        //open LE lib
        qspaLibHandle = dlopen(LELIBPATH, RTLD_NOW | RTLD_LOCAL );
        if (qspaLibHandle == NULL) {
            DBG_ERR("Error: %s\n",dlerror());
            return -1;
        }
        DBG_INFO("lib opened succesfully");
    } else {
        qspaLibHandle = dlopen(LALIBPATH, RTLD_NOW | RTLD_LOCAL );
        if (qspaLibHandle == NULL) {
            DBG_ERR("Error: %s\n",dlerror());
            return -1;
        }
        DBG_INFO("lib opened succesfully");
    }
    // reset errors
    dlerror();

    if (qspaLibHandle) {
        createInstance = reinterpret_cast<CreateInterface_t>(dlsym(qspaLibHandle,"createInstance"));
        destroyInstance = reinterpret_cast<DestroyInterface_t>(dlsym(qspaLibHandle,"destroyInstance"));
        if (!createInstance || !destroyInstance) {
            DBG_ERR("error finding create/destroy functions");
            dlclose(qspaLibHandle);
            rvalue = -1;
        } else {
            DBG_INFO("Got class symbol");
        }
    }

    qspaClientobj = createInstance();
    if (!qspaClientobj) {
        DBG_ERR("failed to create an qspa wrapper instance");
        dlclose(qspaLibHandle);
        rvalue =-1;
    }
    return rvalue;
}

int QspaClient::get_all_subparts(std::vector<struct partInfo>* partinfo) {
    ret = qspaClientobj->getallsubparts(partinfo);
    if (!ret) {
        for (const auto& info : *partinfo) {
          DBG_INFO("%s\t",info.part.c_str());
            for (int data : info.subpart_data) {
              DBG_INFO("%d ",data);
            }
        }
    } else {
        DBG_ERR("getallsubparts failed");
    }
    return ret;
}
int QspaClient::get_available_parts(vector<std::string> *parts) {
    ret = qspaClientobj->getavailableparts(parts);
    if (!ret) {
        for (int i = 0; i < parts->size(); i++)
          DBG_INFO("%s\t",(*parts)[i].c_str());
    } else {
        DBG_ERR("getavailableparts failed");
    }
    return ret;
}
int QspaClient::get_subpart_info(const std::string part,vector<int32_t> *outinfo) {
    if (part.empty())
    {
        DBG_ERR("subpart is empty");
        return ret;
    }
    ret = qspaClientobj->getsubpartinfo(part,outinfo);
    if (!ret) {
        for (int i = 0; i < outinfo->size(); i++)
          DBG_INFO("%d\t",(*outinfo)[i]);
    } else {
        DBG_ERR("getsubpartinfo failed");
    }
    return ret;
}
int QspaClient::get_num_available_cpus(int *out) {
    ret = qspaClientobj->getnumavailablecpus(out);
    if (!ret) {
        DBG_INFO("numavailablecpus = %d",*out);
    } else {
        DBG_ERR("getnumavailablecpus failed");
    }
    return ret;
}
int QspaClient::get_num_available_clusters(int *out) {
    ret = qspaClientobj->getnumavailableclusters(out);
    if (!ret) {
        DBG_INFO("numavailableclusters = %d",*out);
    } else {
        DBG_ERR("getnumavailableclusters failed");
    }
    return ret;
}
int QspaClient::get_num_physical_clusters(int *out) {
    ret = qspaClientobj->getnumphysicalclusters(out);
    if (!ret) {
        DBG_INFO("numphysicalclusters = %d",*out);
    } else {
        DBG_ERR("getnumphysicalclusters failed");
    }
    return ret;
}

int QspaClient::get_cpus_of_physical_clusters(int32_t clustnum,vector<int32_t> *infoclusters) {
    ret = qspaClientobj->getcpusofphysicalclusters(clustnum,infoclusters);
    if (!ret) {
        for (int i = 0; i < infoclusters->size(); i++)
          DBG_INFO("%d\t",(*infoclusters)[i]);
    } else {
        DBG_ERR("getcpusofphysicalclusters failed");
    }
    return ret;
}

int QspaClient::checkLAorLE() {
    int ret =-1;
    DBG_INFO("Checking Lib availability to decide LA/LE device");
    if (access(LELIBPATH, F_OK) == 0) {
        ret = 1;
    } else if (access(LALIBPATH, F_OK) == 0) {
        ret = 0;
    } else {
        DBG_ERR("lib file not present");
    }
    return ret;
}
