#include "AnalysisCombined_multiPlane.hh"
#include "AnalysisUtils.hh"
#include "TrackingUtils.hh"
#include "RootIO.hh"
#include "Utils.hh"
#include <chrono>
#include <iostream>
#include <cmath>
#include <iomanip>

void AnalysisCombined_multiPlane(double threshold, int runNumber, std::string saveName)
{
    auto start = std::chrono::high_resolution_clock::now();
    std::cout << "############################# Analysis started!" << std::endl;
    auto config = GetDigitalConfig(); 
    std::cout << "GetDigitalConfig done!" << std::endl;
    std::string inputPath = config.inputPath+Form("_%04d/", runNumber);
    DetectorConfig detConfig = LoadConfig(inputPath + "flags.cfg");
    std::cout << "LoadConfig done!" << std::endl;

    // Hardcoded dz value for now
    const double plane0Z = 0.0;    // mm
    const double plane1Z = 100.0;  // mm
    const double dz = plane1Z - plane0Z;
    double dx,dy;
    constexpr std::size_t maxDebugTracks = 0;
    std::size_t debugTrackCount = 0;

    // output
    std::vector<ReconstructedTrack> reconstructedTracks;

    // Get the PlaneZ=0 info to define the timing range. We will iterate over all planes later

    std::vector< ProcessedHit> plane0_data, plane1_data;
    
    plane0_data = GetTrackHits(config, threshold, runNumber, saveName, 0);
    plane1_data = GetTrackHits(config, threshold, runNumber, saveName, 1);

    auto vertex_data = GetVertex(config, runNumber);

    std::sort(vertex_data.begin(), vertex_data.end(),
    [](const TrackEntry& first, const TrackEntry& second)
    {
        return first.t < second.t;
    }
    );

    std::size_t nextTruthIndex = 0;

    std::vector<std::vector< ProcessedHit>> planes_data = {plane0_data, plane1_data};

    for (auto& planeData : planes_data)
    {
        std::sort(planeData.begin(), planeData.end(),
            [](const ProcessedHit& first, const ProcessedHit& second)
            {
                return first.time < second.time;
            }
        );
    }

    if (planes_data[0].empty()) return;

    const double minTime = planes_data[0].front().time;
    const double maxTime = planes_data[0].back().time;

    auto timeWindow = config.veto; //TODO: Replace with actual configurable time window

    constexpr std::size_t numberOfPlanes = 2;

    std::array<std::size_t, numberOfPlanes> nextHitIndex{};
    for (std::size_t windowIndex = 0; ; ++windowIndex)
    {
        const double windowStart = minTime + static_cast<double>(windowIndex) * timeWindow;

        if (windowStart > maxTime) break;
        
        const double windowEnd = windowStart + timeWindow;

        std::array<Vec3, numberOfPlanes> planePositions{};

        bool isSignal = false;
        bool isBackground = false;

        for (std::size_t planeZ = 0; planeZ < numberOfPlanes; ++planeZ)
        {
            int numHits = 0;
            const auto& hits = planes_data[planeZ];
            auto& hitIndex = nextHitIndex[planeZ];

            while (hitIndex < hits.size() && hits[hitIndex].time < windowStart)
            {
                ++hitIndex; // Initialize
            }

            while (hitIndex < hits.size() && hits[hitIndex].time < windowEnd)
            {
                const auto& hit = hits[hitIndex];
                const Vec3 localPosition = PixelPositionReconstruction(hit.x, hit.y, detConfig);
                const int ix = hit.planeID % 100;
                const int iy = (hit.planeID / 100) % 100;
                const int iz = hit.planeID / 10000;

                constexpr double modulePitchX = 18.6369; // mm
                const double globalX = localPosition.x + ix * modulePitchX;
                const double globalY = localPosition.y; // All y offsets are zero in this geometry

                planePositions[planeZ].x += globalX;
                planePositions[planeZ].y += globalY;

                numHits++;
                ++hitIndex;
                
                
            }
            if (numHits > 0)
            {
                planePositions[planeZ].x/=numHits;
                planePositions[planeZ].y/=numHits;
            }
            
        }

        while (nextTruthIndex < vertex_data.size() &&
               vertex_data[nextTruthIndex].t < windowStart)
        {
            ++nextTruthIndex;
        }

        while (nextTruthIndex < vertex_data.size() &&
               vertex_data[nextTruthIndex].t < windowEnd)
        {
            const int mcFlag = vertex_data[nextTruthIndex].mcFlag;

            if (mcFlag == 1) isBackground = true;
            if (mcFlag == 0) isSignal = true;
            ++nextTruthIndex;
        }

        if ((planePositions[0].x != 0 || planePositions[0].y != 0) &&
            (planePositions[1].x != 0 || planePositions[1].y != 0))
        {

            const Vec3& p0 = planePositions[0];
            const Vec3& p1 = planePositions[1];

            const double deltaX = p1.x - p0.x;
            const double deltaY = p1.y - p0.y;

            const double mx = deltaX / dz;
            const double my = deltaY / dz;

            const double ex = p0.x - mx * plane0Z;
            const double ey = p0.y - my * plane0Z;

            const double predictedX0 = ex + mx * plane0Z;
            const double predictedY0 = ey + my * plane0Z;
            const double predictedX1 = ex + mx * plane1Z;
            const double predictedY1 = ey + my * plane1Z;

            const double radToDeg = 180.0 / std::acos(-1.0);
            const double angleX = std::atan(mx) * radToDeg;
            const double angleY = std::atan(my) * radToDeg;
            const double totalAngle = std::atan(std::hypot(mx, my)) * radToDeg;

            if (debugTrackCount < maxDebugTracks)
            {
                std::cout << std::fixed << std::setprecision(6);
                std::cout << "\n========== Track " << debugTrackCount << " ==========\n";
                std::cout << "Window: [" << windowStart << ", " << windowEnd << ") ns\n";
                std::cout << "Plane 0: z=" << plane0Z << " x=" << p0.x << " y=" << p0.y << " mm\n";
                std::cout << "Plane 1: z=" << plane1Z << " x=" << p1.x << " y=" << p1.y << " mm\n";
                std::cout << "Delta: dx=" << deltaX << " dy=" << deltaY << " dz=" << dz << " mm\n";
                std::cout << "Slopes: mx=" << mx << " my=" << my << "\n";
                std::cout << "Angles: x=" << angleX << " deg, y=" << angleY << " deg, total=" << totalAngle << " deg\n";
                std::cout << "Intercept: ex=" << ex << " ey=" << ey << " mm\n";
                std::cout << "Line at plane 0: x=" << predictedX0 << " y=" << predictedY0 << "\n";
                std::cout << "Plane 0 residual: dx=" << predictedX0 - p0.x << " dy=" << predictedY0 - p0.y << "\n";
                std::cout << "Line at plane 1: x=" << predictedX1 << " y=" << predictedY1 << "\n";
                std::cout << "Plane 1 residual: dx=" << predictedX1 - p1.x << " dy=" << predictedY1 - p1.y << "\n";
                std::cout << "Truth: background=" << std::boolalpha << isBackground << " signal=" << isSignal << '\n';
                ++debugTrackCount;
            }
            //const double mx = (planePositions[0].x - planePositions[1].x)/dz;
            //const double my = (planePositions[0].y - planePositions[1].y)/dz;
            //const double ex = planePositions[0].x - mx * plane0Z;
            //const double ey = planePositions[0].y - my * plane0Z;
            reconstructedTracks.push_back({ex, ey, mx, my, isBackground, isSignal});
        }        
    }

    FillReconstructedTrackTree(reconstructedTracks, config , runNumber, saveName, threshold);

}