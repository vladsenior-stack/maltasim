#pragma once
#include <string>

struct ReconstructedTrack
{
    double x0;
    double y0;
    double mx;
    double my;
    bool isBck;
    bool isSig;
};

void AnalysisCombined_multiPlane(double threshold, int runNumber, std::string saveName);