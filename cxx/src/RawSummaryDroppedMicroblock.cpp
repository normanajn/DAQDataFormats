#include "DAQDataFormats/RawSummaryDroppedMicroblock.h"
#include "DAQDataFormats/DataFormatException.h"

/// It is requred to
///   1. include DAQDataFormats/DataFormatFirst.inc
///   2. define CURRENT_CLASS
///   3.    define CURRENT_CLASS_VERSION for version of the class
///      OR define LAST_CLASS_VERSION    for the main structure of the class
///   4. (optional) define CURRENT_FIELDS_SUB_NAMESPACE
///   5. include DAQDataFormats/DataFormatLast.inc
/// before the declaration of the DataFormat version class in the header.
#include "DAQDataFormats/DataFormatFirst.inc"
#define  CURRENT_CLASS                RawSummaryDroppedMicroblock
#define  LAST_CLASS_VERSION           0
#define  CURRENT_FIELDS_SUB_NAMESPACE summarydroppedmicroblock
#include "DAQDataFormats/DataFormatLast.inc"

namespace daqdataformats{

//------------------------Constructors------------------------------------------
/// After this constructor the buffer pointer is set to the internal source
RawSummaryDroppedMicroblock::RawSummaryDroppedMicroblock(const version_t version):
     PREVIOUS_VERSION_CLASS_NAME(version)
{
    INITIALIZE_DEBUGGING_VARIABLES;
    /// Apply the default constructor
    defaultConstructorFixedSize();
}

//------------------------------------------------------------------------------
RawSummaryDroppedMicroblock::RawSummaryDroppedMicroblock(const RawSummaryDroppedMicroblock& copy_in):
    PREVIOUS_VERSION_CLASS_NAME(copy_in)
{
    INITIALIZE_DEBUGGING_VARIABLES;
    lastOperationsInDeepCopy(copy_in);
}

//------------------------------------------------------------------------------
RawSummaryDroppedMicroblock::RawSummaryDroppedMicroblock(const void* buffer, const version_t version):
    PREVIOUS_VERSION_CLASS_NAME(version)
{
    INITIALIZE_DEBUGGING_VARIABLES;
    /// Use default Shallow copy constructor
    copy(buffer);
}

RawSummaryDroppedMicroblock::~RawSummaryDroppedMicroblock(){ }

//------------------------------------------------------------------------------
/// All binding routines
#define STANDARD_ROUTINES                                       \
            BIND_GET_AND_SET(Version       , version0, uint32_t)\
            BIND_GET_AND_SET(TimeStampLow  , version0, uint32_t)\
            BIND_GET_AND_SET(TimeStampHigh , version0, uint32_t)\
            BIND_GET_AND_SET(TimeWindow_sec , version0, uint32_t)\
            BIND_GET_AND_SET(TimeWindow_usec, version0, uint32_t)\
            BIND_GET_AND_SET(NumDroppedMicroblocks, version0, uint32_t)\
            BIND_GET_AND_SET(TimeStamp      , version0, uint64_t)\
            BIND_GET_AND_SET(TimeWindowTvUsec, version0, suseconds_t)\
            BIND_GET_AND_SET(TimeWindowTvSec , version0, time_t)\
            BIND_GET_AND_SET(TimeWindowTv    , version0, timeval)\
            BIND_STADARD_FUNCTION(sizeofdata); \
            BIND_STADARD_FUNCTION(readData);

#include "DAQDataFormats/setFunctionPointers_template.inc"

}
