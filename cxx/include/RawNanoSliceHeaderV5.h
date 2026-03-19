#ifndef RAWNANOSLICEHEADERV5_H
#define RAWNANOSLICEHEADERV5_H
#include "DAQDataFormats/RawNanoSliceHeaderV4.h"

/// It is requred to
///   1. include DAQDataFormats/DataFormatFirst.inc
///   2. define CURRENT_CLASS
///   3.    define CURRENT_CLASS_VERSION for version of the class
///      OR define LAST_CLASS_VERSION    for the main structure of the class
///   4. (optional) define CURRENT_FIELDS_SUB_NAMESPACE
///   5. include DAQDataFormats/DataFormatLast.inc
/// before the declaration of the DataFormat version class in the header.
#include "DAQDataFormats/DataFormatFirst.inc"
#define  CURRENT_CLASS                RawNanoSliceHeader
#define  CURRENT_CLASS_VERSION        5
#define  CURRENT_FIELDS_SUB_NAMESPACE nanosliceheader
#include "DAQDataFormats/DataFormatLast.inc"

namespace daqdataformats {
namespace  VERSION_NAMESPACE {

    class RawNanoSliceHeader: public PREVIOUS_VERSION_CLASS_NAME {
    
        public:
            // Constructors
            RawNanoSliceHeader(const version_t); //! The default constructor
            RawNanoSliceHeader(const RawNanoSliceHeader&);
            /// Destructor
            ~RawNanoSliceHeader();

    };
}} // END NAMESPCE daqdataformats

#endif /* RAWNANOSLICEHEADERV5_H */
