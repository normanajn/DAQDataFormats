/*#include <vector>
#include <stdio.h>
#include <stdlib.h>

#include "DAQDataFormats/RawMilliSubframe.h"
using namespace daqdataformats;

//! A short program to test RawMicroSlice*/
int main(){
  

/*std::cout<<"Empty rawsubframe1"<<std::endl;
RawMilliSubframe *millisubframe1 = new RawMilliSubframe();
millisubframe1->print();




std::cout<<"defining Non empty microslice"<<std::endl;
RawMicroSlice *microslice1 = new RawMicroSlice();
microslice1->getTimingMarker()->generate();

NanoSlice params;
        params.Header.LinkStatus          = true;
        params.Header.DataPresent         = true;
        params.Header.DebugMode           = false;
        params.Header.FEBLinkID           = 2;
        params.Header.FEBStatus           = 6;
        params.Header.PixelAddress        = 22;
        params.Header.FrameSequenceNumber = 5;
        params.TimeStamp                  = 1001;
        params.PulseHeight                = 89;

RawNanoSlice *nanoslice_nonempty = new RawNanoSlice(params);
nanoslice_nonempty->pack();

unsigned int buffer[20];
unsigned int* pbuffer = (unsigned int*) buffer; //pointer to the buffer
nanoslice_nonempty->writeData(pbuffer);

pbuffer = (unsigned int*) buffer;
microslice1->addNanoSlice(pbuffer);
microslice1->pack();
microslice1->print();

unsigned int  slice_buffer[100];
unsigned int* pslice_buffer = (unsigned int*)slice_buffer;
microslice1->writeData(pslice_buffer);



printf("\nBuffer=");
    for(int i = 0; i < 6; ++i)
            printf("0x%08x ",slice_buffer[i]);
printf("\n Now adding the microslice to the subframe1");


millisubframe1->addMicroSlice(pslice_buffer);
millisubframe1->pack();
millisubframe1->print();



std::cout<<"Copyinmg to rawsubframe2"<<std::endl;
RawMilliSubframe *millisubframe2 = new RawMilliSubframe();
millisubframe1->writeData(pslice_buffer);
millisubframe2->readData(pslice_buffer);
millisubframe2->unpack();
millisubframe2->print();




   std::cout<<"RawMicroSlice Test"<<std::endl;

std::cout<<"Empty rawmicroslice1"<<std::endl;
RawMicroSlice *microslice1 = new RawMicroSlice();
microslice1->getTimingMarker()->generate();
microslice1->print();



NanoSlice params;
        params.Header.LinkStatus          = true;
        params.Header.DataPresent         = true;
        params.Header.DebugMode           = false;
        params.Header.FEBLinkID           = 2;
        params.Header.FEBStatus           = 6;
        params.Header.PixelAddress        = 22;
        params.Header.FrameSequenceNumber = 5;
        params.TimeStamp                  = 1001;
        params.PulseHeight                = 89;


std::cout<<"Non empty nanoslice"<<std::endl;
RawNanoSlice *nanoslice_nonempty = new RawNanoSlice(params);

nanoslice_nonempty->print();
std::cout<<"packing nanoslice"<<std::endl;
nanoslice_nonempty->pack();
nanoslice_nonempty->print();

unsigned int buffer[20];
unsigned int* pbuffer = (unsigned int*) buffer[0]; //pointer to the buffer
std::cout<<"Writing nanoslicenanoslice_nonempty to a buffer... ";
nanoslice_nonempty->writeData(pbuffer);
printf("Buffer = 0x%08x 0x%08x 0x%08x\n", buffer[0],buffer[1],buffer[2]);

pbuffer = (unsigned int*) buffer;
std::cout<<"Adding the nanoslice to the microslice. And add generator"<<std::endl;
microslice1->addNanoSlice(pbuffer);
microslice1->setHitProbability(.0001);
microslice1->print();

std::cout<<"packing rawmicroslice1"<<std::endl;
microslice1->pack();
microslice1->print();



std::cout<<"Empty rawmicroslice2"<<std::endl;
RawMicroSlice *microslice2 = new RawMicroSlice();
pbuffer = (unsigned int*) buffer;
microslice1->writeData(pbuffer);
printf("Buffer = 0x%08x 0x%08x 0x%08x\n", buffer[0],buffer[1],buffer[2]);
printf("Buffer = 0x%08x 0x%08x 0x%08x\n", buffer[3],buffer[4],buffer[5]);
printf("Buffer = 0x%08x 0x%08x 0x%08x\n", buffer[6],buffer[7],buffer[8]);
pbuffer = (unsigned int*) buffer;
pbuffer=microslice2->readData(pbuffer);

std::cout<<"rawmicroslice2 now:"<<std::endl;
microslice2->print();





unsigned int buffer[20];
unsigned int* pbuffer = (unsigned int*) buffer;
std::cout<<"Writing rawmicroslice2 to a buffer... ";
microslice1->writeData(pbuffer);
printf("Buffer = 0x%08x 0x%08x 0x%08x\n", buffer[0],buffer[1],buffer[2]);

std::cout<<"Reading the buffer to rawmicroslice1";
microslice1->readData(pbuffer,3);

std::cout<<"rawmicroslice1 now"<<std::endl;
microslice1->print();

std::cout<<"unpacking rawmicroslice1"<<std::endl;
microslice1->unpack();
microslice1->print();

std::cout<<"\nJust print rawmicroslice1 header:"<<std::endl;
microslice1->getHeader()->print();
std::cout<<"\n";*/

    return 0;
} // END MAIN
