#ifndef DP_EMITTERRELPARAM_H
#define DP_EMITTERRELPARAM_H

#include <stdio.h>
#include <string.h>
#include "dp_aspj_comm.h"



S32BIT DP_Cal_Emitter_RelParam_from_WayPoint(PS8BIT in_ps8WaypointsFilePath, PS8BIT in_ps8EmiterFilePath);

/*!
*   \fn S32BIT ReadWayPointLatLong(PS8BIT in_ps8FileName, PU32BIT out_pu32NoOfSamples, S_WAY_POINT_LAT_LONG *out_pSdp_LatLong)
*  \breif This function is used to read the Way Point Lat and Long
*  \param[in]  PS8BIT in_ps8FileName                  This is used to take the  file name to store 8 bit data
*  \param[out] S_WAY_POINT_LAT_LONG out_pSdp_LatLong  This is used to take the  latitude and Longitude
*  \author Anunitha J
*  \date  18 June 2026
*  \retval :: 0 or E_ERR_NULL_PTR_REF
*
*  \pre
*  - NA
*  \post
*  -NA
*/

S32BIT ReadWayPointLatLong(PS8BIT in_ps8FileName, S_DP_ASPJ_WAYPOINTS_LAT_LON *out_pSdp_LatLong);

/*!
*   \fn S32BIT ReadEmitterLatLong(PS8BIT in_ps8FileName, PU32BIT out_pu32NoOfSamples, S_EMITTER_LAT_LONG *out_pSdp_EmitLatLong)
*  \breif This function is used to read the Emitter Lat and Long
*  \param[in]  PS8BIT in_ps8FileName                        This is used to take the  file name to store 8 bit data
*  \param[out] out_pSdp_EmitLatLong out_pSdp_EmitLatLong    This is used to take the  latitude and Longitude
*  \author Anunitha J
*  \date  18 June 2026
*  \retval :: 0 or E_ERR_NULL_PTR_REF
*
*  \pre
*  - NA
*  \post
*  -NA
*/

S32BIT ReadEmitterLatLong(PS8BIT in_ps8FileName, S_DP_ASPJ_EMITTERS_LAT_LON *out_pSdp_EmitLatLong);

/*!
*   \fn S32BIT GetEmitterRelativeParameters(S_WAY_POINT_LAT_LONG *in_pSdp_LatLong,S_EMITTER_LAT_LONG *in_pSdp_EmitLatLong,S_WAYPOINT_EMITTER_LOCATIONS *out_pSWayPointEmitter)
*  \breif This function is used to calculate the Emitter Distance and Angle corrsponding to each WayPoint Latitude and Longitude
*
*  \param[in]  S_WAY_POINT_LAT_LONG in_pSdp_LatLong                     This is used to take the Way Point latitude and Longitude
*  \param[in]  S_EMITTER_LAT_LONG in_pSdp_EmitLatLong                   This is used to take the Emitter latitude and Longitude
*  \param[out]  S_WAYPOINT_EMITTER_LOCATIONS out_pSWayPointEmitter      This is used to store the Emitter count ,distance and angle for each waypoint lat and long
*  \author Anunitha J
*  \date  18 June 2026
*  \retval :: 0 or E_ERR_NULL_PTR_REF
*
*  \pre
*  - NA
*  \post
*  -NA
*/

S32BIT GetEmitterRelativeParameters(S_DP_ASPJ_WAYPOINTS_LAT_LON *in_pSdp_LatLong, S_DP_ASPJ_EMITTERS_LAT_LON *in_pSdp_EmitLatLong, \
                                    S_DP_ASPJ_WAYPOINT_EMITTER_LOCATIONS *out_pSWayPointEmitDetRange);

/*!
*   \fn S32BIT WriteWayPointEmitterLatLong(U32BIT in_u32NoOfSamples,U32BIT in_u32EmitterSamples, S_WAYPOINT_EMITTER_LOCATIONS *in_pSWaypntEmtLoc)
*  \breif This function is used to calculate the Emitter Distance and Angle corrsponding to each WayPoint Latitude and Longitude
*
*  \param[in]  U32BIT in_u32NoOfSamples                             This is used to take the  Number of WayPoints sample
*  \param[in]  U32BIT in_u32EmitterSamples                          This is used to take the  Number of Emitter sample
*  \param[in]  S_WAYPOINT_EMITTER_LOCATIONS in_pSWaypntEmtLoc       This is used to take the  latitude and Longitude of each WayPoint and the available Emitter lat and Long
*  \author Anunitha J
*  \date  18 June 2026
*  \retval :: 0 or E_ERR_NULL_PTR_REF
*
*  \pre
*  - NA
*  \post
*  -NA
*/


S32BIT WriteWayPointEmitterLatLong(U32BIT in_u32NoOfSamples, U32BIT in_u32EmitterSamples, S_DP_ASPJ_WAYPOINT_EMITTER_LOCATIONS *in_pSWaypntEmtLoc);

S32BIT Calculate_TotalDistance_And_RelParam(S_DP_ASPJ_WAYPOINTS_LAT_LON *in_pSdp_LatLong,S_DP_ASPJ_EMITTERS_LAT_LON *in_pSdp_EmitLatLong,\
                                            S_DP_ASPJ_WAYPOINT_EMITTER_LOCATIONS *out_pSWayPointEmitDetRange);

S32BIT Calculate_WayPoints_TotalDistance(const S_DP_ASPJ_WAYPOINT_EMITTER_LOCATIONS *in_pSWayPntlatLong, S_DP_ASPJ_WAYPOINT_EMITTER_LOCATIONS *out_pSWayPointEmitter);



#endif // DP_EMITTERRELPARAM_H
