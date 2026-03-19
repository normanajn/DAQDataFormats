/* 
 * File:   RawDAQDataConstructor.cpp
 * Author: denis
 * 
 * Created on September 20, 2012, 2:09 PM
 */

#include "DAQDataFormats/../unittest/RawDAQDataConstructor.h"

namespace daqdataformats {

//------------------------------------------------------------------------------
RawDAQDataConstructor::RawDAQDataConstructor():
    _maximumVersion(-1)
{
}

//------------------------------------------------------------------------------
RawDAQDataConstructor::RawDAQDataConstructor(const version_t ver):
    _maximumVersion(ver)
{
}

//------------------------------------------------------------------------------
RawDAQDataConstructor::~RawDAQDataConstructor() { }

}// end of namespace
