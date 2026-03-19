/*#include <vector>
#include <stdio.h>
#include <stdlib.h>
#include "DAQDataFormats/RawMilliSubframeHeader.h"        // Front Endboard Simulator

using namespace daqdataformats;*/

//! A short program to test RawMilliSubframeHeader
int main(){
  
/*std::cout<<"RawMilliSubframeHeader Test"<<std::endl;

std::cout<<"Empty Millisliceheader1:"<<std::endl;
RawMilliSubframeHeader *header1 = new RawMilliSubframeHeader();
header1->print();std::cout<<"\n";

std::cout<<"\nNon empty Millisliceheader2:"<<std::endl;


RawMilliSubframeHeader *header2 = new RawMilliSubframeHeader();
//header2->addByteCount();

    header2->setTimeStart  (1);
    header2->setTimeEnd    (2);
    header2->setDataSize   (3);
    header2->setDebugMode  (true);
    header2->setDataPresent(false);
    header2->setLinkStatus (false);

    

    
header2->print();std::cout<<"\n";

std::cout<<"\n\npacking Millisliceheader2"<<std::endl;
header2->pack();
header2->print();std::cout<<"\n";

unsigned int buffer[6];
unsigned int* pbuffer = (unsigned int*)buffer;
std::cout<<"\n\nWriting Millisliceheader2 to a buffer... ";
header2->writeData(pbuffer);
printf("Buffer = 0x%08x\n", buffer[0]);

std::cout<<"\nReading the buffer to Millisliceheader1";
header1->readData(buffer,6);

std::cout<<"Millisliceheader1 now:"<<std::endl;
header1->print();std::cout<<"\n";

std::cout<<"\nunpacking Millisliceheader1:"<<std::endl;
header1->unpack();
header1->print();std::cout<<"\n";
*/

    return 0;
} // END MAIN
