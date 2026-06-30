/*!
*	\file DP_LocationFixing_Pro_posix.cpp
*	\brief Non-Windows implementations of the LF-library geodesy routines.
*
*   The proprietary LFLIB/DF_LibGeneration library ships only as a Windows
*   DLL plus a MinGW (COFF) import library, so its symbols cannot be linked
*   into a native Linux/ELF build. This file supplies the two routines the
*   application actually calls — DP_GetDistance and DP_GetBearingAngle —
*   following the spherical-Earth (Haversine) contract documented in
*   DP_LocationFixing_Pro.h. On Windows this file compiles to nothing and the
*   real library is linked instead (see the .pro: it is built only for !win32).
*
*   \copyright Copyright (C) 2026 Data Patterns (India). Ltd.
*/

#include "dp_aspj_comm.h"

#include <cmath>

namespace
{
    /// - Mean Earth radius in metres (spherical model used by the Haversine formula)
    const FDOUBLE DP_EARTH_RADIUS_M = 6371000.0;

    const FDOUBLE DP_PI = 3.14159265358979323846;

    inline FDOUBLE DP_DegToRad(FDOUBLE in_fdDeg)
    {
        return in_fdDeg * DP_PI / 180.0;
    }

    inline FDOUBLE DP_RadToDeg(FDOUBLE in_fdRad)
    {
        return in_fdRad * 180.0 / DP_PI;
    }
}

/*!
*   \brief Great-circle distance between two lat/long points (Haversine).
*          Inputs in degrees, result stored in metres.
*   \retval DP_SUCCESS or DP_ASPJ_FAILURE (null output pointer)
*/
S32BIT DP_GetDistance(FDOUBLE in_fdLatIp1, FDOUBLE in_fdLonIp1, FDOUBLE in_fdLatIp2, FDOUBLE in_fdLonIp2, PFDOUBLE out_pfdDist)
{
    if (out_pfdDist == NULL)
    {
        return DP_ASPJ_FAILURE;
    }

    const FDOUBLE fdLat1 = DP_DegToRad(in_fdLatIp1);
    const FDOUBLE fdLat2 = DP_DegToRad(in_fdLatIp2);
    const FDOUBLE fdDLat = DP_DegToRad(in_fdLatIp2 - in_fdLatIp1);
    const FDOUBLE fdDLon = DP_DegToRad(in_fdLonIp2 - in_fdLonIp1);

    const FDOUBLE fdSinDLat = sin(fdDLat / 2.0);
    const FDOUBLE fdSinDLon = sin(fdDLon / 2.0);

    const FDOUBLE fdA = (fdSinDLat * fdSinDLat) +
                        (cos(fdLat1) * cos(fdLat2) * fdSinDLon * fdSinDLon);
    const FDOUBLE fdC = 2.0 * atan2(sqrt(fdA), sqrt(1.0 - fdA));

    *out_pfdDist = DP_EARTH_RADIUS_M * fdC;

    return DP_SUCCESS;
}

/*!
*   \brief Initial bearing from point 1 to point 2.
*          Inputs in degrees, result stored in degrees normalised to [0, 360).
*   \retval DP_SUCCESS or DP_ASPJ_FAILURE (null output pointer)
*/
S32BIT DP_GetBearingAngle(FDOUBLE in_fdLatIp1, FDOUBLE in_fdLonIp1, FDOUBLE in_fdLatIp2, FDOUBLE in_fdLonIp2, PFDOUBLE out_pfdBearAng_Deg)
{
    if (out_pfdBearAng_Deg == NULL)
    {
        return DP_ASPJ_FAILURE;
    }

    const FDOUBLE fdLat1 = DP_DegToRad(in_fdLatIp1);
    const FDOUBLE fdLat2 = DP_DegToRad(in_fdLatIp2);
    const FDOUBLE fdDLon = DP_DegToRad(in_fdLonIp2 - in_fdLonIp1);

    const FDOUBLE fdY = sin(fdDLon) * cos(fdLat2);
    const FDOUBLE fdX = (cos(fdLat1) * sin(fdLat2)) -
                        (sin(fdLat1) * cos(fdLat2) * cos(fdDLon));

    const FDOUBLE fdBearingDeg = DP_RadToDeg(atan2(fdY, fdX));

    /// - Normalise to [0, 360)
    *out_pfdBearAng_Deg = fmod(fdBearingDeg + 360.0, 360.0);

    return DP_SUCCESS;
}
