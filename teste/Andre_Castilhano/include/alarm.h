#pragma once

#include "libnop/framework.h"
#include <iostream>

enum estadosPortao{
		ABERTO,
		FECHADO,
};

struct Gate : NOP::FBE  
{
	Gate(){
			DEBUG_FBE_NAME(this,"portao");
			DEBUG_ENTITY_FBE(prReady);
			DEBUG_ENTITY_FBE(rl);
	}

	NOP::SharedAttribute<bool> atRemoteStatus {NOP::BuildAttribute<bool>(false)};
	NOP::SharedAttribute<int> atTimer {NOP::BuildAttribute<int>(30)};
	NOP::SharedAttribute<estadosPortao> atGateState {NOP::BuildAttribute<estadosPortao>(ABERTO)}; 

	NOP::SharedPremise pre1 {NOP::BuildPremise(atRemoteStatus,true,NOP::Equal())};
	NOP::SharedPremise pre2 {NOP::BuildPremise(atTimer,0,NOP::Equal())};
	NOP::SharedPremise pre3 {NOP::BuildPremise(atGateState,FECHADO,NOP::Equal())};

	NOP::SharedCondition condRlOpening {NOP::BuildCondition(CONDITION(((*pre1 && *pre2) && *pre3)),pre1,pre2,pre3)};

	NOP::Method mtOpening{ METHOD(std::cout<< "Abrindo portao" << std::endl; )}; 
	NOP::Method mtStatusOff{ METHOD(std::cout<< "Desativado para funcionamento" << std::endl; )}; 

	NOP::SharedInstigation inOpening{ NOP::BuildInstigation(mtOpening)};
	NOP::SharedInstigation inStatusOff{ NOP::BuildInstigation(mtStatusOff)};

	NOP::SharedAction acGate{NOP::BuildAction(inOpening,inStatusOff)};
    NOP::SharedRule rlGate{ NOP::BuildRule(condRlOpening, acGate) };
};
