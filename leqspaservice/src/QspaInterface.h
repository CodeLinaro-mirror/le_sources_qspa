/*
  * Copyright (c) 2024 Qualcomm Innovation Center, Inc. All rights reserved.
  * SPDX-License-Identifier: BSD-3-Clause-Clear
*/


#include <string>
#include <vector>
#include "QspaClient.h"
#include "Qspa.h"

using namespace std;

class QspaInterface : public QspaWrapper
{
    public:
        int getallsubparts(std::vector<struct partInfo>* partinfo) override;
        int getavailableparts(vector<std::string> *ret) override;
        int getsubpartinfo(const std::string in_part,vector<int32_t> *info) override;
        int getnumavailablecpus(int *n) override;
        int getnumavailableclusters(int *n) override;
        int getnumphysicalclusters(int *n) override;
        int getcpusofphysicalclusters(int32_t in_physical_cluster_number,vector<int32_t> *info) override;
};

static QspaWrapper* wrapperInstance = nullptr;
extern "C" {
    QspaWrapper* createInstance();
    void destroyInstance(QspaWrapper* wrapperInstance);
}
void  getServiceHandle();
