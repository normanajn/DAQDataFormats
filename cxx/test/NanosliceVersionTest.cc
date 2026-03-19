#include "DAQDataFormats/NanoSliceVersionConvention.h"        // Front Endboard Simulator

using namespace daqdataformats;

//! A short program to test RawNanoSliceHeader
int main(){

NanoSliceVersionConvention conv;

conv.print();

std::cout<<"get: "<<conv.getEncodeType(0)
        <<", "<<conv.getNSamples(0)
        <<", "<<conv.getNPretriggeredSamples(0)<<"\n";

std::cout<<"get: "<<conv.getEncodeType(1)<<"\n";

return 0;

} // END MAIN
