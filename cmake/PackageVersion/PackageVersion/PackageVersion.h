// Bundled fallback for the NOvA PackageVersion utility.
// Used when the system PackageVersion library is not available.
//
// Parses CVS revision strings of the form "$Revision: X.Y $" and returns
// the version as a string or as individual integer components.

#pragma once

#include <string>
#include <sstream>

/// Return the "X.Y" version string embedded in a CVS $Revision: X.Y $ tag.
inline std::string PackageVersion(const std::string& rev)
{
    const std::string prefix(": ");
    const std::string suffix(" $");
    std::string::size_type s = rev.find(prefix);
    std::string::size_type e = rev.rfind(suffix);
    if (s != std::string::npos && e != std::string::npos &&
        e > s + prefix.size())
    {
        return rev.substr(s + prefix.size(), e - s - prefix.size());
    }
    return rev;
}

/// Return the major (integer) part of the version embedded in a CVS tag.
inline int PackageMajorVersion(const std::string& rev)
{
    int major = 0;
    std::istringstream(PackageVersion(rev)) >> major;
    return major;
}

/// Return the minor (integer) part of the version embedded in a CVS tag.
inline int PackageMinorVersion(const std::string& rev)
{
    int major = 0, minor = 0;
    char dot = 0;
    std::istringstream ss(PackageVersion(rev));
    ss >> major >> dot >> minor;
    return minor;
}
