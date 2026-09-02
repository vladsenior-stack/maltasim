#include "PRIOFIFOFullDigitalProcessing_multiPlane.hh"

#include <iostream>
#include <string>

int main(int argc, char* argv[])
{
    if (argc < 4)
    {
        std::cerr
            << "Usage: run_PRIOFIFOFull "
            << "<threshold> <runNumber> <saveName>\n";
        return 1;
    }

    PRIOFIFOFullDigitalProcessing_multiPlane(
        std::stod(argv[1]),
        std::stoi(argv[2]),
        argv[3]);

    return 0;
}