#include "StdAfx.h"
#include "SingleLens.h"
#include "SingleLensDlg.h"
#include "SequenceMain.h"

#include "Common.h"
#include "Inspector.h"
#include "LogFile.h"
#include "BarcodeLot_Cognex.h"
#include "MesAgent.h"
#include "Dispatcher.h"

#include "WorkDlg.h"

#include <algorithm>

CSequenceMain g_objSequenceMain;


CSequenceMain::CSequenceMain(void)
{
	for (int i = 0; i < AXIS_COUNT; i++) m_pStatus[i] = g_objAJinAXL.Get_pStatus(i);
	for (int i = 0; i < AXIS_COUNT; i++) m_pParam[i] = g_objAJinAXL.Get_pParam(i);

	m_pDX00 = g_objAJinAXL.Get_pDX00();
	m_pDX01 = g_objAJinAXL.Get_pDX01();
	m_pDX02 = g_objAJinAXL.Get_pDX02();
	m_pDX03 = g_objAJinAXL.Get_pDX03();
	

	m_pDY00 = g_objAJinAXL.Get_pDY00();
	m_pDY01 = g_objAJinAXL.Get_pDY01();
	m_pDY02 = g_objAJinAXL.Get_pDY02();
	m_pDY03 = g_objAJinAXL.Get_pDY03();
	

	m_pEquipData = g_objDataManager.Get_pEquipData();
	//m_pModelData = g_objDataManager.Get_pModelData();
	m_pMoveData = g_objDataManager.Get_pMoveData();

	m_strLog = "";

	m_bThreadMainRun = FALSE;
	m_pThreadMainRun = NULL;

	m_pThreadBeep = NULL;
	m_pThreadUnloadCV = NULL;
	m_pThreadMainRun = NULL;

	gData.bTop2Done = FALSE;
	gData.nCurTop2YPos = 0;


	Reset_MainRunCase();
}


CSequenceMain::~CSequenceMain(void)
{
}


void CSequenceMain::Reset_MainRunCase()
{
	m_nLoadConveyorCase	= 0;			
	m_nMZElevCase		= 0;			
	m_nFeederCase		= 0;
	m_nZigPickerCase	= 0;			
	m_nLensCleanerCase	= 0;			
	m_nTopInspectCase	= 0;			
	m_nBtmInspectCase	= 0;			
	m_nMarkUnitCase		= 0;			
	m_nMainIndexCase	= 0;	
	m_nUnloadConveyorCase = 0;
	
}

int *CSequenceMain::Get_pMainRunCase()
{
	static int nMainCase[10] = { 0 };

	nMainCase[0] = m_nLoadConveyorCase;	
	nMainCase[1] = m_nMZElevCase;			
	nMainCase[2] = m_nFeederCase;
	nMainCase[3] = m_nZigPickerCase;		
	nMainCase[4] = m_nLensCleanerCase;		
	nMainCase[5] = m_nTopInspectCase;	
	nMainCase[6] = m_nBtmInspectCase;	
	nMainCase[7] = m_nMarkUnitCase;		
	nMainCase[8] = m_nMainIndexCase;	
	nMainCase[9] = m_nUnloadConveyorCase;
	return nMainCase;
}

int CSequenceMain::Get_MainRunCase(int nRun)
{
	if		(nRun == AUTO_LD_CONVEYOR)			return m_nLoadConveyorCase;	
	else if (nRun == AUTO_MZ_ELEVATOR)		return m_nMZElevCase;	
	else if (nRun == AUTO_FEEDER)			return m_nFeederCase;		
	else if (nRun == AUTO_TRAY_PICKER)		return m_nZigPickerCase;		
	else if (nRun == AUTO_LENS_CLEANER)		return m_nLensCleanerCase;	
	else if (nRun == AUTO_TOP_INSPECT)		return m_nTopInspectCase;	
	else if (nRun == AUTO_BTM_INSPECT)		return m_nBtmInspectCase;		
	else if (nRun == AUTO_MARK_UNIT)			return m_nMarkUnitCase;		
	else if (nRun == AUTO_INDEX_TABLE)		return m_nMainIndexCase;	
	else if (nRun == AUTO_UL_CONVEYOR)		return m_nUnloadConveyorCase;

	return 0;
}

void CSequenceMain::Set_MainRunCase(int nRun, int nCase)
{
	if		(nRun == AUTO_LD_CONVEYOR)		m_nLoadConveyorCase	= nCase;	
	else if (nRun == AUTO_MZ_ELEVATOR)		m_nMZElevCase	= nCase;	
	else if (nRun == AUTO_FEEDER)			m_nFeederCase		= nCase;	
	else if (nRun == AUTO_TRAY_PICKER)		m_nZigPickerCase		= nCase;	
	else if (nRun == AUTO_LENS_CLEANER)		m_nLensCleanerCase	= nCase;	
	else if (nRun == AUTO_TOP_INSPECT)		m_nTopInspectCase	= nCase;	
	else if (nRun == AUTO_BTM_INSPECT)		m_nBtmInspectCase		= nCase;	
	else if (nRun == AUTO_MARK_UNIT)			m_nMarkUnitCase		= nCase;	
	else if (nRun == AUTO_INDEX_TABLE)		m_nMainIndexCase	= nCase;
	else if (nRun == AUTO_UL_CONVEYOR)		m_nUnloadConveyorCase	= nCase;	
}

void CSequenceMain::Set_MainRunLoop(int nRun, int nLoop)
{
	if		(nRun == AUTO_LD_CONVEYOR)			m_nLoadConveyorLoop.Set_LoopTime(nLoop);	
	else if (nRun == AUTO_MZ_ELEVATOR)		m_nMZElevLoop.Set_LoopTime(nLoop);	
	else if (nRun == AUTO_FEEDER)			m_nFeederLoop.Set_LoopTime(nLoop);		
	else if (nRun == AUTO_TRAY_PICKER)		m_nZigPickerLoop.Set_LoopTime(nLoop);		
	else if (nRun == AUTO_LENS_CLEANER)		m_nLensCleanerLoop.Set_LoopTime(nLoop);	
	else if (nRun == AUTO_TOP_INSPECT)		m_nTopInspectLoop.Set_LoopTime(nLoop);	
	else if (nRun == AUTO_BTM_INSPECT)		m_nBtmInspectLoop.Set_LoopTime(nLoop);		
	else if (nRun == AUTO_MARK_UNIT)			m_nMarkUnitLoop.Set_LoopTime(nLoop);		
	else if (nRun == AUTO_INDEX_TABLE)		m_nIndexTLoop.Set_LoopTime(nLoop);
	else if (nRun == AUTO_UL_CONVEYOR)		m_nUnloadConveyorLoop.Set_LoopTime(nLoop);
}



///////////////////////////////////////////////////////////////////////////////

BOOL CSequenceMain::Get_IsAutoRun()
{
	
	if (!Check_IndexEmpty(-1)) return TRUE;
	if (Check_CtZigInMZ(eMZ::Load)) return TRUE;
	if (!Check_ZigPickerEmpty()) return TRUE;
	if (!Check_FeederEmpty()) return TRUE;

	if(gData.bCycleStop) return FALSE;

	int *pCase = Get_pMainRunCase();
	for (int i = 0; i < AUTO_COUNT; i++) 
	{		
		if(i == AUTO_LD_CONVEYOR && m_nLoadConveyorCase == 1) continue;
		if(i == AUTO_UL_CONVEYOR && m_nUnloadConveyorCase == 1) continue;
		if(i == AUTO_MZ_ELEVATOR && m_nMZElevCase == 20) continue;		
		if(i == AUTO_INDEX_TABLE && m_nMainIndexCase == 5) continue;
		if (*(pCase + i) > 0)
		{
			return TRUE;
		}
	}

	
	return FALSE;
}

BOOL CSequenceMain::Check_ElevEmpty(int nPos)
{
	if (g_dlgWork.SearchMZElevInfo(nPos) > 0) return FALSE;	

	return TRUE;
}

BOOL CSequenceMain::Check_ModuleLotEnd(int nLotNo)
{


	return TRUE;
}

void CSequenceMain::Set_ClearRunData(BOOL bInit)
{
	
	for(int i = 0; i < 6; i++) //6개 버퍼 
	{
		gData.sLotID[i] = "";
		gData.sMZID[i] = "";
		for(int j = 0; j < 10; j++) gData.sZigID[i][j] = "";
		gData.nMZNo[i] = 0;

		gData.nCtZigTotalCnt[i] = 0;
		gData.nLensTotalCnt[i] = 0;
		for(int j = 0; j < 10; j++) gData.nLensUseCnt[i][j] = 0;
	}
	gData.nLensMaxCnt = 0;
	gData.nMZCnt = 0;	
	

	for(int i = 0; i < 7; i++)
	{		
		gData.nLoadTrayCnt[i] = 0;
		gData.nUnloadTrayCnt[i] = 0;		
		gLot.dwFirstUnloadTray[i] = 0;

	}
	gData.nTNoPick[0] = 0;
	gData.nTNoPick[1] = 0;

	memset(gData.nStateMZLoad, 0x00, sizeof(int)*10*ZIG_X*ZIG_Y);
	memset(gData.nStateMZReady, 0x00, sizeof(int)*10*ZIG_X*ZIG_Y);
	memset(gData.nStateFeeder, 0x00, sizeof(int)*ZIG_X*ZIG_Y);
	memset(gData.nStateRail, 0x00, sizeof(int)*ZIG_X*ZIG_Y);
	memset(gData.nStateZigPick, 0x00, sizeof(int)*ZIG_X*ZIG_Y);
	memset(gData.nStateMainIndex, 0x00, sizeof(int)*7*ZIG_X*ZIG_Y);
	memset(gData.nStateMZUnload, 0x00, sizeof(int)*10*ZIG_X*ZIG_Y);

	memset(gData.nInfoMainIndex, 0x00, sizeof(int)*3*10*ZIG_X*ZIG_Y);

	memset(gData.cJudgeCode, 0x00, sizeof(char)*7*10*ZIG_X*ZIG_Y*4);
	memset(gData.nInspectInfo, 0x00, sizeof(int)*7*10*ZIG_X*ZIG_Y);
	memset(gData.byInspectDone, 0x00, sizeof(BYTE)*7*10*ZIG_X*ZIG_Y);

	memset(gData.bIndexDone, 0x00, sizeof(BOOL) * 7);

	memset(gData.ZigMap, 0x00, sizeof(BOOL)*3*10);
	memset(gData.LensMap, 0x00, sizeof(int)*3*10*ZIG_X*ZIG_Y);

	for(int i = 0; i < 10; i++)
	{
		gData.nMZNoMZLoad[i] = 0;
		gData.nMZNoMZRdy[i] = 0;
		gData.nMZNoMZUnload[i] = 0;

		gData.sLotIDElevLoad[i].Empty();
		gData.sMZIDElevLoad[i].Empty();
		gData.sZigIDElevLoad[i].Empty();
		gData.sRecipeElevLoad[i].Empty();


		gData.sLotIDElevRdy[i].Empty();
		gData.sMZIDElevReady[i].Empty();
		gData.sZigIDElevReady[i].Empty();
		gData.sRecipeElevReady[i].Empty();

		gData.sZigIDElevUnload[i].Empty();
		gData.sRecipeElevUnload[i].Empty();
		gData.nTablePocketElevUnload[i]=0;

	}
	gData.sLotIDElevUnload.Empty();
	gData.sMZIDElevUnload.Empty();

	gData.sLotIDFeeder.Empty();
	gData.sMZIDFeeder.Empty();
	gData.sZigIDFeeder.Empty();
	gData.sRecipeFeeder.Empty();
	gData.nSlotNoFeeder=0;
	gData.nTablePocketFeeder=0;

	gData.sLotIDRail.Empty();
	gData.sMZIDRail.Empty();
	gData.sZigIDRail.Empty();
	gData.sRecipeRail.Empty();
	gData.nSlotNoRail=0;
	gData.nTablePocketRail=0;

	gData.sLotIDTrayPick.Empty();
	gData.sMZIDTrayPick.Empty();
	gData.sZigIDTrayPick.Empty();
	gData.sRecipeTrayPick.Empty();
	gData.nSlotNoTrayPick=0;
	gData.nTablePocketTrayPick=0;

	for(int i = 0; i < 7; i++)
	{
		gData.sLotIDMainIndex[i].Empty();
		gData.sMZIDMainIdex[i].Empty();
		gData.sZigIDMainIndex[i].Empty();
		gData.sRecipeMainIndex[i].Empty();
		gData.nSlotNoMainIndex[i]=0;
		gData.nTablePocketMainIndex[i]=0;
	}

	for(int i = 0; i < 7; i++) gData.nMZNoMainIndex[i] = 0;
	gData.nMZNoFeeder = 0;
	gData.nMZNoRail = 0;
	gData.nMZNoTrayPicker = 0;

	gData.bElvLoadWait = FALSE;
	gData.bElvUnloadWait = FALSE;
	gData.bElvSlideOverWait = FALSE;
	gData.bFeederWorkWait = FALSE;
	gData.bLdMZWait = FALSE;
	gData.bUldMZWait = FALSE;

	gData.bAgingMode = FALSE;
	gData.bSimulMode = FALSE;
	
	g_dlgWork.TransferMZInfo(eMZ::Load, -1, m_pEquipData->nVisionDir);
	g_dlgWork.TransferMZInfo(eMZ::Ready, -1, m_pEquipData->nVisionDir);
	
	g_dlgWork.PostMessage(UM_UPDATE_MZ_INFO, (int)eMZ::Load, NULL);
	g_dlgWork.PostMessage(UM_UPDATE_MZ_INFO, (int)eMZ::Ready, NULL);
	
	gData.bCycleStop = FALSE;

	if(gData.bAgingMode || gData.bSimulMode)
	{
		m_pDX00->iElvMZExist1 = FALSE;
		m_pDX00->iElvMZExist2 = FALSE;
		m_pDX01->iUldCvMZExist4 = FALSE;
	}	

	for(int i = 0; i < 7; i++) gData.bIndexDone[i] = FALSE;

	for(int i = 0; i < 7 ; i++)
	{
		gLot.sStartTime[i].Empty();
		gLot.sEndTime[i].Empty();

		gLot.dwLotStart[i] = 0;
		gLot.dwLotEnd[i] = 0;

		gLot.nTrayCount[i] = 0;
		gLot.nLensCount[i] = 0;

		gLot.nTotalTrayCnt[i] = 0;
		gLot.nTotalLensCnt[i] = 0;

		gLot.nGoodCount[i] = 0;
		gLot.nNgCount[i] = 0;
		gLot.nEmptyCount[i] = 0;

		for(int j = 0; j < 10 ; j++) gLot.nGoodCountZig[i][j] = 0;
		for(int j = 0; j < 10 ; j++) gLot.nNgCountZig[i][j] = 0;
		for(int j = 0; j < 10 ; j++) gLot.nEmptyCountZig[i][j] = 0;

		gLot.dwStopTime[i] = 0; 
		gLot.dwErrorTime[i] = 0; 
		gLot.nErrorCount[i] = 0;

		gLot.dwTime_StoE[i] = 0; 
		gLot.dwTime_RunTime[i] = 0;
		gLot.dwTime_Unload[i] = 0;
	}
		
	memset(gData.dwElapsedBtm, 0x00, sizeof(DWORD)*3*10);
	memset(gData.dwElapsedTop, 0x00, sizeof(DWORD)*3*10);

	memset(gData.dUPHBtm, 0x00, sizeof(double)*3*10);
	memset(gData.dUPHTop, 0x00, sizeof(double)*3*10);
}

void CSequenceMain::Set_ClearLotData(BOOL bInit, int nLotNo)
{
	
}

void CSequenceMain::Job_LotStart(int nMZNo, int nPos)
{
	SYSTEMTIME time;
	GetLocalTime(&time);
	int nMNo = nMZNo - 1;;

	gLot.sStartTime[nMNo].Format("%04d%02d%02d-%02d%02d%02d", time.wYear, time.wMonth, time.wDay, time.wHour, time.wMinute, time.wSecond);
	gLot.dwLotStart[nMNo] = GetTickCount();

	gLot.dwStopTime[nMNo] = 0;
	gLot.dwErrorTime[nMNo] = 0;

	memset(gData.nGrapFailCnt[nMNo], 0x00, sizeof(int)*10);
	memset(gData.byInspectDone[nMNo], 0x00, sizeof(BYTE)*10*ZIG_X*ZIG_Y);

	memset(gData.nImageCnt[nMNo], 0x00, sizeof(int)*10*ZIG_X*ZIG_Y*4);

	for(int i = 0; i < 7; i++) gLot.nGoodCount[i] = 0;
	for(int i = 0; i < 7; i++) gLot.nNgCount[i] = 0;
	for(int i = 0; i < 7; i++) gLot.nEmptyCount[i] = 0;

	for(int j = 0; j < 10 ; j++) gLot.nGoodCountZig[nMNo][j] = 0;
	for(int j = 0; j < 10 ; j++) gLot.nNgCountZig[nMNo][j] = 0;
	for(int j = 0; j < 10 ; j++) gLot.nEmptyCountZig[nMNo][j] = 0;


	gLot.dwStopTime[nMNo] = 0; 
	for(int j = 0; j < 10 ; j++) gLot.dwStopTimeZig[nMNo][j] = 0;

	gLot.dwErrorTime[nMNo] = 0;
	for(int j = 0; j < 10 ; j++) gLot.dwErrorTimeZig[nMNo][j] = 0;

	gLot.nErrorCount[nMNo] = 0;
	for(int j = 0; j < 10 ; j++) gLot.nErrorCountZig[nMNo][j] = 0;

	gLot.nStopCount[nMNo] = 0;
	for(int j = 0; j < 10 ; j++) gLot.nStopCountZig[nMNo][j] = 0;



	//ROS Clear 
	g_objDispatcher.Reset(nMZNo);	
	g_objLogFile.Save_EfficiencyLog(0, "Start", 903, "Lot Start");	//Lot Start 
}

void CSequenceMain::Job_LotEnd(int nMZNo)
{
	int nMNo = nMZNo -1 ;
	

	SYSTEMTIME time;
	GetLocalTime(&time);
	gLot.dwLotEnd[nMNo] = GetTickCount();
	gLot.sEndTime[nMNo].Format("%04d%02d%02d_%02d%02d%02d", time.wYear, time.wMonth, time.wDay, time.wHour, time.wMinute, time.wSecond);
	
	DWORD dwTime_StoE = gLot.dwLotEnd[nMNo] - gLot.dwLotStart[nMNo];
	gLot.dTactTime_StoETime = dwTime_StoE / 1000.0 / gLot.nLensCount[nMNo];

	DWORD dwTime_RunTime = gLot.dwLotEnd[nMNo] - gLot.dwLotStart[nMNo];
	gLot.dTactTime_RunTime = dwTime_RunTime / 1000.0 / gLot.nLensCount[nMNo];

	DWORD dwTime_Unload = gLot.dwLotEnd[nMNo] - gLot.dwFirstUnloadTray[nMNo];
	gLot.dTackTime_Unload = dwTime_Unload / 1000.0 / gLot.nLensCount[nMNo];
	
	if(gData.bAgingMode)
	{
		gData.sLotIDElevUnload = gData.sMZIDElevUnload;
	}

	m_strLog.Format("%s,%s,%s,%s,%d,%d,%0.3lf,%0.3lf,%0.3lf,%0.3lf,%0.3lf,%0.3lf,%d,%d,%d,%d,%d,%d", 
				   gData.sLotIDElevUnload, gData.sMZIDElevUnload, gLot.sStartTime[nMNo], gLot.sEndTime[nMNo], 
				   dwTime_RunTime, dwTime_Unload,
				   gLot.dTactTime_StoETime, gLot.dTactTime_RunTime, gLot.dTackTime_Unload,				
				   3600.0/gLot.dTactTime_StoETime, 3600.0/gLot.dTactTime_RunTime, 3600.0/gLot.dTackTime_Unload,
				   gLot.nErrorCount[nMNo], 0,
				   gLot.nTrayCount[nMNo], gLot.nLensCount[nMNo], gLot.nGoodCount[nMNo], gLot.nNgCount[nMNo]);

	g_objLogFile.Save_JobListLog(m_strLog, nMZNo);	

	if (time.wHour >= 7 && time.wHour < 19) gUph.nLensCount[0] += gLot.nLensCount[nMNo];
	else gUph.nLensCount[1] += gLot.nLensCount[nMNo];

	int i = (int)time.wHour;
	int j = gUph.nLotCount[i];
	if (j > 49) return;		// 1시간에 LOT 수량 MAX 50개


	gUph.dTaktTime = gLot.dTactTime_RunTime;
	gUph.dTakt[i][j] = gLot.dTactTime_RunTime;
	gUph.nLotCount[i] = j + 1;

	

	g_objLogFile.Save_EfficiencyLog(0, "Stop", 903, "Lot End");	//Lot End

	gData.sLotIDElevUnload.Empty();
	gData.sMZIDElevUnload.Empty();
	
	gLot.dwFirstUnloadTray[nMNo] = 0;

	gLot.sStartTime[nMNo].Empty();
	gLot.sEndTime[nMNo].Empty();

	gLot.dwLotStart[nMNo] = 0;
	gLot.dwLotEnd[nMNo] = 0;

	gLot.nTrayCount[nMNo] = 0;
	gLot.nLensCount[nMNo] = 0;

	gLot.nTotalTrayCnt[nMNo] = 0;
	gLot.nTotalLensCnt[nMNo] = 0;

	gLot.nGoodCount[nMNo] = 0;
	gLot.nNgCount[nMNo] = 0;
	gLot.nEmptyCount[nMNo] = 0;

	for(int j = 0; j < 10 ; j++) gLot.nGoodCountZig[nMNo][j] = 0;
	for(int j = 0; j < 10 ; j++) gLot.nNgCountZig[nMNo][j] = 0;
	for(int j = 0; j < 10 ; j++) gLot.nEmptyCountZig[nMNo][j] = 0;
	

	gLot.dwStopTime[nMNo] = 0; 
	for(int j = 0; j < 10 ; j++) gLot.dwStopTimeZig[nMNo][j] = 0;

	gLot.dwErrorTime[nMNo] = 0;
	for(int j = 0; j < 10 ; j++) gLot.dwErrorTimeZig[nMNo][j] = 0;

	gLot.nErrorCount[nMNo] = 0;
	for(int j = 0; j < 10 ; j++) gLot.nErrorCountZig[nMNo][j] = 0;

	gLot.nStopCount[nMNo] = 0;
	for(int j = 0; j < 10 ; j++) gLot.nStopCountZig[nMNo][j] = 0;

	gLot.dwTime_StoE[nMNo] = 0; 
	gLot.dwTime_RunTime[nMNo] = 0;
	gLot.dwTime_Unload[nMNo] = 0;

	gData.nUnloadTrayCnt[nMNo] = 0;
	gData.nLoadTrayCnt[nMNo] = 0;

	memset(gData.dwElapsedBtm[nMNo], 0x00, sizeof(DWORD)*10);
	memset(gData.dwElapsedTop[nMNo], 0x00, sizeof(DWORD)*10);

	memset(gData.dUPHBtm[nMNo], 0x00, sizeof(double)*10);
	memset(gData.dUPHTop[nMNo], 0x00, sizeof(double)*10);

	memset(gData.cJudgeCode[nMNo], 0x00, sizeof(char)*10*ZIG_X*ZIG_Y*4);
	memset(gData.nInspectInfo[nMNo], 0x00, sizeof(int)*10*ZIG_X*ZIG_Y);
	memset(gData.byInspectDone[nMNo], 0x00, sizeof(BYTE)*10*ZIG_X*ZIG_Y);

	gLot.sStartTime[nMNo] = "";
	gLot.sEndTime[nMNo] = "";

	for(int j = 0; j < 10 ; j++) gLot.sStartTimeZig[nMNo][j] = "";
	for(int j = 0; j < 10 ; j++) gLot.sEndTimeZig[nMNo][j] = "";

	for(int j = 0; j < 10 ; j++) gLot.dwStartTimeZig[nMNo][j] = 0;
	for(int j = 0; j < 10 ; j++) gLot.dwEndTimeZig[nMNo][j] = 0;
	for(int j = 0; j < 10 ; j++) gLot.dwInterval[nMNo][j] = 0;


	for(int i = 0; i < 10; i++) for(int j = 0; j < ZIG_X*ZIG_Y; j++)
	{
		for(int k = 0; k < 4; k++) gData.cJudgeCode[nMNo][i][j][k] = 0x00;
		for(int k = 0; k < 4; k++) gData.sJudgeCode[nMNo][i][j][k].Empty(); 
		for(int k = 0; k < 4; k++) gData.sNGCode[nMNo][i][j][k].Empty();
		gData.nInspectInfo[nMNo][i][j] = 0;    
		gData.byInspectDone[nMNo][i][j] = 0x00;	
	}		

	CSingleLensDlg *pMainDlg = (CSingleLensDlg*)AfxGetApp()->GetMainWnd();
	pMainDlg->Set_LotStateTime();
	pMainDlg->Set_CurrentState(STATE_LOTEND);

	g_dlgWork.PostMessage(UM_UPDATE_UPH, NULL, NULL);

	m_bLotEnd = TRUE;

}


///////////////////////////////////////////////////////////////////////////////

UINT CSequenceMain::Thread_UnloadCV(LPVOID lpVoid)
{
	g_objCommon.Set_UnloadCVRunCW();

	DWORD dwTick = GetTickCount();
	while(TRUE)
	{
		theApp.DoEvents();
		if(GetTickCount() - dwTick > 12000)
		{
			g_objCommon.Set_UnloadCVStop();
			break;
		}
	}
	g_objSequenceMain.m_pThreadUnloadCV = NULL;
	return 0;
}



UINT CSequenceMain::Thread_Beep(LPVOID lpVoid)
{
	g_objSequenceMain.Beep_Post(0, (int)lpVoid);
	g_objSequenceMain.m_pThreadBeep = NULL;
	return 0;
}


BOOL CSequenceMain::LotEnd_Run()
{
	//if (!m_bUnloadLotEndAll) return FALSE;

	if (Get_IsAutoRun()) return FALSE;
	if (g_dlgWork.SearchMZCVInfo() >= 0) return FALSE;
	if (g_dlgWork.SearchMZElevInfo(0) < 0 && g_dlgWork.SearchMZElevInfo(1) < 0 ) return FALSE;

	if(gData.bAgingMode)
	{
		g_dlgWork.InsertMGZTestInfo(144);
		return FALSE;
	}
	
	if (gData.bCycleStop) g_dlgWork.PostMessage(UM_RESET_CYCLE_STOP, NULL, NULL);

	gData.bFirstLotStart = FALSE;

	g_objCommon.Set_LoadCVStop();
	//g_objCommon.Set_UnloadCVStop();
		
	CSingleLensDlg *pMainDlg = (CSingleLensDlg*)AfxGetApp()->GetMainWnd();
	//pMainDlg->Set_LampFlicker_UldRun(FALSE);
	//pMainDlg->Set_LampFlicker_UldOpen(FALSE);	

	g_dlgWork.PostMessage(UM_UPDATE_MZ_INFO, (WPARAM)0, NULL);	// All Clear
	
	Set_ClearRunData(FALSE);
	Reset_MainRunCase();
	
	m_pThreadUnloadCV = AfxBeginThread(Thread_UnloadCV, NULL);

	g_objMesAgent.Set_EquipState(eEquipState::IDLE);	

	CString strMsg;
	strMsg.Format("Run End");
	g_objCommon.Show_Alarm(strMsg, STATE_LOTEND);

	return TRUE;
}

UINT CSequenceMain::Thread_MainRun(LPVOID lpVoid)
{
	while (g_objSequenceMain.m_bThreadMainRun) {
		if (!g_objCommon.Check_MainEmgAir()) break;
		if (!g_objCommon.Check_MainDoor(TRUE)) break;
		if (!g_objCommon.Check_ServoOn()) break;
		if (!g_objCommon.Check_DirveAlarm()) break;
		if (!g_objCommon.Check_EndLimit()) break;
		if (!g_objCommon.Check_HomeDone()) break;

		if (!g_objSequenceMain.LoadConveyorRun()) break;	//  1. (Error : 3100)
		if (!g_objSequenceMain.MZElevRun()) break;	//  2. (Error : 3200)
		if (!g_objSequenceMain.FeederRun()) break;	//  3. (Error : 3300)
		if (!g_objSequenceMain.ZigPickerRun()) break;	//  4. (Error : 3400)
		if (!g_objSequenceMain.LensCleanerRun()) break;	//  5. (Error : 3500)
		if (!g_objSequenceMain.TopInspectorRun()) break;	//  6. (Error : 3600)
		if (!g_objSequenceMain.BtmInspectorRun()) break;	//  7. (Error : 3700)
		if (!g_objSequenceMain.MarkUnitRun()) break;	//  8. (Error : 3800)
		if (!g_objSequenceMain.MainIndexRun()) break;	//  9. (Error : 3900)
		if (!g_objSequenceMain.UnloadConveyorRun()) break;	// 10. (Error : 4000)
		if (!g_objSequenceMain.Run_Simulation()) break;

		if (g_objSequenceMain.LotEnd_Run()) break;
			
	}

	g_objSequenceMain.m_bThreadMainRun = FALSE;
	g_objSequenceMain.m_pThreadMainRun = NULL;

	return 0;
}



void CSequenceMain::Beep_Post(int nState, int nTime)
{
	if (nTime < 500) nTime = 500;

	if (nState == 0) {	// Lot End (Alarm state)
		

	} else if (nState == 1) {	// NG Full
	
	}
	g_objAJinAXL.Write_Output(12);
	theApp.uSleep(nTime);

	g_objAJinAXL.Write_Output(12);
}

//  1. (Error : 3100)
BOOL CSequenceMain::LoadConveyorRun()
{
	static int nDetectCnt[6] = {0, 0, 0, 0, 0, 0}; 
	static DWORD dwTick = 0;

	if(gData.bLdMZWait)
	{
		g_objCommon.Set_LoadCVStop();
		return TRUE;
	}
	if( gData.bCycleStop)
	{
		g_objCommon.Set_LoadCVStop(); m_nLoadConveyorCase = 0;
		return TRUE;
	}

	if( gData.bElvLoadWait || gData.bFeederWorkWait || gData.bElvSlideOverWait || gData.bElvUnloadWait)
	{
		m_nLoadConveyorCase = 0; //eLoadCVBr::Check
		return TRUE;
	}

	if(gData.bAgingMode)	
	{
		if(( g_dlgWork.SearchMZElevInfo(0) > 0 || g_dlgWork.SearchMZElevInfo(1) > 0 ) 
			&& g_dlgWork.SearchMZCVInfo() > 0 
			&& GetTickCount() - dwTick > 5000 )
		{
			dwTick = GetTickCount();
			m_pDX00->iLdCVMZExist5 = TRUE;			
		}

		if(m_pDX00->iLdCVMZExist5)
		{
			m_pDX00->iLdCVMZExist1R = TRUE; m_pDX00->iLdCVMZExist5 = FALSE;
		}
	}

	if(gData.bSimulMode)
	{
	/*	if( GetTickCount() - dwTick > 5000 )
		{
			dwTick = GetTickCount();
			m_pDX00->iLdCVMZExist5 = TRUE;			
		}*/

		if(m_pDX00->iLdCVMZExist5)
		{
			m_pDX00->iLdCVMZExist1R = TRUE; m_pDX00->iLdCVMZExist5 = FALSE;
		}
	}

	if(m_nLoadConveyorCase == eLoadCVBr::Check && 
		(m_pDX00->iLdCVMZExist1R || m_pDX00->iLdCVMZExist2 || m_pDX00->iLdCVMZExist3 || m_pDX00->iLdCVMZExist4 || m_pDX00->iLdCVMZExist5)
		&& (g_dlgWork.SearchMZCVInfo() > 0 || (m_pEquipData->bUseMES || m_pEquipData->bUseBarcodeMGZ ) ))
	{
		m_nLoadConveyorCase = 1; m_nLoadConveyorLoop.Set_LoopTime(5000);
	}
	else if(m_nLoadConveyorCase == eLoadCVBr::Check && 
		!m_pDX00->iLdCVMZExist1R && !m_pDX00->iLdCVMZExist2 && !m_pDX00->iLdCVMZExist3 && !m_pDX00->iLdCVMZExist4 && !m_pDX00->iLdCVMZExist5)
	{
		g_objCommon.Set_LoadCVStop();
		return TRUE;
	}

	switch(m_nLoadConveyorCase)
	{
	case eLoadCVBr::Check:
		m_nLoadConveyorLoop.Set_LoopTime(25000);
		return TRUE;
	case 1:		
		m_nLoadConveyorLoop.Takt_Save(1, m_nLoadConveyorCase, "Load Stopper 1 Up");
		g_objCommon.Set_LdStopper1Up();		
		m_nLoadConveyorCase++; m_nLoadConveyorLoop.Set_LoopTime(25000);
		break;
	case 2:	
		if(g_objCommon.Get_LdStopper1Up())
		{
			dwTick = GetTickCount();
			if(!m_pDX00->iLdCVMZExist1R )
			{
				m_nLoadConveyorLoop.Takt_Save(1, m_nLoadConveyorCase, "Load CV CW Run");
				g_objCommon.Set_LoadCVRunCW();
				m_nLoadConveyorCase++; m_nLoadConveyorLoop.Set_LoopTime(25000);
			}
			else if(m_pDX00->iLdCVMZExist1R)
			{
				m_nLoadConveyorLoop.Takt_Save(1, m_nLoadConveyorCase, "MGZ Already On Exist 1");
				m_nLoadConveyorCase++; m_nLoadConveyorLoop.Set_LoopTime(25000);
			}
		}		
		break;
	case 3:

		if(m_pDX00->iLdCVMZExist1R )
		{
			m_nLoadConveyorLoop.Takt_Save(1, m_nLoadConveyorCase, "Load CV Stop");
			g_objCommon.Set_LoadCVStop();			
			m_nLoadConveyorCase++; m_nLoadConveyorLoop.Set_LoopTime(25000);
		}		
		else if(GetTickCount() - dwTick > 10000)
		{
			m_nLoadConveyorLoop.Takt_Save(1, m_nLoadConveyorCase, "Load CV Stop and return to 0");
			g_objCommon.Set_LoadCVStop();
			m_nLoadConveyorCase = 0; m_nLoadConveyorLoop.Set_LoopTime(25000);
		}
		break;
	case 4:
		m_nLoadConveyorCase++; m_nLoadConveyorLoop.Set_LoopTime(5000);		
		break;
	case 5:
		if(!m_pDX00->iElvMZExist1 || !m_pDX00->iElvMZExist2)
		{
			nDetectCnt[0]++;nDetectCnt[1] = 0; 
			if(nDetectCnt[0] < 5) return TRUE;

			m_nLoadConveyorLoop.Takt_Save(1, m_nLoadConveyorCase, "Elv Start");
						
			g_objCommon.Set_LdStopper1Down();
			g_objCommon.Move_Position(AX_MZ_ELEVATOR_Z, eElv_Z::FromLdCV);
			m_nMZElevCase = ElvBranch::Start; 

			m_nLoadConveyorCase++; m_nLoadConveyorLoop.Set_LoopTime(5000);
		}		
		else if(m_pDX00->iElvMZExist1 && m_pDX00->iElvMZExist2)
		{
			nDetectCnt[1]++; nDetectCnt[0] = 0; 
			if(nDetectCnt[1] < 5) return TRUE;
						
			m_nLoadConveyorLoop.Takt_Save(1, m_nLoadConveyorCase, "Return to 0");
			m_nLoadConveyorCase = 0; m_nLoadConveyorLoop.Set_LoopTime(5000);
		}
		else
		{
			for(int i = 0; i < 5; i++) nDetectCnt[i] = 0;
		}
		return TRUE;
	case 6:
		if(g_objCommon.Get_LdStopper1Down())
		{
			m_nLoadConveyorLoop.Takt_Save(1, m_nLoadConveyorCase, "go to Elv Wait");
			m_nLoadConveyorCase = eLoadCVBr::ElvWait; m_nLoadConveyorLoop.Set_LoopTime(5000);
		}
		break;
	case eLoadCVBr::ElvWait: //wait 
		m_nLoadConveyorLoop.Set_LoopTime(5000);
		return TRUE;
	}
	
	// 1. (Error : 3100)
	if (m_nLoadConveyorLoop.Over_LoopTime()) 
	{		
		g_objCommon.Show_Error(3100 + m_nLoadConveyorCase);
		return FALSE;
	}

	return TRUE;
}

//  2. (Error : 3400)
BOOL CSequenceMain::MZElevRun()
{
	static int  nMZNo = 0;
	static int  nMZCnt = 0;
	static int	nMZDetectCnt[6] = {0,0,0,0,0,0};
	static DWORD dwTick1 = 0, dwTick2 = 0;
	static int	nBarcodeIdx = 0;

	if(gData.bFeederWorkWait) return TRUE;	

	//Suppose MZ on Right of Elev
	switch(m_nMZElevCase)
	{
	case 0:
		m_nMZElevLoop.Set_LoopTime(5000);
		return TRUE;
	case ElvBranch::Start:
		if( gData.bCycleStop)
		{			
			m_nMZElevCase = 0; return TRUE;
		}

		if(g_objCommon.Get_LdStopper1Down() && g_objCommon.Check_Position(AX_MZ_ELEVATOR_Z, eElv_Z::FromLdCV))
		{					
			m_nMZElevLoop.Takt_Save(2, m_nMZElevCase, "Load MZ Elev Start");
			m_nMZElevCase++; m_nMZElevLoop.Set_LoopTime(5000);			
		}	
		return TRUE;
	case 2:
		if(!m_pDX00->iElvMZExist1 && !m_pDX00->iElvMZExist2)
		{	
			nMZDetectCnt[0]++;
			if(nMZDetectCnt[0] > 5)
			{
				m_nMZElevLoop.Takt_Save(2, m_nMZElevCase, "Load MZ from Load CV to Elv(Load)");
				for(int i = 0; i < 6; i++) nMZDetectCnt[i] = 0;

				dwTick1 = GetTickCount();

				g_objCommon.Set_ElevLift1Down(); theApp.uSleep(5);
				g_objCommon.Set_ElevLift2Down(); theApp.uSleep(5);
				g_objCommon.Set_LoadCVRunCW();theApp.uSleep(15);
				g_objCommon.Set_ElevCVRunCW();theApp.uSleep(15);

				gData.bElvLoadWait = TRUE;	
				m_nMZElevCase = ElvBranch::LoadMZ; m_nMZElevLoop.Set_LoopTime(30000);
				
			}
							
		}
		else if (!m_pDX00->iElvMZExist1 && m_pDX00->iElvMZExist2)
		{				
			nMZDetectCnt[1]++;
			if(nMZDetectCnt[1] > 5)
			{
				m_nMZElevLoop.Takt_Save(2, m_nMZElevCase, "Load MZ from Load CV to Elv(Rdy)");
				for(int i = 0; i < 6; i++) nMZDetectCnt[i] = 0;
				
				dwTick1 = GetTickCount();

				g_objCommon.Set_ElevLift1Down(); theApp.uSleep(10);
				g_objCommon.Set_ElevLift1Out(); theApp.uSleep(10);
				g_objCommon.Set_LoadCVRunCW();theApp.uSleep(5); //CW E¸AuCI·A¸e CCWμμ True ·I CØ¾ßCO 
				g_objCommon.Set_ElevCVRunCW();

				gData.bElvLoadWait = TRUE;	
				m_nMZElevCase = ElvBranch::RdyMZ; m_nMZElevLoop.Set_LoopTime(30000);					
			}				
		}
		else if(m_pDX00->iElvMZExist1 && !m_pDX00->iElvMZExist2)
		{			
			nMZDetectCnt[2]++;
			if(nMZDetectCnt[2] > 5)
			{
				m_nMZElevLoop.Takt_Save(2, m_nMZElevCase, "Slide Over");
				dwTick1 = GetTickCount();

				for(int i = 0; i < 6; i++) nMZDetectCnt[i] = 0;
				gData.bElvSlideOverWait = TRUE;
				m_nLoadConveyorCase = eLoadCVBr::Check;
								
				m_nMZElevCase = ElvBranch::SlideOver; m_nMZElevLoop.Set_LoopTime(30000);					
			}
				
		}
		else if(m_pDX00->iElvMZExist1 && m_pDX00->iElvMZExist2)
		{			
			nMZDetectCnt[3]++;
			if(nMZDetectCnt[3] > 5)
			{
				dwTick1 = GetTickCount();
				m_nMZElevLoop.Takt_Save(2, m_nMZElevCase, "Elv Already Full");
				m_nLoadConveyorCase = eLoadCVBr::Check;
				for(int i = 0; i < 6; i++) nMZDetectCnt[i] = 0;
				m_nMZElevCase = 20; m_nMZElevLoop.Set_LoopTime(30000);
				
			}					
		}		
		else 	
		{	
			m_nMZElevLoop.Takt_Save(2, m_nMZElevCase, "Elv Else Case");
			nMZDetectCnt[5]++;
			if(nMZDetectCnt[5] > 5)
			{
				for(int i = 0; i < 6; i++) nMZDetectCnt[i] = 0;
				

				m_nMZElevCase = 0; m_nMZElevLoop.Set_LoopTime(30000);			
			}				
		}
		return TRUE;
	case ElvBranch::LoadMZ:	
		if(gData.bAgingMode )
		{
			if(m_pDX00->iLdCVMZExist1R)
			{
				m_pDX00->iElvMZExist2 = TRUE; m_pDX00->iLdCVMZExist1R = FALSE;
				m_nMZElevCase = 4;m_nMZElevLoop.Set_LoopTime(10000);
				break;
			}
		}

		if(gData.bSimulMode)
		{
			if(m_pDX00->iLdCVMZExist1R)
			{
				m_pDX00->iElvMZExist1 = TRUE; m_pDX00->iLdCVMZExist1R = FALSE;				
				break;
			}
		}
		
		if(m_pEquipData->bUseMES || m_pEquipData->bUseBarcodeMGZ)
		{
			if(m_pDX00->iElvMZExist1)
			{
				m_nMZElevLoop.Takt_Save(2, m_nMZElevCase, "Elev Exist 1 Detect");	

				g_objCommon.Set_LoadCVStop(); theApp.uSleep(5);
				g_objCommon.Set_ElevCVStop(); theApp.uSleep(5);
				
				m_nMZElevCase = 71; m_nMZElevLoop.Set_LoopTime(gData.nLTime[eLT::CV]);						
			}	
		}
		else
		{
			if(m_pDX00->iElvMZExist1)
			{
				m_nMZElevLoop.Takt_Save(2, m_nMZElevCase, "Load CV CW Stop & Elev CV CW Start");
				g_objCommon.Set_LoadCVStop(); theApp.uSleep(5);
				g_objCommon.Set_LoadCVRunCCW(); theApp.uSleep(5);
				g_objCommon.Set_ElevCVRunCW();
				m_nMZElevCase++; m_nMZElevLoop.Set_LoopTime(10000);							
			}	
		}
		break;
	case 71:
		if(m_nMZElevLoop.Waiting_Time(500))
		{
			m_nMZElevLoop.Takt_Save(2, m_nMZElevCase, "Barcode Set Trigger - MZ");
			dwTick1 = GetTickCount();
			m_strBarcode[eBarcode::MZ-1].Empty(); g_objBarcodeLot_Cognex.Set_Trigger(eBarcode::MZ,TRUE);
			/*if(gData.bSimulMode)
			{
				gData.sTempMZID.Format("SkipedMZ-%d", nBarcodeIdx++); 
				m_nMZElevCase = 79; m_nMZElevLoop.Set_LoopTime(10000);	
				break;
			}*/
			m_nMZElevCase++; m_nMZElevLoop.Set_LoopTime(10000);		
		}		
		break;
	case 79:		
		m_nMZElevLoop.Takt_Save(2, m_nMZElevCase, "Set_BarcodeLot");
		if(nBarcodeIdx > 999) nBarcodeIdx = 0;
		m_strBarcode[eBarcode::MZ-1] = gData.sTempMZID; gData.sTempMZID.Empty();
		gMes.sMGZID[eMZ::Load] = m_strBarcode[eBarcode::MZ-1];

		gData.sMZID[eMZBuffer::Load] = gMes.sMGZID[eMZ::Load];
		g_dlgWork.Set_MZInfo(eMZ::Load, gData.sMZID[eMZBuffer::Load]);	

		g_objBarcodeLot_Cognex.Set_BarcodeLot(eBarcode::MZ, m_strBarcode[eBarcode::MZ-1]);
		m_strBarcode[eBarcode::MZ-1].Empty();
		m_nMZElevCase = 74;m_nMZElevLoop.Set_LoopTime(10000);		
		break;
	case 72:
		if(GetTickCount() - dwTick1 < 3000)
		{
			m_strBarcode[eBarcode::MZ-1] = g_objBarcodeLot_Cognex.Get_BarcodeLot(eBarcode::MZ);
			if(gData.bSimulMode || gData.bAgingMode)
			{
				m_strBarcode[eBarcode::MZ-1].Format("TestMZ-%d", nBarcodeIdx++); 				
			}
			if (m_strBarcode[eBarcode::MZ-1] != "" && m_strBarcode[eBarcode::MZ-1] !="NG") 
			{
				m_nMZElevLoop.Takt_Save(2, m_nMZElevCase, "Set_MGZIDReport");
				gMes.sMGZID[eMZ::Load] = m_strBarcode[eBarcode::MZ-1]; m_strBarcode[eBarcode::MZ-1].Empty();
				
				gMes.bMGZIDReported = FALSE;
				
				gData.sMZID[eMZBuffer::Load] = gMes.sMGZID[eMZ::Load];
				g_dlgWork.Set_MZInfo(eMZ::Load, gData.sMZID[eMZBuffer::Load]);				

				gMes.bLotStart = FALSE;

				gMes.nElevPos = eMZ::Load;
				if(m_pEquipData->bUseMES) g_objMesAgent.Set_MGZIDReport(1, gMes.sMGZID[eMZ::Load]);
				m_nMZElevCase++; m_nMZElevLoop.Set_LoopTime(10000);
			}			
		}			 
		break;
	case 73:		
		//if(gMes.bMGZIDReported || m_pEquipData->bUseBarcodeMGZ)
		if(gMes.bLotStart && m_pEquipData->bUseMES) 
		{
			m_nMZElevLoop.Takt_Save(2, m_nMZElevCase, "bMGZIDReported");
			g_objCommon.Set_LoadCVStop(); theApp.uSleep(5);
			g_objCommon.Set_LoadCVRunCCW(); theApp.uSleep(5);
			g_objCommon.Set_ElevCVRunCW();

			gMes.bMGZIDReported = FALSE;
			m_nMZElevCase = 75; m_nMZElevLoop.Set_LoopTime(10000);
		}
		else if(!m_pEquipData->bUseMES)
		{
			m_nMZElevLoop.Takt_Save(2, m_nMZElevCase, "Run C/V s");
			g_objCommon.Set_LoadCVStop(); theApp.uSleep(5);
			g_objCommon.Set_LoadCVRunCCW(); theApp.uSleep(5);
			g_objCommon.Set_ElevCVRunCW();
			m_nMZElevCase = 75; m_nMZElevLoop.Set_LoopTime(10000);
		}
		break;
	case 74: //  retry 
		m_nMZElevLoop.Takt_Save(2, m_nMZElevCase, "Set_MGZIDReport");
		gMes.nElevPos = eMZ::Load;
		if(m_pEquipData->bUseMES) g_objMesAgent.Set_MGZIDReport(1, gMes.sMGZID[eMZ::Load]);
		m_nMZElevCase = 73; m_nMZElevLoop.Set_LoopTime(10000);
		break;
	case 75:
		m_nMZElevLoop.Takt_Save(2, m_nMZElevCase, "Set_PPSelectedReport");
		gMes.bPPConfirm = FALSE;		
		m_nMZElevCase++; m_nMZElevLoop.Set_LoopTime(10000);
		//if(m_pEquipData->bUseMES) g_objMesAgent.Set_PPSelectedReport(gMes.sHostLotID[eMZ::Load], gMes.sMGZID[eMZ::Load], gMes.sHostRecipe[eMZ::Load]);
		break;
	case 76:
		//if(gMes.bPPConfirm || m_pEquipData->bUseBarcodeMGZ)
		{
			m_nMZElevLoop.Takt_Save(2, m_nMZElevCase, "bPPConfirm");
			
			gMes.bLotStart = FALSE;
			//if(m_pEquipData->bUseMES) g_objMesAgent.Set_PPUploadCompletedReport(gMes.sHostLotID[eMZ::Load], gMes.sMGZID[eMZ::Load], gMes.sHostRecipe[eMZ::Load]);
			m_nMZElevCase = 4; m_nMZElevLoop.Set_LoopTime(10000);
		}
		break;
	case 77:		
		m_nMZElevLoop.Takt_Save(2, m_nMZElevCase, "Set_PPUploadCompletedReport");
		m_nMZElevCase++; m_nMZElevLoop.Set_LoopTime(10000);
		//if(m_pEquipData->bUseMES) g_objMesAgent.Set_PPUploadCompletedReport(gMes.sHostLotID[eMZ::Load], gMes.sMGZID[eMZ::Load], gMes.sHostRecipe[eMZ::Load]);
		break;
	case 78:
		if(!gMes.bLotStart) break;
		m_nMZElevLoop.Takt_Save(2, m_nMZElevCase, "Lot Start RCMD Done");
		m_nMZElevCase = 4; m_nMZElevLoop.Set_LoopTime(10000);
		break;
	case 4:
		if(gData.bAgingMode || gData.bSimulMode)
		{
			m_pDX00->iElvMZExist2 = TRUE; m_pDX00->iElvMZExist1 = FALSE;
		}		
		if(m_pDX00->iElvMZExist2)
		{
			m_nMZElevLoop.Takt_Save(2, m_nMZElevCase, "Elev CV CW Stop & Stopper2 Out");
			g_objCommon.Set_ElevCVStop(); theApp.uSleep(5);
			g_objCommon.Set_LoadCVStop(); theApp.uSleep(5);
			g_objCommon.Set_ElevLift2Out();
			
			m_nMZElevCase++; m_nMZElevLoop.Set_LoopTime(gData.nLTime[eLT::CV]);
			
		}
		return TRUE;
	case 5:
		if(g_objCommon.Get_ElevLift2Out() && g_objCommon.Get_ElevLift2Down())
		{
			if(!m_nMZElevLoop.Waiting_Time(1000)) break;

			m_nMZElevLoop.Takt_Save(2, m_nMZElevCase, "Elev Stopper2 Up");
			g_objCommon.Set_ElevLift2Up();						
			m_nMZElevCase++; m_nMZElevLoop.Set_LoopTime(gData.nLTime[eLT::CV]);			
		}
		break;
	case 6:
		if(g_objCommon.Get_ElevLift2Out() && g_objCommon.Get_ElevLift2Up())
		{
			if(!m_nMZElevLoop.Waiting_Time(1000)) break;

			m_nMZElevLoop.Takt_Save(2, m_nMZElevCase, "Elev Stopper2 In");
			g_objCommon.Set_ElevLift2In();
			m_nMZElevCase++; m_nMZElevLoop.Set_LoopTime(gData.nLTime[eLT::CV]);			
		}
		break;
	case 7:
		if(g_objCommon.Get_ElevLift2In() && g_objCommon.Get_ElevLift2Up())
		{			
			if(m_pEquipData->bUseMES)
			{
				m_nMZElevLoop.Takt_Save(2, m_nMZElevCase, "Job Lot Start - MES");
				nMZNo++; if(nMZNo > 3) nMZNo = 1;
				g_dlgWork.Init_TempLensMap(eMZ::Load);

				for(int i = 0; i < 10; i++)
				{
					gData.sLotIDElevLoad[i] = gMes.sHostLotID[eMZ::Load];
					gData.sMZIDElevLoad[i] = gMes.sHostMGZID[eMZ::Load];
					gData.nMZNoMZLoad[i] = nMZNo;
					gData.sZigIDElevLoad[i] = gData.sZigID[eMZ::Load][i];
					gData.sRecipeElevLoad[i] = m_pEquipData->sModelName;//gMes.sHostRecipe[eMZ::Load];
				}	
			}
			else if( m_pEquipData->bUseBarcodeMGZ || m_pEquipData->bUseBarcodeCtZig)
			{
				m_nMZElevLoop.Takt_Save(2, m_nMZElevCase, "Job Lot Start - MES");
				nMZNo++; if(nMZNo > 3) nMZNo = 1;
				g_dlgWork.Init_TempLensMap(eMZ::Load);

				for(int i = 0; i < 10; i++)
				{
					gData.sLotIDElevLoad[i] = gData.sMZID[eMZBuffer::Load];
					gData.sMZIDElevLoad[i] = gData.sMZID[eMZBuffer::Load];
					gData.nMZNoMZLoad[i] = nMZNo;
					gData.sZigIDElevLoad[i] = gData.sZigID[eMZ::Load][i];
					gData.sRecipeElevLoad[i] = m_pEquipData->sModelName;//gMes.sHostRecipe[eMZ::Load];
				}	

			}
			else
			{
				//Info Processing 
				//Check MZ ID if Exist Move Infomation to Loading MZ UI
				m_nMZElevLoop.Takt_Save(2, m_nMZElevCase, "Job Lot Start - Manual");
				int nFrom = g_dlgWork.SearchMZCVInfo();
				int nTo = g_dlgWork.SearchMZElevInfo(eMZ::Load);

				if(nTo != -1)
				{
					nMZNo++; if(nMZNo > 3) nMZNo =1;
					g_dlgWork.TransferMZInfo(nFrom, eMZ::Load, m_pEquipData->nVisionDir);

					for(int i = 0; i < 10; i++)
					{
						gData.sLotIDElevLoad[i] = gMes.sHostLotID[eMZ::Load];
						gData.sMZIDElevLoad[i] = gData.sMZID[eMZ::Load];
						gData.nMZNoMZLoad[i] = nMZNo;
						gData.sZigIDElevLoad[i] = gData.sZigID[eMZ::Load][i];
						gData.sRecipeElevLoad[i] = m_pEquipData->sModelName;
					}				
					g_dlgWork.PostMessage(UM_UPDATE_MZ_INFO, (int)eMZ::Load, NULL);	
				}
			}
			
			if(m_pEquipData->bUseMES) 
			{
				gData.nCtZigTotalCnt[eMZ::Load] = 0;
				gData.nLensTotalCnt[eMZ::Load] = 0;
								
				g_objMesAgent.Set_LotStartedReport(gMes.sHostLotID[eMZ::Load], gMes.sHostMGZID[eMZ::Load], gMes.sHostRecipe[eMZ::Load]);
				
				g_objInspector.Set_RecipeLoad("", "", "", "L1",nMZNo);
				g_objInspector.Set_LotStart(gData.sMZIDElevLoad[gData.nTNoPick[eMZ::Load]-1], nMZNo, gData.nCtZigTotalCnt[eMZ::Load] , gData.nLensTotalCnt[eMZ::Load], gMes.sHostRecipe[eMZ::Load]);
				g_objDispatcher.Set_LotStart(nMZNo, gData.sMZIDElevLoad[gData.nTNoPick[eMZ::Load]-1], gData.nCtZigTotalCnt[eMZ::Load] , gData.nLensTotalCnt[eMZ::Load]); // 이떄 Total Cnt 들 집계가 안될텐데
				
				if(m_pEquipData->bUseAutoRecipeChange) m_nMZElevCase = 92;
				else m_nMZElevCase++; 
				m_nMZElevLoop.Set_LoopTime(5000);		
			}
			else if(!m_pEquipData->bUseMES && m_pEquipData->bUseBarcodeMGZ)
			{
				gData.nCtZigTotalCnt[eMZ::Load] = 0;
				gData.nLensTotalCnt[eMZ::Load] = 0;
				g_objInspector.Set_LotStart(gData.sMZIDElevLoad[gData.nTNoPick[eMZ::Load]-1], nMZNo, gData.nCtZigTotalCnt[eMZ::Load] , gData.nLensTotalCnt[eMZ::Load], m_pEquipData->sModelName);
				g_objDispatcher.Set_LotStart(nMZNo, gData.sMZIDElevLoad[gData.nTNoPick[eMZ::Load]-1], gData.nCtZigTotalCnt[eMZ::Load] , gData.nLensTotalCnt[eMZ::Load]); // 이떄 Total Cnt 들 집계가 안될텐데
				m_nMZElevCase++; m_nMZElevLoop.Set_LoopTime(5000);		
			}
			else
			{			
				gLot.nLensCount[nMZNo-1] = gData.nLensTotalCnt[eMZ::Load];
				g_objInspector.Set_LotStart(gData.sMZIDElevLoad[gData.nTNoPick[eMZ::Load]-1], nMZNo, gData.nCtZigTotalCnt[eMZ::Load] , gData.nLensTotalCnt[eMZ::Load], m_pEquipData->sModelName);
				g_objDispatcher.Set_LotStart(nMZNo, gData.sMZIDElevLoad[gData.nTNoPick[eMZ::Load]-1], gData.nCtZigTotalCnt[eMZ::Load] , gData.nLensTotalCnt[eMZ::Load]); // 이떄 Total Cnt 들 집계가 안될텐데
				m_nMZElevCase++; m_nMZElevLoop.Set_LoopTime(5000);		
			}
						
		}
		break;
	case 92:
		m_sRecipe = gMes.sHostRecipe[eMZ::Load];
		if(m_sRecipe != "")
		{
			if(m_sRecipe == "L1")
			{
				if(!Get_RecipeData(eVision::TC, "P1")) break;
				if(!Get_RecipeData(eVision::BC, "P1")) break;
				if(!Get_RecipeData(eVision::T2, "P1")) break;				
			}
			if(m_sRecipe == "L2")
			{
				if(!Get_RecipeData(eVision::TC, "P2")) break;
				if(!Get_RecipeData(eVision::BC, "P2")) break;
				if(!Get_RecipeData(eVision::T2, "P2")) break;
				//g_objInspector.Set_RecipeLoad("TC", "", "", "L2", nMZNo);
			}
			if(m_sRecipe == "L3")
			{
				if(!Get_RecipeData(eVision::TC, "P3")) break;
				if(!Get_RecipeData(eVision::BC, "P3")) break;
				if(!Get_RecipeData(eVision::T2, "P3")) break;
				//g_objInspector.Set_RecipeLoad("TC", "", "", "L3", nMZNo);
			}
			if(m_sRecipe == "L4")
			{
				if(!Get_RecipeData(eVision::TC, "P4")) break;
				if(!Get_RecipeData(eVision::BC, "P4")) break;
				if(!Get_RecipeData(eVision::T2, "P4")) break;
				//g_objInspector.Set_RecipeLoad("TC", "", "", "L4", nMZNo);
			}
			m_strLog.Format("MZID:%s, TrayID:%s, Recipe:%s, TopVision", gMes.sHostMGZID[eMZ::Load], "", m_sRecipe);
			g_objLogFile.Save_TestLog(m_strLog);
			m_nTopInspectCase++; m_nTopInspectLoop.Set_LoopTime(10000);	
		}
		break;
	case 93:
		if(gData.bRcpChange[eVision::TC] && gData.bRcpChange[eVision::BC] && gData.bRcpChange[eVision::T2] )
		{
			m_nTopInspectCase = 8; m_nTopInspectLoop.Set_LoopTime(10000);	
		}
		break;
	case 94:
		g_objInspector.Set_LotStart(gData.sMZIDElevLoad[gData.nTNoPick[eMZ::Load]-1], nMZNo, gData.nCtZigTotalCnt[eMZ::Load] , gData.nLensTotalCnt[eMZ::Load], gMes.sHostRecipe[eMZ::Load]);
		if(m_pEquipData->bUseAutoRecipeChange) m_nMZElevCase = 92;
		else m_nMZElevCase = 8; 
		m_nMZElevLoop.Set_LoopTime(5000);
		break;

	case 8:
		if(!g_objInspector.Check_LotReady()) break;

		m_nMZElevLoop.Takt_Save(2, m_nMZElevCase, "Check_LotReady");
		gData.bElvLoadWait = FALSE;	
		m_nLoadConveyorCase = eLoadCVBr::Check;
		m_nMZElevCase = 20;	m_nMZElevLoop.Set_LoopTime(5000);	
		break;
	case 9:
		m_nMZElevLoop.Takt_Save(2, m_nMZElevCase, "Set_LotStart");
		g_objInspector.Set_LotStart(gData.sMZIDElevLoad[gData.nTNoPick[eMZ::Load]-1], nMZNo, gData.nCtZigTotalCnt[eMZ::Load] , gData.nLensTotalCnt[eMZ::Load],"Model");
		g_objDispatcher.Set_LotStart(nMZNo, gData.sMZIDElevLoad[gData.nTNoPick[eMZ::Load]-1], gData.nCtZigTotalCnt[eMZ::Load] , gData.nLensTotalCnt[eMZ::Load]); // 이떄 Total Cnt 들 집계가 안될텐데
		m_nMZElevCase = 8;	m_nMZElevLoop.Set_LoopTime(5000);	
		break;
	

	case ElvBranch::RdyMZ:
		if(gData.bAgingMode || gData.bSimulMode)
		{
			if(m_pDX00->iLdCVMZExist1R)
			{
				m_pDX00->iElvMZExist1 = TRUE; m_pDX00->iLdCVMZExist1R = FALSE;
			}
		}
		
		if(m_pEquipData->bUseMES || m_pEquipData->bUseBarcodeMGZ || m_pEquipData->bUseBarcodeCtZig)
		{
			if(m_pDX00->iElvMZExist1)
			{
				m_nMZElevLoop.Takt_Save(2, m_nMZElevCase, "Load CV CW Stop & Elev CV CW Start");
				g_objCommon.Set_ElevCVStop();theApp.uSleep(5);
				g_objCommon.Set_LoadCVStop();theApp.uSleep(5);
								
				g_objCommon.Set_ElevLift1Out();
				m_nMZElevCase = 81; m_nMZElevLoop.Set_LoopTime(10000);
				
			}
		}
		else
		{
			if(m_pDX00->iElvMZExist1)
			{
				m_nMZElevLoop.Takt_Save(2, m_nMZElevCase, "Load CV CW Stop & Elev CV CW Start");

				g_objCommon.Set_LoadCVStop(); theApp.uSleep(5);
				g_objCommon.Set_LoadCVRunCCW(); theApp.uSleep(5);
				g_objCommon.Set_ElevCVStop();
				m_nMZElevCase++; m_nMZElevLoop.Set_LoopTime(10000);

			}	
		}
		break;
	case 81:
		if(m_nMZElevLoop.Waiting_Time(500))
		{
			m_nMZElevLoop.Takt_Save(2, m_nMZElevCase, "Set_Trigger");
			dwTick1 = GetTickCount();
			m_strBarcode[eBarcode::MZ-1].Empty(); g_objBarcodeLot_Cognex.Set_Trigger(eBarcode::MZ,TRUE);
			/*if(gData.bSimulMode)
			{
				gData.sTempMZID.Format("SkipedMZ-%d", nBarcodeIdx++); 
				m_nMZElevCase = 89; m_nMZElevLoop.Set_LoopTime(10000);	
				break;
			}*/

			m_nMZElevCase++; m_nMZElevLoop.Set_LoopTime(10000);
		}		
		break;
	case 89:		
		m_nMZElevLoop.Takt_Save(2, m_nMZElevCase, "Set_BarcodeLot");  
		if(nBarcodeIdx > 999) nBarcodeIdx = 0; 
		m_strBarcode[eBarcode::MZ-1] = gData.sTempMZID; gData.sTempMZID.Empty();
		gMes.sMGZID[eMZ::Ready] = m_strBarcode[eBarcode::MZ-1];

		gData.sMZID[eMZBuffer::Ready] = gMes.sMGZID[eMZ::Ready];
		g_dlgWork.Set_MZInfo(eMZ::Ready, gData.sMZID[eMZBuffer::Ready]);

		g_objBarcodeLot_Cognex.Set_BarcodeLot(eBarcode::MZ, m_strBarcode[eBarcode::MZ-1]);
		m_strBarcode[eBarcode::MZ-1].Empty();
		m_nMZElevCase = 84;m_nMZElevLoop.Set_LoopTime(10000);		
		break;
	case 82:
		if(GetTickCount() - dwTick1 < 3000)
		{
			m_strBarcode[eBarcode::MZ-1] = g_objBarcodeLot_Cognex.Get_BarcodeLot(eBarcode::MZ);
			if(gData.bSimulMode || gData.bAgingMode)
			{
				m_strBarcode[eBarcode::MZ-1].Format("TestMZ-%d", nBarcodeIdx++); 				
			}
			if (m_strBarcode[eBarcode::MZ-1] != "" && m_strBarcode[eBarcode::MZ-1] != "NG") 
			{				
				m_nMZElevLoop.Takt_Save(2, m_nMZElevCase, "Set_MGZIDReport");
				gMes.sMGZID[eMZ::Ready] = m_strBarcode[eBarcode::MZ-1]; m_strBarcode[eBarcode::MZ-1].Empty();
				
				gMes.bMGZIDReported = FALSE; 
								
				gData.sMZID[eMZBuffer::Ready] = gMes.sMGZID[eMZ::Ready];
				g_dlgWork.Set_MZInfo(eMZ::Ready, gData.sMZID[eMZBuffer::Ready]);	

				gMes.bLotStart = FALSE;

				gMes.nElevPos = eMZ::Ready;
				if(m_pEquipData->bUseMES)g_objMesAgent.Set_MGZIDReport(1, gMes.sMGZID[eMZ::Ready]);
				m_nMZElevCase++; m_nMZElevLoop.Set_LoopTime(10000);
			}			
		}			 
		break;	
	case 83:
		if(gMes.bLotStart && m_pEquipData->bUseMES) //if(m_pEquipData->bUseBarcodeMGZ)//if(gMes.bMGZIDReported || m_pEquipData->bUseBarcodeMGZ)
		{
			m_nMZElevLoop.Takt_Save(2, m_nMZElevCase, "bMGZIDReported");
			g_objCommon.Set_ElevCVStop(); theApp.uSleep(5);
			g_objCommon.Set_LoadCVRunCCW(); theApp.uSleep(5);
			
			gMes.bMGZIDReported = FALSE; 
			m_nMZElevCase = 85; m_nMZElevLoop.Set_LoopTime(10000);
		}
		else if(!m_pEquipData->bUseMES)
		{
			m_nMZElevLoop.Takt_Save(2, m_nMZElevCase, "bMGZIDReported");
			g_objCommon.Set_ElevCVStop(); theApp.uSleep(5);
			g_objCommon.Set_LoadCVRunCCW(); theApp.uSleep(5);		
			m_nMZElevCase = 85; m_nMZElevLoop.Set_LoopTime(10000);
		}
		break;
	case 84: //  retry
		m_nMZElevLoop.Takt_Save(2, m_nMZElevCase, "Set_MGZIDReport");
		gMes.nElevPos = eMZ::Ready;
		m_nMZElevCase = 83; m_nMZElevLoop.Set_LoopTime(10000);
		if(m_pEquipData->bUseMES) g_objMesAgent.Set_MGZIDReport(1, gMes.sMGZID[eMZ::Ready]);
		
		break;
	case 85:
		m_nMZElevLoop.Takt_Save(2, m_nMZElevCase, "Set_PPSelectedReport");
		gMes.bPPConfirm = FALSE;		
		m_nMZElevCase++; m_nMZElevLoop.Set_LoopTime(10000);
		//if(m_pEquipData->bUseMES) g_objMesAgent.Set_PPSelectedReport(gMes.sHostLotID[eMZ::Ready], gMes.sMGZID[eMZ::Ready], gMes.sHostRecipe[eMZ::Ready]);
		break;
	case 86:
		//if(gMes.bPPConfirm || m_pEquipData->bUseBarcodeMGZ)
		{
			m_nMZElevLoop.Takt_Save(2, m_nMZElevCase, "Set_PPUploadCompletedReport");

			gMes.bLotStart = FALSE;
			//if(m_pEquipData->bUseMES) g_objMesAgent.Set_PPUploadCompletedReport(gMes.sHostLotID[eMZ::Ready], gMes.sMGZID[eMZ::Ready], gMes.sHostRecipe[eMZ::Ready]);
			m_nMZElevCase = 12; m_nMZElevLoop.Set_LoopTime(10000);
		}
		break;
	case 87:
		m_nMZElevLoop.Takt_Save(2, m_nMZElevCase, "");
		m_nMZElevCase++; m_nMZElevLoop.Set_LoopTime(10000);
		//if(m_pEquipData->bUseMES) g_objMesAgent.Set_PPUploadCompletedReport(gMes.sHostLotID[eMZ::Ready], gMes.sMGZID[eMZ::Ready], gMes.sHostRecipe[eMZ::Ready]);
		break;
	case 88:
		if(!gMes.bLotStart) break;
		m_nMZElevLoop.Takt_Save(2, m_nMZElevCase, "Lot Start RCMD Done");
		m_nMZElevCase = 12; m_nMZElevLoop.Set_LoopTime(10000);
		break;

	case 12:
		if(g_objCommon.Get_ElevLift1Out() && g_objCommon.Get_ElevLift1Down())
		{
			if(!m_nMZElevLoop.Waiting_Time(1000)) break;

			m_nMZElevLoop.Takt_Save(2, m_nMZElevCase, "Elev Stopper2 Up");
			g_objCommon.Set_LoadCVStop();theApp.uSleep(5);
			g_objCommon.Set_ElevLift1Up();
			
			m_nMZElevCase++; m_nMZElevLoop.Set_LoopTime(5000);			
		}
		break;
	case 13:		
		m_nMZElevCase++; m_nMZElevLoop.Set_LoopTime(5000);
		break;
	case 14:
		if(g_objCommon.Get_ElevLift1Out() && g_objCommon.Get_ElevLift1Up())
		{
			if(!m_nMZElevLoop.Waiting_Time(1000)) break;

			m_nMZElevLoop.Takt_Save(2, m_nMZElevCase, "Elev Stopper2 In");
			g_objCommon.Set_ElevLift1In();			

			m_nMZElevCase++; m_nMZElevLoop.Set_LoopTime(10000);			
		}
		break;
	case 15:
		if(g_objCommon.Get_ElevLift1In() && g_objCommon.Get_ElevLift1Up())
		{			
			if(m_pEquipData->bUseMES )
			{
				m_nMZElevLoop.Takt_Save(2, m_nMZElevCase, "Init_TempLensMap & Set_LotStartedReport");
				nMZNo++;if(nMZNo > 3) nMZNo =1;
				g_dlgWork.Init_TempLensMap(eMZ::Ready);
				for(int i = 0; i < 10; i++)
				{
					gData.sLotIDElevRdy[i] = gMes.sHostLotID[eMZ::Ready];
					gData.sMZIDElevReady[i] = gMes.sHostMGZID[eMZ::Ready];
					gData.nMZNoMZRdy[i] = nMZNo;
					gData.sZigIDElevReady[i] = gData.sZigID[eMZ::Ready][i];
					gData.sRecipeElevReady[i] = m_pEquipData->sModelName;//gMes.sHostRecipe[eMZ::Ready];									
				}			
			}
			else if(m_pEquipData->bUseBarcodeMGZ || m_pEquipData->bUseBarcodeCtZig)
			{
				m_nMZElevLoop.Takt_Save(2, m_nMZElevCase, "Init_TempLensMap & Set_LotStartedReport");
				nMZNo++;if(nMZNo > 3) nMZNo =1;
				g_dlgWork.Init_TempLensMap(eMZ::Ready);
				for(int i = 0; i < 10; i++)
				{
					gData.sLotIDElevRdy[i] = gData.sMZID[eMZBuffer::Ready];
					gData.sMZIDElevReady[i] = gData.sMZID[eMZBuffer::Ready];
					gData.nMZNoMZRdy[i] = nMZNo;
					gData.sZigIDElevReady[i] = gData.sZigID[eMZ::Ready][i];
					gData.sRecipeElevReady[i] = m_pEquipData->sModelName;//gMes.sHostRecipe[eMZ::Ready];									
				}	
			}
			else
			{
				//Info Processing 
				//Check MZ ID if Exist Move Infomation to Loading MZ UI
				m_nMZElevLoop.Takt_Save(2, m_nMZElevCase, "TransferMZInfo & Set_LotStartedReport");
				int nFrom = g_dlgWork.SearchMZCVInfo();
				int nTo = g_dlgWork.SearchMZElevInfo(eMZ::Ready);

				if(nTo != -1)
				{
					nMZNo++;if(nMZNo > 3) nMZNo = 1;
					g_dlgWork.TransferMZInfo(nFrom, eMZ::Ready, m_pEquipData->nVisionDir);

					for(int i = 0; i < 10; i++)
					{
						gData.sLotIDElevRdy[i] = gData.sMZID[eMZ::Ready];
						gData.sMZIDElevReady[i] = gData.sMZID[eMZ::Ready];
						gData.nMZNoMZRdy[i] = nMZNo;
						gData.sZigIDElevReady[i] = gData.sZigID[eMZ::Ready][i];
						gData.sRecipeElevReady[i] = m_pEquipData->sModelName;						
					}				
					g_dlgWork.PostMessage(UM_UPDATE_MZ_INFO, (int)eMZ::Ready, NULL);
				}
			}		

			if(m_pEquipData->bUseMES ) 
			{					
				gData.nCtZigTotalCnt[eMZ::Ready] = 0;
				gData.nLensTotalCnt[eMZ::Ready] = 0;

				g_objInspector.Set_RecipeLoad("", "", "", gMes.sHostRecipe[eMZ::Ready],nMZNo);
				g_objMesAgent.Set_LotStartedReport(gMes.sHostLotID[eMZ::Ready], gMes.sHostMGZID[eMZ::Ready], gMes.sHostRecipe[eMZ::Ready]);
				g_objInspector.Set_LotStart(gData.sMZIDElevReady[gData.nTNoPick[eMZ::Ready] - 1], nMZNo, gData.nCtZigTotalCnt[eMZ::Ready] , gData.nLensTotalCnt[eMZ::Ready],gMes.sHostRecipe[eMZ::Ready]);
				g_objDispatcher.Set_LotStart(nMZNo,gData.sMZIDElevLoad[gData.nTNoPick[eMZ::Ready]-1], gData.nCtZigTotalCnt[eMZ::Ready] , gData.nLensTotalCnt[eMZ::Ready]); // 이떄 Total Cnt 들 집계가 안될텐데
				
				if(m_pEquipData->bUseAutoRecipeChange) m_nMZElevCase = 95;
				else m_nMZElevCase++; 
				m_nMZElevLoop.Set_LoopTime(5000);
				
			}
			else if(!m_pEquipData->bUseMES && m_pEquipData->bUseBarcodeMGZ)
			{
				gData.nCtZigTotalCnt[eMZ::Ready] = 0;
				gData.nLensTotalCnt[eMZ::Ready] = 0;			
				g_objInspector.Set_LotStart(gData.sMZIDElevReady[gData.nTNoPick[eMZ::Ready] - 1], nMZNo, gData.nCtZigTotalCnt[eMZ::Ready] , gData.nLensTotalCnt[eMZ::Ready], m_pEquipData->sModelName);
				g_objDispatcher.Set_LotStart(nMZNo,gData.sMZIDElevLoad[gData.nTNoPick[eMZ::Ready]-1], gData.nCtZigTotalCnt[eMZ::Ready] , gData.nLensTotalCnt[eMZ::Ready]); // 이떄 Total Cnt 들 집계가 안될텐데
			
				m_nMZElevCase++; m_nMZElevLoop.Set_LoopTime(5000);			
			}
			else
			{				
				gLot.nLensCount[nMZNo-1] = gData.nLensTotalCnt[eMZ::Ready];
				g_objInspector.Set_LotStart(gData.sMZIDElevReady[gData.nTNoPick[eMZ::Ready] - 1], nMZNo, gData.nCtZigTotalCnt[eMZ::Ready] , gData.nLensTotalCnt[eMZ::Ready], m_pEquipData->sModelName);
				g_objDispatcher.Set_LotStart(nMZNo,gData.sMZIDElevLoad[gData.nTNoPick[eMZ::Ready]-1], gData.nCtZigTotalCnt[eMZ::Ready] , gData.nLensTotalCnt[eMZ::Ready]); // 이떄 Total Cnt 들 집계가 안될텐데
				m_nMZElevCase++; m_nMZElevLoop.Set_LoopTime(5000);
			}				
		}
		break;
	case 95:
		m_sRecipe = gMes.sHostRecipe[eMZ::Ready];
		if(m_sRecipe != "")
		{
			if(m_sRecipe == "L1")
			{
				if(!Get_RecipeData(eVision::TC, "P1")) break;
				if(!Get_RecipeData(eVision::BC, "P1")) break;
				if(!Get_RecipeData(eVision::T2, "P1")) break;				
			}
			if(m_sRecipe == "L2")
			{
				if(!Get_RecipeData(eVision::TC, "P2")) break;
				if(!Get_RecipeData(eVision::BC, "P2")) break;
				if(!Get_RecipeData(eVision::T2, "P2")) break;
				//g_objInspector.Set_RecipeLoad("TC", "", "", "L2", nMZNo);
			}
			if(m_sRecipe == "L3")
			{
				if(!Get_RecipeData(eVision::TC, "P3")) break;
				if(!Get_RecipeData(eVision::BC, "P3")) break;
				if(!Get_RecipeData(eVision::T2, "P3")) break;
				//g_objInspector.Set_RecipeLoad("TC", "", "", "L3", nMZNo);
			}
			if(m_sRecipe == "L4")
			{
				if(!Get_RecipeData(eVision::TC, "P4")) break;
				if(!Get_RecipeData(eVision::BC, "P4")) break;
				if(!Get_RecipeData(eVision::T2, "P4")) break;
				//g_objInspector.Set_RecipeLoad("TC", "", "", "L4", nMZNo);
			}
			m_strLog.Format("MZID:%s, TrayID:%s, Recipe:%s, TopVision", gMes.sHostMGZID[eMZ::Ready], "", m_sRecipe);
			g_objLogFile.Save_TestLog(m_strLog);
			m_nTopInspectCase++; m_nTopInspectLoop.Set_LoopTime(10000);	
		}
		break;
	case 96:
		if(gData.bRcpChange[eVision::TC] && gData.bRcpChange[eVision::BC] && gData.bRcpChange[eVision::T2] )
		{
			m_nTopInspectCase = 16; m_nTopInspectLoop.Set_LoopTime(10000);	
		}
		break;
	case 97:
		g_objInspector.Set_LotStart(gData.sMZIDElevLoad[gData.nTNoPick[eMZ::Ready]-1], nMZNo, gData.nCtZigTotalCnt[eMZ::Ready] , gData.nLensTotalCnt[eMZ::Ready], gMes.sHostRecipe[eMZ::Ready]);
		if(m_pEquipData->bUseAutoRecipeChange) m_nMZElevCase = 95;
		else m_nMZElevCase = 16; 
		m_nMZElevLoop.Set_LoopTime(5000);
		break;

	case 16:
		if(!g_objInspector.Check_LotReady()) break;
		m_nMZElevLoop.Takt_Save(2, m_nMZElevCase, "Lot Ready Done");
		gData.bElvLoadWait = FALSE;
		m_nLoadConveyorCase = eLoadCVBr::Check;
		m_nMZElevCase = 20;	m_nMZElevLoop.Set_LoopTime(5000);	
		break;
	case 17:
		m_nMZElevLoop.Takt_Save(2, m_nMZElevCase, "Set_LotStart");
		g_objInspector.Set_LotStart(gData.sMZIDElevReady[gData.nTNoPick[eMZ::Ready] - 1], nMZNo, gData.nCtZigTotalCnt[eMZ::Ready] , gData.nLensTotalCnt[eMZ::Ready],gMes.sHostRecipe[eMZ::Ready]);
		g_objDispatcher.Set_LotStart(nMZNo,gData.sMZIDElevLoad[gData.nTNoPick[eMZ::Ready]-1], gData.nCtZigTotalCnt[eMZ::Ready] , gData.nLensTotalCnt[eMZ::Ready]); // 이떄 Total Cnt 들 집계가 안될텐데
		m_nMZElevCase = 16;	m_nMZElevLoop.Set_LoopTime(5000);	
		break;


	case 20: // working 
		//If additional M/Z added from operator with UI, case can be changed 
		return TRUE;

	case ElvBranch::Unload:
		/*if(m_pEquipData->bUseMES)
		{
			gMes.bUldIDReported = FALSE;
			m_nMZElevCase = 91;m_nMZElevLoop.Set_LoopTime(10000);
			g_objMesAgent.Set_MGZIDReport(2, gData.sMZIDElevUnload);			
		}
		else
		{*/
			m_nMZElevLoop.Takt_Save(2, m_nMZElevCase, "eElv_Z::ToUldCV");
			nMZCnt = 0;
			g_objCommon.Move_Position(AX_MZ_ELEVATOR_Z, eElv_Z::ToUldCV);
			m_nMZElevCase = 32;m_nMZElevLoop.Set_LoopTime(10000);
		//}
		break;
	/*case 91:
		if(gMes.bUldIDReported)
		{
			m_nMZElevCase = 32;m_nMZElevLoop.Set_LoopTime(10000);
		}
		break;*/
	case 32:		
		if(gData.bAgingMode || gData.bSimulMode)
		{
			m_pDX01->iUldCvMZExist1L = FALSE;
			m_pDX01->iUldCvMZExist2 = FALSE;
			m_pDX01->iUldCvMZExist3 = FALSE;
			m_pDX01->iUldCvMZExist4 = FALSE;
		}
		if(!g_objCommon.Check_Position(AX_MZ_ELEVATOR_Z, eElv_Z::ToUldCV)) break; 
		if(m_pDX01->iUldCvMZExist1L)
		{
			nMZDetectCnt[0]++;
			if(nMZDetectCnt[0] > 5)
			{
				m_nMZElevLoop.Takt_Save(2, m_nMZElevCase, "iUldCvMZExist1L");
				nMZCnt++; for(int i = 0; i < 5; i++) nMZDetectCnt[i] = 0;
			}
		}
		if(m_pDX01->iUldCvMZExist2)
		{
			nMZDetectCnt[1]++;
			if(nMZDetectCnt[1] > 5)
			{
				m_nMZElevLoop.Takt_Save(2, m_nMZElevCase, "iUldCvMZExist2");
				nMZCnt++; for(int i = 0; i < 5; i++) nMZDetectCnt[i] = 0;
			}
		}
		if(m_pDX01->iUldCvMZExist3)
		{
			nMZDetectCnt[2]++;
			if(nMZDetectCnt[2] > 5)
			{
				m_nMZElevLoop.Takt_Save(2, m_nMZElevCase, "iUldCvMZExist3");
				nMZCnt++; for(int i = 0; i < 5; i++) nMZDetectCnt[i] = 0;
			}
		}
		if(m_pDX01->iUldCvMZExist4)
		{
			nMZDetectCnt[3]++;
			if(nMZDetectCnt[3] > 5)
			{
				m_nMZElevLoop.Takt_Save(2, m_nMZElevCase, "iUldCvMZExist4");
				nMZCnt++; for(int i = 0; i < 5; i++) nMZDetectCnt[i] = 0;
			}
		}
		nMZDetectCnt[5]++;
		if(nMZDetectCnt[5] > 8)
		{
			m_nMZElevLoop.Takt_Save(2, m_nMZElevCase, "Detect finished");
			for(int i = 0; i < 6; i++) nMZDetectCnt[i] = 0;
			m_nMZElevCase++;m_nMZElevLoop.Set_LoopTime(5000);
		}		
		break;
	case 33:
		if(nMZCnt >= 4) //If it's full, wait until some spot becomes available.
		{
			m_nMZElevLoop.Takt_Save(2, m_nMZElevCase, "nMZCnt >= 4");
			nMZDetectCnt[5] = 0;
			m_nMZElevCase = ElvBranch::Unload;			
		}
		else if(nMZCnt < 4 && m_pDX01->iUldCvMZExist1L)
		{
			m_nMZElevLoop.Takt_Save(2, m_nMZElevCase, "nMZCnt < 4 && m_pDX01->iUldCvMZExist1L");
			nMZDetectCnt[5] = 0; // Wait 
			m_nMZElevCase = ElvBranch::Unload;	
		}
		else if(nMZCnt < 4 && !m_pDX01->iUldCvMZExist1L )
		{
			nMZDetectCnt[5]++;
			if(nMZDetectCnt[5] > 5) // over 5 times 
			{
				m_nMZElevLoop.Takt_Save(2, m_nMZElevCase, "nMZCnt < 4 && !m_pDX01->iUldCvMZExist1L");
				m_nMZElevCase++;m_nMZElevLoop.Set_LoopTime(5000);
			}					
		}		
		else
		{
			nMZDetectCnt[5] = 0;
		}
		return TRUE;				
	case 34:
		if(gData.bAgingMode || gData.bSimulMode)
		{			
			//if(m_pDX00->iElvMZExist2)
			//{
				m_nMZElevLoop.Takt_Save(2, m_nMZElevCase, "Set_ElevLift2Down");
				gData.bElvUnloadWait = TRUE;
				g_objCommon.Set_ElevLift2Down();
				
				m_nMZElevCase++;m_nMZElevLoop.Set_LoopTime(5000);
			//}
		}
		else
		{
			if(m_pDX00->iElvMZExist2 && g_objCommon.Get_ElevLift2Up() && g_objCommon.Get_ElevLift2In())
			{
				m_nMZElevLoop.Takt_Save(2, m_nMZElevCase, "Set_ElevLift2Down");
				gData.bElvUnloadWait = TRUE;
				g_objCommon.Set_ElevLift2Down();				
				m_nMZElevCase++;m_nMZElevLoop.Set_LoopTime(5000);
			}
		}		
		break;
	case 35:
		m_nMZElevCase++;m_nMZElevLoop.Set_LoopTime(5000);
		break;
	case 36:
		if(g_objCommon.Get_ElevLift2Down())
		{			
			m_nMZElevLoop.Takt_Save(2, m_nMZElevCase, "Set_ElevLift2Out");
			g_objCommon.Set_ElevLift2Out();			
			m_nMZElevCase++;m_nMZElevLoop.Set_LoopTime(5000);
		}
		break;
	case 37:
		m_nMZElevLoop.Takt_Save(2, m_nMZElevCase, "");
		m_nMZElevCase = 91;m_nMZElevLoop.Set_LoopTime(5000);
		break;
	case 91:
		if(m_pEquipData->bLotEndSelect)
		{
			m_nMZElevLoop.Takt_Save(2, m_nMZElevCase, "Lot End");
			g_objCommon.Set_UnloadCVStop();
			g_objCommon.Show_Alarm("Lot End");			
			m_nMZElevCase = 38; m_nMZElevLoop.Set_LoopTime(5000);
			return FALSE;
		}
		else
		{
			m_nMZElevLoop.Takt_Save(2, m_nMZElevCase, "Lot End");
			g_objMesAgent.Set_LotCompleted(gData.sLotIDElevUnload, gData.sMZIDElevUnload, gData.sRecipeElevUnload[Find_UnloadMZNo()]);
			m_nMZElevCase = 38; m_nMZElevLoop.Set_LoopTime(5000);
			break;
		}		
		
	case 38:
		if(g_objCommon.Get_ElevLift2Out())
		{
			m_nMZElevLoop.Takt_Save(2, m_nMZElevCase, "Job_LotEnd");			
			g_objInspector.Set_LotEnd(gData.sMZIDElevUnload, Find_UnloadMZNo());
			
			Job_LotEnd(Find_UnloadMZNo());

			g_dlgWork.TransferMZInfo(eMZ::Load, -1, m_pEquipData->nVisionDir); // From Load To Out(-1)
			//Info Processing
			gData.sLotIDElevUnload.Empty();
			gData.sMZIDElevUnload.Empty();
			
			for(int i = 0; i < 10; i++) gData.sRecipeElevUnload[i].Empty();
			for(int i = 0; i < 10; i++) gData.sZigIDElevUnload[i].Empty();
			memset( gData.nStateMZUnload, 0x00, sizeof(int)*10*ZIG_X*ZIG_Y);

			g_dlgWork.PostMessage(UM_UPDATE_MZ_INFO,eMZ::Unload, NULL);

 			g_objCommon.Set_ElevCVRunCW();
 			theApp.uSleep(1);
			m_pThreadUnloadCV = AfxBeginThread(Thread_UnloadCV, NULL);

			m_nMZElevCase++;m_nMZElevLoop.Set_LoopTime(gData.nLTime[eLT::CV]);
		}
		break;
	case 39:
		if(gData.bAgingMode || gData.bSimulMode)
		{
			if(m_pDX00->iElvMZExist2)
			{
				m_pDX01->iUldCvMZExist1L = TRUE; m_pDX00->iElvMZExist2 = FALSE;
			}
		}
	
		if(m_pDX01->iUldCvMZExist1L)
		{
			m_nMZElevLoop.Takt_Save(2, m_nMZElevCase, "SlideOver");
			g_objCommon.Set_ElevCVStop();
			theApp.uSleep(5);
			g_objCommon.Set_UnloadCVStop();	
			gData.bElvUnloadWait = FALSE;
									
			m_nUnloadConveyorCase = eUnloadCVBr::start; //Unload CV Start 
			
			m_nMZElevCase = ElvBranch::SlideOver; //Check Slide Over
			m_nMZElevLoop.Set_LoopTime(5000);
		}
		break;
	case ElvBranch::SlideOver:		
		if(m_pDX00->iElvMZExist1)
		{
			nMZDetectCnt[0]++; nMZDetectCnt[1] = 0; 
			if(nMZDetectCnt[0] < 5) return TRUE;

			m_nMZElevLoop.Takt_Save(2, m_nMZElevCase, "Elevator Ready detect && Set_ElevLift1Out");
			g_objCommon.Set_ElevLift1Out();
			m_nMZElevCase++;m_nMZElevLoop.Set_LoopTime(5000);
		}
		else if(!m_pDX00->iElvMZExist1)
		{
			nMZDetectCnt[1]++; nMZDetectCnt[0] = 0;
			if(nMZDetectCnt[1] < 5) return TRUE;

			m_nMZElevLoop.Takt_Save(2, m_nMZElevCase, "Elevator Ready empty");
			m_nMZElevCase = 20; m_nMZElevLoop.Set_LoopTime(5000);
		}	
		return TRUE;
	case 52:
		m_nMZElevCase++; m_nMZElevLoop.Set_LoopTime(5000);
		break;
	case 53:
		if(g_objCommon.Get_ElevLift1Out())
		{
			m_nMZElevLoop.Takt_Save(2, m_nMZElevCase, "Set_ElevLift1Down");
			g_objCommon.Set_ElevLift1Down();
			m_nMZElevCase++; m_nMZElevLoop.Set_LoopTime(5000);
		}		
		break;
	case 54:
		m_nMZElevCase++; m_nMZElevLoop.Set_LoopTime(15000);
		break;
	case 55:
		if(g_objCommon.Get_ElevLift1Down() && g_objCommon.Get_ElevLift1Out()
			&& g_objCommon.Get_ElevLift2Down() && g_objCommon.Get_ElevLift2Out())
		{
			m_nMZElevLoop.Takt_Save(2, m_nMZElevCase, "Set_ElevCVRunCW");
			g_objCommon.Set_ElevCVRunCW();
			m_nMZElevCase++; m_nMZElevLoop.Set_LoopTime(25000);
		}	
		break; 
	case 56:
		m_nMZElevCase++; m_nMZElevLoop.Set_LoopTime(25000);
		break;
	case 57:
		if(gData.bAgingMode || gData.bSimulMode)
		{
			if(m_pDX00->iElvMZExist1)
			{
				m_pDX00->iElvMZExist2 = TRUE; m_pDX00->iElvMZExist1 = FALSE;
			}
		}

		if(!m_pDX00->iElvMZExist1 && m_pDX00->iElvMZExist2)
		{
			m_nMZElevLoop.Takt_Save(2, m_nMZElevCase, "Set_ElevCVStop");
			g_objCommon.Set_ElevCVStop();
			m_nMZElevCase++; m_nMZElevLoop.Set_LoopTime(25000);
		}		
		break;
	case 58:

		m_nMZElevCase++; m_nMZElevLoop.Set_LoopTime(25000);
		break;
	case 59:
		m_nMZElevLoop.Takt_Save(2, m_nMZElevCase, "Set_ElevLift2Up");
		g_objCommon.Set_ElevLift2Up();
		m_nMZElevCase++; m_nMZElevLoop.Set_LoopTime(25000);
		break;
	case 60:
		if(g_objCommon.Get_ElevLift2Up())
		{
			m_nMZElevLoop.Takt_Save(2, m_nMZElevCase, "Set_ElevLift2In");
			if (!m_nMZElevLoop.Waiting_Time(200)) break;			
			g_objCommon.Set_ElevLift2In();
			m_nMZElevCase++; m_nMZElevLoop.Set_LoopTime(gData.nLTime[eLT::CV]);
		}		
		break;
	case 61:
		if(g_objCommon.Get_ElevLift2In())
		{
			if (!m_nMZElevLoop.Waiting_Time(200)) break;

			m_nMZElevLoop.Takt_Save(2, m_nMZElevCase, "TransferMZInfo");

			//Info Processing 
			//Check MZ ID if Exist Move Infomation to Loading MZ UI
			int nFrom = g_dlgWork.SearchMZElevInfo(eMZ::Ready);
			int nTo = g_dlgWork.SearchMZElevInfo(eMZ::Load);

			if(nTo != -1)
			{
				g_dlgWork.TransferMZInfo(eMZ::Ready, eMZ::Load, m_pEquipData->nVisionDir);
				//gData.sLotIDElevLoad[gData.nTNoPick[eMZ::Load]-1] = gData.sLotIDElevRdy[gData.nTNoPick[eMZ::Ready]-1]; gData.sLotIDElevRdy[gData.nTNoPick[eMZ::Ready]-1].Empty();
				//gData.sMZIDElevLoad[gData.nTNoPick[eMZ::Load]-1] = gData.sMZIDElevReady[gData.nTNoPick[eMZ::Ready]-1]; 	gData.sMZIDElevReady[gData.nTNoPick[eMZ::Ready]-1].Empty();
				//gData.sRecipeElevLoad[gData.nTNoPick[eMZ::Load]-1] = gData.sRecipeElevReady[gData.nTNoPick[eMZ::Ready]-1]; 	gData.sRecipeElevReady[gData.nTNoPick[eMZ::Ready]-1].Empty();
				for(int i = 0; i < 10; i++)
				{
					gData.nMZNoMZLoad[i] = gData.nMZNoMZRdy[i]; gData.nMZNoMZRdy[i] = 0;
					gData.sLotIDElevLoad[i] = gData.sLotIDElevRdy[i]; gData.sLotIDElevRdy[i].Empty();
					gData.sMZIDElevLoad[i] = gData.sMZIDElevReady[i]; 	gData.sMZIDElevReady[i].Empty();
					gData.sRecipeElevLoad[i] = gData.sRecipeElevReady[i]; 	gData.sRecipeElevReady[gData.nTNoPick[eMZ::Ready]-1].Empty();
					gData.sZigIDElevLoad[i] = gData.sZigID[eMZ::Load][i];
					gData.sZigIDElevReady[i].Empty();
				}				
				g_dlgWork.PostMessage(UM_UPDATE_MZ_INFO, (int)eMZ::Load, NULL);
				g_dlgWork.PostMessage(UM_UPDATE_MZ_INFO, (int)eMZ::Ready, NULL);

				m_nMZElevCase++; m_nMZElevLoop.Set_LoopTime(5000);
				m_nMZElevLoop.Takt_Save(2, m_nMZElevCase, "Elev Stopper2 In Done");
			}

			gData.bElvSlideOverWait = FALSE;
			m_nMZElevCase = 20; m_nMZElevLoop.Set_LoopTime(5000);
		}		
		break;
	}

	// 2. (Error : 3400)
	if (m_nMZElevLoop.Over_LoopTime()) 
	{		
		g_objCommon.Show_Error(3400 + m_nMZElevCase);
		return FALSE;
	}

	return TRUE;
}
// 3. (Error : 3700)
BOOL CSequenceMain::FeederRun()
{	
	static double dPosZ, dPosY = 0.0;
	static DWORD dwTick = 0;
	static int	nMZDetectCnt[6] = {0,0,0,0,0,0}; 
	static int nBarcodeIdx = 0;
	
	if( gData.bElvSlideOverWait || gData.bElvLoadWait || gData.bElvUnloadWait) return TRUE;
	
	switch(m_nFeederCase)
	{
	case 0:
		m_nFeederLoop.Set_LoopTime(5000);
		return TRUE;

	case (int) eFeederBr::LoadSearch:	
		if(gData.bCycleStop)
		{
			if(Check_TrayAllReturn())
			{
				m_nMZElevCase = ElvBranch::Unload;
			}			
			m_nFeederCase = 0; return TRUE; 
		}
		if(gData.bElvLoadWait || gData.bElvSlideOverWait || gData.bElvUnloadWait) return TRUE;
		m_nFeederCase++; m_nFeederLoop.Set_LoopTime(5000);		
		return TRUE;
	case 2:
		if(g_objCommon.Check_Position(AX_ZIG_FEEDER_Y, eFeeder_Y::Ready) || g_objCommon.Check_Position(AX_ZIG_FEEDER_Y, eFeeder_Y::MZLoad)  )
		{
			m_strLog.Format("Elev Z pitch Move, SlotNo : %d", gData.nTNoPick);
			m_nFeederLoop.Takt_Save(3, m_nFeederCase, m_strLog);

			gData.bFeederWorkWait = TRUE; // load Start

			dPosZ = m_pMoveData->dMZElevZ[eElv_Z::Down] + m_pEquipData->dElevPitchZ * (gData.nTNoPick[eMZ::Load] - 1);
			g_objAJinAXL.Move_Absolute(AX_MZ_ELEVATOR_Z, dPosZ);
			g_objCommon.Move_Position(AX_ZIG_FEEDER_X, eFeeder_X::MZLoad);
			m_nFeederCase++; m_nFeederLoop.Set_LoopTime(5000);			
		}		
		break;
	case 3:
		if(g_objAJinAXL.Is_MoveDone(AX_MZ_ELEVATOR_Z, dPosZ) && g_objCommon.Check_Position(AX_ZIG_FEEDER_X, eFeeder_X::MZLoad))
		{						
			m_strLog.Format("FeederUnit X Move (MZ2), %d");
			m_nFeederLoop.Takt_Save(3, m_nFeederCase, m_strLog);
			g_objCommon.Move_Position(AX_ZIG_FEEDER_Y, eFeeder_Y::MZLoad);
			m_nFeederCase++; m_nFeederLoop.Set_LoopTime(15000);			
		}
		break;
	case 4:
		if(g_objCommon.Check_Position(AX_ZIG_FEEDER_Y, eFeeder_Y::MZLoad))
		{
			m_strLog.Format("Feeder Y Move (Zig Exist) ");
			m_nFeederLoop.Takt_Save(3, m_nFeederCase, m_strLog);
			m_nFeederCase++; m_nFeederLoop.Set_LoopTime(60000);			
		}		
		break;
	case 5:	
		if(gData.bAgingMode || gData.bSimulMode)
		{
			m_pDX01->iFeederZigExist = TRUE;
			//Test when Tray not fulled 
			//if(gData.nTNoPick[eMZ::Load] == 3  ) m_pDX01->iFeederZigExist = TRUE;
			//else m_pDX01->iFeederZigExist = FALSE;
		}
		if(m_pDX01->iFeederZigExist)
		{
			nMZDetectCnt[0]++;
			nMZDetectCnt[1] = 0;

			if(nMZDetectCnt[0] > 5)
			{
				nMZDetectCnt[0] = 0; nMZDetectCnt[1] = 0;

				if(m_pEquipData->bUseMES || m_pEquipData->bUseBarcodeMGZ || m_pEquipData->bUseBarcodeCtZig)
				{
					m_strLog.Format("Feeder Y Move (Grip Zig)"); 
					m_nFeederLoop.Takt_Save(3, m_nFeederCase, m_strLog);
					gLot.nTrayCount[gData.nMZNoMZLoad[gData.nTNoPick[eMZ::Load] -1]-1]++;
					m_nFeederCase = 10; m_nFeederLoop.Set_LoopTime(5000);
				}
				else
				{
					int nExist = -1;
					nExist = g_dlgWork.CheckZigExistInMZ(0, gData.nTNoPick[eMZ::Load]);

					if(nExist == gData.nTNoPick[eMZ::Load])	
					{								
						m_strLog.Format("Feeder Y Move (Grip Zig)"); 
						m_nFeederLoop.Takt_Save(3, m_nFeederCase, m_strLog);
						gLot.nTrayCount[gData.nMZNoMZLoad[gData.nTNoPick[eMZ::Load] -1]-1]++;						
						m_nFeederCase = 10; m_nFeederLoop.Set_LoopTime(5000);						
					}
				}				
			}
		}
		else
		{
			nMZDetectCnt[1]++;
			nMZDetectCnt[0] = 0;

			if(nMZDetectCnt[1] > 5)
			{
				nMZDetectCnt[0] = 0; nMZDetectCnt[1] = 0;				
				g_dlgWork.Set_TempSlot(eMZ::Load, gData.nTNoPick[eMZ::Load], FALSE);			
				m_nFeederLoop.Takt_Save(3, m_nFeederCase, "");
				m_nFeederCase++; m_nFeederLoop.Set_LoopTime(5000);
			}
		}
		break;
	case 6:		
		gData.nTNoPick[eMZ::Load]++;
		m_strLog.Format("Tray Number Add & Feeder Back to avoid : %d", gData.nTNoPick[eMZ::Load]);
		m_nFeederLoop.Takt_Save(3, m_nFeederCase, m_strLog);
		dPosY = m_pMoveData->dFeederY[eFeeder_Y::MZLoad] - 100;
		g_objAJinAXL.Move_Absolute(AX_ZIG_FEEDER_Y, dPosY);		
		m_nFeederCase++; m_nFeederLoop.Set_LoopTime(5000);
		break;
	case 7:
		if(g_objAJinAXL.Is_MoveDone(AX_ZIG_FEEDER_Y, dPosY))
		{
			if(gData.nTNoPick[eMZ::Load] > 10)
			{
				gData.bFeederWorkWait = FALSE;
				gData.nTNoPick[eMZ::Load] = 1;
				m_strLog.Format("Tray Number Init : %d", gData.nTNoPick[eMZ::Load]);
				m_nFeederLoop.Takt_Save(3, m_nFeederCase, m_strLog);
				if(Check_TrayAllReturn())
				{
					m_nMZElevCase = ElvBranch::Unload;
				}
				m_nFeederCase = 0; m_nFeederLoop.Set_LoopTime(5000);
				break;
			}
			dPosZ = m_pMoveData->dMZElevZ[eElv_Z::Down] + m_pEquipData->dElevPitchZ * (gData.nTNoPick[eMZ::Load] - 1);
			g_objAJinAXL.Move_Absolute(AX_MZ_ELEVATOR_Z, dPosZ);
			m_strLog.Format("Elev Z Pitch Move : %0.3lf", dPosZ);
			m_nFeederLoop.Takt_Save(3, m_nFeederCase, m_strLog);

			m_nFeederCase++; m_nFeederLoop.Set_LoopTime(5000);
		}
		break;
	case 8:
		if(g_objAJinAXL.Is_MoveDone(AX_MZ_ELEVATOR_Z, dPosZ))
		{
			m_strLog.Format("Feeder Move to Load Position");
			m_nFeederLoop.Takt_Save(3, m_nFeederCase, m_strLog);

			g_objCommon.Move_Position(AX_ZIG_FEEDER_X, eFeeder_X::MZLoad);
			g_objCommon.Move_Position(AX_ZIG_FEEDER_Y, eFeeder_Y::MZLoad);
			
			m_nFeederCase++; m_nFeederLoop.Set_LoopTime(5000);
		}
		break;

	case 9:		
		if(g_objCommon.Check_Position(AX_ZIG_FEEDER_X, eFeeder_X::MZLoad) && g_objCommon.Check_Position(AX_ZIG_FEEDER_Y, eFeeder_Y::MZLoad))
		{			
			m_strLog.Format("Feeder Move Done Check");
			m_nFeederLoop.Takt_Save(3, m_nFeederCase, m_strLog);

			m_nFeederCase = 5; m_nFeederLoop.Set_LoopTime(5000);
		}
		break;

	case 10:
		if(g_objCommon.Check_Position(AX_ZIG_FEEDER_Y, eFeeder_Y::MZLoad))
		{
			m_strLog.Format("Feeder Grip Close"); 
			m_nFeederLoop.Takt_Save(3, m_nFeederCase, m_strLog);
			g_objCommon.Set_FeederClose();
			
			m_nFeederCase++; m_nFeederLoop.Set_LoopTime(5000);
			
		}
		break;
	case 11:
		if(gData.bAgingMode)
		{
			m_pDX01->iFeederGripClose = TRUE;
			m_pDX01->iFeederGripOpen = FALSE;
		}
		if(g_objCommon.Get_FeederClose() )
		{
			
//#ifndef AJIN_BOARD_USE
//			m_strLog.Format("%d", gData.nSlotNoElev++);
//			gData.sZigIDElev = m_strLog;
//#endif
			//gData.sZigIDElev = Get barcode 
			g_objCommon.Move_Position(AX_ZIG_FEEDER_Y, eFeeder_Y::TrayOpen);
			m_strLog.Format("Feeder Y Move (PickUp)"); m_nFeederLoop.Takt_Save(3, m_nFeederCase, m_strLog);
			m_nFeederCase++; m_nFeederLoop.Set_LoopTime(15000);
			
		}
		break;
	case 12:
		if(g_objCommon.Check_Position(AX_ZIG_FEEDER_Y, eFeeder_Y::TrayOpen))
		{
			gData.bFeederWorkWait = FALSE;
			//Info Processing 		
			gData.sLotIDFeeder = gData.sLotIDElevLoad[gData.nTNoPick[eMZ::Load]-1]; gData.sLotIDElevLoad[gData.nTNoPick[eMZ::Load]-1].Empty();
			gData.sMZIDFeeder = gData.sMZIDElevLoad[gData.nTNoPick[eMZ::Load]-1]; gData.sMZIDElevLoad[gData.nTNoPick[eMZ::Load]-1].Empty();
			gData.sZigIDFeeder = gData.sZigIDElevLoad[gData.nTNoPick[eMZ::Load] -1]; gData.sZigIDElevLoad[gData.nTNoPick[eMZ::Load] -1].Empty();
			gData.sRecipeFeeder = gData.sRecipeElevLoad[gData.nTNoPick[eMZ::Load] -1]; gData.sRecipeElevLoad[gData.nTNoPick[eMZ::Load] -1].Empty();
			
			gData.nSlotNoFeeder = gData.nTNoPick[eMZ::Load]; 
			
			gData.nMZNoFeeder = gData.nMZNoMZLoad[gData.nTNoPick[eMZ::Load] -1];
			gData.nMZNoMZLoad[gData.nTNoPick[eMZ::Load] -1] = 0;
			
			memcpy(gData.nStateFeeder, gData.nStateMZLoad[gData.nTNoPick[eMZ::Load] -1], sizeof(int)*ZIG_X*ZIG_Y );
			memset(gData.nStateMZLoad[gData.nTNoPick[eMZ::Load] -1], 0x00, sizeof(int)*ZIG_X*ZIG_Y );
			
			g_dlgWork.PostMessage(UM_UPDATE_MZ_INFO,eMZ::Load, NULL);

			m_strLog.Format("Feeder X Move (PickUp)"); m_nFeederLoop.Takt_Save(3, m_nFeederCase, m_strLog);
			m_nFeederCase++; m_nFeederLoop.Set_LoopTime(5000);
			
		}
		break;
	case 13:
		//if(g_objCommon.Check_Position(AX_ZIG_FEEDER_X, eFeeder_X::TrayGrip))
		{
			if(gLot.nTrayCount[gData.nMZNoFeeder-1] == 1) Job_LotStart(gData.nMZNoFeeder, eMZ::Load);
			g_objCommon.Set_FeederOpen();
			m_strLog.Format("Feeder Open"); m_nFeederLoop.Takt_Save(3, m_nFeederCase, m_strLog);
			m_nFeederCase++; m_nFeederLoop.Set_LoopTime(5000);
			
		}
		break;
	case 14:
		if(g_objCommon.Get_FeederOpen())
		{
			g_objCommon.Move_Position(AX_ZIG_FEEDER_Y, eFeeder_Y::Ready);
			m_strLog.Format("Feeder Y Move (Ready)"); m_nFeederLoop.Takt_Save(3, m_nFeederCase, m_strLog);
			m_nFeederCase++; m_nFeederLoop.Set_LoopTime(5000);
			
		}
		break;
	case 15:
		if(gData.bAgingMode || gData.bSimulMode) m_pDX01->iRailZigExist  = TRUE;

		if(g_objCommon.Check_Position(AX_ZIG_FEEDER_Y, eFeeder_Y::Ready) )
		{
			g_objCommon.Set_RailAlignIn();

			if(m_pEquipData->bUseMES || m_pEquipData->bUseBarcodeCtZig)
			{
				m_strLog.Format("Set_RailAlignIn"); m_nFeederLoop.Takt_Save(3, m_nFeederCase, m_strLog);
				m_nFeederCase = 71; m_nFeederLoop.Set_LoopTime(5000);
			}
			else
			{				
				m_strLog.Format("Set_RailAlignIn"); m_nFeederLoop.Takt_Save(3, m_nFeederCase, m_strLog);
				m_nFeederCase++; m_nFeederLoop.Set_LoopTime(5000);
			}			
			
		}
		break;
	case 71:
		if(g_objCommon.Get_RailAlignIn() && g_objCommon.Check_Position(AX_ZIG_FEEDER_Y, eFeeder_Y::Ready) )
		{
			m_strLog.Format("Feeder Grip Close"); 
			m_nFeederLoop.Takt_Save(3, m_nFeederCase, m_strLog);

			g_objCommon.Move_Position(AX_ZIG_FEEDER_X, eFeeder_X::Barcode);
			
			m_nFeederCase++; m_nFeederLoop.Set_LoopTime(5000);
		}
		break;
	case 72:
		if(g_objCommon.Check_Position(AX_ZIG_FEEDER_X, eFeeder_X::Barcode))
		{
			if(!m_nFeederLoop.Waiting_Time(300)) break;

			m_strLog.Format("Tray Barcode Triggered"); 
			m_nFeederLoop.Takt_Save(3, m_nFeederCase, m_strLog);

			dwTick = GetTickCount();
			g_objBarcodeLot_Cognex.Set_Trigger(eBarcode::CtZig, TRUE);

			/*if(gData.bSimulMode)
			{
				gData.sTempZigID.Format("Skip-%d", gData.nSlotNoFeeder);
				m_nFeederCase = 79; m_nFeederLoop.Set_LoopTime(10000);	
				break;
			}*/		
			m_nFeederCase++; m_nFeederLoop.Set_LoopTime(5000);
		}
		break;
	case 79:		
		if(nBarcodeIdx > 999) nBarcodeIdx = 0;
		m_strBarcode[eBarcode::CtZig-1]= gData.sTempZigID; gData.sTempZigID.Empty();
		gData.sZigIDFeeder = m_strBarcode[eBarcode::CtZig-1];
		
		gData.sZigID[eMZBuffer::Load][gData.nSlotNoFeeder-1] = gData.sZigIDFeeder;
		g_dlgWork.Set_CtZigInfo(eMZ::Load, gData.nSlotNoFeeder,gData.sZigIDFeeder);

		g_objBarcodeLot_Cognex.Set_BarcodeLot(eBarcode::CtZig, m_strBarcode[eBarcode::CtZig-1]);
		m_strBarcode[eBarcode::CtZig-1].Empty();
		
		m_strLog.Format("Barcode : %s", m_strBarcode[eBarcode::CtZig-1]); 
		m_nFeederLoop.Takt_Save(3, m_nFeederCase, m_strLog);

		m_nFeederCase = 74;m_nFeederLoop.Set_LoopTime(10000);		
		break;
	case 73:
		if(GetTickCount() - dwTick < 5000)
		{			
			m_strBarcode[eBarcode::CtZig-1].Empty(); m_strBarcode[eBarcode::CtZig-1] = g_objBarcodeLot_Cognex.Get_BarcodeLot(eBarcode::CtZig);

			if(gData.bSimulMode || gData.bAgingMode)
			{
				int nTemp = g_objCommon.Get_Random(1,99);
				if(nTemp < 25) m_strBarcode[eBarcode::CtZig-1].Format("CA1Test-%d", gData.nSlotNoFeeder);
				else if(nTemp < 50) m_strBarcode[eBarcode::CtZig-1].Format("CA2Test-%d", gData.nSlotNoFeeder);	
				else if(nTemp < 50) m_strBarcode[eBarcode::CtZig-1].Format("CA3Test-%d", gData.nSlotNoFeeder);	
				else m_strBarcode[eBarcode::CtZig-1].Format("CA4Test-%d", gData.nSlotNoFeeder);	
			}

			if(m_strBarcode[eBarcode::CtZig-1] != "" && m_strBarcode[eBarcode::CtZig-1] != "NG")
			{
				gData.sZigIDFeeder = m_strBarcode[eBarcode::CtZig-1]; m_strBarcode[eBarcode::CtZig-1].Empty();

				gData.sZigID[eMZBuffer::Load][gData.nSlotNoFeeder-1] = gData.sZigIDFeeder;
				g_dlgWork.Set_CtZigInfo(eMZ::Load, gData.nSlotNoFeeder,gData.sZigIDFeeder);

				m_strLog.Format("Barcode read Done : %s", m_strBarcode[eBarcode::CtZig-1]); 
				m_nFeederLoop.Takt_Save(3, m_nFeederCase, m_strLog);
				m_nFeederCase++; m_nFeederLoop.Set_LoopTime(5000);
			}
		}
		break;
	case 74:
		if(m_pEquipData->bUseMES || m_pEquipData->bUseBarcodeMGZ || m_pEquipData->bUseBarcodeCtZig)
		{
			gMes.bTrayIDConfirm = FALSE; //Load : 1
			m_nFeederLoop.Takt_Save(3, m_nFeederCase, "Set_TrayIDReport");
			m_nFeederCase++; m_nFeederLoop.Set_LoopTime(5000);
			if(m_pEquipData->bUseMES) g_objMesAgent.Set_TrayIDReport(1, gData.sZigIDFeeder); 
			
		}
		else m_nFeederCase++; m_nFeederLoop.Set_LoopTime(5000);
		break;
	case 75:
		if(m_pEquipData->bUseMES && gMes.bTrayIDConfirm)
		{
			m_nFeederLoop.Takt_Save(3, m_nFeederCase, "Tray ID Confirmed");

			gMes.bTrayIDConfirm = FALSE; //Load : 1
			//g_dlgWork.init_LensMap();	 // Get_TrayID_Confirm 에서 처리하는 걸로 변경 			
			gData.nLensUseCnt[gData.nMZNoFeeder-1][gData.nSlotNoFeeder-1] = gMes.nPocketCnt;			
			gData.nLensTotalCnt[gData.nMZNoFeeder-1] += gData.nLensUseCnt[gData.nMZNoFeeder-1][gData.nSlotNoFeeder-1];
			gLot.nLensCount[gData.nMZNoFeeder-1] = gData.nLensTotalCnt[gData.nMZNoFeeder-1];
			g_objCommon.Move_Position(AX_ZIG_FEEDER_X, eFeeder_X::TrayGrip);
			
			m_nFeederCase = 16; m_nFeederLoop.Set_LoopTime(5000);
		}
		else if(!m_pEquipData->bUseMES && m_pEquipData->bUseBarcodeCtZig)
		{
			m_nFeederLoop.Takt_Save(3, m_nFeederCase, "Feeder X Move to Tray-Grip Pos");

			gMes.bTrayIDConfirm = FALSE; //Load : 1		

			g_dlgWork.init_LensMap();	 // MES 사용안할때 
			gData.nLensUseCnt[gData.nMZNoFeeder-1][gData.nSlotNoFeeder-1] = 141;			
			gData.nLensTotalCnt[gData.nMZNoFeeder-1] += gData.nLensUseCnt[gData.nMZNoFeeder-1][gData.nSlotNoFeeder-1];
			gLot.nLensCount[gData.nMZNoFeeder-1] = gData.nLensTotalCnt[gData.nMZNoFeeder-1];

			g_objCommon.Move_Position(AX_ZIG_FEEDER_X, eFeeder_X::TrayGrip);
			m_nFeederCase = 16; m_nFeederLoop.Set_LoopTime(5000);
		}
		break;
	case 16:
		if(gData.bAgingMode)
		{
			m_pDX01->iRailZigExist = TRUE;
		}
		if(g_objAJinAXL.Is_Done(AX_ZIG_FEEDER_X) && g_objCommon.Get_RailAlignIn() && m_pDX01->iRailZigExist )
		{
			m_nFeederLoop.Takt_Save(3, m_nFeederCase, "Feeder X Move to Tray-Grip Pos");

			g_objCommon.Move_Position(AX_ZIG_FEEDER_X, eFeeder_X::TrayGrip);			
			m_nFeederCase++; m_nFeederLoop.Set_LoopTime(35000);
		}		
		break;
	case 17:
		if(g_objCommon.Check_Position(AX_ZIG_FEEDER_X, eFeeder_X::TrayGrip) )
		{
			if(!m_nFeederLoop.Waiting_Time(300)) break;

			m_nFeederLoop.Takt_Save(3, m_nFeederCase, "Set_RailAlignOut");

			g_objCommon.Set_RailAlignOut();			
			m_nFeederCase++; m_nFeederLoop.Set_LoopTime(35000);
		}
		break;
	case 18:
		if(g_objCommon.Get_RailAlignOut())
		{	
			//Info Processing 
			gData.sLotIDRail = gData.sLotIDFeeder; gData.sLotIDFeeder.Empty();
			gData.sMZIDRail = gData.sMZIDFeeder; gData.sMZIDFeeder.Empty();
			gData.sZigIDRail = gData.sZigIDFeeder; gData.sZigIDFeeder.Empty();
			gData.sRecipeRail = gData.sRecipeFeeder; gData.sRecipeFeeder.Empty();
			gData.nSlotNoRail = gData.nSlotNoFeeder; gData.nSlotNoFeeder = 0;

			gData.nMZNoRail = gData.nMZNoFeeder; gData.nMZNoFeeder = 0;

			memcpy( gData.nStateRail, gData.nStateFeeder,  sizeof(int)*ZIG_X*ZIG_Y);
			memset( gData.nStateFeeder, 0x00, sizeof(int)*ZIG_X*ZIG_Y);	
			
			if(m_pEquipData->bUseMES) g_objMesAgent.Set_TrayStartedReport(gMes.sHostLotID[eMZ::Load], gMes.sHostTrayID, gMes.sHostRecipe[eMZ::Load]);

			gData.nTNoPick[eMZ::Load]++;
			if(gData.nTNoPick[eMZ::Load] > 10) gData.nTNoPick[eMZ::Load] = 1;
			m_nZigPickerCase = eTrayPickerBr::Load; // Tray Picker load Start 
			m_strLog.Format("Zig Picker load Start "); m_nFeederLoop.Takt_Save(3, m_nFeederCase, m_strLog);
			m_nFeederCase = 0; m_nFeederLoop.Set_LoopTime(5000);
			
		}
		break;
	case 20: // Tray Pick working 
		return TRUE;

	case eFeederBr::Unload:
		if(gData.bElvLoadWait || gData.bElvSlideOverWait || gData.bElvUnloadWait ) return TRUE;
		m_nFeederCase++; m_nFeederLoop.Set_LoopTime(5000);
		return TRUE;
	case 31:
		if(g_objCommon.Check_Position(AX_ZIG_FEEDER_Y, eFeeder_Y::Ready) 
			&& g_objCommon.Check_Position(AX_ZIG_FEEDER_X, eFeeder_X::TrayGrip)
			&& g_objCommon.Get_FeederOpen())
		{
			g_objCommon.Move_Position(AX_ZIG_FEEDER_Y, eFeeder_Y::TrayOpen);
			m_strLog.Format("Feeder Y Move (To Pick) "); m_nFeederLoop.Takt_Save(3, m_nFeederCase, m_strLog);
			m_nFeederCase++; m_nFeederLoop.Set_LoopTime(5000);
			
		}
		break;
	case 32:
		if(g_objCommon.Check_Position(AX_ZIG_FEEDER_Y, eFeeder_Y::TrayOpen) && g_objCommon.Get_FeederOpen())
		{
			g_objCommon.Set_FeederClose();
			m_strLog.Format("Feeder Close "); m_nFeederLoop.Takt_Save(3, m_nFeederCase, m_strLog);
			m_nFeederCase++; m_nFeederLoop.Set_LoopTime(5000);
			
		}
		break;
	case 33:
		m_nFeederCase++; m_nFeederLoop.Set_LoopTime(5000);
		break;
	case 34:
		if(g_objCommon.Get_FeederClose())
		{
			if(!m_nFeederLoop.Waiting_Time(m_pEquipData->nDelayAdd[eDelay::FeederGrip])) break;
				
			//Info Processing
			gData.sLotIDFeeder = gData.sLotIDRail; gData.sLotIDRail.Empty();
			gData.sMZIDFeeder = gData.sMZIDRail; gData.sMZIDRail.Empty();
			gData.sZigIDFeeder = gData.sZigIDRail; gData.sZigIDRail.Empty();
			gData.sRecipeFeeder = gData.sRecipeRail; gData.sRecipeRail.Empty();
			gData.nSlotNoFeeder = gData.nSlotNoRail; gData.nSlotNoRail = 0;

			gData.nMZNoFeeder = gData.nMZNoRail; gData.nMZNoRail = 0;

			memcpy( gData.nStateFeeder, gData.nStateRail,  sizeof(int)*ZIG_X*ZIG_Y);
			memset( gData.nStateRail, 0x00, sizeof(int)*ZIG_X*ZIG_Y);	

			gData.nTablePocketFeeder = gData.nTablePocketRail; gData.nTablePocketRail = 0;
			
			gData.bFeederWorkWait = TRUE; // unload Start 
			
			g_objCommon.Move_Position(AX_ZIG_FEEDER_X, eFeeder_X::MZLoad);

			dPosZ = m_pMoveData->dMZElevZ[eElv_Z::Down] + m_pEquipData->dElevPitchZ * (gData.nSlotNoFeeder - 1);
			
			g_objAJinAXL.Move_Absolute(AX_MZ_ELEVATOR_Z, dPosZ);
			m_strLog.Format("Rail X Move (Unload)"); m_nFeederLoop.Takt_Save(3, m_nFeederCase, m_strLog);
			m_nFeederCase++; m_nFeederLoop.Set_LoopTime(5000);
			
		}
		break;
	case 35:
		m_nFeederCase++; m_nFeederLoop.Set_LoopTime(5000);		
		return TRUE;

	case 36:
		if(g_objCommon.Check_Position(AX_ZIG_FEEDER_X, eFeeder_X::MZLoad))
		{							
			g_objCommon.Move_Position(AX_ZIG_FEEDER_Y, eFeeder_Y::MZLoad);
			m_strLog.Format("Feeder Y Move (Unload)"); m_nFeederLoop.Takt_Save(3, m_nFeederCase, m_strLog);	
			m_nFeederCase++; m_nFeederLoop.Set_LoopTime(5000);
					
		}
		break;
	case 37:
		if(g_objCommon.Check_Position(AX_ZIG_FEEDER_Y, eFeeder_Y::MZLoad) )
		{
			g_objCommon.Set_FeederOpen();
			m_strLog.Format("Feeder Open"); m_nFeederLoop.Takt_Save(3, m_nFeederCase, m_strLog);
			m_nFeederCase = 38; m_nFeederLoop.Set_LoopTime(5000);			
		}
		break;
	case 38:
		if(g_objCommon.Get_FeederOpen() )
		{
			int nMNo = gData.nMZNoFeeder-1;
			int nZNo = gData.nSlotNoFeeder-1;


			int nLensCntZig = gLot.nGoodCountZig[nMNo][nZNo]+gLot.nEmptyCountZig[nMNo][nZNo]+gLot.nNgCountZig[nMNo][nZNo];
			int nNgCntZig = gLot.nEmptyCountZig[nMNo][nZNo]+gLot.nNgCountZig[nMNo][nZNo];
			double dYield =  ((double)gLot.nGoodCountZig[nMNo][nZNo] * 100.0) / (double)nLensCntZig;

			double dTact1 = 0, dTact2 = 0;
			double dUPH1 = 0, dUPH2 = 0;
			double dInterval = 0;

			dInterval = ((double)gLot.dwInterval[nMNo][nZNo])/1000.0;
			dTact1 = ((double)(gLot.dwEndTimeZig[nMNo][nZNo] - gLot.dwStartTimeZig[nMNo][nZNo])/1000.0) / nLensCntZig;
			dUPH1 = 3600.0 / dTact1;

			dTact2 = dInterval / (double)nLensCntZig;
			dUPH2 = 3600.0 / dTact2;

			
			double	dAlmTime = 0, dStopTime = 0;

			dAlmTime = (double)gLot.dwErrorTimeZig[nMNo][nZNo] / 1000.0;
			dStopTime = (double)gLot.dwStopTimeZig[nMNo][nZNo] / 1000.0;

			CString sRandom, sMarking, sTC, sBC, sTC2;
			if(m_pEquipData->bResultTestUse)
			{
				int nOK = 0;
				sRandom.Format("OK%d%%NG%d%%", nOK-m_pEquipData->nResultTestNg, m_pEquipData->nResultTestNg);
			}
			else
			{
				sRandom.Format("OFF");
			}

			if(m_pEquipData->bUseMark) sMarking = "ON";
			else sMarking = "OFF";

			if(m_pEquipData->bUseTopVision) sTC = "ON";
			else sTC = "OFF";

			if(m_pEquipData->bUseBtmVision) sBC = "ON";
			else sBC = "OFF";

			if(m_pEquipData->bUseTop2Vision) sTC2 = "ON";
			else sTC2 = "OFF";

			int nGFCnt = gData.nGrapFailCnt[nMNo][nZNo];


			m_strLog.Format("%s,%s,%s,%s,%s,%s,%s,%s,%s,%d,%d,%d,%d,%d,%0.1lf,%s,%s,%0.3lf,%0.1lf,%0.3lf,%0.3lf,%0.1lf,%d,%0.3lf,%d,%0.3lf,%d,%s,%s,%s,%s,%s,%d", 
				gData.sComName, m_pEquipData->sEquipName, MAIN_VERSION, gData.sRecipeFeeder,"", //station,Machine,HSW_Version,Recipe_H,SensorID
				gData.sLotIDFeeder, "", gData.sMZIDFeeder, gData.sZigIDFeeder, gData.nTablePocketFeeder, gData.nSlotNoFeeder, // LotNum,Barcode,MGZ_ID,Tray_ID,Index_No,Tray_No
				nLensCntZig, gLot.nGoodCountZig[nMNo][nZNo], nNgCntZig, dYield,gLot.sStartTimeZig[nMNo][nZNo], gLot.sEndTimeZig[nMNo][nZNo],  // Cnt,OK,NG,Yield,Start_Time,End_Time
				dTact1, dUPH1, dInterval, dTact2, dUPH2,
				gLot.nErrorCountZig[nMNo][nZNo], dAlmTime, gLot.nStopCountZig[nMNo][nZNo], dStopTime,
				m_pEquipData->nCleanRepeat, sMarking, sRandom, sTC, sBC, sTC2, nGFCnt);

			g_objLogFile.Save_DailyResult(m_strLog);
			g_dlgWork.PostMessage(UM_UPDATE_DAILY_RESULT, NULL, NULL);
			

			//Info Processing
			gData.sLotIDElevUnload = gData.sLotIDFeeder; gData.sLotIDFeeder.Empty();
			gData.sMZIDElevUnload = gData.sMZIDFeeder; gData.sMZIDFeeder.Empty();
			gData.sZigIDElevUnload[gData.nSlotNoFeeder - 1] = gData.sZigIDFeeder; gData.sZigIDFeeder.Empty();
			gData.sRecipeElevUnload[gData.nSlotNoFeeder - 1] = gData.sRecipeFeeder; gData.sRecipeFeeder.Empty();
						
			gData.nMZNoMZUnload[gData.nSlotNoFeeder-1] = gData.nMZNoFeeder; gData.nMZNoFeeder = 0;

			memcpy( gData.nStateMZUnload[gData.nSlotNoFeeder-1], gData.nStateFeeder,  sizeof(int)*ZIG_X*ZIG_Y);
			memset( gData.nStateFeeder, 0x00, sizeof(int)*ZIG_X*ZIG_Y);	

			gData.nTablePocketElevUnload[gData.nSlotNoFeeder-1] = gData.nTablePocketFeeder; gData.nTablePocketFeeder = 0;

			g_objMesAgent.Set_TrayCompleted(gData.sLotIDElevUnload, gData.sMZIDElevUnload, gData.sRecipeElevUnload[gData.nSlotNoFeeder - 1], gData.sZigIDElevUnload[gData.nSlotNoFeeder - 1]);
			gData.nSlotNoFeeder = 0;
			
			g_objCommon.Move_Position(AX_ZIG_FEEDER_Y, eFeeder_Y::Ready);

			g_dlgWork.PostMessage(UM_UPDATE_MZ_INFO,eMZ::Load, NULL);

			m_strLog.Format("Set_TrayCompleted"); m_nFeederLoop.Takt_Save(3, m_nFeederCase, m_strLog);
			m_nFeederCase = 40; m_nFeederLoop.Set_LoopTime(5000);			
		}
		break;
	case 40:
		if(g_objCommon.Check_Position(AX_ZIG_FEEDER_Y, eFeeder_Y::Ready))
		{
			gData.bFeederWorkWait = FALSE;

			if(Check_TrayAllReturn())
			{
				m_nMZElevCase = ElvBranch::Unload;
			}
			m_strLog.Format("Back to Branch"); m_nFeederLoop.Takt_Save(3, m_nFeederCase, m_strLog);
			m_nFeederCase = 0; m_nFeederLoop.Set_LoopTime(5000);			
		}		
		break;


	case (int) eFeederBr::RdySearch:	
		if(gData.bCycleStop)
		{
			if(Check_TrayAllReturn())
			{
				m_nMZElevCase = ElvBranch::Unload;
			}			
			m_nFeederCase = 0; return TRUE; 
		}
		if(gData.bElvLoadWait || gData.bElvSlideOverWait || gData.bElvUnloadWait) return TRUE;
		g_objCommon.Move_Position(AX_ZIG_FEEDER_Y, eFeeder_Y::Ready);
		m_nFeederCase++; m_nFeederLoop.Set_LoopTime(5000);
		return TRUE;
	case 52:
		if(g_objCommon.Check_Position(AX_ZIG_FEEDER_Y, eFeeder_Y::Ready) || g_objCommon.Check_Position(AX_ZIG_FEEDER_Y, eFeeder_Y::MZReady) )
		{
			gData.bFeederWorkWait = TRUE; // load Start

			dPosZ = m_pMoveData->dMZElevZ[eElv_Z::Down] + m_pEquipData->dElevPitchZ * (gData.nTNoPick[eMZ::Ready] - 1) ;
			g_objAJinAXL.Move_Absolute(AX_MZ_ELEVATOR_Z, dPosZ);
			g_objCommon.Move_Position(AX_ZIG_FEEDER_X, eFeeder_X::MZReady);

			m_strLog.Format("Elev Z pitch Move, SlotNo : %d", gData.nTNoPick); m_nFeederLoop.Takt_Save(3, m_nFeederCase, m_strLog);
			m_nFeederCase++; m_nFeederLoop.Set_LoopTime(5000);
			
		}		
		break;
	case 53:
		if(g_objAJinAXL.Is_MoveDone(AX_MZ_ELEVATOR_Z, dPosZ) && g_objCommon.Check_Position(AX_ZIG_FEEDER_X, eFeeder_X::MZReady))
		{
			g_objCommon.Move_Position(AX_ZIG_FEEDER_Y, eFeeder_Y::MZReady);
			m_strLog.Format("FeederUnit X Move (MZ2), %d"); m_nFeederLoop.Takt_Save(3, m_nFeederCase, m_strLog);
			m_nFeederCase++; m_nFeederLoop.Set_LoopTime(15000);
			
		}
		break;
	case 54:
		if(g_objCommon.Check_Position(AX_ZIG_FEEDER_Y, eFeeder_Y::MZReady))
		{
			m_strLog.Format("Feeder Y Move (Zig Exist) "); m_nFeederLoop.Takt_Save(3, m_nFeederCase, m_strLog);
			m_nFeederCase++; m_nFeederLoop.Set_LoopTime(15000);			
		}		
		break;
	case 55:
	/*	if(gData.bAgingMode || gData.bSimulMode)
		{
			m_pDX01->iFeederZigExist = TRUE;
		}*/

		if(gData.bAgingMode || gData.bSimulMode)
		{
			 m_pDX01->iFeederZigExist = TRUE;
			 	
			/*if(gData.nTNoPick[eMZ::Ready] == 3 || gData.nTNoPick[eMZ::Ready] == 6 ) m_pDX01->iFeederZigExist = TRUE;
			else m_pDX01->iFeederZigExist = FALSE;*/
		}

		if(m_pDX01->iFeederZigExist)
		{
			nMZDetectCnt[0]++;
			nMZDetectCnt[1] = 0;

			if(nMZDetectCnt[0] > 5)
			{
				nMZDetectCnt[0] = 0; nMZDetectCnt[1] = 0;

				if(m_pEquipData->bUseMES || m_pEquipData->bUseBarcodeMGZ || m_pEquipData->bUseBarcodeCtZig)
				{
					gLot.nTrayCount[gData.nMZNoMZRdy[gData.nTNoPick[eMZ::Ready] -1]-1]++;
					m_nFeederCase = 60; m_nFeederLoop.Set_LoopTime(5000);
				}
				else
				{
					int nExist = -1;
					nExist = g_dlgWork.CheckZigExistInMZ(eMZ::Ready, gData.nTNoPick[eMZ::Ready]);

					if( nExist == gData.nTNoPick[eMZ::Ready])
					{					
						gLot.nTrayCount[gData.nMZNoMZRdy[gData.nTNoPick[eMZ::Ready] -1]-1]++;
						m_strLog.Format("Feeder Y Move (Grip Zig)"); m_nFeederLoop.Takt_Save(3, m_nFeederCase, m_strLog);
						m_nFeederCase = 60; m_nFeederLoop.Set_LoopTime(5000);
						
					}
				}				
			}
		}
		else
		{
			nMZDetectCnt[1]++;
			nMZDetectCnt[0] = 0;

			if(nMZDetectCnt[1] > 5)
			{
				m_nFeederLoop.Takt_Save(3, m_nFeederCase, "MZ detected");

				nMZDetectCnt[0] = 0; nMZDetectCnt[1] = 0;
				g_dlgWork.Set_TempSlot(eMZ::Ready, gData.nTNoPick[eMZ::Ready], FALSE);				
				m_nFeederCase++; m_nFeederLoop.Set_LoopTime(5000);
			}
		}		
		break;
	case 56:
	
		m_nFeederLoop.Takt_Save(3, m_nFeederCase, "Feeder Y Back to avoid");
		gData.nTNoPick[eMZ::Ready]++;
		dPosY = m_pMoveData->dFeederY[eFeeder_Y::MZReady] - 100;
		g_objAJinAXL.Move_Absolute(AX_ZIG_FEEDER_Y, dPosY);		
		m_nFeederCase++; m_nFeederLoop.Set_LoopTime(5000);
		break;
	case 57:
		if(g_objAJinAXL.Is_MoveDone(AX_ZIG_FEEDER_Y, dPosY))
		{
			if(gData.nTNoPick[eMZ::Ready] > 10)
			{
				m_nFeederLoop.Takt_Save(3, m_nFeederCase, "Tray No Init");

				gData.bFeederWorkWait = FALSE;
				gData.nTNoPick[eMZ::Ready] = 1;
				
				if(Check_TrayAllReturn())
				{
					m_nFeederLoop.Takt_Save(3, m_nFeederCase, "Check_TrayAllReturn");
					m_nMZElevCase = ElvBranch::Unload;
				}
				m_nFeederCase = 0; m_nFeederLoop.Set_LoopTime(5000);
				break;
			}
			dPosZ = m_pMoveData->dMZElevZ[eElv_Z::Down] + m_pEquipData->dElevPitchZ * (gData.nTNoPick[eMZ::Ready] - 1);
			g_objAJinAXL.Move_Absolute(AX_MZ_ELEVATOR_Z, dPosZ);		
			m_nFeederCase++; m_nFeederLoop.Set_LoopTime(5000);
		}
		break;
	case 58:
		if(g_objAJinAXL.Is_MoveDone(AX_MZ_ELEVATOR_Z, dPosZ))
		{
			m_nFeederLoop.Takt_Save(3, m_nFeederCase, "Feeder X & Y Move to Ready");
			g_objCommon.Move_Position(AX_ZIG_FEEDER_X, eFeeder_X::MZReady);
			g_objCommon.Move_Position(AX_ZIG_FEEDER_Y, eFeeder_Y::MZReady);
			m_nFeederLoop.Takt_Save(3, m_nFeederCase, "");
			m_nFeederCase++; m_nFeederLoop.Set_LoopTime(5000);
		}
		break;

	case 59:		
		if(g_objCommon.Check_Position(AX_ZIG_FEEDER_X, eFeeder_X::MZReady) && g_objCommon.Check_Position(AX_ZIG_FEEDER_Y, eFeeder_Y::MZReady))
		{			
			m_nFeederLoop.Takt_Save(3, m_nFeederCase, "Feeder X&Y Move Done");
			m_nFeederCase = 55; m_nFeederLoop.Set_LoopTime(5000);
		}
		break;


	case 60:
		if(g_objCommon.Check_Position(AX_ZIG_FEEDER_Y, eFeeder_Y::MZReady))
		{
			g_objCommon.Set_FeederClose();
			g_objAJinAXL.Write_Output(1);
			m_strLog.Format("Feeder Grip Close"); m_nFeederLoop.Takt_Save(3, m_nFeederCase, m_strLog);
			m_nFeederCase++; m_nFeederLoop.Set_LoopTime(5000);
			
		}
		break;
	case 61:
		if(g_objCommon.Get_FeederClose())
		{
			//#ifndef AJIN_BOARD_USE
			//			m_strLog.Format("%d", gData.nSlotNoElev++);
			//			gData.sZigIDElev = m_strLog;
			//#endif
			//gData.sZigIDElev = Get barcode 
			g_objCommon.Move_Position(AX_ZIG_FEEDER_Y, eFeeder_Y::TrayOpen);
			m_nFeederCase++; m_nFeederLoop.Set_LoopTime(5000);
			m_strLog.Format("Feeder Y Move (PickUp)"); m_nFeederLoop.Takt_Save(3, m_nFeederCase, m_strLog);
		}
		break;
	case 62:
		if(g_objCommon.Check_Position(AX_ZIG_FEEDER_Y, eFeeder_Y::TrayOpen))
		{
			gData.bFeederWorkWait = FALSE;	
			m_strLog.Format("Feeder X Move (PickUp)"); m_nFeederLoop.Takt_Save(3, m_nFeederCase, m_strLog);

			//Info Processing
			gData.sLotIDFeeder = gData.sLotIDElevRdy[gData.nTNoPick[eMZ::Ready]-1]; gData.sLotIDElevRdy[gData.nTNoPick[eMZ::Ready]-1].Empty();
			gData.sMZIDFeeder = gData.sMZIDElevReady[gData.nTNoPick[eMZ::Ready]-1]; gData.sMZIDElevReady[gData.nTNoPick[eMZ::Ready]-1].Empty();
			gData.sZigIDFeeder = gData.sZigIDElevReady[gData.nTNoPick[eMZ::Ready] -1]; gData.sZigIDElevReady[gData.nTNoPick[eMZ::Ready] -1].Empty();
			gData.sRecipeFeeder = gData.sRecipeElevReady[gData.nTNoPick[eMZ::Ready] -1]; gData.sRecipeElevReady[gData.nTNoPick[eMZ::Ready] -1].Empty();
			gData.nSlotNoFeeder = gData.nTNoPick[eMZ::Ready]; 
			
			gData.nMZNoFeeder = gData.nMZNoMZRdy[gData.nTNoPick[eMZ::Ready] -1]; 
			gData.nMZNoMZRdy[gData.nTNoPick[eMZ::Ready] -1] = 0; 
			
			memcpy(gData.nStateFeeder, gData.nStateMZReady[gData.nTNoPick[eMZ::Ready] -1], sizeof(int)*ZIG_X*ZIG_Y );
			memset(gData.nStateMZReady[gData.nTNoPick[eMZ::Ready] -1], 0x00, sizeof(int)*ZIG_X*ZIG_Y );

			g_dlgWork.PostMessage(UM_UPDATE_MZ_INFO,eMZ::Ready, NULL);
						
			m_nFeederCase++; m_nFeederLoop.Set_LoopTime(5000);
			
		}
		break;
	case 63:
		//if(g_objCommon.Check_Position(AX_ZIG_FEEDER_X, eFeeder_X::TrayGrip))
		{
			m_strLog.Format("Feeder Open"); m_nFeederLoop.Takt_Save(3, m_nFeederCase, m_strLog);
			if(gLot.nTrayCount[gData.nMZNoFeeder-1] == 1) Job_LotStart(gData.nMZNoFeeder, eMZ::Ready);
			g_objCommon.Set_FeederOpen();
			m_nFeederCase++; m_nFeederLoop.Set_LoopTime(5000);			
		}
		break;
	case 64:
		if(g_objCommon.Get_FeederOpen())
		{
			m_strLog.Format("Feeder Y Move (Ready)"); m_nFeederLoop.Takt_Save(3, m_nFeederCase, m_strLog);
			g_objCommon.Move_Position(AX_ZIG_FEEDER_Y, eFeeder_Y::Ready);
			m_nFeederCase++; m_nFeederLoop.Set_LoopTime(35000);			
		}
		break;
	case 65:
		if(gData.bAgingMode || gData.bSimulMode) m_pDX01->iRailZigExist  = TRUE;

		if(g_objCommon.Check_Position(AX_ZIG_FEEDER_Y, eFeeder_Y::Ready) && m_pDX01->iRailZigExist)
		{
			g_objCommon.Set_RailAlignIn();
			if(m_pEquipData->bUseMES || m_pEquipData->bUseBarcodeCtZig)
			{
				m_nFeederCase = 81; m_nFeederLoop.Set_LoopTime(35000);
			}
			else
			{
				m_nFeederCase++; m_nFeederLoop.Set_LoopTime(5000);
			}		
			m_strLog.Format("Zig Picker load Start "); m_nFeederLoop.Takt_Save(3, m_nFeederCase, m_strLog);
		}
		break;

	case 81:
		if(g_objCommon.Get_RailAlignIn() && g_objCommon.Check_Position(AX_ZIG_FEEDER_Y, eFeeder_Y::Ready))
		{
			m_nFeederLoop.Takt_Save(3, m_nFeederCase, "Feeder X Move to Barcode");
			g_objCommon.Move_Position(AX_ZIG_FEEDER_X, eFeeder_X::Barcode);			
			m_nFeederCase++; m_nFeederLoop.Set_LoopTime(5000);
		}
		break;
	case 82:
		if(g_objCommon.Check_Position(AX_ZIG_FEEDER_X, eFeeder_X::Barcode))
		{
			if(!m_nFeederLoop.Waiting_Time(300)) break;
			dwTick = GetTickCount();
			g_objBarcodeLot_Cognex.Set_Trigger(eBarcode::CtZig, TRUE);

			/*if(gData.bSimulMode)
			{
				gData.sTempZigID.Format("Skip-%d", gData.nSlotNoFeeder);
				m_nFeederCase = 89; m_nFeederLoop.Set_LoopTime(10000);	
				break;
			}*/
			m_nFeederLoop.Takt_Save(3, m_nFeederCase, "Set_Trigger");
			m_nFeederCase++; m_nFeederLoop.Set_LoopTime(5000);
		}
		break;
	case 89:		
		if(nBarcodeIdx > 999) nBarcodeIdx = 0;
		m_strBarcode[eBarcode::CtZig-1]= gData.sTempZigID; gData.sTempZigID.Empty();
		gData.sZigIDFeeder =  m_strBarcode[eBarcode::CtZig-1]; 

		gData.sZigID[eMZBuffer::Ready][gData.nSlotNoFeeder-1] = gData.sZigIDFeeder;
		g_dlgWork.Set_CtZigInfo(eMZ::Ready, gData.nSlotNoFeeder,gData.sZigIDFeeder);

		g_objBarcodeLot_Cognex.Set_BarcodeLot(eBarcode::CtZig, m_strBarcode[eBarcode::CtZig-1]);
		
		m_strLog.Format("Barcode : %s", m_strBarcode[eBarcode::CtZig-1]);
		m_nFeederLoop.Takt_Save(3, m_nFeederCase, m_strLog);
		
		m_strBarcode[eBarcode::CtZig-1].Empty();
		
		m_nFeederCase = 84; m_nFeederLoop.Set_LoopTime(10000);		
		break;
	case 83:
		if(GetTickCount() - dwTick < 5000)
		{			
			m_strBarcode[eBarcode::CtZig-1].Empty(); m_strBarcode[eBarcode::CtZig-1] = g_objBarcodeLot_Cognex.Get_BarcodeLot(eBarcode::CtZig);
			
			if(gData.bSimulMode || gData.bAgingMode)
			{
				int nTemp = g_objCommon.Get_Random(1,99);
				if(nTemp < 25) m_strBarcode[eBarcode::CtZig-1].Format("CA1Test-%d", gData.nSlotNoFeeder);
				else if(nTemp < 50) m_strBarcode[eBarcode::CtZig-1].Format("CA2Test-%d", gData.nSlotNoFeeder);	
				else if(nTemp < 50) m_strBarcode[eBarcode::CtZig-1].Format("CA3Test-%d", gData.nSlotNoFeeder);	
				else m_strBarcode[eBarcode::CtZig-1].Format("CA4Test-%d", gData.nSlotNoFeeder);		
			}

			if(m_strBarcode[eBarcode::CtZig-1] != "" && m_strBarcode[eBarcode::CtZig-1] != "NG")
			{
				gData.sZigIDFeeder = m_strBarcode[eBarcode::CtZig-1]; m_strBarcode[eBarcode::CtZig-1].Empty();

				gData.sZigID[eMZBuffer::Ready][gData.nSlotNoFeeder-1] = gData.sZigIDFeeder;
				g_dlgWork.Set_CtZigInfo(eMZ::Ready, gData.nSlotNoFeeder,gData.sZigIDFeeder);

				m_strLog.Format("Barcode : %s", m_strBarcode[eBarcode::CtZig-1]);
				m_nFeederLoop.Takt_Save(3, m_nFeederCase, m_strLog);

				m_nFeederCase++; m_nFeederLoop.Set_LoopTime(5000);
			}
		}
		break;
	case 84:
		if(m_pEquipData->bUseMES)
		{			
			m_strLog.Format("Set_TrayIDReport %s", gData.sZigIDFeeder);
			m_nFeederLoop.Takt_Save(3, m_nFeederCase, m_strLog);

			gMes.bTrayIDConfirm = FALSE; //Load : 1
			m_nFeederCase++; m_nFeederLoop.Set_LoopTime(5000);
			g_objMesAgent.Set_TrayIDReport(1, gData.sZigIDFeeder); 
		}
		else m_nFeederCase++; m_nFeederLoop.Set_LoopTime(5000);
		break;
	case 85:
		if(m_pEquipData->bUseMES && gMes.bTrayIDConfirm)
		{
			m_nFeederLoop.Takt_Save(3, m_nFeederCase, "TrayIDConfirm");

			gMes.bTrayIDConfirm = FALSE; //Load : 1
			//g_dlgWork.init_LensMap(); // Get_TrayID_Confirm 에서 처리하는 걸로 변경 
			gData.nLensUseCnt[gData.nMZNoFeeder-1][gData.nSlotNoFeeder-1] = gMes.nPocketCnt;
			gData.nLensTotalCnt[gData.nMZNoFeeder-1] += gData.nLensUseCnt[gData.nMZNoFeeder-1][gData.nSlotNoFeeder-1];
			gLot.nLensCount[gData.nMZNoFeeder-1] = gData.nLensTotalCnt[gData.nMZNoFeeder-1];
			g_objCommon.Move_Position(AX_ZIG_FEEDER_X, eFeeder_X::TrayGrip);
			
			m_nFeederCase = 66; m_nFeederLoop.Set_LoopTime(5000);
		}
		else if(!m_pEquipData->bUseMES && m_pEquipData->bUseBarcodeCtZig)
		{
			m_nFeederLoop.Takt_Save(3, m_nFeederCase, "Feeder X Move to TrayGrip");

			gMes.bTrayIDConfirm = FALSE; //Load : 1
			g_dlgWork.init_LensMap(); //MES 사용 안할때 
			gData.nLensUseCnt[gData.nMZNoFeeder-1][gData.nSlotNoFeeder-1] = 141;//gMes.nPocketCnt;
			gData.nLensTotalCnt[gData.nMZNoFeeder-1] += gData.nLensUseCnt[gData.nMZNoFeeder-1][gData.nSlotNoFeeder-1];
			gLot.nLensCount[gData.nMZNoFeeder-1] = gData.nLensTotalCnt[gData.nMZNoFeeder-1];

			g_objCommon.Move_Position(AX_ZIG_FEEDER_X, eFeeder_X::TrayGrip);	

			m_nFeederCase = 66; m_nFeederLoop.Set_LoopTime(5000);
		}
		break;
	case 66:
		if(gData.bAgingMode)
		{
			m_pDX01->iRailZigExist = TRUE;
		}
		if(g_objAJinAXL.Is_Done(AX_ZIG_FEEDER_X) && g_objCommon.Get_RailAlignIn() && m_pDX01->iRailZigExist)
		{
			m_nFeederLoop.Takt_Save(3, m_nFeederCase, "Feeder X Move to TrayGrip");

			g_objCommon.Move_Position(AX_ZIG_FEEDER_X, eFeeder_X::TrayGrip);			
			m_nFeederCase++; m_nFeederLoop.Set_LoopTime(5000);
		}
		break;
	case 67:
		if(g_objCommon.Check_Position(AX_ZIG_FEEDER_X, eFeeder_X::TrayGrip) )
		{
			if(!m_nFeederLoop.Waiting_Time(300)) break;

			m_nFeederLoop.Takt_Save(3, m_nFeederCase, "Set_RailAlignOut");
			g_objCommon.Set_RailAlignOut();			
			m_nFeederCase++; m_nFeederLoop.Set_LoopTime(5000);
		}
		break;
	case 68:
		if(g_objCommon.Get_RailAlignOut())
		{	
			//Info Processing 
			gData.sLotIDRail = gData.sLotIDFeeder; gData.sLotIDFeeder.Empty();
			gData.sMZIDRail = gData.sMZIDFeeder; gData.sMZIDFeeder.Empty();
			gData.sZigIDRail = gData.sZigIDFeeder; gData.sZigIDFeeder.Empty();
			gData.sRecipeRail = gData.sRecipeFeeder; gData.sRecipeFeeder.Empty();
			gData.nSlotNoRail = gData.nSlotNoFeeder; gData.nSlotNoFeeder = 0;

			gData.nMZNoRail = gData.nMZNoFeeder; gData.nMZNoFeeder = 0;
						
			memcpy( gData.nStateRail, gData.nStateFeeder,  sizeof(int)*ZIG_X*ZIG_Y);
			memset( gData.nStateFeeder, 0x00, sizeof(int)*ZIG_X*ZIG_Y);	

			if(m_pEquipData->bUseMES) g_objMesAgent.Set_TrayStartedReport(gMes.sHostLotID[eMZ::Ready], gMes.sHostTrayID, gMes.sHostRecipe[eMZ::Ready]);


			gData.nTNoPick[eMZ::Ready]++;
			if(gData.nTNoPick[eMZ::Ready] > 10) gData.nTNoPick[eMZ::Ready] = 1;
			m_nZigPickerCase = eTrayPickerBr::Load; // Tray Picker load Start 		
			m_strLog.Format("Zig Picker load Start "); m_nFeederLoop.Takt_Save(3, m_nFeederCase, m_strLog);
			m_nFeederCase = 0; m_nFeederLoop.Set_LoopTime(5000);
			
		}
		break;
	}
	
	// 3. (Error : 3700)
	if (m_nFeederLoop.Over_LoopTime()) 
	{		
		g_objCommon.Show_Error(3700 + m_nFeederCase);
		return FALSE;
	}

	return TRUE;
}
// 4. (Error : 4000)
BOOL CSequenceMain::ZigPickerRun()
{
	switch(m_nZigPickerCase)
	{
	case 0:
		m_nZigPickerLoop.Set_LoopTime(gData.nLTime[eLT::Motion]);
		return TRUE;
	case (int) eTrayPickerBr::Load:
			if(g_objCommon.Check_Position(AX_ZIG_PICKER_Z, eZigPicker_Z::Ready) 
				&& (!m_pDX01->iZigPickerExist || gData.bAgingMode || gData.bSimulMode))
			{
				m_strLog.Format("Zig Picker Y Move (Rail)"); m_nZigPickerLoop.Takt_Save(4, m_nZigPickerCase, m_strLog);
				g_objCommon.Move_Position(AX_ZIG_PICKER_Y, eZigPicker_Y::Load);
				g_objCommon.Set_RailAlignOut();
				m_nZigPickerCase++; m_nZigPickerLoop.Set_LoopTime(gData.nLTime[eLT::Motion]);
				
			}
		
		break;
	case 2:
		if(g_objCommon.Check_Position(AX_ZIG_PICKER_Y, eZigPicker_Y::Load) && g_objCommon.Get_RailAlignOut())
		{
			m_strLog.Format("ZigPicker Z Move (Pickup)"); m_nZigPickerLoop.Takt_Save(4, m_nZigPickerCase, m_strLog);
			g_objCommon.Move_Position(AX_ZIG_PICKER_Z, eZigPicker_Z::LoadDown);
			m_nZigPickerCase++; m_nZigPickerLoop.Set_LoopTime(gData.nLTime[eLT::Motion]);
			
		}
		break;
	case 3:
		if(g_objCommon.Check_Position(AX_ZIG_PICKER_Z, eZigPicker_Z::LoadDown))
		{
			m_strLog.Format("Picker Master In"); m_nZigPickerLoop.Takt_Save(4, m_nZigPickerCase, m_strLog);
			g_objCommon.Set_TrayPickMasterIn();
			m_nZigPickerCase++; m_nZigPickerLoop.Set_LoopTime(gData.nLTime[eLT::Motion]);			
		}
		break;
	case 4:
		if(g_objCommon.Get_TrayPickMasterIn())
		{
			if(!m_nFeederLoop.Waiting_Time(m_pEquipData->nDelayAdd[eDelay::TrayPickGrip])) break;
			m_strLog.Format("Picker Slave In"); m_nZigPickerLoop.Takt_Save(4, m_nZigPickerCase, m_strLog);
			g_objCommon.Set_TrayPickSlaveIn();
			m_nZigPickerCase++; m_nZigPickerLoop.Set_LoopTime(gData.nLTime[eLT::Motion]);			
		}
		break;	
	case 5:
#ifndef AJINB_BOARD_USE
	m_pDX01->iZigPickerExist = TRUE;
#endif
		if(g_objCommon.Get_TrayPickMasterSlaveIn() && m_pDX01->iZigPickerExist)
		{
			if(!m_nFeederLoop.Waiting_Time(m_pEquipData->nDelayAdd[eDelay::TrayPickGrip])) break;

			m_strLog.Format("Picker Z Move (Ready)"); m_nZigPickerLoop.Takt_Save(4, m_nZigPickerCase, m_strLog);

			//Info Processing
			gData.sLotIDTrayPick = gData.sLotIDRail; gData.sLotIDRail.Empty();
			gData.sMZIDTrayPick = gData.sMZIDRail; gData.sMZIDRail = "";
			gData.sZigIDTrayPick =  gData.sZigIDRail; gData.sZigIDRail = "";
			gData.sRecipeTrayPick =  gData.sRecipeRail; gData.sRecipeRail = "";
			gData.nSlotNoTrayPick = gData.nSlotNoRail; gData.nSlotNoRail = 0;

			gData.nMZNoTrayPicker = gData.nMZNoRail; gData.nMZNoRail = 0;

			memcpy(gData.nStateZigPick, gData.nStateRail, sizeof(int)*ZIG_X*ZIG_Y);
			memset( gData.nStateRail, 0, sizeof(int)*ZIG_X*ZIG_Y);
			
			g_objCommon.Move_Position(AX_ZIG_PICKER_Z, eZigPicker_Z::Ready);
			m_nZigPickerCase = 10; m_nZigPickerLoop.Set_LoopTime(gData.nLTime[eLT::Motion]);			
		}
		break;
	case 10:
		if( m_nFeederCase == 0 ) 
		{
			m_strLog.Format("Feeder Search restart"); m_nZigPickerLoop.Takt_Save(4, m_nZigPickerCase, m_strLog);
			m_nZigPickerCase++; m_nZigPickerLoop.Set_LoopTime(gData.nLTime[eLT::Motion]);			
		}		
		return TRUE;
	case 11:
		if(g_objCommon.Check_Position(AX_ZIG_PICKER_Z, eZigPicker_Z::Ready) 
			&& (!m_pDX01->iRailZigExist || gData.bAgingMode || gData.bSimulMode))
		{				
			m_strLog.Format("Picker Y Move (Index)"); m_nZigPickerLoop.Takt_Save(4, m_nZigPickerCase, m_strLog);
			g_objCommon.Move_Position(AX_ZIG_PICKER_Y, eZigPicker_Y::Index);
			g_objCommon.Set_IndexLoadAlignOut();
			m_nZigPickerCase++; m_nZigPickerLoop.Set_LoopTime(gData.nLTime[eLT::Motion]);			
		}
		break;
	case 12:
		if(g_objCommon.Check_Position(AX_ZIG_PICKER_Y, eZigPicker_Y::Index)
			&& g_objCommon.Get_IndexLoadAlignOut())
		{
			m_strLog.Format("Picker Z Move Down"); m_nZigPickerLoop.Takt_Save(4, m_nZigPickerCase, m_strLog);
			g_objCommon.Move_Position(AX_ZIG_PICKER_Z, eZigPicker_Z::IndexLoad);
			m_nZigPickerCase++; m_nZigPickerLoop.Set_LoopTime(gData.nLTime[eLT::Motion]);			
		}
		break;
	case 13:
		if(g_objCommon.Check_Position(AX_ZIG_PICKER_Z, eZigPicker_Z::IndexLoad))
		{
			m_strLog.Format("Picker Slave Out"); m_nZigPickerLoop.Takt_Save(4, m_nZigPickerCase, m_strLog);
			g_objCommon.Set_TrayPickSlaveOut();
			m_nZigPickerCase++; m_nZigPickerLoop.Set_LoopTime(gData.nLTime[eLT::Motion]);			
		}
		break;
	case 14:
		if(g_objCommon.Get_TrayPickSlaveOut())
		{
			if(!m_nFeederLoop.Waiting_Time(m_pEquipData->nDelayAdd[eDelay::TrayPickUnGrip])) break;
			m_strLog.Format("Picker Master Out"); m_nZigPickerLoop.Takt_Save(4, m_nZigPickerCase, m_strLog);
			g_objCommon.Set_TrayPickMasterOut();
			m_nZigPickerCase++; m_nZigPickerLoop.Set_LoopTime(gData.nLTime[eLT::Motion]);			
		}
		break;
	case 15:
#ifndef AJIN_BOARD_USE
		m_pDX02->iIndexTZigExist = TRUE;
#endif
		if(g_objCommon.Get_TrayPickMasterSlaveOut() )
		{
			if(!m_nFeederLoop.Waiting_Time(m_pEquipData->nDelayAdd[eDelay::TrayPickUnGrip])) break;

			m_strLog.Format("Picker Z Move (Ready Up)"); m_nZigPickerLoop.Takt_Save(4, m_nZigPickerCase, m_strLog);

			//Info Processing 
			gData.sLotIDMainIndex[eMainIndex::Load] = gData.sLotIDTrayPick; gData.sLotIDTrayPick.Empty();
			gData.sMZIDMainIdex[eMainIndex::Load] = gData.sMZIDTrayPick; gData.sMZIDTrayPick = "";
			gData.sZigIDMainIndex[eMainIndex::Load] =  gData.sZigIDTrayPick; gData.sZigIDTrayPick = "";
			gData.sRecipeMainIndex[eMainIndex::Load] =  gData.sRecipeTrayPick; gData.sRecipeTrayPick = "";
			gData.nSlotNoMainIndex[eMainIndex::Load] = gData.nSlotNoTrayPick; gData.nSlotNoTrayPick = 0;

			gData.nMZNoMainIndex[eMainIndex::Load] = gData.nMZNoTrayPicker; gData.nMZNoTrayPicker = 0;

			memcpy(gData.nStateMainIndex[eMainIndex::Load], gData.nStateZigPick, sizeof(int)*ZIG_X*ZIG_Y);
			memset(gData.nStateZigPick, 0x00, sizeof(int)*ZIG_X*ZIG_Y);
			
			gData.nTablePocketMainIndex[eMainIndex::Load] = g_objCommon.Get_TablePocketNo();

			g_objCommon.Move_Position(AX_ZIG_PICKER_Z, eZigPicker_Z::Ready);
			m_nZigPickerCase++; m_nZigPickerLoop.Set_LoopTime(gData.nLTime[eLT::Motion]);
			
		}
		break;
	case 16:
		if(g_objCommon.Check_Position(AX_ZIG_PICKER_Z, eZigPicker_Z::Ready) && (!m_pDX01->iZigPickerExist || gData.bAgingMode || gData.bSimulMode))
		{
			//Load Done		
			m_strLog.Format("Picker Load Done"); m_nZigPickerLoop.Takt_Save(4, m_nZigPickerCase, m_strLog);
			gData.bIndexDone[eMainIndex::Load] = TRUE;
			m_nZigPickerCase = 0; m_nZigPickerLoop.Set_LoopTime(gData.nLTime[eLT::Motion]);
			
		}
		break;
		//Unload 
	case (int) eTrayPickerBr::Unload:
		m_nZigPickerCase++; m_nZigPickerLoop.Set_LoopTime(gData.nLTime[eLT::Motion]);
		return TRUE;
	case 21:
		if(g_objCommon.Check_Position(AX_ZIG_PICKER_Z, eZigPicker_Z::Ready) && (!m_pDX01->iZigPickerExist || gData.bAgingMode || gData.bSimulMode))
		{
			m_strLog.Format("Picker Y Move (Index)"); m_nZigPickerLoop.Takt_Save(4, m_nZigPickerCase, m_strLog);
			g_objCommon.Move_Position(AX_ZIG_PICKER_Y, eZigPicker_Y::Index);
			g_objCommon.Set_IndexLoadAlignOut();
			m_nZigPickerCase++; m_nZigPickerLoop.Set_LoopTime(gData.nLTime[eLT::Motion]);			
		}
		break;
	case 22:
		if(g_objCommon.Check_Position(AX_ZIG_PICKER_Y, eZigPicker_Y::Index) && g_objCommon.Get_IndexLoadAlignOut())
		{
			m_strLog.Format("Picker Z Move (Pick Up)"); m_nZigPickerLoop.Takt_Save(4, m_nZigPickerCase, m_strLog);
			g_objCommon.Move_Position(AX_ZIG_PICKER_Z, eZigPicker_Z::IndexUnload);
			m_nZigPickerCase++; m_nZigPickerLoop.Set_LoopTime(gData.nLTime[eLT::Motion]);			
		}
		break;
	case 23:
		if(g_objCommon.Check_Position(AX_ZIG_PICKER_Z, eZigPicker_Z::IndexUnload))
		{
			m_strLog.Format("Picker Master In"); m_nZigPickerLoop.Takt_Save(4, m_nZigPickerCase, m_strLog);
			g_objCommon.Set_TrayPickMasterIn();
			m_nZigPickerCase++; m_nZigPickerLoop.Set_LoopTime(gData.nLTime[eLT::Motion]);			
		}
		break;
	case 24:
		if(g_objCommon.Get_TrayPickMasterIn())
		{
			if(!m_nFeederLoop.Waiting_Time(m_pEquipData->nDelayAdd[eDelay::TrayPickGrip])) break;
			m_strLog.Format("Picker Slave In"); m_nZigPickerLoop.Takt_Save(4, m_nZigPickerCase, m_strLog);
			g_objCommon.Set_TrayPickSlaveIn();
			m_nZigPickerCase++; m_nZigPickerLoop.Set_LoopTime(gData.nLTime[eLT::Motion]);			
		}
		break;
	case 25:
		if(g_objCommon.Get_TrayPickMasterSlaveIn())
		{
			if(!m_nFeederLoop.Waiting_Time(m_pEquipData->nDelayAdd[eDelay::TrayPickGrip])) break;

			m_strLog.Format("Picker Z Move (Ready)"); m_nZigPickerLoop.Takt_Save(4, m_nZigPickerCase, m_strLog);
			//Info Processing
			gData.sLotIDTrayPick = gData.sLotIDMainIndex[eMainIndex::Unload]; gData.sLotIDMainIndex[eMainIndex::Unload].Empty();
			gData.sMZIDTrayPick = gData.sMZIDMainIdex[eMainIndex::Unload]; gData.sMZIDMainIdex[eMainIndex::Unload] = "";
			gData.sZigIDTrayPick = gData.sZigIDMainIndex[eMainIndex::Unload]; gData.sZigIDMainIndex[eMainIndex::Unload] = "";
			gData.sRecipeTrayPick = gData.sRecipeMainIndex[eMainIndex::Unload]; gData.sRecipeMainIndex[eMainIndex::Unload] = "";
			gData.nSlotNoTrayPick = gData.nSlotNoMainIndex[eMainIndex::Unload]; gData.nSlotNoMainIndex[eMainIndex::Unload] = 0;

			gData.nMZNoTrayPicker = gData.nMZNoMainIndex[eMainIndex::Unload]; gData.nMZNoMainIndex[eMainIndex::Unload] = 0;

			memcpy(gData.nStateZigPick, gData.nStateMainIndex[eMainIndex::Unload], sizeof(int)*ZIG_X*ZIG_Y);
			memset( gData.nStateMainIndex[eMainIndex::Unload], 0x00, sizeof(int)*ZIG_X*ZIG_Y);
			

			gData.nTablePocketTrayPick = gData.nTablePocketMainIndex[eMainIndex::Unload]; gData.nTablePocketMainIndex[eMainIndex::Unload] = 0;

			g_objCommon.Move_Position(AX_ZIG_PICKER_Z, eZigPicker_Z::Ready);
			m_nZigPickerCase++; m_nZigPickerLoop.Set_LoopTime(gData.nLTime[eLT::Motion]);
			
		}
		break;
	case 26:
		if(g_objCommon.Check_Position(AX_ZIG_PICKER_Z, eZigPicker_Z::Ready) && (m_pDX01->iZigPickerExist || gData.bAgingMode || gData.bSimulMode))
		{
			gData.nUnloadTrayCnt[gData.nMZNoTrayPicker - 1]++;

			if(gData.nUnloadTrayCnt[gData.nMZNoTrayPicker - 1] == 1)
			{
				gLot.dwFirstUnloadTray[gData.nMZNoTrayPicker-1] = GetTickCount();
			}
			gData.bIndexDone[eMainIndex::Unload] = TRUE; // Index Unload Done 	

			m_strLog.Format("Picker Y Move (Rail)"); m_nZigPickerLoop.Takt_Save(4, m_nZigPickerCase, m_strLog);

			g_objCommon.Move_Position(AX_ZIG_PICKER_Y, eZigPicker_Y::Load);
			g_objCommon.Move_Position(AX_ZIG_FEEDER_X, eFeeder_X::TrayGrip);
			g_objCommon.Move_Position(AX_ZIG_FEEDER_Y, eFeeder_Y::Ready);
			g_objCommon.Set_RailAlignOut();

			m_nZigPickerCase++; m_nZigPickerLoop.Set_LoopTime(gData.nLTime[eLT::Motion]);			
		}
		break;
	case 27:		
		if(g_objCommon.Check_Position(AX_ZIG_PICKER_Y, eZigPicker_Y::Load)
			&& g_objCommon.Check_Position(AX_ZIG_FEEDER_X, eFeeder_X::TrayGrip)
			&& g_objCommon.Check_Position(AX_ZIG_FEEDER_Y, eFeeder_Y::Ready)
			&& g_objCommon.Get_RailAlignOut())
		{
			m_strLog.Format("Picker Z Move Pick Down"); m_nZigPickerLoop.Takt_Save(4, m_nZigPickerCase, m_strLog);
			g_objCommon.Move_Position(AX_ZIG_PICKER_Z, eZigPicker_Z::LoadDown);
			m_nZigPickerCase++; m_nZigPickerLoop.Set_LoopTime(gData.nLTime[eLT::Motion]);			
		}
		break;
	case 28:		
		if(g_objCommon.Check_Position(AX_ZIG_PICKER_Z, eZigPicker_Z::LoadDown))
		{
			m_strLog.Format("Picker Slave Out"); m_nZigPickerLoop.Takt_Save(4, m_nZigPickerCase, m_strLog);
			g_objCommon.Set_TrayPickSlaveOut(); 
			m_nZigPickerCase++; m_nZigPickerLoop.Set_LoopTime(gData.nLTime[eLT::Motion]);			
		}
		break;
	case 29:
		if(g_objCommon.Get_TrayPickSlaveOut())
		{
			if(!m_nFeederLoop.Waiting_Time(m_pEquipData->nDelayAdd[eDelay::TrayPickUnGrip])) break;
			m_strLog.Format("Picker Master Out"); m_nZigPickerLoop.Takt_Save(4, m_nZigPickerCase, m_strLog);
			g_objCommon.Set_TrayPickMasterOut();
			m_nZigPickerCase++; m_nZigPickerLoop.Set_LoopTime(gData.nLTime[eLT::Motion]);			
		}
		break;
	case 30:
		if(g_objCommon.Get_TrayPickMasterSlaveOut() )
		{
			if(!m_nFeederLoop.Waiting_Time(m_pEquipData->nDelayAdd[eDelay::TrayPickUnGrip])) break;

			m_strLog.Format("Picker Z Move (Ready)"); m_nZigPickerLoop.Takt_Save(4, m_nZigPickerCase, m_strLog);

			//Info Processing 
			gData.sLotIDRail = gData.sLotIDTrayPick; gData.sLotIDTrayPick.Empty();
			gData.sMZIDRail = gData.sMZIDTrayPick; gData.sMZIDTrayPick.Empty();
			gData.sZigIDRail = gData.sZigIDTrayPick; gData.sZigIDTrayPick.Empty();
			gData.sRecipeRail = gData.sRecipeTrayPick; gData.sRecipeTrayPick.Empty();
			gData.nSlotNoRail = gData.nSlotNoTrayPick; gData.nSlotNoTrayPick = 0;

			gData.nMZNoRail = gData.nMZNoTrayPicker; gData.nMZNoTrayPicker = 0;

			memcpy( gData.nStateRail, gData.nStateZigPick,  sizeof(int)*ZIG_X*ZIG_Y);
			memset( gData.nStateZigPick, 0x00, sizeof(int)*ZIG_X*ZIG_Y);		

			gData.nTablePocketRail = gData.nTablePocketTrayPick; gData.nTablePocketTrayPick = 0;

			g_objCommon.Move_Position(AX_ZIG_PICKER_Z, eZigPicker_Z::Ready);
			m_nZigPickerCase++; m_nZigPickerLoop.Set_LoopTime(gData.nLTime[eLT::Motion]);			
		}
		break;
	case 31:		
		if(g_objCommon.Check_Position(AX_ZIG_PICKER_Z, eZigPicker_Z::Ready) && (!m_pDX01->iZigPickerExist || gData.bAgingMode || gData.bSimulMode))
		{			
			m_strLog.Format("Feeder and Rail Start (Unload)"); m_nZigPickerLoop.Takt_Save(4, m_nZigPickerCase, m_strLog);
			m_nFeederCase = (int) eFeederBr::Unload;					
			m_nZigPickerCase = 0; m_nZigPickerLoop.Set_LoopTime(gData.nLTime[eLT::Motion]);
			
		}
		break;
	

	}

	// 4. (Error : 4000)
	if (m_nZigPickerLoop.Over_LoopTime()) 
	{		
		g_objCommon.Show_Error(4000 + m_nZigPickerCase);
		return FALSE;
	}
	return TRUE;
}

// 5. (Error : 4300)
BOOL CSequenceMain::LensCleanerRun()
{
	static int nRepeat = 0;

	if(gData.bCycleStop)
	{
		gData.bIndexDone[eMainIndex::Clean] = TRUE;
		return TRUE;
	}
	
	switch(m_nLensCleanerCase)
	{
	case 0:
		nRepeat = 1;
		m_nLensCleanerLoop.Set_LoopTime(gData.nLTime[eLT::Motion]);
		return TRUE;
	case 1:
		if(!gData.bIndexDone[eMainIndex::Clean] && !Check_IndexEmpty(eMainIndex::Clean))
		{
			//m_pDY03->oDustPowerOn = TRUE; g_objAJinAXL.Write_Output(3);
			m_strLog.Format("Lens Cleanner Start"); m_nLensCleanerLoop.Takt_Save(5, m_nLensCleanerCase, m_strLog);
			m_nLensCleanerCase++;  m_nLensCleanerLoop.Set_LoopTime(gData.nLTime[eLT::Motion]);
			
		}
		else if(!gData.bIndexDone[eMainIndex::Clean] && Check_IndexEmpty(eMainIndex::Clean) )
		{
			gData.bIndexDone[eMainIndex::Clean] = TRUE;
			m_strLog.Format("Lens Cleanner Done"); m_nLensCleanerLoop.Takt_Save(5, m_nLensCleanerCase, m_strLog);
			m_nLensCleanerCase = 0; m_nLensCleanerLoop.Set_LoopTime(gData.nLTime[eLT::Motion]);	
			
		}
		return TRUE;
	case 2:
		m_strLog.Format("Lens Cleanner Close"); m_nLensCleanerLoop.Takt_Save(5, m_nLensCleanerCase, m_strLog);
		g_objCommon.Set_CleanerClose();
		m_nLensCleanerCase++; m_nLensCleanerLoop.Set_LoopTime(gData.nLTime[eLT::Motion]);
		break;
	case 3:
		if(g_objCommon.Get_CleanerClose())
		{
			m_strLog.Format("Lens Cleanner Forward"); m_nLensCleanerLoop.Takt_Save(5, m_nLensCleanerCase, m_strLog);
			g_objCommon.Set_CleanerForward();
			m_nLensCleanerCase++; m_nLensCleanerLoop.Set_LoopTime(gData.nLTime[eLT::Motion]);			
		}		
		break;
	case 4:
		if(g_objCommon.Get_CleanerForwardDone())
		{
			m_strLog.Format("Lens Cleanner Open"); m_nLensCleanerLoop.Takt_Save(5, m_nLensCleanerCase, m_strLog);
			g_objCommon.Set_CleanerOpen();
			m_nLensCleanerCase++; m_nLensCleanerLoop.Set_LoopTime(gData.nLTime[eLT::Motion]);			
		}
		break;
	case 5:
		if(g_objCommon.Get_CleanerOpen())
		{
			m_strLog.Format("Lens Cleanner Backward"); m_nLensCleanerLoop.Takt_Save(5, m_nLensCleanerCase, m_strLog);
			g_objCommon.Set_CleanerBackward();
			m_nLensCleanerCase++; m_nLensCleanerLoop.Set_LoopTime(gData.nLTime[eLT::Motion]);
			
		}
	case 6:
		if(g_objCommon.Get_CleanerBackwardDone())
		{			
			m_strLog.Format("Lens Cleanner Backward Done"); m_nLensCleanerLoop.Takt_Save(5, m_nLensCleanerCase, m_strLog);
			m_nLensCleanerCase++; m_nLensCleanerLoop.Set_LoopTime(gData.nLTime[eLT::Motion]);				
		}
		break;
	case 7:
		if(nRepeat >= m_pEquipData->nCleanRepeat)
		{
			//
			m_strLog.Format("Lens Cleanner Done"); m_nLensCleanerLoop.Takt_Save(5, m_nLensCleanerCase, m_strLog);
			nRepeat = 1; gData.bIndexDone[eMainIndex::Clean] = TRUE;			
			m_nLensCleanerCase = 0; m_nLensCleanerLoop.Set_LoopTime(gData.nLTime[eLT::Motion]);	
		}
		else
		{
			nRepeat++;
			m_nLensCleanerCase = 2; m_nLensCleanerLoop.Set_LoopTime(gData.nLTime[eLT::Motion]);
		}

		break;
	}


	// 5. (Error : 4300)
	if (m_nLensCleanerLoop.Over_LoopTime()) 
	{		
		g_objCommon.Show_Error(4300 + m_nLensCleanerCase);
		return FALSE;
	}
	return TRUE;
}

// 6. (Error : 4600)
BOOL CSequenceMain::TopInspectorRun()
{
	static int nTopXPos = 0, nTopYPos = 0;
	static double	dTopUnitX, dTopUnitY, dTopUnitZ = 0.0;

	static double dTopZ = 0.0;
	static int nLensNo = 0;

	static DWORD dwStartTop = 0, dwEndTop = 0;
	


	if(gData.bCycleStop)
	{
		gData.bIndexDone[eMainIndex::Top] = TRUE;
		return TRUE;
	}
	
	switch(m_nTopInspectCase)
	{
	case 0:
		m_nTopInspectLoop.Set_LoopTime(5000);
		return TRUE;
	case 1:
		if(!gData.bIndexDone[eMainIndex::Top] && !Check_IndexEmpty(eMainIndex::Top) &&
			g_objAJinAXL.Is_Done(AX_TOP_INSPECTOR_Y) &&
			g_objAJinAXL.Is_Done(AX_TOP_INSPECTOR_X) &&
			g_objAJinAXL.Is_Done(AX_TOP_INSPECTOR_Z))
		{
			m_strLog.Format("AxisNo,%d, Current,%0.3lf", AX_TOP_INSPECTOR_Y, g_objAJinAXL.Get_Position(AX_TOP_INSPECTOR_Y));	g_objLogFile.Save_PositionLog(m_strLog);
			m_strLog.Format("AxisNo,%d, Current,%0.3lf", AX_TOP_INSPECTOR_X, g_objAJinAXL.Get_Position(AX_TOP_INSPECTOR_X));	g_objLogFile.Save_PositionLog(m_strLog);
			m_strLog.Format("AxisNo,%d, Current,%0.3lf", AX_TOP_INSPECTOR_Z, g_objAJinAXL.Get_Position(AX_TOP_INSPECTOR_Z));	g_objLogFile.Save_PositionLog(m_strLog);

			if(!m_pEquipData->bUseTopVision)
			{
				gData.nInspectCnt[eVision::TC] = 0;
				dwStartTop = 0; dwEndTop = 0;

				gData.bIndexDone[eMainIndex::Top] = TRUE;
				m_nTopInspectCase = 0; m_nTopInspectLoop.Set_LoopTime(gData.nLTime[eLT::Motion]);	
				m_strLog.Format("Top Vision Done"); m_nTopInspectLoop.Takt_Save(5, m_nTopInspectCase, m_strLog);
			}
// 			else if(m_pEquipData->bUseAutoRecipeChange && m_pEquipData->bUseTopVision)
// 			{
// 				m_nTopInspectCase = 31; m_nTopInspectLoop.Set_LoopTime(10000);
// 			}
			else
			{
				gData.nInspectCnt[eVision::TC] = 0;
				dwStartTop = GetTickCount(); dwEndTop = 0;

				SYSTEMTIME time;
				GetLocalTime(&time);

				gData.sStartTime[eVision::TC].Format("%04d-%02d-%02d %02d:%02d:%02d %03d", 
					time.wYear, time.wMonth, time.wDay, time.wHour, time.wMinute, time.wSecond, time.wMilliseconds);
			
				gRcp.dStartZ[eVision::TC]	= m_pEquipData->dTopStartZ;
				gRcp.nCount[eVision::TC]	= m_pEquipData->nTopCount;
				gRcp.dPeriod[eVision::TC]	= m_pEquipData->dTopPeriod;
				gRcp.dVelocity[eVision::TC] = m_pEquipData->dTopVelocity;
				gRcp.dStartX[eVision::TC]	= m_pEquipData->dTopStartX;
				gRcp.dStartY[eVision::TC]	= m_pEquipData->dTopStartY;
				gRcp.dPitchX[eVision::TC]	= m_pEquipData->dZigPitchX;
				gRcp.dPitchY[eVision::TC]	= m_pEquipData->dZigPitchY;

				m_nTopInspectCase++;
				m_nTopInspectLoop.Set_LoopTime(gData.nLTime[eLT::Motion]);
				m_strLog.Format("Top Vision Start"); m_nTopInspectLoop.Takt_Save(6, m_nTopInspectCase, m_strLog);
			}			
		}
		else if(!gData.bIndexDone[eMainIndex::Top] && Check_IndexEmpty(eMainIndex::Top) &&
			g_objAJinAXL.Is_Done(AX_TOP_INSPECTOR_Y) &&
			g_objAJinAXL.Is_Done(AX_TOP_INSPECTOR_X) &&
			g_objAJinAXL.Is_Done(AX_TOP_INSPECTOR_Z) )
		{
			m_strLog.Format("AxisNo,%d, Current,%0.3lf", AX_TOP_INSPECTOR_Y, g_objAJinAXL.Get_Position(AX_TOP_INSPECTOR_Y));	g_objLogFile.Save_PositionLog(m_strLog);
			m_strLog.Format("AxisNo,%d, Current,%0.3lf", AX_TOP_INSPECTOR_X, g_objAJinAXL.Get_Position(AX_TOP_INSPECTOR_X));	g_objLogFile.Save_PositionLog(m_strLog);
			m_strLog.Format("AxisNo,%d, Current,%0.3lf", AX_TOP_INSPECTOR_Z, g_objAJinAXL.Get_Position(AX_TOP_INSPECTOR_Z));	g_objLogFile.Save_PositionLog(m_strLog);

			gData.nInspectCnt[eVision::TC] = 0;
			dwStartTop = 0; dwEndTop = 0;

			gData.bIndexDone[eMainIndex::Top] = TRUE;
			m_nTopInspectCase = 0; m_nTopInspectLoop.Set_LoopTime(gData.nLTime[eLT::Motion]);	
			m_strLog.Format("Top Vision Done"); m_nTopInspectLoop.Takt_Save(5, m_nTopInspectCase, m_strLog);
		}		
		return TRUE;
	
		//Auto Recipe Change 
	case 31:
		m_sRecipe = gData.sZigIDMainIndex[eMainIndex::Top].Left(3);
		if(m_sRecipe != "")
		{
			if(m_sRecipe == "CA1")
			{
				if(!Get_RecipeData(eVision::TC, "P1")) break;
				g_objInspector.Set_RecipeLoad("TC", gData.sMZIDMainIdex[eMainIndex::Top], gData.sZigIDMainIndex[eMainIndex::Top], "L1", gData.nMZNo[eMainIndex::Top]);
			}
			if(m_sRecipe == "CA2")
			{
				if(!Get_RecipeData(eVision::TC, "P2")) break;
				g_objInspector.Set_RecipeLoad("TC", gData.sMZIDMainIdex[eMainIndex::Top], gData.sZigIDMainIndex[eMainIndex::Top], "L2", gData.nMZNo[eMainIndex::Top]);
			}
			if(m_sRecipe == "CA3")
			{
				if(!Get_RecipeData(eVision::TC, "P3")) break;
				g_objInspector.Set_RecipeLoad("TC", gData.sMZIDMainIdex[eMainIndex::Top], gData.sZigIDMainIndex[eMainIndex::Top], "L3", gData.nMZNo[eMainIndex::Top]);
			}
			if(m_sRecipe == "CA4")
			{
				if(!Get_RecipeData(eVision::TC, "P4")) break;
				g_objInspector.Set_RecipeLoad("TC", gData.sMZIDMainIdex[eMainIndex::Top], gData.sZigIDMainIndex[eMainIndex::Top], "L4", gData.nMZNo[eMainIndex::Top]);
			}
			m_strLog.Format("MZID:%s, TrayID:%s, Recipe:%s, TopVision", gData.sMZIDMainIdex[eMainIndex::Top], gData.sZigIDMainIndex[eMainIndex::Top], m_sRecipe);
			g_objLogFile.Save_TestLog(m_strLog);
			m_strLog.Format("Period:%0.2lf,PitchX:%0.2lf,PitchY:%0.2lf,dStartX:%0.2lf,dStartY:%0.2lf,dStartZ:%0.2lf,dVel:%0.2lf,Count:%d",
				gRcp.dPeriod[eVision::TC], gRcp.dPitchX[eVision::TC], gRcp.dPitchY[eVision::TC], gRcp.dStartX[eVision::TC],gRcp.dStartY[eVision::TC],gRcp.dStartZ[eVision::TC], gRcp.dVelocity[eVision::TC], gRcp.nCount[eVision::TC]);
			g_objLogFile.Save_TestLog(m_strLog);
			m_nTopInspectCase = 32; m_nTopInspectLoop.Set_LoopTime(10000);	
		}
		break;
	case 32:
		if(gData.bRcpChange[eVision::TC])
		{
			m_nTopInspectCase = 2; m_nTopInspectLoop.Set_LoopTime(10000);	
		}
		break;
	case 2:
		if(g_objAJinAXL.Is_Done(AX_TOP_INSPECTOR_Z))
		{			
			m_strLog.Format("AxisNo,%d, Current,%0.3lf", AX_TOP_INSPECTOR_Z, g_objAJinAXL.Get_Position(AX_TOP_INSPECTOR_Z));	g_objLogFile.Save_PositionLog(m_strLog);

			Init_TopZig();
			nTopXPos = 1; nTopYPos = 1;	
			gData.dDeltaY[eMainIndex::Top] = 0; gData.dDeltaX[eMainIndex::Top] = 0;
			m_nTopInspectCase++; m_nTopInspectLoop.Set_LoopTime(gData.nLTime[eLT::Motion]);
			m_strLog.Format("Top Vision Use"); m_nTopInspectLoop.Takt_Save(6, m_nTopInspectCase, m_strLog);											
		}
		break;
	case 3:
		if(Select_TopScanPos(nTopXPos, nTopYPos, m_pEquipData->nVisionDir))
		{
			if(m_pEquipData->nVisionDir == eVDir::fixY)
			{
				nLensNo = (gData.nLensCntX * (nTopYPos-1)) + nTopXPos;	
			}
			else if(m_pEquipData->nVisionDir == eVDir::fixX)
			{
				nLensNo = (gData.nLensCntY * (nTopXPos-1)) + nTopYPos;
			}

			if(nLensNo == 32 || nLensNo== 68 || nLensNo == 113)
			{
				gData.nStateMainIndex[eMainIndex::Top][nTopXPos-1][nTopYPos-1] = eLensState::TopDone;	//Scan Done
				m_nTopInspectCase = 10; m_nTopInspectLoop.Set_LoopTime(gData.nLTime[eLT::Motion]);
				break;
			}

			//Init at First Vision  
			Init_InspectInfo(gData.nMZNoMainIndex[eMainIndex::Top], gData.nSlotNoMainIndex[eMainIndex::Top], nLensNo);
						
			int nIdx = (nTopYPos - 1) * gData.nLensCntX + nTopXPos;
			dTopUnitY = gRcp.dStartY[eVision::TC] - (gRcp.dPitchY[eVision::TC] * (nTopYPos - 1)) + gData.dDeltaY[eMainIndex::Top];
			dTopUnitX = gRcp.dStartX[eVision::TC] + (gRcp.dPitchX[eVision::TC] * (nTopXPos - 1)) + gData.dDeltaX[eMainIndex::Top];
			dTopUnitZ = gRcp.dStartZ[eVision::TC] - (gRcp.dPeriod[eVision::TC] / 10); 
			
			m_strLog.Format("Align Value : %0.3lf, %0.3lf,%0.3lf, %0.3lf",dTopUnitX,dTopUnitY,gData.dDeltaX[eMainIndex::Top], gData.dDeltaY[eMainIndex::Top]); g_objLogFile.Save_HandlerLog(m_strLog);			
			if(dTopUnitY > 199) break;
			if(dTopUnitX > 149) break;

			g_objAJinAXL.Move_Absolute(AX_TOP_INSPECTOR_Y, dTopUnitY);
			g_objAJinAXL.Move_Absolute(AX_TOP_INSPECTOR_X, dTopUnitX);
			g_objAJinAXL.Move_Absolute(AX_TOP_INSPECTOR_Z, dTopUnitZ);

			m_nTopInspectCase++; m_nTopInspectLoop.Set_LoopTime(gData.nLTime[eLT::Motion]); 
		}
		else
		{
			//Done
			m_nTopInspectCase = 15; m_nTopInspectLoop.Set_LoopTime(gData.nLTime[eLT::Motion]);
		}
		break;
	case 4:
		if (g_objAJinAXL.Is_Done(AX_TOP_INSPECTOR_Y) &&
			g_objAJinAXL.Is_Done(AX_TOP_INSPECTOR_X) &&
			g_objAJinAXL.Is_Done(AX_TOP_INSPECTOR_Z))
		{
			m_strLog.Format("AxisNo,%d, Current,%0.3lf", AX_TOP_INSPECTOR_Y, g_objAJinAXL.Get_Position(AX_TOP_INSPECTOR_Y));	g_objLogFile.Save_PositionLog(m_strLog);
			m_strLog.Format("AxisNo,%d, Current,%0.3lf", AX_TOP_INSPECTOR_X, g_objAJinAXL.Get_Position(AX_TOP_INSPECTOR_X));	g_objLogFile.Save_PositionLog(m_strLog);
			m_strLog.Format("AxisNo,%d, Current,%0.3lf", AX_TOP_INSPECTOR_Z, g_objAJinAXL.Get_Position(AX_TOP_INSPECTOR_Z));	g_objLogFile.Save_PositionLog(m_strLog);

			if(nTopXPos < 1 || nTopYPos < 1) break;
			if(gData.nInspectCnt[eVision::TC] == 0 || m_pEquipData->bDelayTop_All) 
			{
				if(!m_nTopInspectLoop.Waiting_Time(m_pEquipData->nDelayAdd[eDelay::TopStart])) break;
			}


			if(gData.bAgingMode) if(!m_nTopInspectLoop.Waiting_Time(250)) break;
			
			if (!m_pEquipData->bUseTopVision)
			{
				if (gData.nStateMainIndex[eMainIndex::Top][nTopXPos-1][nTopYPos-1] == eLensState::TopReady)
					gData.nStateMainIndex[eMainIndex::Top][nTopXPos-1][nTopYPos-1] = eLensState::TopDone;	//Scan Done
			
				m_nTopInspectCase = 10; m_nTopInspectLoop.Set_LoopTime(gData.nLTime[eLT::Scan]);
			} 
			else 
			{							
				m_nTopInspectCase = (int)eTopBr::VisionWait;
				g_objInspector.Set_LoadComplete("TC", gData.sMZIDMainIdex[eMainIndex::Top], gData.nMZNoMainIndex[eMainIndex::Top]
				, gData.sZigIDMainIndex[eMainIndex::Top], gData.nSlotNoMainIndex[eMainIndex::Top], g_objCommon.ConvertToMESNo(nLensNo));				
				m_nTopInspectLoop.Set_LoopTime(gData.nLTime[eLT::Scan]);			
			}
		}
		break;
	case (int)eTopBr::VisionWait:
		if (!m_pEquipData->bUseTopVision)
		{
			m_nTopInspectCase = 10; m_nTopInspectLoop.Set_LoopTime(gData.nLTime[eLT::Scan]);
		}
		/*else
		{
			m_nTopInspectCase = 10; m_nTopInspectLoop.Set_LoopTime(gData.nLTime[eLT::Scan]);
		}*/
		break;
	case eTopBr::Trigger:		// Move Frist
		if (g_objAJinAXL.Is_Done(AX_TOP_INSPECTOR_Z)) 
		{			
			if(gData.bReload[eVision::TC]) gData.bReload[eVision::TC] = FALSE;
			m_nTopInspectCase++;m_nTopInspectLoop.Set_LoopTime(gData.nLTime[eLT::Motion]);
		}
		break;
	case 7:		// Scan Move
		if (g_objAJinAXL.Is_Done(AX_TOP_INSPECTOR_Z)) 
		{
			double dPeriod = gRcp.dPeriod[eVision::TC];//m_pEquipData->dTopPeriod;	
			double dTrigS =  gRcp.dStartZ[eVision::TC];//m_pEquipData->dTopStartZ;				
			double dTrigE = dTrigS + (dPeriod) * (gRcp.nCount[eVision::TC]-1);	// Trigger End
			dTopZ = dTrigE + (dPeriod/10);								// Motion End (가감속)
			double dVelocity = gRcp.dVelocity[eVision::TC];
			g_objAJinAXL.Start_Scan(eTrigCh::TC, AX_TOP_INSPECTOR_Z, dTopZ, dTrigS, dTrigE, dPeriod, dPeriod/2, dVelocity);
			m_nTopInspectCase++; m_nTopInspectLoop.Set_LoopTime(gData.nLTime[eLT::Motion]);
		}
		break;
	case 8:		// Scan End
		if (g_objAJinAXL.Is_MoveDone(AX_TOP_INSPECTOR_Z, dTopZ) && gData.bScanDone[eVision::TC]) 
		{
			m_strLog.Format("AxisNo,%d, Current,%0.3lf", AX_TOP_INSPECTOR_Z, g_objAJinAXL.Get_Position(AX_TOP_INSPECTOR_Z));	g_objLogFile.Save_PositionLog(m_strLog);

			g_objLogFile.Save_HandlerLog("Stop Scan");
			g_objAJinAXL.Stop_Scan(eTrigCh::TC, AX_TOP_INSPECTOR_Z);
			//gData.nStateMainIndex[eMainIndex::Top][nTopXPos-1][nTopYPos-1] = eLensState::TopDone;	//Scan Done
			//m_nTopInspectCase = eTopBr::VisionWait;//
			m_nTopInspectCase = 10;
			m_nTopInspectLoop.Set_LoopTime(30000);		
			
		}
		break;


	case 21:	// Top1 Z Focus Move
		if (g_objAJinAXL.Is_Done(AX_TOP_INSPECTOR_Z)) 
		{
			g_objAJinAXL.Move_Absolute(AX_TOP_INSPECTOR_Z, m_dTop1Z);
					
			m_nTopInspectCase++; m_nTopInspectLoop.Set_LoopTime(5000);
		}
		break;
	case 22:	// Send Move Complete
		if (g_objAJinAXL.Is_Done(AX_TOP_INSPECTOR_Z)) 
		{			
			CString strLog;
			//g_objInspector.Set_ZMoveComplete(VISION_PC1, "T1");
			m_nTopInspectCase = 5; m_nTopInspectLoop.Set_LoopTime(30000);	// 90AE		
		}
		break;
	case 10:		
		if(m_pEquipData->nVisionDir == eVDir::fixY)
		{
			nTopXPos++;
			if(nTopXPos > gData.nLensCntX) 
			{
				nTopYPos++; nTopXPos = 1;
			}
		}
		else if(m_pEquipData->nVisionDir == eVDir::fixX)
		{
			nTopYPos++;
			if(nTopYPos > gData.nLensCntY) 
			{
				nTopXPos++; nTopYPos = 1;
			}
		}
		gData.nInspectCnt[eVision::TC]++;
		g_dlgWork.PostMessage(UM_UPDATE_VISION_INFO, (int)eVision::TC, NULL);
		m_nTopInspectCase = 3; m_nTopInspectLoop.Set_LoopTime(gData.nLTime[eLT::Scan]);
		break;	
	case 15:
		{
			SYSTEMTIME time;
			GetLocalTime(&time);

			gData.sEndTime[eVision::TC].Format("%04d-%02d-%02d %02d:%02d:%02d %03d", 
				time.wYear, time.wMonth, time.wDay, time.wHour, time.wMinute, time.wSecond, time.wMilliseconds);

			dwEndTop = GetTickCount();			
			DWORD	dwInspect = gData.dwElapsedTop[gData.nMZNoMainIndex[eMainIndex::Top]-1][gData.nSlotNoMainIndex[eMainIndex::Top]-1] =  dwEndTop - dwStartTop;
			double	dTactTime = dwInspect / 1000.0 / gData.nInspectCnt[eVision::TC];
			gData.dUPHTop[gData.nMZNoMainIndex[eMainIndex::Top]-1][gData.nSlotNoMainIndex[eMainIndex::Top]-1] = 3600 / dTactTime;				
						
			dTopUnitY = gRcp.dStartY[eVision::TC]; 
			dTopUnitX = gRcp.dStartX[eVision::TC];;
			//dTopUnitZ = gRcp.dStartZ[eVision::TC] - (gRcp.dPeriod[eVision::TC] / 10); 						

			g_objAJinAXL.Move_Absolute(AX_TOP_INSPECTOR_Y, dTopUnitY);
			g_objAJinAXL.Move_Absolute(AX_TOP_INSPECTOR_X, dTopUnitX);
			g_objCommon.Move_Position(AX_TOP_INSPECTOR_Z, eTopInspect_Z::Ready);
			//g_objAJinAXL.Move_Absolute(AX_TOP_INSPECTOR_Z, dTopUnitZ);

			gData.bIndexDone[eMainIndex::Top] = TRUE;
			m_nTopInspectCase = 0; m_nTopInspectLoop.Set_LoopTime(gData.nLTime[eLT::Motion]);
			m_strLog.Format("Top Vision Done"); m_nTopInspectLoop.Takt_Save(6, m_nTopInspectCase, m_strLog);
		}		
		break;

	}

	// 6. (Error : 4600)
	if (m_nTopInspectLoop.Over_LoopTime()) 
	{		
		g_objCommon.Show_Error(4600 + m_nTopInspectCase);
		return FALSE;
	}
	return TRUE;
}

// 7. (Error : 4900)
BOOL CSequenceMain::BtmInspectorRun()
{
	static int nBtmXPos = 0, nBtmYPos = 0;
	static double	dBtmUnitX, dBtmUnitY, dBtmUnitZ = 0.0;
	static double dBtmZ;
	static int nLensNo = 0;

	static DWORD dwStartBtm = 0, dwEndBtm = 0;


	if(gData.bCycleStop)
	{
		gData.bIndexDone[eMainIndex::None] = TRUE;
		gData.bIndexDone[eMainIndex::Btm] = TRUE;
		return TRUE;
	}
	
	switch(m_nBtmInspectCase)
	{

	case 0:
		m_nBtmInspectLoop.Set_LoopTime(5000);
		return TRUE;
	case 1:
		if(!gData.bIndexDone[eMainIndex::Btm] && !Check_IndexEmpty(eMainIndex::Btm) &&
			g_objAJinAXL.Is_Done(AX_BTM_INSPECTOR_Y) &&
			g_objAJinAXL.Is_Done(AX_BTM_INSPECTOR_X) &&
			g_objAJinAXL.Is_Done(AX_BTM_INSPECTOR_Z))
		{
			if(!m_pEquipData->bUseBtmVision)
			{
				gData.nInspectCnt[eVision::BC] = 0;
				dwStartBtm = 0; dwEndBtm = 0;
				
				gData.bIndexDone[eMainIndex::Btm] = TRUE;
				m_nBtmInspectCase = 0; m_nBtmInspectLoop.Set_LoopTime(gData.nLTime[eLT::Motion]);	
				m_strLog.Format("Btm Vision Done"); m_nBtmInspectLoop.Takt_Save(5, m_nBtmInspectCase, m_strLog);
			}
// 			else if(m_pEquipData->bUseAutoRecipeChange && m_pEquipData->bUseBtmVision)
// 			{
// 				m_nBtmInspectCase = 31; m_nBtmInspectLoop.Set_LoopTime(10000);
// 			}
			else
			{
				gData.nInspectCnt[eVision::BC] = 0;
				dwStartBtm = GetTickCount(); dwEndBtm = 0;

				SYSTEMTIME time;
				GetLocalTime(&time);

				gData.sStartTime[eVision::BC].Format("%04d-%02d-%02d %02d:%02d:%02d %03d", 
					time.wYear, time.wMonth, time.wDay, time.wHour, time.wMinute, time.wSecond, time.wMilliseconds);
				
				gRcp.dStartZ[eVision::BC]	= m_pEquipData->dBtmStartZ;
				gRcp.nCount[eVision::BC]	= m_pEquipData->nBtmCount;
				gRcp.dPeriod[eVision::BC]	= m_pEquipData->dBtmPeriod;
				gRcp.dVelocity[eVision::BC] = m_pEquipData->dBtmVelocity;
				gRcp.dStartX[eVision::BC]	= m_pEquipData->dBtmStartX;
				gRcp.dStartY[eVision::BC]	= m_pEquipData->dBtmStartY;
				gRcp.dPitchX[eVision::BC]	= m_pEquipData->dZigPitchX;
				gRcp.dPitchY[eVision::BC]	= m_pEquipData->dZigPitchY;

				m_nBtmInspectCase++;
				m_nBtmInspectLoop.Set_LoopTime(gData.nLTime[eLT::Motion]);
				m_strLog.Format("Btm Vision Start"); m_nBtmInspectLoop.Takt_Save(7, m_nBtmInspectCase, m_strLog);
			}			
		}
		else if(!gData.bIndexDone[eMainIndex::Btm] && Check_IndexEmpty(eMainIndex::Btm) &&
			g_objAJinAXL.Is_Done(AX_BTM_INSPECTOR_Y) &&
			g_objAJinAXL.Is_Done(AX_BTM_INSPECTOR_X) &&
			g_objAJinAXL.Is_Done(AX_BTM_INSPECTOR_Z))
		{
			gData.nInspectCnt[eVision::BC] = 0;
			dwStartBtm = 0; dwEndBtm = 0;

			gData.bIndexDone[eMainIndex::Btm] = TRUE;
			m_nBtmInspectCase = 0; m_nBtmInspectLoop.Set_LoopTime(gData.nLTime[eLT::Motion]);	
			m_strLog.Format("Btm Vision Done"); m_nBtmInspectLoop.Takt_Save(5, m_nBtmInspectCase, m_strLog);
		}		
		return TRUE;

		//Auto Recipe Change 
	case 31:
		m_sRecipe = gData.sZigIDMainIndex[eMainIndex::Btm].Left(3);
		if(m_sRecipe != "")
		{
			if(m_sRecipe == "CA1")
			{
				if(!Get_RecipeData(eVision::BC, "P1")) break;
				g_objInspector.Set_RecipeLoad("BC", gData.sMZIDMainIdex[eMainIndex::Btm], gData.sZigIDMainIndex[eMainIndex::Btm], "L1", gData.nMZNo[eMainIndex::Btm]);
			}
			if(m_sRecipe == "CA2")
			{
				if(!Get_RecipeData(eVision::BC, "P2")) break;
				g_objInspector.Set_RecipeLoad("BC", gData.sMZIDMainIdex[eMainIndex::Btm], gData.sZigIDMainIndex[eMainIndex::Btm], "L2", gData.nMZNo[eMainIndex::Btm]);
			}
			if(m_sRecipe == "CA3")
			{
				if(!Get_RecipeData(eVision::BC, "P3")) break;
				g_objInspector.Set_RecipeLoad("BC", gData.sMZIDMainIdex[eMainIndex::Btm], gData.sZigIDMainIndex[eMainIndex::Btm], "L3", gData.nMZNo[eMainIndex::Btm]);
			}
			if(m_sRecipe == "CA4")
			{
				if(!Get_RecipeData(eVision::BC, "P4")) break;
				g_objInspector.Set_RecipeLoad("BC", gData.sMZIDMainIdex[eMainIndex::Btm], gData.sZigIDMainIndex[eMainIndex::Btm], "L4", gData.nMZNo[eMainIndex::Btm]);
			}
			m_strLog.Format("MZID:%s, TrayID:%s, Recipe:%s, BtmVision", gData.sMZIDMainIdex[eMainIndex::Btm], gData.sZigIDMainIndex[eMainIndex::Btm], m_sRecipe);
			g_objLogFile.Save_TestLog(m_strLog);
			m_strLog.Format("Period:%0.2lf,PitchX:%0.2lf,PitchY:%0.2lf,dStartX:%0.2lf,dStartY:%0.2lf,dStartZ:%0.2lf,dVel:%0.2lf,Count:%d",
				gRcp.dPeriod[eVision::BC], gRcp.dPitchX[eVision::BC], gRcp.dPitchY[eVision::BC], gRcp.dStartX[eVision::BC], gRcp.dStartY[eVision::BC], gRcp.dStartZ[eVision::BC], gRcp.dVelocity[eVision::BC], gRcp.nCount[eVision::BC]);
			g_objLogFile.Save_TestLog(m_strLog);
			m_nBtmInspectCase = 32; m_nBtmInspectLoop.Set_LoopTime(10000);	
		}
		break;
	case 32:
		if(gData.bRcpChange[eVision::BC])
		{
			m_nBtmInspectCase = 2; m_nBtmInspectLoop.Set_LoopTime(10000);	
		}
		break;

	case 2:
		if(g_objCommon.Check_Position(AX_BTM_INSPECTOR_Z, eBtmInspect_Z::Ready))
		{
			Init_BtmZig();
			nBtmXPos = 1; nBtmYPos = 1;
			
			m_nBtmInspectCase++; m_nBtmInspectLoop.Set_LoopTime(gData.nLTime[eLT::Motion]);
			m_strLog.Format("Btm Vision Use"); m_nBtmInspectLoop.Takt_Save(7, m_nBtmInspectCase, m_strLog);		
		}
		break;
	case 3:
		if(Select_BtmScanPos(nBtmXPos, nBtmYPos, m_pEquipData->nVisionDir))	
		{						
			if(nBtmYPos < 9 && gData.nCurTop2YPos < 8 && !gData.bTop2Done) //Interlock with Top2 
			{
				m_nBtmInspectLoop.Set_LoopTime(10000);
				return TRUE;
			}

			if(m_pEquipData->nVisionDir == eVDir::fixY)
			{
				nLensNo = (gData.nLensCntX * (nBtmYPos-1)) + nBtmXPos;	
			}
			else if(m_pEquipData->nVisionDir == eVDir::fixX)
			{
				nLensNo = (gData.nLensCntY * (nBtmXPos-1)) + nBtmYPos;
			}	

			if(nLensNo == 32 || nLensNo==68 || nLensNo == 113)
			{
				gData.nStateMainIndex[eMainIndex::Btm][nBtmXPos-1][nBtmYPos-1] = eLensState::BtmDone;	//Scan Done
				m_nBtmInspectCase = 10; m_nBtmInspectLoop.Set_LoopTime(gData.nLTime[eLT::Motion]);
				break;
			}

			int nIdx = (nBtmYPos - 1) * gData.nLensCntX + nBtmXPos;
			dBtmUnitY = gRcp.dStartY[eVision::BC] - (gRcp.dPitchY[eVision::BC] * (nBtmYPos - 1)) + gData.dDeltaY[eMainIndex::Btm];
			dBtmUnitX = gRcp.dStartX[eVision::BC] + (gRcp.dPitchX[eVision::BC] * (nBtmXPos - 1)) + gData.dDeltaX[eMainIndex::Btm];
			dBtmUnitZ = gRcp.dStartZ[eVision::BC] - (gRcp.dPeriod[eVision::BC]/10);

			m_strLog.Format("Align Value : %0.3lf, %0.3lf,%0.3lf, %0.3lf",dBtmUnitX,dBtmUnitY,gData.dDeltaX[eMainIndex::Btm], gData.dDeltaY[eMainIndex::Btm]);
			g_objLogFile.Save_HandlerLog(m_strLog);
			if(dBtmUnitY > 199) break;
			if(dBtmUnitX > 149) break;

			g_objAJinAXL.Move_Absolute(AX_BTM_INSPECTOR_Y, dBtmUnitY);
			g_objAJinAXL.Move_Absolute(AX_BTM_INSPECTOR_X, dBtmUnitX);
			g_objAJinAXL.Move_Absolute(AX_BTM_INSPECTOR_Z, dBtmUnitZ);

			m_nBtmInspectCase++; m_nBtmInspectLoop.Set_LoopTime(gData.nLTime[eLT::Motion]);
		}
		else
		{
			//Done
			m_nBtmInspectCase = 15; m_nBtmInspectLoop.Set_LoopTime(gData.nLTime[eLT::Motion]);
		}
		break;
	case 4:
		if (g_objAJinAXL.Is_Done(AX_BTM_INSPECTOR_Y) &&
			g_objAJinAXL.Is_Done(AX_BTM_INSPECTOR_X) &&
			g_objAJinAXL.Is_Done(AX_BTM_INSPECTOR_Z))
		{		
			if(nBtmXPos < 1 || nBtmYPos < 1) break;

			if(gData.nInspectCnt[eVision::BC] == 0 || m_pEquipData->bDelayBtm_All) 
			{
				if(!m_nBtmInspectLoop.Waiting_Time(m_pEquipData->nDelayAdd[eDelay::BtmStart])) break;
			}

			if(gData.bAgingMode) if(!m_nBtmInspectLoop.Waiting_Time(250)) break;


			if (!m_pEquipData->bUseBtmVision)
			{
				if (gData.nStateMainIndex[eMainIndex::Btm][nBtmXPos-1][nBtmYPos-1] == eLensState::BtmReady)
					gData.nStateMainIndex[eMainIndex::Btm][nBtmXPos-1][nBtmYPos-1] = eLensState::BtmDone;	//Scan Done
				
				m_nBtmInspectCase = 10; m_nBtmInspectLoop.Set_LoopTime(gData.nLTime[eLT::Scan]);
			} 
			else 
			{
							
				m_nBtmInspectCase = (int)eBtmBr::VisionWait;
				g_objInspector.Set_LoadComplete("BC", gData.sMZIDMainIdex[eMainIndex::Btm],gData.nMZNoMainIndex[eMainIndex::Btm],
					gData.sZigIDMainIndex[eMainIndex::Btm], gData.nSlotNoMainIndex[eMainIndex::Btm],g_objCommon.ConvertToMESNo(nLensNo));				
				 m_nBtmInspectLoop.Set_LoopTime(gData.nLTime[eLT::Scan]);			
			}
		}
		break;
	case (int)eBtmBr::VisionWait:
		if (!m_pEquipData->bUseBtmVision)
		{
			m_nBtmInspectCase = 10; m_nBtmInspectLoop.Set_LoopTime(gData.nLTime[eLT::Scan]);
		}
		break;
	case eBtmBr::Trigger:		// Move Frist
		if (g_objAJinAXL.Is_Done(AX_BTM_INSPECTOR_Z)) 
		{			
			if(gData.bReload[eVision::BC]) gData.bReload[eVision::BC] = FALSE;
			m_nBtmInspectCase++;m_nBtmInspectLoop.Set_LoopTime(gData.nLTime[eLT::Scan]);
		}
		break;
	case 7:		// Scan Move
		if (g_objAJinAXL.Is_Done(AX_BTM_INSPECTOR_Z)) 
		{
			double dPeriod = gRcp.dPeriod[eVision::BC]; 	// 33mm
			double dTrigS = gRcp.dStartZ[eVision::BC];		// Trigger Start
			double dTrigE = dTrigS + dPeriod * (gRcp.nCount[eVision::BC] - 1) ;	// Trigger End
			dBtmZ = dTrigE + (dPeriod/10);								// Motion End (가감속)
			double dVelocity = gRcp.dVelocity[eVision::BC];
			g_objAJinAXL.Start_Scan(eTrigCh::BC, AX_BTM_INSPECTOR_Z, dBtmZ, dTrigS, dTrigE, dPeriod, dPeriod/2, dVelocity);
			m_nBtmInspectCase++; m_nBtmInspectLoop.Set_LoopTime(gData.nLTime[eLT::Scan]);
		}
		break;
	case 8:		// Scan End
		if (g_objAJinAXL.Is_MoveDone(AX_BTM_INSPECTOR_Z,dBtmZ) && gData.bScanDone[eVision::BC]) 
		{
			g_objLogFile.Save_HandlerLog("Stop Scan");
			g_objAJinAXL.Stop_Scan(eTrigCh::BC, AX_BTM_INSPECTOR_Z);

			//gData.nStateMainIndex[eMainIndex::Btm][nBtmXPos-1][nBtmYPos-1] = eLensState::BtmDone;	//Scan Done
			m_nBtmInspectCase = 10;//eBtmBr::VisionWait; 
			m_nBtmInspectLoop.Set_LoopTime(gData.nLTime[eLT::Scan]);
		}
		break;
	case 21:	// Top1 Z Focus Move
		if (g_objAJinAXL.Is_Done(AX_BTM_INSPECTOR_Z)) 
		{
			g_objAJinAXL.Move_Absolute(AX_BTM_INSPECTOR_Z, m_dTop1Z);
			m_nBtmInspectCase++; m_nBtmInspectLoop.Set_LoopTime(5000);
		}
		break;
	case 22:	// Send Move Complete
		if (g_objAJinAXL.Is_Done(AX_BTM_INSPECTOR_Z)) 
		{			
			CString strLog;
			//g_objInspector.Set_ZMoveComplete(VISION_PC1, "B1");
			m_nBtmInspectCase = (int)eBtmBr::VisionWait; m_nBtmInspectLoop.Set_LoopTime(30000);	// 90AE		
		}
		break;
	case 10:
		if(m_pEquipData->nVisionDir == eVDir::fixY)
		{
			nBtmXPos++;
			if(nBtmXPos > gData.nLensCntX) 
			{
				nBtmYPos++; nBtmXPos = 1;
			}
		}
		else if(m_pEquipData->nVisionDir == eVDir::fixX)
		{
			nBtmYPos++;
			if(nBtmYPos > gData.nLensCntY) 
			{
				nBtmXPos++; nBtmYPos = 1;
			}
		}
		gData.nInspectCnt[eVision::BC]++;
		g_dlgWork.PostMessage(UM_UPDATE_VISION_INFO, (int)eVision::BC, NULL);
		m_nBtmInspectCase = 3; m_nBtmInspectLoop.Set_LoopTime(5000);
		break;	
	case 15:
		if(dwEndBtm == 0)
		{
			dwEndBtm = GetTickCount();		
			DWORD	dwInspect =gData.dwElapsedBtm[gData.nMZNoMainIndex[eMainIndex::Btm]-1][gData.nSlotNoMainIndex[eMainIndex::Btm]-1] = dwEndBtm - dwStartBtm;
			double	dTactTime = dwInspect / 1000.0 / gData.nInspectCnt[eVision::BC];
			gData.dUPHBtm[gData.nMZNoMainIndex[eMainIndex::Btm]-1][gData.nSlotNoMainIndex[eMainIndex::Btm]-1] = 3600 / dTactTime;

			SYSTEMTIME time;
			GetLocalTime(&time);

			gData.sEndTime[eVision::BC].Format("%04d-%02d-%02d %02d:%02d:%02d %03d", 
				time.wYear, time.wMonth, time.wDay, time.wHour, time.wMinute, time.wSecond, time.wMilliseconds);

		}		
		{			
			//Interlock Pos with Top2 Vision 			
			dBtmUnitX = gRcp.dStartX[eVision::BC] + (gRcp.dPitchX[eVision::BC] * (gData.nLensCntX - 1)) + gData.dDeltaX[eMainIndex::Btm];
			g_objAJinAXL.Move_Absolute(AX_BTM_INSPECTOR_X, dBtmUnitX);

			g_objCommon.Move_Position(AX_BTM_INSPECTOR_Z, eBtmInspect_Z::Ready);			

			m_nBtmInspectCase++; m_nBtmInspectLoop.Set_LoopTime(10000);
			m_strLog.Format("Btm Vision Done"); m_nBtmInspectLoop.Takt_Save(7, m_nBtmInspectCase, m_strLog);
		}		
		break;
	case 16:
		if(g_objAJinAXL.Is_MoveDone(AX_BTM_INSPECTOR_X, dBtmUnitX))
		{
			//Interlock Pos with Top2 Vision 
			dBtmUnitY = gRcp.dStartY[eVision::BC] - (gRcp.dPitchY[eVision::BC] * (gData.nLensCntY - 1)) + gData.dDeltaY[eMainIndex::Btm];			
			g_objAJinAXL.Move_Absolute(AX_BTM_INSPECTOR_Y, dBtmUnitY);

			m_nBtmInspectCase++; m_nBtmInspectLoop.Set_LoopTime(10000);
			m_strLog.Format("Btm Vision Done"); m_nBtmInspectLoop.Takt_Save(7, m_nBtmInspectCase, m_strLog);
		}
		break;
	case 17:
		if(g_objAJinAXL.Is_MoveDone(AX_BTM_INSPECTOR_Y, dBtmUnitY))
		{
			gData.nCurTop2YPos = 0;
			gData.bIndexDone[eMainIndex::Btm] = TRUE;
			m_nBtmInspectCase = 0; m_nBtmInspectLoop.Set_LoopTime(10000);
			m_strLog.Format("Btm Vision Done"); m_nBtmInspectLoop.Takt_Save(7, m_nBtmInspectCase, m_strLog);
		}
		break;

	}
	
	// 7. (Error : 4900)
	if (m_nBtmInspectLoop.Over_LoopTime()) 
	{		
		g_objCommon.Show_Error(4900 + m_nBtmInspectCase);
		return FALSE;
	}
	return TRUE;
}

// 8. (Error : 5200)
BOOL CSequenceMain::MarkUnitRun()
{	
	BOOL	bInspectAll = FALSE;	
	static int nMarkXPos = 0, nMarkYPos = 0, nLensNo = 0;
	static double	dMarkUnitX, dMarkUnitY, dMarkUnitZ = 0.0;
	static DWORD	dwTick = 0;
	static int		nTempInfo = 0;

	static int nTop2XPos = 0, nTop2YPos = 0;
	static double dTop2Z = 0.0;

	static DWORD dwStartTop = 0, dwEndTop = 0;

	static DWORD dwInspectDoneTime = 0;
	static DWORD dwROSDoneTime = 0;

	static int nQSize = 0;
	static int nMNo, nTNo = 0;
	
	if(gData.bCycleStop)
	{
		gData.bIndexDone[eMainIndex::Top2] = TRUE;
		return TRUE;
	}
	//Continuous Inspection Done Check 
	if(m_nMarkUnitCase != 0 
		&& m_nMarkUnitCase != 31 && m_nMarkUnitCase != 32)
	{
		nMNo = gData.nMZNoMainIndex[eMainIndex::Mark];
		nTNo = gData.nSlotNoMainIndex[eMainIndex::Mark];

		for(int nLNo = 1; nLNo <= 144; nLNo++)
		{	
			if(GetTickCount() - dwInspectDoneTime < 0.1 *1000) break; // 300ms 간격 

			if(!isInspectDone(1) && nLNo > 70 ) continue; //1번만 늦게 되니까 보기가 안좋아서... 절반 지나기 전에 1번 결과부터 무조건 확인 

			if(isInspectDone(nLNo)) continue;

			if(nLNo == 32 || nLNo== 68 || nLNo == 113)
			{
				continue;
			}
			
			if(Check_InspectDone(gData.sZigIDMainIndex[eMainIndex::Mark], nMNo,	nTNo, nLNo, nTempInfo)) 
			{
				dwInspectDoneTime = GetTickCount();
				m_qLensNoInspectDone.push(nLNo);
				
				m_strLog.Format("Inspect Done, %d, %d", g_objCommon.ConvertToMESNo(nLNo), nTempInfo); g_objLogFile.Save_TestLog(m_strLog);	

				// 양품은 바로 보고, NG 전수 ROS 의뢰
				if(nTempInfo == eLensInfo::Good)
				{
					if(m_pEquipData->bUseMES) g_objMesAgent.Set_ProductCompletedReport(gData.sLotIDMainIndex[eMainIndex::Mark], gData.sZigIDMainIndex[eMainIndex::Mark], gData.sRecipeMainIndex[eMainIndex::Mark], g_objCommon.ConvertToMESNo(nLNo), 
						"OK", gData.sNGCode[nMNo-1][nTNo-1][nLNo-1][eVision::MARKING] );
					gLot.nGoodCount[nMNo-1]++;
					gLot.nGoodCountZig[nMNo-1][nTNo-1]++;

					g_objLogFile.Save_TrackingLog(nTempInfo, gData.sZigIDMainIndex[eMainIndex::Mark], nMNo, nTNo, g_objCommon.ConvertToMESNo(nLNo));
					Write_LotJudge(nMNo, gData.nSlotNoMainIndex[eMainIndex::Mark],nLNo, nTempInfo);
					g_objDispatcher.Set_InspDone(nMNo, nTNo, nLNo, TRUE);

				}
				else if((nTempInfo == eLensInfo::NG ))
				{
					if(m_pEquipData->bUseROS) 
					{
						g_objDispatcher.Set_JudgeRequest(nMNo,gData.sMZIDMainIdex[eMainIndex::Mark], nTNo, nLNo); //Ros판정	
						g_objDispatcher.Set_InspDone(nMNo, nTNo, nLNo, TRUE);
					}
					else 
					{
						m_qLensNoNG.push(nLNo);

						if(m_pEquipData->bUseMES) g_objMesAgent.Set_ProductCompletedReport(gData.sLotIDMainIndex[eMainIndex::Mark], gData.sZigIDMainIndex[eMainIndex::Mark], gData.sRecipeMainIndex[eMainIndex::Mark], g_objCommon.ConvertToMESNo(nLNo), 
							"NG", gData.sNGCode[nMNo-1][nTNo-1][nLNo-1][eVision::MARKING] );
						gLot.nNgCount[nMNo-1]++;
						gLot.nNgCountZig[nMNo-1][nTNo-1]++;	

						g_objLogFile.Save_TrackingLog(nTempInfo, gData.sZigIDMainIndex[eMainIndex::Mark], nMNo, nTNo, g_objCommon.ConvertToMESNo(nLNo));
						Write_LotJudge(nMNo, gData.nSlotNoMainIndex[eMainIndex::Mark],nLNo, nTempInfo);
					}					
				}
				else if(nTempInfo == eLensInfo::Empty )
				{					
					if(m_pEquipData->bUseROS)
					{
						g_objDispatcher.Set_JudgeRequest(nMNo, gData.sMZIDMainIdex[eMainIndex::Mark], nTNo, nLNo); //Ros판정
						g_objDispatcher.Set_InspDone(nMNo, nTNo, nLNo, TRUE);
					}						
					else
					{
						if(m_pEquipData->bUseMES) g_objMesAgent.Set_ProductCompletedReport(gData.sLotIDMainIndex[eMainIndex::Mark], gData.sZigIDMainIndex[eMainIndex::Mark], gData.sRecipeMainIndex[eMainIndex::Mark], g_objCommon.ConvertToMESNo(nLNo), 
							"NG", gData.sNGCode[nMNo-1][nTNo-1][nLNo-1][eVision::MARKING] );
						gLot.nEmptyCount[nMNo-1]++;
						gLot.nEmptyCountZig[nMNo-1][nTNo-1]++;		

						g_objLogFile.Save_TrackingLog(nTempInfo, gData.sZigIDMainIndex[eMainIndex::Mark], nMNo, nTNo, g_objCommon.ConvertToMESNo(nLNo));
						Write_LotJudge(nMNo, gData.nSlotNoMainIndex[eMainIndex::Mark],nLNo, nTempInfo);
					}					
				}
			}
		}
	}
	//Continuous ROS Done Check 
	if(m_nMarkUnitCase != 0 && m_pEquipData->bUseROS)
	{
		nMNo = gData.nMZNoMainIndex[eMainIndex::Mark];
		nTNo = gData.nSlotNoMainIndex[eMainIndex::Mark];

		for(int nLNo = 1; nLNo <= 144; nLNo++)
		{	
			if(GetTickCount() - dwROSDoneTime < 0.1 *1000) break; // 300ms 간격 
						
			if(isROSDone(nLNo)) continue;
			if(nLNo == 32 || nLNo== 68 || nLNo == 113)
			{
				continue;
			}
			
			if(Check_ROSDone(nMNo, nTNo, nLNo, nTempInfo)) 
			{
				dwROSDoneTime = GetTickCount();
				m_qLensNoROSDone.push(nLNo);
				
				m_strLog.Format("ROS Done, %d, %d", g_objCommon.ConvertToMESNo(nLNo), nTempInfo); g_objLogFile.Save_TestLog(m_strLog);
								
				if( nTempInfo == eROSInfo::Good)
				{
					if(m_pEquipData->bUseMES) g_objMesAgent.Set_ProductCompletedReport(gData.sLotIDMainIndex[eMainIndex::Mark], gData.sZigIDMainIndex[eMainIndex::Mark], gData.sRecipeMainIndex[eMainIndex::Mark], g_objCommon.ConvertToMESNo(nLNo), 
						"OK", gData.sNGCode[nMNo-1][nTNo-1][nLNo-1][eVision::MARKING] );
					gLot.nGoodCount[nMNo-1]++;
					gLot.nGoodCountZig[nMNo-1][nTNo-1]++;

				}
				else if(nTempInfo == eROSInfo::NG || nTempInfo == eROSInfo::Repair)
				{
					m_qLensNoNG.push(nLNo);

					if(m_pEquipData->bUseMES) g_objMesAgent.Set_ProductCompletedReport(gData.sLotIDMainIndex[eMainIndex::Mark], gData.sZigIDMainIndex[eMainIndex::Mark], gData.sRecipeMainIndex[eMainIndex::Mark], g_objCommon.ConvertToMESNo(nLNo), 
						"NG", gData.sNGCode[nMNo-1][nTNo-1][nLNo-1][eVision::MARKING] );
					gLot.nNgCount[nMNo-1]++;
					gLot.nNgCountZig[nMNo-1][nTNo-1]++;				
				}
				else if(nTempInfo == eROSInfo::Empty)
				{					
					if(m_pEquipData->bUseMES) g_objMesAgent.Set_ProductCompletedReport(gData.sLotIDMainIndex[eMainIndex::Mark], gData.sZigIDMainIndex[eMainIndex::Mark], gData.sRecipeMainIndex[eMainIndex::Mark], g_objCommon.ConvertToMESNo(nLNo), 
						"NG", gData.sNGCode[nMNo-1][nTNo-1][nLNo-1][eVision::MARKING] );
					gLot.nEmptyCount[nMNo-1]++;
					gLot.nEmptyCountZig[nMNo-1][nTNo-1]++;				
				}
				g_objLogFile.Save_TrackingLog(nTempInfo, gData.sZigIDMainIndex[eMainIndex::Mark], nMNo, nTNo, g_objCommon.ConvertToMESNo(nLNo));
				Write_LotJudge(nMNo, gData.nSlotNoMainIndex[eMainIndex::Mark],nLNo, nTempInfo);
			}
		}
	}
	

	switch(m_nMarkUnitCase)
	{
	case 0:
		m_pEquipData->bUseInspectTimeOut = FALSE;
		m_nMarkUnitLoop.Set_LoopTime(gData.nLTime[eLT::Motion]);	
		return TRUE;
	case 31:
		ClearQueueNG();
		ClearQInspectDone();
		ClearQROSDone();
		bInspectAll = FALSE;
		m_pEquipData->bUseInspectTimeOut = FALSE;

	
		if(!gData.bIndexDone[eMainIndex::Top2] && !Check_IndexEmpty(eMainIndex::Top2) &&
			g_objAJinAXL.Is_Done(AX_MARK_UNIT_X) &&
			g_objAJinAXL.Is_Done(AX_MARK_UNIT_Y) &&
			g_objAJinAXL.Is_Done(AX_MARK_UNIT_Z)  )
		{
			m_strLog.Format("AxisNo,%d, Current,%0.3lf", AX_MARK_UNIT_Y, g_objAJinAXL.Get_Position(AX_MARK_UNIT_Y)); g_objLogFile.Save_PositionLog(m_strLog);
			m_strLog.Format("AxisNo,%d, Current,%0.3lf", AX_MARK_UNIT_X, g_objAJinAXL.Get_Position(AX_MARK_UNIT_X)); g_objLogFile.Save_PositionLog(m_strLog);
			m_strLog.Format("AxisNo,%d, Current,%0.3lf", AX_MARK_UNIT_Z, g_objAJinAXL.Get_Position(AX_MARK_UNIT_Z)); g_objLogFile.Save_PositionLog(m_strLog);

			if(!m_pEquipData->bUseTop2Vision)
			{
				gData.nInspectCnt[eVision::T2] = 0;
				dwStartTop = 0; dwEndTop = 0;

				gData.bIndexDone[eMainIndex::Top2] = TRUE; 
				gData.bTop2Done = TRUE;
				m_nMarkUnitCase = 1; m_nMarkUnitLoop.Set_LoopTime(gData.nLTime[eLT::Motion]);	
			}
// 			else if(m_pEquipData->bUseAutoRecipeChange && m_pEquipData->bUseTop2Vision)
// 			{
// 				gData.bTop2Done = FALSE;
// 				m_nMarkUnitCase = 61; m_nMarkUnitLoop.Set_LoopTime(10000);
// 			}
			else
			{
				gData.bTop2Done = FALSE; gData.nCurTop2YPos = 0;
				gData.nInspectCnt[eVision::T2] = 0;
				dwStartTop = GetTickCount(); dwEndTop = 0;

				SYSTEMTIME time;
				GetLocalTime(&time);

				gData.sStartTime[eVision::T2].Format("%04d-%02d-%02d %02d:%02d:%02d %03d", 
					time.wYear, time.wMonth, time.wDay, time.wHour, time.wMinute, time.wSecond, time.wMilliseconds);

				gRcp.dStartZ[eVision::T2]	= m_pEquipData->dTop2StartZ;
				gRcp.nCount[eVision::T2]	= m_pEquipData->nTop2Count;
				gRcp.dPeriod[eVision::T2]	= m_pEquipData->dTop2Period;
				gRcp.dVelocity[eVision::T2] = m_pEquipData->dTop2Velocity;
				gRcp.dStartX[eVision::T2]	= m_pEquipData->dTop2StartX;
				gRcp.dStartY[eVision::T2]	= m_pEquipData->dTop2StartY;
				gRcp.dPitchX[eVision::T2]	= m_pEquipData->dZigPitchX;
				gRcp.dPitchY[eVision::T2]	= m_pEquipData->dZigPitchY;

				m_strLog.Format("Top 2 Vision Start"); m_nMarkUnitLoop.Takt_Save(8, m_nMarkUnitCase, m_strLog);
				m_nMarkUnitCase++; m_nMarkUnitLoop.Set_LoopTime(10000);				
			}			
		}
		else if(!gData.bIndexDone[eMainIndex::Top2] && Check_IndexEmpty(eMainIndex::Top2) &&
			g_objAJinAXL.Is_Done(AX_MARK_UNIT_X) &&
			g_objAJinAXL.Is_Done(AX_MARK_UNIT_Y) &&
			g_objAJinAXL.Is_Done(AX_MARK_UNIT_Z) )
		{
			m_strLog.Format("AxisNo,%d, Current,%0.3lf", AX_MARK_UNIT_Y, g_objAJinAXL.Get_Position(AX_MARK_UNIT_Y)); g_objLogFile.Save_PositionLog(m_strLog);
			m_strLog.Format("AxisNo,%d, Current,%0.3lf", AX_MARK_UNIT_X, g_objAJinAXL.Get_Position(AX_MARK_UNIT_X)); g_objLogFile.Save_PositionLog(m_strLog);
			m_strLog.Format("AxisNo,%d, Current,%0.3lf", AX_MARK_UNIT_Z, g_objAJinAXL.Get_Position(AX_MARK_UNIT_Z)); g_objLogFile.Save_PositionLog(m_strLog);

			m_strLog.Format("Top2 Vision Done"); m_nMarkUnitLoop.Takt_Save(8, m_nMarkUnitCase, m_strLog);

			gData.nInspectCnt[eVision::T2] = 0;
			dwStartTop = 0; dwEndTop = 0;

			gData.bIndexDone[eMainIndex::Top2] = TRUE;
			gData.bTop2Done = TRUE;
			m_nMarkUnitCase = 0; m_nMarkUnitLoop.Set_LoopTime(gData.nLTime[eLT::Motion]);	
			
		}		
		return TRUE;

		//Auto Recipe Change 
	case 61:
		m_sRecipe = gData.sZigIDMainIndex[eMainIndex::Top2].Left(3);
		if(m_sRecipe != "")
		{
			if(m_sRecipe == "CA1")
			{
				if(!Get_RecipeData(eVision::T2, "P1")) break;
				g_objInspector.Set_RecipeLoad("TC", gData.sMZIDMainIdex[eMainIndex::Top2], gData.sZigIDMainIndex[eMainIndex::Top2], "L1", gData.nMZNo[eMainIndex::Top2]);
			}
			if(m_sRecipe == "CA2")
			{
				if(!Get_RecipeData(eVision::T2, "P2")) break;
				g_objInspector.Set_RecipeLoad("TC", gData.sMZIDMainIdex[eMainIndex::Top2], gData.sZigIDMainIndex[eMainIndex::Top2], "L2", gData.nMZNo[eMainIndex::Top2]);
			}
			if(m_sRecipe == "CA3")
			{
				if(!Get_RecipeData(eVision::T2, "P3")) break;
				g_objInspector.Set_RecipeLoad("TC", gData.sMZIDMainIdex[eMainIndex::Top2], gData.sZigIDMainIndex[eMainIndex::Top2], "L3", gData.nMZNo[eMainIndex::Top2]);
			}
			if(m_sRecipe == "CA4")
			{
				if(!Get_RecipeData(eVision::T2, "P4")) break;
				g_objInspector.Set_RecipeLoad("TC", gData.sMZIDMainIdex[eMainIndex::Top2], gData.sZigIDMainIndex[eMainIndex::Top2], "L4", gData.nMZNo[eMainIndex::Top2]);
			}
			m_strLog.Format("MZID:%s, TrayID:%s, Recipe:%s, TopVision", gData.sMZIDMainIdex[eMainIndex::Top2], gData.sZigIDMainIndex[eMainIndex::Top2], m_sRecipe);
			g_objLogFile.Save_TestLog(m_strLog);
			m_strLog.Format("Period:%0.2lf,PitchX:%0.2lf,PitchY:%0.2lf,dStartX:%0.2lf,dStartY:%0.2lf,dStartZ:%0.2lf,dVel:%0.2lf,Count:%d",
				gRcp.dPeriod[eVision::T2], gRcp.dPitchX[eVision::T2], gRcp.dPitchY[eVision::T2], gRcp.dStartX[eVision::T2],gRcp.dStartY[eVision::T2],gRcp.dStartZ[eVision::T2], gRcp.dVelocity[eVision::T2], gRcp.nCount[eVision::T2]);
			g_objLogFile.Save_TestLog(m_strLog);
			m_nMarkUnitCase = 32; m_nMarkUnitLoop.Set_LoopTime(10000);	
		}
		break;
	case 62:
		if(gData.bRcpChange[eVision::T2])
		{
			m_nMarkUnitCase = 32; m_nMarkUnitLoop.Set_LoopTime(10000);	
		}
		break;
	case 32:
		if(g_objAJinAXL.Is_Done(AX_MARK_UNIT_Z))
		{			
			
			m_strLog.Format("AxisNo,%d, Current,%0.3lf", AX_MARK_UNIT_Z, g_objAJinAXL.Get_Position(AX_MARK_UNIT_Z)); g_objLogFile.Save_PositionLog(m_strLog);

			m_strLog.Format("Top Vision Use"); m_nTopInspectLoop.Takt_Save(6, m_nTopInspectCase, m_strLog);	
			Init_Top2Zig();
			nTop2XPos = 1; nTop2YPos = 1;	
			gData.dDeltaY[eMainIndex::Top2] = 0; gData.dDeltaX[eMainIndex::Top2] = 0;
			
			for(int j = 0; j <ZIG_X*ZIG_Y; j++)
			{
				gData.dwInspectWait[gData.nMZNoMainIndex[eMainIndex::Mark]-1][gData.nSlotNoMainIndex[eMainIndex::Mark]-1][j] = GetTickCount();
			}	
			
			m_nMarkUnitCase++; m_nMarkUnitLoop.Set_LoopTime(10000);													
		}
		break;
	case 33:
		if(Select_Top2ScanPos(nTop2XPos, nTop2YPos, m_pEquipData->nVisionDir))
		{
			gData.nCurTop2YPos = nTop2YPos;

			if(m_pEquipData->nVisionDir == eVDir::fixY)
			{
				nLensNo = (gData.nLensCntX * (nTop2YPos-1)) + nTop2XPos;	
			}
			else if(m_pEquipData->nVisionDir == eVDir::fixX)
			{
				nLensNo = (gData.nLensCntY * (nTop2XPos-1)) + nTop2YPos;
			}

			if(nLensNo == 32 || nLensNo== 68 || nLensNo == 113)
			{
				gData.nStateMainIndex[eMainIndex::Top2][nTop2XPos-1][nTop2YPos-1] = eLensState::Top2Done;	//Scan Done
				m_nMarkUnitCase = 40; m_nMarkUnitLoop.Set_LoopTime(10000);
				break;
			}
			
			int nIdx = (nTop2YPos - 1) * gData.nLensCntX + nTop2XPos;
			dMarkUnitY = gRcp.dStartY[eVision::T2] - (gRcp.dPitchY[eVision::T2] * (nTop2YPos - 1)) + gData.dDeltaY[eMainIndex::Top2];
			dMarkUnitX = gRcp.dStartX[eVision::T2] + (gRcp.dPitchX[eVision::T2] * (nTop2XPos - 1)) + gData.dDeltaX[eMainIndex::Top2];
			dMarkUnitZ = gRcp.dStartZ[eVision::T2] - (gRcp.dPeriod[eVision::T2] / 10); 

			m_strLog.Format("Align Value : %0.3lf, %0.3lf,%0.3lf, %0.3lf",dMarkUnitX,dMarkUnitY,gData.dDeltaX[eMainIndex::Top2], gData.dDeltaY[eMainIndex::Top2]); g_objLogFile.Save_HandlerLog(m_strLog);			
			if(dMarkUnitY > 199) break;
			if(dMarkUnitX > 149) break;

			g_objAJinAXL.Move_Absolute(AX_MARK_UNIT_Y, dMarkUnitY);
			g_objAJinAXL.Move_Absolute(AX_MARK_UNIT_X, dMarkUnitX);
			g_objAJinAXL.Move_Absolute(AX_MARK_UNIT_Z, dMarkUnitZ);

			m_nMarkUnitCase++; m_nMarkUnitLoop.Set_LoopTime(10000); 
		}
		else
		{
			//Done
			m_nMarkUnitCase = 45; m_nMarkUnitLoop.Set_LoopTime(10000);
		}
		break;
	case 34:
		if (g_objAJinAXL.Is_Done(AX_MARK_UNIT_Y) &&
			g_objAJinAXL.Is_Done(AX_MARK_UNIT_X) &&
			g_objAJinAXL.Is_Done(AX_MARK_UNIT_Z))
		{
			m_strLog.Format("AxisNo,%d, Current,%0.3lf", AX_MARK_UNIT_Y, g_objAJinAXL.Get_Position(AX_MARK_UNIT_Y)); g_objLogFile.Save_PositionLog(m_strLog);
			m_strLog.Format("AxisNo,%d, Current,%0.3lf", AX_MARK_UNIT_X, g_objAJinAXL.Get_Position(AX_MARK_UNIT_X)); g_objLogFile.Save_PositionLog(m_strLog);
			m_strLog.Format("AxisNo,%d, Current,%0.3lf", AX_MARK_UNIT_Z, g_objAJinAXL.Get_Position(AX_MARK_UNIT_Z)); g_objLogFile.Save_PositionLog(m_strLog);

			if(nTop2XPos < 1 || nTop2YPos < 1) break;
			if(gData.nInspectCnt[eVision::T2] == 0 || m_pEquipData->bDelayTop2_All) 
			{
				if(!m_nMarkUnitLoop.Waiting_Time(m_pEquipData->nDelayAdd[eDelay::TopStart])) break;
			}
			
			if(gData.bAgingMode) if(!m_nMarkUnitLoop.Waiting_Time(250)) break;

			if (!m_pEquipData->bUseTop2Vision)
			{
				if (gData.nStateMainIndex[eMainIndex::Top2][nTop2XPos-1][nTop2YPos-1] == eLensState::Top2Ready)
					gData.nStateMainIndex[eMainIndex::Top2][nTop2XPos-1][nTop2YPos-1] = eLensState::Top2Done;	//Scan Done

				m_nMarkUnitCase = 40; m_nMarkUnitLoop.Set_LoopTime(30000);
			} 
			else 
			{							
				m_nMarkUnitCase = (int)eTop2Br::VisionWait; m_nMarkUnitLoop.Set_LoopTime(30000);	
				g_objInspector.Set_LoadComplete("T2", gData.sMZIDMainIdex[eMainIndex::Top2], gData.nMZNoMainIndex[eMainIndex::Top2]
				, gData.sZigIDMainIndex[eMainIndex::Top2], gData.nSlotNoMainIndex[eMainIndex::Top2], g_objCommon.ConvertToMESNo(nLensNo));						
			}
		}
		break;
	case (int)eTop2Br::VisionWait:
		if (!m_pEquipData->bUseTop2Vision)
		{
			m_nMarkUnitCase = 40; m_nMarkUnitLoop.Set_LoopTime(30000);
		}		
		break;
	case eTop2Br::Trigger:		// Move Frist
		if (g_objAJinAXL.Is_Done(AX_MARK_UNIT_Z)) 
		{			
			if(gData.bReload[eVision::T2]) gData.bReload[eVision::T2] = FALSE;
			m_nMarkUnitCase++;m_nMarkUnitLoop.Set_LoopTime(10000);
		}
		break;
	case 37:		// Scan Move
		
		if (g_objAJinAXL.Is_Done(AX_MARK_UNIT_Z)) 
		{
			double dPeriod = gRcp.dPeriod[eVision::T2];//m_pEquipData->dTopPeriod;	
			double dTrigS =  gRcp.dStartZ[eVision::T2];//m_pEquipData->dTopStartZ;
			double dTrigE = dTrigS + (dPeriod) * (gRcp.nCount[eVision::T2]-1);	// Trigger End
			dTop2Z = dTrigE + (dPeriod/10);								// Motion End (가감속)
			double dVelocity = gRcp.dVelocity[eVision::T2];
			g_objAJinAXL.Start_Scan(eTrigCh::T2, AX_MARK_UNIT_Z, dTop2Z, dTrigS, dTrigE, dPeriod, dPeriod/2, dVelocity);
			m_nMarkUnitCase++; m_nMarkUnitLoop.Set_LoopTime(10000);
		}
		break;
	case 38:		// Scan End
		if (g_objAJinAXL.Is_MoveDone(AX_MARK_UNIT_Z, dTop2Z) && gData.bScanDone[eVision::T2]) 
		{			
			m_strLog.Format("AxisNo,%d, Current,%0.3lf", AX_MARK_UNIT_Z, g_objAJinAXL.Get_Position(AX_MARK_UNIT_Z)); g_objLogFile.Save_PositionLog(m_strLog);
			g_objLogFile.Save_HandlerLog("Stop Scan");
			g_objAJinAXL.Stop_Scan(eTrigCh::T2, AX_MARK_UNIT_Z);
			m_nMarkUnitCase = 40;
			m_nMarkUnitLoop.Set_LoopTime(30000);		

		}
		break;
	case 40:
		if(m_pEquipData->nVisionDir == eVDir::fixY)
		{
			nTop2XPos++;
			if(nTop2XPos > gData.nLensCntX) 
			{
				nTop2YPos++; nTop2XPos = 1;
			}
		}
		else if(m_pEquipData->nVisionDir == eVDir::fixX)
		{
			nTop2YPos++;
			if(nTop2YPos > gData.nLensCntY) 
			{
				nTop2XPos++; nTop2YPos = 1;
			}
		}
		m_pEquipData->bUseInspectTimeOut = TRUE;
		gData.nInspectCnt[eVision::T2]++;
		g_dlgWork.PostMessage(UM_UPDATE_VISION_INFO, (int)eVision::T2, NULL);
		m_nMarkUnitCase = 33; m_nMarkUnitLoop.Set_LoopTime(10000);
		break;	
	case 45:
		{
			m_strLog.Format("Top Vision 2 Done"); m_nMarkUnitLoop.Takt_Save(8, m_nMarkUnitCase, m_strLog);

			SYSTEMTIME time;
			GetLocalTime(&time);

			gData.sEndTime[eVision::T2].Format("%04d-%02d-%02d %02d:%02d:%02d %03d", 
				time.wYear, time.wMonth, time.wDay, time.wHour, time.wMinute, time.wSecond, time.wMilliseconds);

			/*dwEndTop = GetTickCount();			
			DWORD	dwInspect = gData.dwElapsedTop[gData.nMZNoMainIndex[eMainIndex::Top2]-1][gData.nSlotNoMainIndex[eMainIndex::Top2]-1] =  dwEndTop - dwStartTop;
			double	dTactTime = dwInspect / 1000.0 / gData.nInspectCnt[eVision::T2];
			gData.dUPHTop[gData.nMZNoMainIndex[eMainIndex::Top2]-1][gData.nSlotNoMainIndex[eMainIndex::Top2]-1] = 3600 / dTactTime;		*/		
					
			g_objCommon.Move_Position(AX_MARK_UNIT_Z, eMark_Z::Ready);
			//gData.bIndexDone[eMainIndex::Top2] = TRUE;
			m_nMarkUnitCase = 1; m_nMarkUnitLoop.Set_LoopTime(10000);
		
		}		
		break;

	case 1:		
		if(!gData.bIndexDone[eMainIndex::Btm]) return TRUE; // 바텀 검사가 다 끝나고 안전위치로 이동 후 마킹 시작. 
		
		if (!m_pEquipData->bUseMark)
		{
				g_objCommon.Move_Position(AX_MARK_UNIT_Z, eMark_Z::Ready);
				m_nMarkUnitCase = 15; m_nMarkUnitLoop.Set_LoopTime(10000);
				
			//nQSize = static_cast<int>(m_qLensNoDone.size());
			//if(nQSize >= gData.nLensUseCnt[nMNo-1][nTNo-1] && m_qLensNoNG.empty()) //if(nQSize >= 141 && m_qLensNoNG.empty()) //done 
			//{
			//	ClearQueueDone();
			//	g_objCommon.Move_Position(AX_MARK_UNIT_Z, eMark_Z::Ready);
			//	m_nMarkUnitCase = 15; m_nMarkUnitLoop.Set_LoopTime(10000);
			//	break;
			//}
			//else
			//{
			//	m_nMarkUnitLoop.Set_LoopTime(10000);
			//	return TRUE;
			//}			
		} 	
		else if(!gData.bIndexDone[eMainIndex::Top2] && !Check_IndexEmpty(eMainIndex::Top2))
		{			
			m_nMarkUnitCase++; m_nMarkUnitLoop.Set_LoopTime(gData.nLTime[eLT::Motion]);
			m_strLog.Format("Marking Start"); m_nMarkUnitLoop.Takt_Save(8, m_nMarkUnitCase, m_strLog);
		}
		else if(!gData.bIndexDone[eMainIndex::Top2] && Check_IndexEmpty(eMainIndex::Top2))
		{
			gData.bIndexDone[eMainIndex::Top2] = TRUE;
			m_nMarkUnitCase = 0; m_nMarkUnitLoop.Set_LoopTime(gData.nLTime[eLT::Motion]);	
			m_strLog.Format("Marking Done"); m_nMarkUnitLoop.Takt_Save(5, m_nMarkUnitCase, m_strLog);
		}		
		return TRUE;

	case 2:
		if(gData.bSimulMode || gData.bAgingMode)
		{
			m_pDX02->IMarkPenExist = TRUE;
			m_pDX02->IMarkPenDown = TRUE;
			m_pDX02->IMarkPenUp = FALSE;
		}
		if(g_objCommon.Check_Position(AX_MARK_UNIT_Z, eMark_Z::Ready) )
		{
			m_strLog.Format("Marking Use"); m_nMarkUnitLoop.Takt_Save(8, m_nMarkUnitCase, m_strLog);
			Init_MarkZig();						
			m_nMarkUnitCase = 3; m_nMarkUnitLoop.Set_LoopTime(gData.nLTime[eLT::Motion]);			
		}
		break;
	case 3:
		if(m_pEquipData->bUseROS)
		{
			nQSize = static_cast<int>(m_qLensNoROSDone.size());
		}
		else
		{
			nQSize = static_cast<int>(m_qLensNoInspectDone.size());
		}
		if(m_pEquipData->bUseNgRateAlarm && nQSize < gData.nLensUseCnt[nMNo-1][nTNo-1]) return TRUE;
		if(m_pEquipData->bUseNgRateAlarm)
		{
			if(nQSize >= gData.nLensUseCnt[nMNo-1][nTNo-1])
			{
				int good = gLot.nGoodCountZig[nMNo-1][nTNo-1];
				int ng = gLot.nNgCountZig[nMNo-1][nTNo-1];
				int empty = gLot.nEmptyCountZig[nMNo-1][nTNo-1];
				int total = good + ng + empty;
								
				if (total > 0)
				{
					const double rate = 100.0 * (ng + empty) / total;				
					if (total >= m_pEquipData->nMinLensCount && rate >= m_pEquipData->dNgRate) 
					{
						g_objCommon.Show_Error(7001);
						return FALSE;
					}
				}				
			}
		}

		if(nQSize >= gData.nLensUseCnt[nMNo-1][nTNo-1] && m_qLensNoNG.empty()) //if(nQSize >= 141 && m_qLensNoNG.empty()) //done 
		{
			g_objCommon.Move_Position(AX_MARK_UNIT_Z, eMark_Z::Ready);
			m_nMarkUnitCase = 15; m_nMarkUnitLoop.Set_LoopTime(10000);
			break;
		}
		else if(!m_qLensNoNG.empty())
		{
			nLensNo = m_qLensNoNG.front();
			m_qLensNoNG.pop();
			m_strLog.Format("Lens No popped , %d", nLensNo); g_objLogFile.Save_HandlerLog(m_strLog);
						
			if(m_pEquipData->nVisionDir == eVDir::fixY)
			{
				nMarkYPos = ((nLensNo-1) / gData.nLensCntX);
				nMarkXPos = (nLensNo-1) % gData.nLensCntX;
			}
			else
			{
				nMarkXPos = ((nLensNo-1) / gData.nLensCntY);
				nMarkYPos = (nLensNo-1) % gData.nLensCntY;
			}	

			if(nLensNo == 32 || nLensNo== 68 || nLensNo == 113)
			{				
				gData.nStateMainIndex[eMainIndex::Mark][nMarkXPos-1][nMarkYPos-1] = eLensState::NotMarked;	//Scan Done
				m_nMarkUnitCase = 10; m_nMarkUnitLoop.Set_LoopTime(gData.nLTime[eLT::Motion]);
				break;
			}
						
			dMarkUnitY = m_pMoveData->dMarkUnitY[eMark_Y::MarkStart] - (m_pEquipData->dZigPitchY * (nMarkYPos )) + gData.dDeltaY[eMainIndex::Mark];
			dMarkUnitX = m_pMoveData->dMarkUnitX[eMark_X::MarkStart] + (m_pEquipData->dZigPitchX * (nMarkXPos )) + gData.dDeltaX[eMainIndex::Mark];
			dMarkUnitZ = m_pMoveData->dMarkUnitZ[eMark_Z::MarkStart];

			m_strLog.Format("Align Value : %0.3lf, %0.3lf, %0.3lf, %0.3lf",dMarkUnitX,dMarkUnitY,gData.dDeltaX[eMainIndex::Mark],gData.dDeltaY[eMainIndex::Mark]);
			g_objLogFile.Save_HandlerLog(m_strLog);
			if(dMarkUnitY > 199) break;
			if(dMarkUnitX > 149) break;

			g_objAJinAXL.Move_Absolute(AX_MARK_UNIT_Y, dMarkUnitY);
			g_objAJinAXL.Move_Absolute(AX_MARK_UNIT_X, dMarkUnitX);
			g_objAJinAXL.Move_Absolute(AX_MARK_UNIT_Z, dMarkUnitZ);

			m_nMarkUnitCase++; m_nMarkUnitLoop.Set_LoopTime(gData.nLTime[eLT::Motion]);	

		}					
		return TRUE;

	case 4:
		if (g_objAJinAXL.Is_Done(AX_MARK_UNIT_Y) &&
			g_objAJinAXL.Is_Done(AX_MARK_UNIT_X) &&
			g_objAJinAXL.Is_Done(AX_MARK_UNIT_Z))
		{
			m_strLog.Format("AxisNo,%d, Current,%0.3lf", AX_MARK_UNIT_X, g_objAJinAXL.Get_Position(AX_MARK_UNIT_X)); g_objLogFile.Save_PositionLog(m_strLog);
			m_strLog.Format("AxisNo,%d, Current,%0.3lf", AX_MARK_UNIT_Y, g_objAJinAXL.Get_Position(AX_MARK_UNIT_Y)); g_objLogFile.Save_PositionLog(m_strLog);
			m_strLog.Format("AxisNo,%d, Current,%0.3lf", AX_MARK_UNIT_Z, g_objAJinAXL.Get_Position(AX_MARK_UNIT_Z)); g_objLogFile.Save_PositionLog(m_strLog);

			
			m_nMarkUnitCase++; m_nMarkUnitLoop.Set_LoopTime(gData.nLTime[eLT::Motion]);
		}		
		break;
	case 5:		
		m_nMarkUnitCase++; m_nMarkUnitLoop.Set_LoopTime(gData.nLTime[eLT::Motion]);			
		break;

	case 6:
		m_strLog.Format("NG Mark, %d, %d", nLensNo, gData.nInfoMainIndex[nMNo-1][nTNo-1][nLensNo-1]); 
		g_objLogFile.Save_TestLog(m_strLog);

		if(m_pEquipData->bUseROS)
		{
			if(gData.nInfoMainIndex[nMNo-1][nTNo-1][nLensNo-1] == eROSInfo::NG 
				|| gData.nInfoMainIndex[nMNo-1][nTNo-1][nLensNo-1] == eROSInfo::Repair)
			{
				m_pDY02->oMarkPenDown = TRUE;m_pDY02->oMarkPenUp = FALSE;
				g_objAJinAXL.Write_Output(2);

				m_pEquipData->nMarkCount++; g_objDataManager.Save_MarkData();

				gData.nStateMainIndex[eMainIndex::Mark][nMarkXPos][nMarkYPos] = eLensState::Marked;	//Scan Done
				m_nMarkUnitCase++; m_nMarkUnitLoop.Set_LoopTime(10000);
			}			
			else
			{
				gData.nStateMainIndex[eMainIndex::Mark][nMarkXPos][nMarkYPos] = eLensState::NotMarked;	//Scan Done
				m_nMarkUnitCase = 10; m_nMarkUnitLoop.Set_LoopTime(gData.nLTime[eLT::Motion]);
			}
		}
		else //Only Vision 
		{
			if(gData.nInfoMainIndex[nMNo-1][nTNo-1][nLensNo-1] == eLensInfo::NG)
			{
				m_pDY02->oMarkPenDown = TRUE;m_pDY02->oMarkPenUp = FALSE;
				g_objAJinAXL.Write_Output(2);

				m_pEquipData->nMarkCount++; g_objDataManager.Save_MarkData();

				gData.nStateMainIndex[eMainIndex::Mark][nMarkXPos][nMarkYPos] = eLensState::Marked;	//Scan Done
				m_nMarkUnitCase++; m_nMarkUnitLoop.Set_LoopTime(10000);
			}			
			else
			{
				gData.nStateMainIndex[eMainIndex::Mark][nMarkXPos][nMarkYPos] = eLensState::NotMarked;	//Scan Done
				m_nMarkUnitCase = 10; m_nMarkUnitLoop.Set_LoopTime(gData.nLTime[eLT::Motion]);
			}
		}		
		break;
	case 7:
		if((m_pDX02->IMarkPenExist || !m_pEquipData->bUseMark)  
			&& m_pDX02->IMarkPenDown && !m_pDX02->IMarkPenUp)
		{
			g_objCommon.Move_Position(AX_MARK_UNIT_Z, eMark_Z::MarkDown);
			m_nMarkUnitCase++; m_nMarkUnitLoop.Set_LoopTime(10000);
		}		
		break;
	case 8:
		if(g_objCommon.Check_Position(AX_MARK_UNIT_Z, eMark_Z::MarkDown))
		{
			m_pDY02->oMarkPenDown = FALSE;m_pDY02->oMarkPenUp = TRUE;
			g_objAJinAXL.Write_Output(2);
			g_objCommon.Move_Position(AX_MARK_UNIT_Z, eMark_Z::MarkStart);
			m_nMarkUnitCase = 9; m_nMarkUnitLoop.Set_LoopTime(10000);
		}		
		break;	
	case 9:
		if(g_objCommon.Check_Position(AX_MARK_UNIT_Z, eMark_Z::MarkStart) && m_pDX02->IMarkPenExist 
			&& !m_pDX02->IMarkPenDown && m_pDX02->IMarkPenUp)
		{			
			m_nMarkUnitCase = 10; m_nMarkUnitLoop.Set_LoopTime(10000);
		}		
		break;	
	case 10:		
		g_dlgWork.PostMessage(UM_UPDATE_VISION_INFO, (int)eVision::MARKING, NULL);
		m_nMarkUnitCase = 3; m_nMarkUnitLoop.Set_LoopTime(5000);
		break;	
	case 15:
		if(g_objCommon.Check_Position(AX_MARK_UNIT_Z, eMark_Z::Ready))
		{			
			g_dlgWork.PostMessage(UM_UPDATE_VISION_RESULT, NULL, NULL);
			gData.bIndexDone[eMainIndex::Mark] = TRUE;
			m_pEquipData->bUseInspectTimeOut = FALSE;
			m_nMarkUnitCase = 0; m_nMarkUnitLoop.Set_LoopTime(gData.nLTime[eLT::Motion]);
			m_strLog.Format("Marking Done"); m_nMarkUnitLoop.Takt_Save(8, m_nMarkUnitCase, m_strLog);
		}
		break;
	}
	
	// 8. (Error : 5200)
	if (m_nMarkUnitLoop.Over_LoopTime()) 
	{		
		g_objCommon.Show_Error(5200 + m_nMarkUnitCase);
		return FALSE;
	}
	return TRUE;
}

// 9. (Error : 5500)
BOOL CSequenceMain::MainIndexRun()
{	
	switch(m_nMainIndexCase)
	{
	case 0:
		m_nIndexTLoop.Set_LoopTime(5000);
		return TRUE;
	case 1:		
		m_nMainIndexCase++; m_nIndexTLoop.Set_LoopTime(5000);
		m_strLog.Format("MainIdex Start"); m_nIndexTLoop.Takt_Save(9, m_nMainIndexCase, m_strLog);
		break;
	case 2:
		//g_objCommon.Set_IndexLoadAlignOut();
	 	m_nMainIndexCase++; m_nIndexTLoop.Set_LoopTime(5000);
		m_strLog.Format("Load Align Out"); m_nIndexTLoop.Takt_Save(9, m_nMainIndexCase, m_strLog);
		break;
	case 3:
		//if(g_objCommon.Get_IndexLoadAlignOut())
		{
			m_nMainIndexCase++; m_nIndexTLoop.Set_LoopTime(5000);
			m_strLog.Format("In or Out Branch"); m_nIndexTLoop.Takt_Save(9, m_nMainIndexCase, m_strLog);
		}
		break;
	case 4:
		if(Check_IndexEmpty(-1) && !Check_CtZigInMZ(eMZ::Load) && Check_FeederEmpty() && Check_ZigPickerEmpty()) return TRUE;
			
		if(!gData.bIndexDone[eMainIndex::Clean]) m_nLensCleanerCase = 1;		
		if(!gData.bIndexDone[eMainIndex::Top]) m_nTopInspectCase = 1;			
		if(!gData.bIndexDone[eMainIndex::Btm]) m_nBtmInspectCase = 1;		
		if(!gData.bIndexDone[eMainIndex::Mark]) m_nMarkUnitCase = 31;
		
		//Unload Check 		
		gData.bIndexDone[eMainIndex::None] = TRUE;
		m_nMainIndexCase ++; m_nIndexTLoop.Set_LoopTime(25000);
		return TRUE;
	case (int) MainIndexBranch::CheckInOut:	

		if( m_nMZElevCase == 20 && m_nFeederCase == 0 && m_nZigPickerCase == 0 && !Check_IndexEmpty(eMainIndex::Unload) && !gData.bIndexDone[eMainIndex::Unload]) 
		{ 
			m_nZigPickerCase = eTrayPickerBr::Unload; // ZigPicker ºIAI 			
			m_strLog.Format("Zig Picker Unload"); m_nIndexTLoop.Takt_Save(9, m_nMainIndexCase, m_strLog);
		}
		else if(Check_IndexEmpty(eMainIndex::Load) 
			&& m_nMZElevCase == 20 && m_nFeederCase == 0 && m_nZigPickerCase == 0
			&& !gData.bIndexDone[eMainIndex::Load] && Check_CtZigInMZ(eMZ::Load)) // Unload °¡ ºn¿oAo¸e ´U½A Load 
		{			
			m_nFeederCase = eFeederBr::LoadSearch; // Feeder  ºIAI			
			m_strLog.Format("Feeder LoadSearch"); m_nIndexTLoop.Takt_Save(9, m_nMainIndexCase, m_strLog);
		}
		else if(Check_IndexEmpty(eMainIndex::Load) 
			&& m_nMZElevCase == 20 && m_nFeederCase == 0 && m_nZigPickerCase == 0
			&& !gData.bIndexDone[eMainIndex::Load] && Check_CtZigInMZ(eMZ::Ready)) // Unload °¡ ºn¿oAo¸e ´U½A Load 
		{				
			m_nFeederCase = eFeederBr::RdySearch; // Feeder  ºIAI			
			m_strLog.Format("Feeder Ready Search"); m_nIndexTLoop.Takt_Save(9, m_nMainIndexCase, m_strLog);
		}
		else if(Check_IndexEmpty(eMainIndex::Load) &&  !gData.bIndexDone[eMainIndex::Load]
			&& m_nMZElevCase == 20 && m_nFeederCase == 0 && m_nZigPickerCase == 0 && !Check_IndexEmpty(-1))
		{
			gData.bIndexDone[eMainIndex::Load] = TRUE;
			m_nMainIndexCase = 10;
		}
		else if(Check_IndexDone())
		{
			m_nMainIndexCase = 10;			
		}

		return TRUE;
	case 10:
		if(Check_IndexDone()) // && g_objCommon.Get_IndexLoadAlignIn()
		{
			if (Check_IndexEmpty(-1) && m_nMZElevCase == 20 && m_nFeederCase == 0 && m_nZigPickerCase == 0) 
			{ 
				Set_IndexEnd();
				m_nMainIndexCase = 5;

				return TRUE;
			}

			if ( g_objCommon.Check_Position(AX_ZIG_PICKER_Z, eZigPicker_Z::Ready) 
				&& g_objCommon.Get_CleanerOpen()
				&& g_objCommon.Check_Position(AX_TOP_INSPECTOR_Z, eTopInspect_Z::Ready)
				&& g_objCommon.Check_Position(AX_BTM_INSPECTOR_Z, eBtmInspect_Z::Ready)
				&& g_objCommon.Check_Position(AX_MARK_UNIT_Z, eMark_Z::Ready))				 
			{
				g_objCommon.Set_IndexLoadAlignIn();
				m_nIndexTLoop.Takt_Save(9, m_nMainIndexCase, "Check_IndexDone");
				m_nMainIndexCase++; m_nIndexTLoop.Set_LoopTime(10000);
			}
			else if(gData.bCycleStop)
			{
				g_objCommon.Set_IndexLoadAlignIn();

				m_nMainIndexCase++; m_nIndexTLoop.Set_LoopTime(10000);
			}
		}
		return TRUE;
	case 11:
		if(gData.bAgingMode)
		{
			m_pDX02->iIndexTZigExist = TRUE;
		}
		if(g_objCommon.Get_IndexLoadAlignIn() && (m_pDX02->iIndexTZigExist || Check_IndexEmpty(0)))
		{
			g_objAJinAXL.Move_Relative(AX_MAIN_INDEX_R, m_pMoveData->dMainIndexR[eIndex_R::MoveP]);
			m_nIndexTLoop.Takt_Save(9, m_nMainIndexCase, "Rotation 60 degree");
			m_nMainIndexCase++; m_nIndexTLoop.Set_LoopTime(10000);
		}
		break;
	case 12:
		if (g_objAJinAXL.Is_MoveDone(AX_MAIN_INDEX_R, m_pMoveData->dMainIndexR[eIndex_R::MoveP])) 
		{			
			Set_IndexEnd();
			m_nIndexTLoop.Takt_Save(9, m_nMainIndexCase, "Rotation Done");
			m_nMainIndexCase = 4; m_nIndexTLoop.Set_LoopTime(5000);
		}
		break;
		// Lot End Home
	case 50:		// Index R Home

		if ((g_objAJinAXL.Get_Position(AX_ZIG_PICKER_Y) <= 200.0 && g_objCommon.Check_Position(AX_ZIG_PICKER_Z, eZigPicker_Z::Ready)) 
			&& g_objCommon.Get_CleanerOpen()
			&& g_objCommon.Check_Position(AX_TOP_INSPECTOR_Z, eTopInspect_Z::Ready)
			&& g_objCommon.Check_Position(AX_BTM_INSPECTOR_Z, eBtmInspect_Z::Ready)
			&& g_objCommon.Check_Position(AX_MARK_UNIT_Z, eMark_Z::Ready))				 
		{
			g_objAJinAXL.Home_Search(AX_MAIN_INDEX_R);
			m_nMainIndexCase++; m_nIndexTLoop.Set_LoopTime(10000);
		}
		break;
	case 51:		// Check R Home Done
		if (g_objAJinAXL.Is_Home(AX_MAIN_INDEX_R)) 
		{
			m_nMainIndexCase = 0;
		}
		break;
	}
	// 9. (Error : 5500)
	if (m_nIndexTLoop.Over_LoopTime()) 
	{		
		g_objCommon.Show_Error(5500 + m_nMainIndexCase);
		return FALSE;
	}
	return TRUE;
}

BOOL CSequenceMain::UnloadConveyorRun()
{
	static BOOL bMZExist[5] = {FALSE, FALSE, FALSE, FALSE, FALSE };
	static int nDetectCnt[6] = {0,0,0,0,0,0};

	static DWORD dwTick;

	if(gData.bSimulMode)
	{
		m_pDX01->iUldCvMZExist1L = FALSE;
	}

	if(gData.bUldMZWait || gData.bElvUnloadWait) return TRUE;
	
	switch(m_nUnloadConveyorCase)
	{
	case 0:
		m_nUnloadConveyorLoop.Set_LoopTime(gData.nLTime[eLT::CV]);
		return TRUE;
	case eUnloadCVBr::start:
		if(gData.bAgingMode || gData.bSimulMode) m_pDX01->iUldCvMZExist4 = FALSE;
		
		if(m_pDX01->iUldCvMZExist1L)
		{
			nDetectCnt[0]++;
			if(nDetectCnt[0] > 5){ bMZExist[0] = TRUE;  nDetectCnt[0] = 0; }
		}
		if(m_pDX01->iUldCvMZExist2)
		{
			nDetectCnt[1]++;
			if(nDetectCnt[1] > 5){ bMZExist[1] = TRUE; nDetectCnt[1] = 0; }
		}
		if(m_pDX01->iUldCvMZExist3)
		{
			nDetectCnt[2]++;
			if(nDetectCnt[2] > 5){ bMZExist[2] = TRUE;  nDetectCnt[2] = 0; }
		}
		if(m_pDX01->iUldCvMZExist4)
		{
			nDetectCnt[3]++;
			if(nDetectCnt[3] > 5){ bMZExist[3] = TRUE;  nDetectCnt[3] = 0; }
		}
		nDetectCnt[5]++;
		if(nDetectCnt[5] > 8)
		{
			for(int i = 0; i < 6; i++) nDetectCnt[i] = 0;
			m_nUnloadConveyorCase++; m_nUnloadConveyorLoop.Set_LoopTime(10000);
		}		
		return TRUE;
	case 2:
		if( bMZExist[0] && bMZExist[1] && bMZExist[2] && bMZExist[3] )
		{
			m_nUnloadConveyorCase = 1; m_nUnloadConveyorLoop.Set_LoopTime(30000);
		}
		else
		{
			dwTick = GetTickCount();
			m_pThreadUnloadCV = AfxBeginThread(Thread_UnloadCV, NULL);
			m_nIndexTLoop.Takt_Save(10, m_nUnloadConveyorCase, "There is Empty Place for MZ on C/V");
			m_nUnloadConveyorCase++; m_nUnloadConveyorLoop.Set_LoopTime(30000);
		}
		break;
	case 3:
		if(!bMZExist[3])
		{
			if(m_pDX01->iUldCvMZExist4)
			{
				nDetectCnt[3]++;m_nUnloadConveyorLoop.Set_LoopTime(10000);

				if(nDetectCnt[3] > 5)
				{
					m_nUnloadConveyorLoop.Takt_Save(10, m_nUnloadConveyorCase, "iUldCvMZExist4");
					nDetectCnt[3] = 0;
					//m_nUnloadConveyorLoop.Takt_Save(10, m_nUnloadConveyorCase, "Detection End");
					m_nUnloadConveyorCase++;m_nUnloadConveyorLoop.Set_LoopTime(30000);
				}
			}
		}
		else if(!bMZExist[2])
		{
			if(m_pDX01->iUldCvMZExist3)
			{
				nDetectCnt[2]++;m_nUnloadConveyorLoop.Set_LoopTime(10000);
				if(nDetectCnt[2] > 5){ 
					m_nUnloadConveyorLoop.Takt_Save(10, m_nUnloadConveyorCase, "iUldCvMZExist3");
					nDetectCnt[2] = 0;
					m_nUnloadConveyorCase++;m_nUnloadConveyorLoop.Set_LoopTime(30000);
				}
			}
		}
		else if(!bMZExist[1])
		{
			if(m_pDX01->iUldCvMZExist2)
			{
				nDetectCnt[1]++;m_nUnloadConveyorLoop.Set_LoopTime(10000);
				if(nDetectCnt[1] > 5)
				{ 
					m_nUnloadConveyorLoop.Takt_Save(10, m_nUnloadConveyorCase, "iUldCvMZExist2");
					nDetectCnt[1] = 0;
					m_nUnloadConveyorCase++;m_nUnloadConveyorLoop.Set_LoopTime(30000);
				}
			}
		}
		else if(!bMZExist[0])
		{
			if(m_pDX01->iUldCvMZExist1L)
			{
				nDetectCnt[0]++;m_nUnloadConveyorLoop.Set_LoopTime(10000);
				if(nDetectCnt[0] > 5)
				{ 
					m_nUnloadConveyorLoop.Takt_Save(10, m_nUnloadConveyorCase, "iUldCvMZExist1Left");
					nDetectCnt[0] = 0;
					m_nUnloadConveyorCase++;m_nUnloadConveyorLoop.Set_LoopTime(30000);
				}
			}
		}		
		nDetectCnt[5]++;
		if(nDetectCnt[5] > 8)
		{			
			for(int i = 0; i < 6; i++) nDetectCnt[i] = 0;		
		}				
		break;
	case 4:
		if(gData.bAgingMode || gData.bSimulMode)
		{
			if(m_pDX01->iUldCvMZExist1L)
			{
				m_pDX01->iUldCvMZExist4 = TRUE; m_pDX01->iUldCvMZExist1L = FALSE;
			}
		}

		if(1)
		{
			g_objCommon.Set_UnloadCVStop();
			m_nUnloadConveyorLoop.Takt_Save(10, m_nUnloadConveyorCase, "Set_UnloadCVStop");
			m_nUnloadConveyorCase++; m_nUnloadConveyorLoop.Set_LoopTime(10000);			
		}
		else if(GetTickCount() - dwTick > 15000 )
		{				
			g_objCommon.Set_UnloadCVStop();
			m_nUnloadConveyorLoop.Takt_Save(10, m_nUnloadConveyorCase, "Set_UnloadCVStop");
			m_nUnloadConveyorCase = 0; m_nUnloadConveyorLoop.Set_LoopTime(10000);		
		}
		break;
	case 5:
		g_objCommon.Set_LdStopper1Down();
		g_objCommon.Move_Position(AX_MZ_ELEVATOR_Z, eElv_Z::FromLdCV);		
		m_nUnloadConveyorLoop.Takt_Save(10, m_nUnloadConveyorCase, "Set_LdStopper1Down");
		m_nUnloadConveyorCase++; m_nUnloadConveyorLoop.Set_LoopTime(10000);	
	case 6:
		if(gData.bAgingMode || gData.bSimulMode)
		{
			if(m_pDX01->iUldCvMZExist4)
			{
				m_pDX01->iUldCvMZExist4 = FALSE; 
			}	
		}
		dwTick = GetTickCount();
		m_nUnloadConveyorLoop.Takt_Save(10, m_nUnloadConveyorCase, "Unload C/V Init");
		m_nUnloadConveyorCase = 0; m_nUnloadConveyorLoop.Set_LoopTime(10000);
		break;	
	}

	// 10. (Error : 5800)
	if (m_nUnloadConveyorLoop.Over_LoopTime()) 
	{		
		g_objCommon.Show_Error(5800 + m_nUnloadConveyorCase);
		return FALSE;
	}
	return TRUE;
}

void CSequenceMain::Begin_MainRunThread()
{
	if (m_nMainIndexCase == 0 )		m_nMainIndexCase = 1;
	if (m_nLoadConveyorCase == 0)	m_nLoadConveyorCase = 1;
	//if (m_nUnloadConveyorCase == 0) m_nUnloadConveyorCase = 1;

	m_nLoadConveyorLoop.Set_LoopTime(5000);
	m_nMZElevLoop.Set_LoopTime(5000);
	m_nFeederLoop.Set_LoopTime(5000);
	m_nZigPickerLoop.Set_LoopTime(5000);
	m_nLensCleanerLoop.Set_LoopTime(5000);
	m_nTopInspectLoop.Set_LoopTime(5000);
	m_nBtmInspectLoop.Set_LoopTime(5000);
	m_nMarkUnitLoop.Set_LoopTime(5000);
	m_nIndexTLoop.Set_LoopTime(5000);
	m_nMarkUnitLoop.Set_LoopTime(5000);
	
	if (m_pThreadMainRun) End_MainRunThread(INFINITE);
	
	if(gLot.dwErrorStart != 0)
	{	
		gLot.dwErrorEnd = GetTickCount() - gLot.dwErrorStart;
		for(int i = 0; i < 3; i++)
		{
			gLot.dwErrorTime[i] += gLot.dwErrorEnd;
			for(int j = 0; j < 10; j++) gLot.dwErrorTimeZig[i][j] += gLot.dwErrorEnd;
		}
		gLot.dwErrorStart = 0;
		gLot.dwErrorEnd = 0;
	}
	
	m_bThreadMainRun = TRUE;
	m_pThreadMainRun = AfxBeginThread(Thread_MainRun, NULL);
}

void CSequenceMain::End_MainRunThread(DWORD dwWait)
{
	if (m_pThreadMainRun) {
		m_bThreadMainRun = FALSE;
		WaitForSingleObject(m_pThreadMainRun->m_hThread, dwWait);
	}
}


void CSequenceMain::Begin_UnloadCVThread()
{
	if(m_pThreadUnloadCV) End_UnloadCVThread(3000);
	m_pThreadUnloadCV = AfxBeginThread(Thread_UnloadCV, NULL);
}

void CSequenceMain::End_UnloadCVThread(DWORD dwWait)
{
	if(m_pThreadUnloadCV)
	{
		WaitForSingleObject(m_pThreadUnloadCV->m_hThread, dwWait);
	}
}


BOOL CSequenceMain::Check_IndexDone()
{
	for(int i = 0 ; i < 6; i++)
	{
		//if(!gData.bIndexDone[i] && !Check_IndexEmpty(i))
		if(!gData.bIndexDone[i])
		{
			return FALSE;
		}
	}

	if(!gData.bIndexDone[6] && !Check_IndexEmpty(eMainIndex::Unload)) return FALSE;

	return TRUE;	
}


BOOL CSequenceMain::Check_IndexEmpty(int nPos)
{
	// nPos (0:Load, 1:clean, 2:top, 3:empty, 4:btm, 5:Mark, 6:Unload  -1:All)
	int nS = (nPos == -1 ? 0 : nPos);
	int nE = (nPos == -1 ? 6 : nPos);

	for (int i = nS; i < nE + 1; i++) 
	{
		for (int j = 0; j < gData.nLensCntX; j++) 
		{
			for (int k = 0; k < gData.nLensCntY; k++) 
			{
				if (gData.nStateMainIndex[i][j][k] > 0) return FALSE;
			}			
		}
	}
	return TRUE;
}

BOOL CSequenceMain::Check_ZigPickerEmpty()
{
	for (int i = 0; i < gData.nLensCntX; i++) 
	{
		for(int j = 0; j < gData.nLensCntY; j++)
		{
			if (gData.nStateZigPick[i][j] > 0)
			{
				return FALSE;
			}
		}		
	}
	return TRUE;
}

BOOL CSequenceMain::Check_FeederEmpty()
{
	for (int i = 0; i < gData.nLensCntX; i++) 
	{
		for(int j = 0; j < gData.nLensCntY; j++)
		{
			if (gData.nStateFeeder[i][j] > 0) return FALSE; 
		}		
	}

	for (int i = 0; i < gData.nLensCntX; i++) 
	{
		for(int j = 0; j < gData.nLensCntY; j++)
		{
			if (gData.nStateRail[i][j] > 0) return FALSE; 
		}		
	}
	return TRUE;
}




void CSequenceMain::Set_IndexEnd()
{
	static DWORD dwIntervalStart = 0, dwIntervalEnd = 0;

	double dUphTop = gData.dUPHTop[gData.nMZNoMainIndex[eMainIndex::Top]-1][gData.nSlotNoMainIndex[eMainIndex::Top]-1];
	double dUphBtm = gData.dUPHBtm[gData.nMZNoMainIndex[eMainIndex::Btm]-1][gData.nSlotNoMainIndex[eMainIndex::Btm]-1];
	double dUphSmaller = 0;

	if(dUphTop != 0 && dUphBtm != 0)
	{
		if(dUphTop < dUphBtm)
		{
			dUphSmaller = dUphTop; 
		}
		else if(dUphTop >= dUphBtm)
		{
			dUphSmaller = dUphBtm;
		}
	}
	else if(dUphBtm == 0 && dUphTop != 0) //Top 만 검사
	{
		dUphSmaller = dUphTop;
	}
	else if(dUphTop == 0 && dUphBtm != 0) // Btm 만 검사 
	{
		dUphSmaller = dUphBtm;
	}
	else
	{
		dUphSmaller = 0;
	}
	gData.dUPHTray = dUphSmaller;


	CString sLog;

	if(dUphSmaller !=0 && gData.sMZIDMainIdex[eMainIndex::Top] != "")
	{
		sLog.Format("%s,%s,%s,%s,%0.2lf,%0.2lf,%0.2lf,%0.2lf,%d", 
			gData.sLotIDMainIndex[eMainIndex::Top], gData.sMZIDMainIdex[eMainIndex::Top], 
			gData.sStartTime[eVision::TC], gData.sEndTime[eVision::TC],
			(3600.0 / dUphTop)*gData.nInspectCnt[eVision::TC], (3600.0 / dUphTop), dUphTop,
			dUphSmaller, gData.nInspectCnt[eVision::TC]);
		g_objLogFile.Save_CtZigResult(sLog, gData.nMZNoMainIndex[eMainIndex::Top], eVision::TC);		
	}

	if(dUphSmaller !=0 && gData.sMZIDMainIdex[eMainIndex::Btm] != "")
	{
		sLog.Format("%s,%s,%s,%s,%0.2lf,%0.2lf,%0.2lf,%0.2lf,%d", 
			gData.sLotIDMainIndex[eMainIndex::Btm], gData.sMZIDMainIdex[eMainIndex::Btm], 
			gData.sStartTime[eVision::BC], gData.sEndTime[eVision::BC],
			(3600.0 / dUphBtm)*gData.nInspectCnt[eVision::BC], (3600.0 / dUphBtm), dUphBtm,
			dUphSmaller, gData.nInspectCnt[eVision::BC]);
		g_objLogFile.Save_CtZigResult(sLog, gData.nMZNoMainIndex[eMainIndex::Btm], eVision::BC);
	}
	
	g_dlgWork.PostMessage(UM_UPDATE_UPH, 1, 0);
		
	gData.sLotIDMainIndex[eMainIndex::Unload] = gData.sLotIDMainIndex[eMainIndex::Mark];
	gData.sLotIDMainIndex[eMainIndex::Mark] = gData.sLotIDMainIndex[eMainIndex::Btm];
	gData.sLotIDMainIndex[eMainIndex::Btm] = gData.sLotIDMainIndex[eMainIndex::None];
	gData.sLotIDMainIndex[eMainIndex::None] = gData.sLotIDMainIndex[eMainIndex::Top];
	gData.sLotIDMainIndex[eMainIndex::Top] = gData.sLotIDMainIndex[eMainIndex::Clean];
	gData.sLotIDMainIndex[eMainIndex::Clean] = gData.sLotIDMainIndex[eMainIndex::Load];
	gData.sLotIDMainIndex[eMainIndex::Load] = "";

	gData.sMZIDMainIdex[eMainIndex::Unload] = gData.sMZIDMainIdex[eMainIndex::Mark];
	gData.sMZIDMainIdex[eMainIndex::Mark] = gData.sMZIDMainIdex[eMainIndex::Btm];
	gData.sMZIDMainIdex[eMainIndex::Btm] = gData.sMZIDMainIdex[eMainIndex::None];
	gData.sMZIDMainIdex[eMainIndex::None] = gData.sMZIDMainIdex[eMainIndex::Top];
	gData.sMZIDMainIdex[eMainIndex::Top] = gData.sMZIDMainIdex[eMainIndex::Clean];
	gData.sMZIDMainIdex[eMainIndex::Clean] = gData.sMZIDMainIdex[eMainIndex::Load];
	gData.sMZIDMainIdex[eMainIndex::Load] = "";

	gData.nMZNoMainIndex[eMainIndex::Unload] = gData.nMZNoMainIndex[eMainIndex::Mark]; 
	gData.nMZNoMainIndex[eMainIndex::Mark] = gData.nMZNoMainIndex[eMainIndex::Btm]; 
	gData.nMZNoMainIndex[eMainIndex::Btm] = gData.nMZNoMainIndex[eMainIndex::None]; 
	gData.nMZNoMainIndex[eMainIndex::None] = gData.nMZNoMainIndex[eMainIndex::Top]; 
	gData.nMZNoMainIndex[eMainIndex::Top] = gData.nMZNoMainIndex[eMainIndex::Clean]; 
	gData.nMZNoMainIndex[eMainIndex::Clean] = gData.nMZNoMainIndex[eMainIndex::Load];
	gData.nMZNoMainIndex[eMainIndex::Load] = 0;

	gData.sZigIDMainIndex[eMainIndex::Unload] = gData.sZigIDMainIndex[eMainIndex::Mark];
	gData.sZigIDMainIndex[eMainIndex::Mark] = gData.sZigIDMainIndex[eMainIndex::Btm];
	gData.sZigIDMainIndex[eMainIndex::Btm] = gData.sZigIDMainIndex[eMainIndex::None];
	gData.sZigIDMainIndex[eMainIndex::None] = gData.sZigIDMainIndex[eMainIndex::Top];
	gData.sZigIDMainIndex[eMainIndex::Top] = gData.sZigIDMainIndex[eMainIndex::Clean];
	gData.sZigIDMainIndex[eMainIndex::Clean] = gData.sZigIDMainIndex[eMainIndex::Load];
	gData.sZigIDMainIndex[eMainIndex::Load] = "";

	gData.sRecipeMainIndex[eMainIndex::Unload] = gData.sRecipeMainIndex[eMainIndex::Mark];
	gData.sRecipeMainIndex[eMainIndex::Mark] = gData.sRecipeMainIndex[eMainIndex::Btm];
	gData.sRecipeMainIndex[eMainIndex::Btm] = gData.sRecipeMainIndex[eMainIndex::None];
	gData.sRecipeMainIndex[eMainIndex::None] = gData.sRecipeMainIndex[eMainIndex::Top];
	gData.sRecipeMainIndex[eMainIndex::Top] = gData.sRecipeMainIndex[eMainIndex::Clean];
	gData.sRecipeMainIndex[eMainIndex::Clean] = gData.sRecipeMainIndex[eMainIndex::Load];
	gData.sRecipeMainIndex[eMainIndex::Load] = "";
	
	gData.nSlotNoMainIndex[eMainIndex::Unload] = gData.nSlotNoMainIndex[eMainIndex::Mark];
	gData.nSlotNoMainIndex[eMainIndex::Mark] = gData.nSlotNoMainIndex[eMainIndex::Btm];
	gData.nSlotNoMainIndex[eMainIndex::Btm] = gData.nSlotNoMainIndex[eMainIndex::None];
	gData.nSlotNoMainIndex[eMainIndex::None] = gData.nSlotNoMainIndex[eMainIndex::Top];
	gData.nSlotNoMainIndex[eMainIndex::Top] = gData.nSlotNoMainIndex[eMainIndex::Clean];
	gData.nSlotNoMainIndex[eMainIndex::Clean] = gData.nSlotNoMainIndex[eMainIndex::Load];
	gData.nSlotNoMainIndex[eMainIndex::Load] = 0;

	gData.nTablePocketMainIndex[eMainIndex::Unload] = gData.nTablePocketMainIndex[eMainIndex::Mark];
	gData.nTablePocketMainIndex[eMainIndex::Mark] = gData.nTablePocketMainIndex[eMainIndex::Btm];
	gData.nTablePocketMainIndex[eMainIndex::Btm] = gData.nTablePocketMainIndex[eMainIndex::None];
	gData.nTablePocketMainIndex[eMainIndex::None] = gData.nTablePocketMainIndex[eMainIndex::Top];
	gData.nTablePocketMainIndex[eMainIndex::Top] = gData.nTablePocketMainIndex[eMainIndex::Clean];
	gData.nTablePocketMainIndex[eMainIndex::Clean] = gData.nTablePocketMainIndex[eMainIndex::Load];
	gData.nTablePocketMainIndex[eMainIndex::Load] = 0;
		
	gData.dDeltaX[eMainIndex::Unload] = gData.dDeltaX[eMainIndex::Mark]; 
	gData.dDeltaX[eMainIndex::Mark] = gData.dDeltaX[eMainIndex::Btm]; 
	gData.dDeltaX[eMainIndex::Btm] = gData.dDeltaX[eMainIndex::None]; 
	gData.dDeltaX[eMainIndex::None] = gData.dDeltaX[eMainIndex::Top]; 
	gData.dDeltaX[eMainIndex::Top] = gData.dDeltaX[eMainIndex::Clean]; 
	gData.dDeltaX[eMainIndex::Clean] = gData.dDeltaX[eMainIndex::Load];
	gData.dDeltaX[eMainIndex::Load] = 0;

	gData.dDeltaY[eMainIndex::Unload] = gData.dDeltaY[eMainIndex::Mark]; 
	gData.dDeltaY[eMainIndex::Mark] =   gData.dDeltaY[eMainIndex::Btm]; 
	gData.dDeltaY[eMainIndex::Btm] =    gData.dDeltaY[eMainIndex::None]; 
	gData.dDeltaY[eMainIndex::None] =   gData.dDeltaY[eMainIndex::Top]; 
	gData.dDeltaY[eMainIndex::Top] =    gData.dDeltaY[eMainIndex::Clean]; 
	gData.dDeltaY[eMainIndex::Clean] =  gData.dDeltaY[eMainIndex::Load];
	gData.dDeltaY[eMainIndex::Load] = 0;

	memmove(gData.nStateMainIndex[eMainIndex::Unload], gData.nStateMainIndex[eMainIndex::Mark], sizeof(int)*ZIG_X*ZIG_Y);
	memmove(gData.nStateMainIndex[eMainIndex::Mark], gData.nStateMainIndex[eMainIndex::Btm], sizeof(int)*ZIG_X*ZIG_Y);
	memmove(gData.nStateMainIndex[eMainIndex::Btm], gData.nStateMainIndex[eMainIndex::None], sizeof(int)*ZIG_X*ZIG_Y);
	memmove(gData.nStateMainIndex[eMainIndex::None], gData.nStateMainIndex[eMainIndex::Top], sizeof(int)*ZIG_X*ZIG_Y);
	memmove(gData.nStateMainIndex[eMainIndex::Top], gData.nStateMainIndex[eMainIndex::Clean], sizeof(int)*ZIG_X*ZIG_Y);
	memmove(gData.nStateMainIndex[eMainIndex::Clean], gData.nStateMainIndex[eMainIndex::Load], sizeof(int)*ZIG_X*ZIG_Y);
	memset(gData.nStateMainIndex[eMainIndex::Load], 0x00, sizeof(int)*ZIG_X*ZIG_Y);

	memset(gData.bIndexDone, 0x00, sizeof(BOOL) * 7);

	int nMNo1 = gData.nMZNoMainIndex[eMainIndex::Clean]-1;
	int nZNo1 = gData.nSlotNoMainIndex[eMainIndex::Clean]-1;

	int nMNo2 = gData.nMZNoMainIndex[eMainIndex::Unload]-1;
	int nZNo2 = gData.nSlotNoMainIndex[eMainIndex::Unload]-1;

	SYSTEMTIME time;
	GetLocalTime(&time);
		
	if (nMNo1 >= 0 && nZNo1 >= 0) 
	{
		gLot.dwStartTimeZig[nMNo1][nZNo1] = GetTickCount();
		gLot.sStartTimeZig[nMNo1][nZNo1].Format("%04d-%02d-%02d %02d:%02d:%02d.%03d", 
			time.wYear, time.wMonth, time.wDay, time.wHour, time.wMinute, time.wSecond, time.wMilliseconds);
	}
		
	if (nMNo2 >= 0 && nZNo2 >= 0) 
	{
		gLot.dwEndTimeZig[nMNo2][nZNo2] = GetTickCount();
		gLot.sEndTimeZig[nMNo2][nZNo2].Format("%04d-%02d-%02d %02d:%02d:%02d.%03d", 
			time.wYear, time.wMonth, time.wDay, time.wHour, time.wMinute, time.wSecond, time.wMilliseconds);

		if(dwIntervalStart != 0 )
		{
			dwIntervalEnd = GetTickCount();
			gLot.dwInterval[nMNo2][nZNo2] = dwIntervalEnd - dwIntervalStart;
			dwIntervalStart = GetTickCount();
		}
		else if(dwIntervalStart == 0)
		{
			dwIntervalStart = GetTickCount();
			gLot.dwInterval[nMNo2][nZNo2] = 0;
		}
	}
}

void CSequenceMain::Init_TopZig()
{
	for(int i = 0; i < gData.nLensCntX; i++)
	{
		for(int j = 0; j < gData.nLensCntY; j++)
		{
			if(gData.nStateMainIndex[eMainIndex::Top][i][j] > 0)
			{
				gData.nStateMainIndex[eMainIndex::Top][i][j] = eLensState::TopReady;
			}
		}
	}	
}



BOOL CSequenceMain::Select_TopScanPos(int &nTopPosX, int &nTopPosY, int nDir)
{
	// Module¸¸ Scan

	nTopPosX = nTopPosY = 0;


	if(nDir == eVDir::fixX)
	{
		for(int i= 0; i < gData.nLensCntX; i++) 
		{
			if (i % 2 == 1)
			{
				for(int j = gData.nLensCntY - 1; j >= 0; j--) 
				{
					if (gData.nStateMainIndex[eMainIndex::Top][i][j] == eLensState::TopReady)  
					{					
						nTopPosY = j + 1;
						nTopPosX = i + 1;					
						break;
					}
				}
			}
			else
			{
				for(int j = 0 ; j < gData.nLensCntY ; j++)
				{
					if (gData.nStateMainIndex[eMainIndex::Top][i][j] == eLensState::TopReady) 
					{					
						nTopPosY = j + 1;
						nTopPosX = i + 1;					
						break;
					}
				}
			}		
			if (nTopPosY > 0) break;
		}

		if (nTopPosX > gData.nLensCntX) return FALSE;
		if (nTopPosY == 0 || nTopPosX == 0) return FALSE;
	}
	else if(nDir == eVDir::fixY)
	{
		for(int i= 0; i < gData.nLensCntY; i++) 
		{
			if (i % 2 == 1)
			{
				for(int j = gData.nLensCntX - 1; j >= 0; j--) 
				{
					if (gData.nStateMainIndex[eMainIndex::Top][j][i] == eLensState::TopReady)  
					{					
						nTopPosY = i + 1;
						nTopPosX = j + 1;					
						break;
					}
				}
			}
			else
			{
				for(int j = 0 ; j < gData.nLensCntX ; j++)
				{
					if (gData.nStateMainIndex[eMainIndex::Top][j][i] == eLensState::TopReady) 
					{					
						nTopPosY = i + 1;
						nTopPosX = j + 1;					
						break;
					}
				}
			}		
			if (nTopPosX > 0) break;
		}

		if (nTopPosY > gData.nLensCntY) return FALSE;
		if (nTopPosY == 0 || nTopPosX == 0) return FALSE;
	}	
	return TRUE;
}


void CSequenceMain::Init_BtmZig()
{	
	for(int i = 0; i < gData.nLensCntX; i++)
	{
		for(int j = 0; j < gData.nLensCntY; j++)
		{
			if(gData.nStateMainIndex[eMainIndex::Btm][i][j] > 0)
			{
				gData.nStateMainIndex[eMainIndex::Btm][i][j] = eLensState::BtmReady;
			}
		}
	}		
}




BOOL CSequenceMain::Select_BtmScanPos(int &nBtmPosX, int &nBtmPosY, int nDir)
{
	// Module¸Scan

	nBtmPosX = nBtmPosY = 0;

	if(nDir == eVDir::fixX)
	{
		for(int i= 0; i < gData.nLensCntX; i++) 
		{
			if (i % 2 == 1)
			{
				for(int j = gData.nLensCntY - 1; j >= 0; j--) 
				{
					if (gData.nStateMainIndex[eMainIndex::Btm][i][j] == eLensState::BtmReady)  
					{
						nBtmPosY = j + 1;
						nBtmPosX = i + 1;
						break;
					}
				}
			}
			else
			{
				for(int j = 0 ; j < gData.nLensCntY ; j++)
				{
					if (gData.nStateMainIndex[eMainIndex::Btm][i][j] == eLensState::BtmReady) 
					{
						nBtmPosY = j + 1;
						nBtmPosX = i + 1;
						break;
					}
				}
			}

			if (nBtmPosY > 0) break;
		}

		if (nBtmPosX > gData.nLensCntX) return FALSE;
		
	}
	else if(nDir == eVDir::fixY)
	{
		for(int i= gData.nLensCntY ; i >= 0; i--) 
		{
			if (i % 2 == 1 )
			{
				for(int j = gData.nLensCntX - 1; j >= 0; j--) 
				{
					if (gData.nStateMainIndex[eMainIndex::Btm][j][i] == eLensState::BtmReady)  
					{
						nBtmPosY = i + 1;
						nBtmPosX = j + 1;
						break;
					}
				}
			}
			else
			{
				for(int j = 0 ; j < gData.nLensCntX ; j++)
				{
					if (gData.nStateMainIndex[eMainIndex::Btm][j][i] == eLensState::BtmReady) 
					{
						nBtmPosY = i + 1;
						nBtmPosX = j + 1;
						break;
					}
				}
			}

			if (nBtmPosX > 0) break;
		}

		if (nBtmPosY > gData.nLensCntY) return FALSE;
	}

	if (nBtmPosY == 0 || nBtmPosX == 0) return FALSE;
	
	return TRUE;
}

void CSequenceMain::Init_MarkZig()
{
	for(int i = 0; i < gData.nLensCntX; i++)
	{
		for(int j = 0; j < gData.nLensCntY; j++)
		{
			if(gData.nStateMainIndex[eMainIndex::Mark][i][j] > 0)
			{
				gData.nStateMainIndex[eMainIndex::Mark][i][j] = eLensState::MarkReady;
			}
		}
	}	
}


BOOL CSequenceMain::Select_MarkScanPos(int &nMarkPosX, int &nMarkPosY, int nDir)
{
	nMarkPosX = nMarkPosY = 0;


	if(nDir == eVDir::fixX)
	{
		for(int i= 0; i < gData.nLensCntX; i++) 
		{
			if (i % 2 == 1)
			{
				for(int j = gData.nLensCntY - 1; j >= 0; j--) 
				{
					if (gData.nStateMainIndex[eMainIndex::Mark][i][j] == eLensState::MarkReady)  
					{					
						nMarkPosY = j + 1;
						nMarkPosX = i + 1;					
						break;
					}
				}
			}
			else
			{
				for(int j = 0 ; j < gData.nLensCntY ; j++)
				{
					if (gData.nStateMainIndex[eMainIndex::Mark][i][j] == eLensState::MarkReady) 
					{					
						nMarkPosY = j + 1;
						nMarkPosX = i + 1;					
						break;
					}
				}
			}		
			if (nMarkPosY > 0) break;
		}

		if (nMarkPosX > gData.nLensCntX) return FALSE;
		if (nMarkPosY == 0 || nMarkPosX == 0) return FALSE;
	}
	else if(nDir == eVDir::fixY)
	{
		for(int i= 0; i < gData.nLensCntY; i++) 
		{
			if (i % 2 == 1)
			{
				for(int j = gData.nLensCntX - 1; j >= 0; j--) 
				{
					if (gData.nStateMainIndex[eMainIndex::Mark][j][i] == eLensState::MarkReady)  
					{					
						nMarkPosY = i + 1;
						nMarkPosX = j + 1;					
						break;
					}
				}
			}
			else
			{
				for(int j = 0 ; j < gData.nLensCntX ; j++)
				{
					if (gData.nStateMainIndex[eMainIndex::Mark][j][i] == eLensState::MarkReady) 
					{					
						nMarkPosY = i + 1;
						nMarkPosX = j + 1;					
						break;
					}
				}
			}		
			if (nMarkPosX > 0) break;
		}

		if (nMarkPosY > gData.nLensCntY) return FALSE;
		if (nMarkPosY == 0 || nMarkPosX == 0) return FALSE;
	}	
	return TRUE;

}


void CSequenceMain::Init_Top2Zig()
{
	for(int i = 0; i < gData.nLensCntX; i++)
	{
		for(int j = 0; j < gData.nLensCntY; j++)
		{
			if(gData.nStateMainIndex[eMainIndex::Top2][i][j] > 0)
			{
				gData.nStateMainIndex[eMainIndex::Top2][i][j] = eLensState::Top2Ready;
			}
		}
	}	
}



BOOL CSequenceMain::Select_Top2ScanPos(int &nTop2PosX, int &nTop2PosY, int nDir)
{
	// Module¸¸ Scan
	nTop2PosX = nTop2PosY = 0;


	if(nDir == eVDir::fixX)
	{
		for(int i= 0; i < gData.nLensCntX; i++) 
		{
			if (i % 2 == 1)
			{
				for(int j = gData.nLensCntY - 1; j >= 0; j--) 
				{
					if (gData.nStateMainIndex[eMainIndex::Top2][i][j] == eLensState::Top2Ready)  
					{					
						nTop2PosY = j + 1;
						nTop2PosX = i + 1;					
						break;
					}
				}
			}
			else
			{
				for(int j = 0 ; j < gData.nLensCntY ; j++)
				{
					if (gData.nStateMainIndex[eMainIndex::Top2][i][j] == eLensState::Top2Ready) 
					{					
						nTop2PosY = j + 1;
						nTop2PosX = i + 1;					
						break;
					}
				}
			}		
			if (nTop2PosY > 0) break;
		}

		if (nTop2PosX > gData.nLensCntX) return FALSE;
		if (nTop2PosY == 0 || nTop2PosX == 0) return FALSE;
	}
	else if(nDir == eVDir::fixY)
	{
		for(int i= 0; i < gData.nLensCntY; i++) 
		{
			if (i % 2 == 1)
			{
				for(int j = gData.nLensCntX - 1; j >= 0; j--) 
				{
					if (gData.nStateMainIndex[eMainIndex::Top2][j][i] == eLensState::Top2Ready)  
					{					
						nTop2PosY = i + 1;
						nTop2PosX = j + 1;					
						break;
					}
				}
			}
			else
			{
				for(int j = 0 ; j < gData.nLensCntX ; j++)
				{
					if (gData.nStateMainIndex[eMainIndex::Top2][j][i] == eLensState::Top2Ready) 
					{					
						nTop2PosY = i + 1;
						nTop2PosX = j + 1;					
						break;
					}
				}
			}		
			if (nTop2PosX > 0) break;
		}

		if (nTop2PosY > gData.nLensCntY) return FALSE;
		if (nTop2PosY == 0 || nTop2PosX == 0) return FALSE;
	}	
	return TRUE;
}




BOOL CSequenceMain::Check_InspectDone(const CString& sZigID, int nMZNo, int nTNo, int nLNo, int& nInfo)
{
	int nMNo = nMZNo - 1;
	int nSlot = nTNo - 1;
	int nLens = nLNo - 1;

	
	CString strLog;

	if(nMNo < 0 || nMNo > 3 || nSlot < 0 || nSlot > 10 || nLens < 0 || nLens > 200) return FALSE;

	if (((gData.byInspectDone[nMNo][nSlot][nLens] >> 7) & 1) == 1) return TRUE;		
	
	BOOL bDone = TRUE;
	
	if (m_pEquipData->bUseTopVision && ((gData.byInspectDone[nMNo][nSlot][nLens] >> (int)eVision::TC) & 1) == 0) bDone = FALSE;	
	if (m_pEquipData->bUseBtmVision  && ((gData.byInspectDone[nMNo][nSlot][nLens] >> (int)eVision::BC) & 1) == 0) bDone = FALSE;
	if (m_pEquipData->bUseTop2Vision && ((gData.byInspectDone[nMNo][nSlot][nLens] >> (int)eVision::T2) & 1) == 0) bDone = FALSE;	

	if (m_pEquipData->bResultTestUse) 
	{
		int nRand = g_objCommon.Get_Random(0, 99);
		int nNg = m_pEquipData->nResultTestNg;

		int nJudge = nRand < nNg ? 2 : 1;
		nInfo = gData.nInspectInfo[nMNo][nSlot][nLens] = nJudge;
		if (nInfo == 9) { nInfo = gData.nInspectInfo[nMNo][nSlot][nLens] = eLensInfo::Good; }
		strLog.Format("ResultTest_Use : %d,%d,%d",nInfo, nSlot+1, nLens+1);
		g_objLogFile.Save_TestLog(strLog);
	} 
	
	DWORD dwTick = GetTickCount();
	DWORD dwTemp =(int)(dwTick - gData.dwInspectWait[nMNo][nSlot][nLens]);
	if (!bDone) 
	{
		if (m_pEquipData->bUseInspectTimeOut && (dwTemp > (m_pEquipData->nInspectTimeOut*1000))) 
		{
			gData.nInspectInfo[nMNo][nSlot][nLens] = eLensInfo::NG;			
			m_strLog.Format("Judge Time Over, SlotNo(%d), LensNo(%d)", nSlot+1, nLens+1);
			g_objLogFile.Save_HandlerLog(m_strLog);						
		}
		else
		{
			return FALSE;
		}
	}		

	nInfo = gData.nInspectInfo[nMNo][nSlot][nLens];
	if(nInfo == eLensInfo::Init) 
	{	
		nInfo = eLensInfo::Good;		
	}

	//Final Inspection Result OverWrite 
	gData.nInfoMainIndex[nMNo][nSlot][nLens] = nInfo;

	gData.byInspectDone[nMNo][nSlot][nLens] |= (1 << 7);
	

	return TRUE;	
}



void CSequenceMain::Init_MZSlot(int nSlotNo, int nX, int nY)
{

}

BOOL CSequenceMain::Check_CtZigInMZ(int nPos)
{
	for(int i = 0; i < 10; i++)
	{
		for(int j = 0;  j < gData.nLensCntX; j++)
		{
			for(int k = 0; k < gData.nLensCntY; k++)
			{
				 if(nPos == eMZ::Load)  if(gData.nStateMZLoad[i][j][k] > 0 )  return TRUE; 
				 if(nPos == eMZ::Ready)  if(gData.nStateMZReady[i][j][k] > 0 )  return TRUE; 
				 if(nPos == eMZ::Unload)  if(gData.nStateMZUnload[i][j][k] > 0 )  return TRUE;
			}
		}		
	}
	return FALSE;
}




int CSequenceMain::Search_ZigSlotNo(int nPos, int nSlot)
{

	for(int j = 0;  j < ZIG_X; j++)
	{
		for(int k = 0; k < ZIG_Y; k++)
		{
			if(nPos == eMZ::Load)  if(gData.nStateMZLoad[nSlot-1][j][k] > 0 )  return nSlot; 
			if(nPos == eMZ::Ready)  if(gData.nStateMZReady[nSlot-1][j][k] > 0 )  return nSlot; 
			if(nPos == eMZ::Unload)  if(gData.nStateMZUnload[nSlot-1][j][k] > 0 )  return nSlot;
		}
	}		

	return -1;
}

BOOL CSequenceMain::Check_TrayAllReturn()
{
	for(int i = 0; i < 10; i++ )
	{
		if(gData.ZigMap[eMZ::Load][i])
		{
			if(Search_ZigSlotNo(eMZ::Unload, i + 1) < 0)
			{
				return FALSE;
			}
		}
		
	}
	return TRUE;
}


int CSequenceMain::Find_UnloadMZNo()
{
	int nMZNo = 0;
	for(int i = 0; i < 10; i++)
	{
		if(gData.nMZNoMZUnload[i] > 0)
		{
			nMZNo = gData.nMZNoMZUnload[i];
			return nMZNo;
		}
	}
	return nMZNo;
}

void CSequenceMain::Init_InspectInfo(int nMZNo, int nTNo, int nLensNo)
{
	gData.nInspectInfo[nMZNo-1][nTNo-1][nLensNo-1] = eLensInfo::Init;
}



void CSequenceMain::Write_LotJudge(int nMZNo, int nTrayNo, int nLensNo, int nInfo)
{
	CString strTemp;
	int nMx = nMZNo - 1;
	int nTx = nTrayNo - 1;
	int nLx = nLensNo - 1;
	if (nMx < 0 || nMx > 10 || nTx < 0 || nTx > 10 || nLx < 0 || nLx > ZIG_X*ZIG_Y || nInfo == 0) {
		strTemp.Format("Exception Write Judge(1) : %d,%d,%d,%d", nMx+1, nTx+1, nLx+1, nInfo);
		g_objLogFile.Save_TestLog(strTemp);
		return;
	}

	char chCode[4];	// 판정코드 (0:AG, 1:B1SP, 2:T1, 3:T2, 4:B2 5:B1AG 6:B13D)
	memcpy(chCode, gData.cJudgeCode[nMx][nTx][nLx], sizeof(char) *4);
	
	for (int i = 0; i < 4; i++) 
	{
		if(i == 0 && m_pEquipData->bUseTopVision && chCode[i] == 0)
		{
			chCode[i] = 0x6E; //  비전 결과가 안오면 공란으로 두지말고 E으로 기록해 달라. (From kjw request)
			strTemp.Format("Exception Write Judge(2) : %d,%d,%d,%d,%d", nMx+1, nTx+1, nLx+1, nInfo, i);
			g_objLogFile.Save_TestLog(strTemp);
		}
		else if(i == 1 && m_pEquipData->bUseBtmVision && chCode[i] == 0)
		{
			chCode[i] = 0x6E; //  비전 결과가 안오면 공란으로 두지말고 E으로 기록해 달라. (From kjw request)
			strTemp.Format("Exception Write Judge(2) : %d,%d,%d,%d,%d", nMx+1, nTx+1, nLx+1, nInfo, i);
			g_objLogFile.Save_TestLog(strTemp);
		}		
		else if(i == 3 && m_pEquipData->bUseTop2Vision && chCode[i] == 0)
		{
			chCode[i] = 0x6E; //  비전 결과가 안오면 공란으로 두지말고 E으로 기록해 달라. (From kjw request)
			strTemp.Format("Exception Write Judge(2) : %d,%d,%d,%d,%d", nMx+1, nTx+1, nLx+1, nInfo, i);
			g_objLogFile.Save_TestLog(strTemp);
		}		
		//else if (chCode[i] == 0) {
		//	chCode[i] = 0x45; //  비전 결과가 안오면 공란으로 두지말고 E으로 기록해 달라. (From kjw request)
		//	strTemp.Format("Exception Write Judge(2) : %d,%d,%d,%d,%d", nMx+1, nTx+1, nLx+1, nInfo, i);
		//	g_objLogFile.Save_TestLog(strTemp);
		//}
	}

	
	CString strResult = (nInfo == 1 ? "Pass" : nInfo == 8 ? "Empty" : "Fail");
	for (int i = 0; i < 4; i++)
	{
		if(chCode[i] == 0x6E) strResult = "Empty";
	}

	int nFlag = 0;
	if(strResult =="Pass") nFlag = 1;
	else				   nFlag = 0;

	int nMarking = 0;
	if(m_pEquipData->bUseMark) nMarking = 1;
	else nMarking = 0;

	//CString strCode;	
	//strCode.Format("%c,%c,%s", chCode[0], chCode[1], gData.sNGCode[nMx][nTx][nLx][eVision::MARKING]);	// 마지막 CODE열 추가, 불량 종류 숫자 표시
	//
	m_strLog.Format("%s,%s,%s,%s,%s,%s,%s,%s,%d,%d,%d,%d,%d,%c,%s,%c,%s,%c,%s,%s,%01d,%s",
					m_pEquipData->sEquipName, MAIN_VERSION, gData.sRecipeMainIndex[eMainIndex::Mark],"",
					gData.sLotIDMainIndex[eMainIndex::Mark],"", gData.sMZIDMainIdex[eMainIndex::Mark], gData.sZigIDMainIndex[eMainIndex::Mark],
					gData.nTablePocketMainIndex[eMainIndex::Mark], nTrayNo, g_objCommon.ConvertToMESNo(nLensNo), nLensNo,
					nMarking, chCode[0], gData.sNGCode[nMx][nTx][nLx][eVision::TC], chCode[1], gData.sNGCode[nMx][nTx][nLx][eVision::BC], chCode[3], gData.sNGCode[nMx][nTx][nLx][eVision::T2], 
					strResult, nFlag, gData.sNGCode[nMx][nTx][nLx][eVision::MARKING]);
	g_objLogFile.Save_LotTime(nMZNo, m_strLog);
}


BOOL CSequenceMain::Get_RecipeData(int nVision, CString sRcp)
{
	m_sVisionModel = sRcp;
	CString sPathSource;
	sPathSource = gsCurrentDir + "\\System\\Model";
	sPathSource += _T("\\");
	sPathSource += m_sVisionModel;
	sPathSource += _T("\\");

	CIniFileCS INI(sPathSource + "EquipData.ini");
	if (!INI.Check_File()) {
		AfxMessageBox("EquipData.ini File Not Found!!!!");
		return FALSE;
	}

	if(nVision == eVision::TC)
	{
		gRcp.dStartZ[nVision]	= INI.Get_Double("TRIGGER",  "TOP_START_Z", 0.00);
		gRcp.nCount[nVision]	= INI.Get_Integer("TRIGGER", "TOP_COUNT",	 0);
		gRcp.dPeriod[nVision]	= INI.Get_Double("TRIGGER",  "TOP_PERIOD",  0.00);
		gRcp.dVelocity[nVision]	= INI.Get_Double("TRIGGER",  "TOP_VEL",	 0.00);
		gRcp.dStartX[nVision]	= INI.Get_Double("TRIGGER",  "TOP_START_X", 0.00);
		gRcp.dStartY[nVision]	= INI.Get_Double("TRIGGER",  "TOP_START_Y", 0.00);

		gRcp.dPitchX[nVision]	= INI.Get_Double("COAT_ZIG",  "PITCH_X", 0.00);
		gRcp.dPitchY[nVision]	= INI.Get_Double("COAT_ZIG",  "PITCH_Y", 0.00);
	}
	else if(nVision == eVision::BC)
	{
		gRcp.dStartZ[nVision]	= INI.Get_Double("TRIGGER",  "BTM_START_Z", 0.00);
		gRcp.nCount[nVision]	= INI.Get_Integer("TRIGGER", "BTM_COUNT",	 0);
		gRcp.dPeriod[nVision]	= INI.Get_Double("TRIGGER",  "BTM_PERIOD",  0.00);
		gRcp.dVelocity[nVision]	= INI.Get_Double("TRIGGER",  "BTM_VEL",	 0.00);
		gRcp.dStartX[nVision]	= INI.Get_Double("TRIGGER",  "BTM_START_X", 0.00);
		gRcp.dStartY[nVision]	= INI.Get_Double("TRIGGER",  "BTM_START_Y", 0.00);

		gRcp.dPitchX[nVision]	= INI.Get_Double("COAT_ZIG",  "PITCH_X", 0.00);
		gRcp.dPitchY[nVision]	= INI.Get_Double("COAT_ZIG",  "PITCH_Y", 0.00);
	}
	else if(nVision == eVision::T2)
	{
		gRcp.dStartZ[nVision]	= INI.Get_Double("TRIGGER",  "TOP2_START_Z", 0.00);
		gRcp.nCount[nVision]	= INI.Get_Integer("TRIGGER", "TOP2_COUNT",	 0);
		gRcp.dPeriod[nVision]	= INI.Get_Double("TRIGGER",  "TOP2_PERIOD",  0.00);
		gRcp.dVelocity[nVision]	= INI.Get_Double("TRIGGER",  "TOP2_VEL",	 0.00);
		gRcp.dStartX[nVision]	= INI.Get_Double("TRIGGER",  "TOP2_START_X", 0.00);
		gRcp.dStartY[nVision]	= INI.Get_Double("TRIGGER",  "TOP2_START_Y", 0.00);

		gRcp.dPitchX[nVision]	= INI.Get_Double("COAT_ZIG",  "PITCH_X", 0.00);
		gRcp.dPitchY[nVision]	= INI.Get_Double("COAT_ZIG",  "PITCH_Y", 0.00);
	}
	return TRUE;
	
}


BOOL CSequenceMain::isInspectDone(int nNo) 
{
	// 원본 큐를 보호하기 위해 복사본 사용
	std::queue<int> tempQueue = m_qLensNoInspectDone;

	while (!tempQueue.empty())
	{
		if (tempQueue.front() == nNo)
		{
			return true;
		}
		tempQueue.pop();
	}
	return false;
}

BOOL CSequenceMain::isROSDone(int nNo) 
{
	// 원본 큐를 보호하기 위해 복사본 사용
	std::queue<int> tempQueue = m_qLensNoROSDone;

	while (!tempQueue.empty())
	{
		if (tempQueue.front() == nNo)
		{
			return true;
		}
		tempQueue.pop();
	}
	return false;
}


BOOL CSequenceMain::Check_ROSDone(int nMzNo, int nTNo, int nLNo, int& nInfo)
{
	if ( nMzNo < 1 || nMzNo > 7 || nTNo < 1 || nTNo > 10) return FALSE;

	if(!m_pEquipData->bUseROS) return FALSE;

	if (!g_objDispatcher.Is_JudgeDone(nMzNo, nTNo, nLNo, nInfo)) return FALSE;
		
	return TRUE;
}




BOOL CSequenceMain::Run_Simulation()
{
#ifdef AJIN_BOARD_USE
	return TRUE;
#endif
	theApp.uSleep(SIM_WAITTIMES);

	
	if(m_nFeederCase == 34)
	{
		m_pDX01->iFeederZigExist = TRUE;
	}

	if(m_nZigPickerCase == 11)
	{
		m_pDX01->iRailZigExist = TRUE;
	}

	if(m_nZigPickerCase == 26)
	{
		m_pDX01->iZigPickerExist = TRUE;
	}

	if(m_nZigPickerCase == 31)
	{
		m_pDX01->iZigPickerExist = FALSE;
	}

	if(m_nFeederCase == 36)
	{
		m_pDX01->iFeederZigExist = TRUE;
	}

	if(m_nFeederCase == 38)
	{
		m_pDX01->iFeederZigExist = FALSE;
	}

	return TRUE;
}


