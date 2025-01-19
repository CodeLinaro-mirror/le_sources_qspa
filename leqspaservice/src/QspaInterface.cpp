/*
  * Copyright (c) 2024 Qualcomm Innovation Center, Inc. All rights reserved.
  * SPDX-License-Identifier: BSD-3-Clause-Clear
*/

#include "QspaInterface.h"
#include <iostream>
#include <stdlib.h>
#include <getopt.h>

int32_t cpus = 0;
int32_t clusters = 0;
vector<string> parts;
vector<int32_t> subpart_info;
vector<int32_t> cpu_ph_clusters;
vector<PartInfo> partsInfo;
static Qspa *qspaInterface= nullptr;

extern "C"
{
    QspaWrapper *createInstance()
    {
        cout << "calling createInstance" << endl;
        if (!qspaInterface) {
           qspaInterface = new Qspa;
        }
        if (!wrapperInstance) {
           wrapperInstance = new QspaInterface;
        }
        return wrapperInstance;
    }

    void destroyInstance(QspaWrapper *wrapperInstance)
    {

        if (qspaInterface) {
            delete qspaInterface;
        }
        if (wrapperInstance) {
            delete wrapperInstance;
        }
    }
}

int QspaInterface::getallsubparts(vector<struct partInfo>* partinfo)
{
    cout << "QSPA:get all subparts returns subpart info" << endl;
    if (qspaInterface == nullptr) {
        getServiceHandle();
    }
    int status = -1;
    struct partInfo info_t;
    if (qspaInterface != nullptr) {
        status = qspaInterface->get_all_subparts(&partsInfo);
        if (!status) {
            for (const auto& info : partsInfo) {
                info_t.part = info.part.c_str();
                info_t.subpart_data = info.subpart_data;
                partinfo->push_back(info_t);
            }
            cout << "get_all_subparts() SUCCESS" << endl;
        } else {
            cout << "get_all_subparts() FAILED" << endl;
            qspaInterface = nullptr;
        }
    }
    return status;
}

int QspaInterface::getavailableparts(vector<string> *avparts)
{
    cout << "QSPA:get available parts Returns available parts stored as keys." << endl;
    if (qspaInterface == nullptr) {
        getServiceHandle();
    }
    int status = -1;
    if (qspaInterface != nullptr) {
        status = qspaInterface->get_available_parts(&parts);
        if (!status) {
            *avparts = parts;
            cout << "get_available_parts() SUCCESS" << endl;

        } else {
            cout << "get_available_parts() FAILED" << endl;
            qspaInterface = nullptr;
        }
    }
    return status;
}

int QspaInterface::getsubpartinfo(const string in_part,vector<int32_t> *info)
{
    cout <<"QSPA:get subpart info Returns array of 32 bit value representing sub function available corresponding to input part." << endl;
    if (qspaInterface == nullptr) {
        getServiceHandle();
    }
    int status = -1;
    if (qspaInterface != nullptr) {
        status = qspaInterface->get_subpart_info(in_part,&subpart_info);
        if (!status) {
            *info = subpart_info;
            cout << "get_subpart_info SUCCESS" << endl;
        } else {
            cout << "get_subpart_info FAILED" << endl;
            qspaInterface = nullptr;
        }
    }
    return status;
}

int QspaInterface::getnumavailablecpus(int *num)
{
    cout <<"QSPA:get num available cpus returns the total number of available CPUs" << endl;
    if (qspaInterface == nullptr) {
            getServiceHandle();
    }
    int status = -1;
    if (qspaInterface != nullptr) {
        status = qspaInterface->get_num_available_cpus(&cpus);
        if (!status) {
            *num = cpus;
            cout << "get_num_available_cpus() SUCESS" << endl;
        } else {
            cout << "get_num_available_cpus() FAILED" << endl;
            qspaInterface = nullptr;
        }
    }
    return status;
}

int QspaInterface::getnumavailableclusters(int *num)
{
    cout <<"QSPA:get num available clusters Returns the total number of available clusters" << endl;
    if (qspaInterface == nullptr) {
        getServiceHandle();
    }
    int status = -1;
    if (qspaInterface != nullptr) {
        status = qspaInterface->get_num_available_clusters(&clusters);
        if (!status) {
            *num = clusters;
            cout << "get_num_available_clusters() SUCCESS" << endl;
        } else {
            cout << "get_num_available_clusters() FAILED" << endl;
            qspaInterface = nullptr;
        }
    }
    return status;
}

int QspaInterface::getnumphysicalclusters(int *num)
{
    cout <<"QSPA:get num physical clusters Returns the total number of physical clusters" << endl;
    //UNSUPPORTED API
    return -2;
}

int QspaInterface::getcpusofphysicalclusters(int32_t phy_cluster_num,vector<int32_t> *info)
{
    cout <<"QSPA:get cpus of physical clusters Returns CPUs of the input physical cluster" << endl;
    //UNSUPPORTED API
    return -2;
}

void  getServiceHandle()
{
    qspaInterface = new Qspa;
    if (qspaInterface == nullptr) {
        cout << "Failed to get Qspa service handler" << endl;
   }
}
