/*
 * algoInterface_SOC.h
 *
 *  Created on: Jul 30, 2025
 *      Author: Sandeep Krishnan
 */

#include "api_algoInterface_SOC.h"

#ifndef INTERFACE_SOC_ALGOINTERFACE_SOC_H_
#define INTERFACE_SOC_ALGOINTERFACE_SOC_H_




typedef struct
{

	SOCalgoInterfaceInput_ts input_s;
	SOCalgoInterfaceOutput_ts output_s;

}SOCalgoInterface_ts;


void SOC_AlgoUpdateOutputParams();
void SOC_AlgoUpdateInputParams();
void SOC_AlgoInterfacePeriodic();
void SOC_AlgoInterfaceGetOutputParams(SOCalgoInterface_ts *aAlgoInterfaceSOC_s);
void SOC_AlgoInterfaceSetInputParams(SOCalgoInterface_ts *aAlgoInterfaceSOC_s);

#endif /* INTERFACE_SOC_ALGOINTERFACE_SOC_H_ */
