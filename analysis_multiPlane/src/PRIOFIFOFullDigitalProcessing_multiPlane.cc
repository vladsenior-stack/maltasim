#include "PRIOFIFOFullDigitalProcessing_multiPlane.hh"
#include "CalorimetryUtils.hh"
#include "DigitalUtils.hh"
#include "RootIO.hh"
#include "Utils.hh"

#include <chrono>
#include <iostream>
#include <random>
#include <stdexcept>
#include <vector>

void PRIOFIFOFullDigitalProcessing_multiPlane(double inputThreshold, int runNumber, std::string saveName)
{
    const auto start = std::chrono::high_resolution_clock::now();

    std::cout << "############################# Full FIFO Processing started!" << std::endl;

    const auto config = GetDigitalConfig();

    const auto thresholdMap = generateThrMap(inputThreshold, runNumber, saveName, config, std::random_device{}());

    auto multiPlanes = CaloPreProcessing(inputThreshold, runNumber, saveName, config);

    const auto planes = BuildPlaneIDs(config);

    if (multiPlanes.size() != planes.size())
    {
        throw std::runtime_error(
            "Number of preprocessed trees does not match "
            "the configured number of planes");
    }

    std::vector<ProcessedHit> allProcessedHits;

    for (std::size_t i = 0; i < planes.size(); ++i)
    {
        const int planeID = planes[i];

        const auto rawHits = GetRawHits(multiPlanes[i]);

        const auto [energyMap, timeMap] = BuildEnergyTimeMap(rawHits);

        const auto sortedTimings = CorrectAndSortTimeMap(energyMap, timeMap, thresholdMap, config, std::random_device{}());
        // MALTA3ReducedWord is a missnomer for the method, as it is now also used for the full word in this case
        const auto encodedWords = EncodeMALTA3ReducedWord(energyMap, sortedTimings, thresholdMap, config);

        const auto groupMap = SortWordsByGroup(SortWordsByBus(encodedWords));

        const auto groupMergedWords = GroupMerge(groupMap, config);

        const auto busMergedWords = BusMerge(SortWordsByBus(groupMergedWords), config);

        const auto memoryPassedWords = MemorySynchronizeFull(busMergedWords, config);

        const auto fifoPassedWords = FIFOPass(memoryPassedWords, config);

        const auto planeHits = DecodeMALTA3FullHits(fifoPassedWords, planeID, config);

        allProcessedHits.insert(allProcessedHits.end(), planeHits.begin(), planeHits.end());

        std::cout << "Plane " << planeID << " processing complete" << std::endl;
    }

    // Write all planes into one tree, with planeID identifying
    // their origin.
    FillMALTA3Tree({allProcessedHits, {}}, config, inputThreshold, runNumber, saveName);

    const auto end = std::chrono::high_resolution_clock::now();

    const std::chrono::duration<double, std::milli> elapsed = end - start;

    std::cout << "############################# Full FIFO Processing stopped after " << elapsed.count() << " ms" << std::endl;
}