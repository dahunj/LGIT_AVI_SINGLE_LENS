// CME8000Dlg.cpp : 구현 파일
//
#include "stdafx.h"
#include "SingleLens.h"
#include "SingleLensDlg.h"
#include "afxdialogex.h"

#include "SplashDlg.h"

#include "LogFile.h"
#include "AJinAXL.h"
#include "DataManager.h"
#include "Common.h"

#include "OperatorDlg.h"
#include "InitialDlg.h"
#include "WorkDlg.h"
#include "ManualDlg.h"
#include "SetupDlg.h"
#include "ProhibitDlg.h"
#include "MonitorDlg.h"
#include "ErrorDlg.h"
#include "AlarmDlg.h"
#include "VersionDlg.h"

#include "MesAgent.h"
#include "Dispatcher.h"
#include "Inspector.h"
#include "BarcodeLot_Cognex.h"
#include "NoWorkDlg.h"


#include "SequenceInit.h"
#include "SequenceMain.h"

#include "FifoTaskProcessor.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#endif

// CSingleLensDlg 대화 상자

CSingleLensDlg::CSingleLensDlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(CSingleLensDlg::IDD, pParent)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CSingleLensDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_IMG_LG_LOGO, m_imgLgLogo);
	DDX_Control(pDX, IDC_PIC_MAIN_LOGO, m_picMainLogo);
	DDX_Control(pDX, IDC_STC_MAIN_EQUIP, m_stcMainEquip);
	DDX_Control(pDX, IDC_STC_MAIN_MODE, m_stcMainMode);
	DDX_Control(pDX, IDC_STC_MAIN_OP_ENG, m_stcMainOpEng);
	DDX_Control(pDX, IDC_STC_MAIN_DATE, m_stcMainDate);
	DDX_Control(pDX, IDC_STC_MAIN_TIME, m_stcMainTime);
	DDX_Control(pDX, IDC_STC_MAIN_VER, m_stcMainVer);
	for (int i = 0; i < 3; i++) DDX_Control(pDX, IDC_STC_MAIN_TOWER_0 + i, m_stcMainTower[i]);
	DDX_Control(pDX, IDC_PIC_MODE_BACK, m_picModeBack);
	DDX_Control(pDX, IDC_BTN_MAIN_OPERATOR, m_btnMainOperator);
	DDX_Control(pDX, IDC_RDO_MAIN_PARAM, m_rdoMainParm);
	DDX_Control(pDX, IDC_RDO_MAIN_WORK, m_rdoMainWork);
	DDX_Control(pDX, IDC_RDO_MAIN_MANUAL, m_rdoMainManual);
	DDX_Control(pDX, IDC_RDO_MAIN_SETUP, m_rdoMainSetup);
	DDX_Control(pDX, IDC_RDO_MAIN_PROHIBIT, m_rdoMainProhibit);
	DDX_Control(pDX, IDC_BTN_MAIN_MONITOR, m_btnMainMonitor);
	DDX_Control(pDX, IDC_BTN_MAIN_EXIT, m_btnMainExit);
	DDX_Control(pDX, IDC_BTN_MAIN_IO, m_btnMainIO);
	DDX_Control(pDX, IDC_BTN_MAIN_ALARM, m_btnMainAlarm);
	DDX_Control(pDX, IDC_STC_DOOR_LOCK, m_stcDoorLock);
}

BEGIN_MESSAGE_MAP(CSingleLensDlg, CDialogEx)
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_WM_DESTROY()
	ON_WM_SHOWWINDOW()
	ON_WM_TIMER()
	ON_BN_CLICKED(IDC_BTN_MAIN_OPERATOR, &CSingleLensDlg::OnBnClickedBtnMainOperator)
	ON_BN_CLICKED(IDC_RDO_MAIN_PARAM, &CSingleLensDlg::OnBnClickedRdoMainParam)
	ON_BN_CLICKED(IDC_RDO_MAIN_WORK, &CSingleLensDlg::OnBnClickedRdoMainWork)
	ON_BN_CLICKED(IDC_RDO_MAIN_MANUAL, &CSingleLensDlg::OnBnClickedRdoMainManual)
	ON_BN_CLICKED(IDC_RDO_MAIN_SETUP, &CSingleLensDlg::OnBnClickedRdoMainSetup)
	ON_BN_CLICKED(IDC_RDO_MAIN_PROHIBIT, &CSingleLensDlg::OnBnClickedRdoMainProhibit)
	ON_BN_CLICKED(IDC_BTN_MAIN_MONITOR, &CSingleLensDlg::OnBnClickedBtnMainMonitor)
	ON_BN_CLICKED(IDC_BTN_MAIN_IO, &CSingleLensDlg::OnBnClickedBtnMainIO)
	ON_BN_CLICKED(IDC_BTN_MAIN_ALARM, &CSingleLensDlg::OnBnClickedBtnMainAlarm)
	ON_BN_CLICKED(IDC_BTN_MAIN_EXIT, &CSingleLensDlg::OnBnClickedBtnMainExit)
	ON_STN_CLICKED(IDC_STC_MAIN_VER, &CSingleLensDlg::OnStnClickedStcMainVer)
	ON_STN_DBLCLK(IDC_STC_MAIN_EQUIP, &CSingleLensDlg::OnDblclkStcMainEquip)
END_MESSAGE_MAP()

// CSingleLensDlg 메시지 처리기

void CSingleLensDlg::Initial_Controls() 
{
	m_bmpLgLogo.LoadBitmap(IDB_LGINNOTEK_LOGO);
	m_imgLgLogo.SetBitmap(m_bmpLgLogo);
	m_imgLgLogo.SetWindowPos(this, 5, 8, 315, 60, SWP_NOZORDER);

	m_picMainLogo.Init_Ctrl(COLOR_DEFAULT, RGB(0xFF, 0xFF, 0xFF));
	m_stcMainEquip.Init_Ctrl("Segoe UI", 14, TRUE, RGB(0x00, 0x00, 0x00), RGB(0xE6, 0xE6, 0xE6));
	m_stcMainMode.Init_Ctrl("Segoe UI", 14, TRUE, RGB(0x00, 0x00, 0x00), RGB(0xE6, 0xE6, 0xE6));
	m_stcMainOpEng.Init_Ctrl("Segoe UI", 14, TRUE, RGB(0x00, 0x00, 0x00), RGB(0xE6, 0xE6, 0xE6));
	m_stcMainDate.Init_Ctrl("Segoe UI", 14, TRUE, RGB(0x00, 0x00, 0x00), RGB(0xE6, 0xE6, 0xE6));
	m_stcMainTime.Init_Ctrl("Segoe UI", 14, TRUE, RGB(0x00, 0x00, 0x00), RGB(0xE6, 0xE6, 0xE6));
	m_stcMainVer.Init_Ctrl("Segoe UI", 14, TRUE, RGB(0x00, 0x00, 0x00), RGB(0xE6, 0xE6, 0xE6));

	m_stcDoorLock.Init_Ctrl("Segoe UI", 12, TRUE, RGB(0x00, 0x00, 0x00), RGB(0xE6, 0xE6, 0xE6));
	for (int i = 0; i < 3; i++) m_stcMainTower[i].Init_Ctrl("Segoe UI", 14, TRUE, COLOR_DEFAULT, RGB(0xFF, 0xFF, 0xFF));

#ifdef DRY_RUN_TEST
	m_stcMainEquip.Init_Ctrl("Segoe UI", 14, TRUE, RGB(0xFF, 0xFF, 0xFF), RGB(0xFF, 0x00, 0x00));
#endif
	m_picModeBack.Init_Ctrl(COLOR_DEFAULT, COLOR_DEFAULT);
	m_btnMainOperator.Init_Ctrl("Segoe UI", 14, TRUE, COLOR_DEFAULT, COLOR_DEFAULT, 0, 0);
	m_rdoMainParm.Init_Ctrl("Segoe UI", 14, TRUE, COLOR_DEFAULT, COLOR_DEFAULT, 0, 0);
	m_rdoMainWork.Init_Ctrl("Segoe UI", 14, TRUE, COLOR_DEFAULT, COLOR_DEFAULT, 0, 0);
	m_rdoMainManual.Init_Ctrl("Segoe UI", 14, TRUE, COLOR_DEFAULT, COLOR_DEFAULT, 0, 0);
	m_rdoMainSetup.Init_Ctrl("Segoe UI", 14, TRUE, COLOR_DEFAULT, COLOR_DEFAULT, 0, 0);
	m_rdoMainProhibit.Init_Ctrl("Segoe UI", 14, TRUE, COLOR_DEFAULT, COLOR_DEFAULT, 0, 0);
	m_btnMainMonitor.Init_Ctrl("Segoe UI", 14, TRUE, COLOR_DEFAULT, COLOR_DEFAULT, 0, 0);
	m_btnMainIO.Init_Ctrl("Segoe UI", 14, TRUE, COLOR_DEFAULT, COLOR_DEFAULT, 0, 0);
	m_btnMainAlarm.Init_Ctrl("Segoe UI", 14, TRUE, COLOR_DEFAULT, COLOR_DEFAULT, 0, 0);
	m_btnMainExit.Init_Ctrl("Segoe UI", 14, TRUE, COLOR_DEFAULT, COLOR_DEFAULT, 0, 0);

}

BOOL CSingleLensDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// 이 대화 상자의 아이콘을 설정합니다. 응용 프로그램의 주 창이 대화 상자가 아닐 경우에는
	//  프레임워크가 이 작업을 자동으로 수행합니다.
	SetIcon(m_hIcon, TRUE);			// 큰 아이콘을 설정합니다.
	SetIcon(m_hIcon, FALSE);		// 작은 아이콘을 설정합니다.

	// TODO: 여기에 추가 초기화 작업을 추가합니다.
	SetWindowText("SingleLens_Handler");

	Initial_Controls();

	m_bInsideLight = FALSE;
	m_bTowerOn = FALSE;
	m_bBuzzerOn = FALSE;

	m_bScreenOff = FALSE;
	m_dwScreenTime = m_dwNoWorkTime = GetTickCount();

	g_objCommon.Create(NULL, NULL, WS_CHILD, CRect(0,0,0,0), this, 0);
	g_objInspector.Create(NULL, NULL, WS_CHILD, CRect(0,0,0,0), this, 0);
	
	g_dlgOperator.Create(COperatorDlg::IDD, this);
	g_dlgInitial.Create(CInitialDlg::IDD, this);
	g_dlgWork.Create(CWorkDlg::IDD, this);
	g_dlgManual.Create(CManualDlg::IDD, this);
	g_dlgSetup.Create(CSetupDlg::IDD, this);
	g_dlgProhibit.Create(CProhibitDlg::IDD, this);
	g_dlgMonitor.Create(CMonitorDlg::IDD, this);
	g_dlgError.Create(CErrorDlg::IDD, this);
	g_dlgAlarm.Create(CAlarmDlg::IDD, this);
	g_dlgVersion.Create(CVersionDlg::IDD, this);
	g_objMesAgent.Create(NULL, NULL, WS_CHILD, CRect(0,0,0,0), this, 0);
	g_dlgNoWork.Create(CNoWorkDlg::IDD, this);
	g_objDispatcher.Create(NULL, NULL, WS_CHILD, CRect(0,0,0,0), this, 0);

	g_objBarcodeLot_Cognex.Create(NULL, NULL, WS_CHILD, CRect(0,0,0,0), this, 0);

	m_toast.Create(IDD_TOASTMSG_DLG, this);
	m_toast.SetColors(RGB(20,20,120), RGB(255,220,120), RGB(120,120,120));

	CString strLog;
	strLog.Format("[Main Dialog] Program Begin [%s]", MAIN_VERSION);
	g_objLogFile.Save_HandlerLog(strLog);

	SetTimer(TIMER_DATE_TIME, 500, NULL);
	SetTimer(TIMER_DOOR_LOCK, 1000, NULL);
	
	gData.nSpeedOption = SpeedMode::Slow;
	if(gData.nSpeedOption == SpeedMode::Slow)
	{
		gData.nLTime[eLT::Motion] = 15000;
		gData.nLTime[eLT::Scan] = 30000;
		gData.nLTime[eLT::CV] = 30000;
		gData.nLTime[eLT::Wait] = 60000;
	}
	else if(gData.nSpeedOption == SpeedMode::Fast)
	{
		gData.nLTime[eLT::Motion] = 10000;
		gData.nLTime[eLT::Scan] = 30000;
		gData.nLTime[eLT::Wait] = 45000;
		gData.nLTime[eLT::CV] = 30000;

	}
	else if(gData.nSpeedOption == SpeedMode::Normal)
	{
		gData.nLTime[eLT::Motion] = 10000;
		gData.nLTime[eLT::Scan] = 30000;
		gData.nLTime[eLT::Wait] = 60000;
		gData.nLTime[eLT::CV] = 30000;
	}
	
	m_rdoMainParm.ShowWindow(SW_HIDE);
	m_btnMainAlarm.ShowWindow(SW_HIDE);

	m_bLampOnLdOpen = FALSE;
	m_bLampOnLdRun = FALSE;
	m_bLampOnUldOpen = FALSE;
	m_bLampOnUldRun = FALSE;
	return TRUE;  // 포커스를 컨트롤에 설정하지 않으면 TRUE를 반환합니다.
}

// 대화 상자에 최소화 단추를 추가할 경우 아이콘을 그리려면
//  아래 코드가 필요합니다. 문서/뷰 모델을 사용하는 MFC 응용 프로그램의 경우에는
//  프레임워크에서 이 작업을 자동으로 수행합니다.

void CSingleLensDlg::OnPaint()
{
	if (IsIconic())
	{
		CPaintDC dc(this); // 그리기를 위한 디바이스 컨텍스트입니다.

		SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

		// 클라이언트 사각형에서 아이콘을 가운데에 맞춥니다.
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// 아이콘을 그립니다.
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDialogEx::OnPaint();
	}
}

// 사용자가 최소화된 창을 끄는 동안에 커서가 표시되도록 시스템에서
//  이 함수를 호출합니다.
HCURSOR CSingleLensDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}

BOOL CSingleLensDlg::PreTranslateMessage(MSG* pMsg)
{
	switch (pMsg->message)
	{
	case WM_KEYDOWN:
	case WM_KEYUP:
	case WM_SYSKEYDOWN:
	case WM_SYSKEYUP:
		gData.dwTouched = GetTickCount();
		break;
	case WM_LBUTTONDOWN:
	case WM_LBUTTONUP:
	case WM_RBUTTONDOWN:
	case WM_RBUTTONUP:
	case WM_MBUTTONDOWN:
	case WM_MBUTTONUP:
	case WM_MOUSEMOVE:
	case WM_MOUSEWHEEL:	
		gData.dwTouched = GetTickCount();
		break;
	}

	if (pMsg->message == WM_KEYDOWN && (pMsg->wParam == VK_RETURN || pMsg->wParam == VK_ESCAPE))
		return TRUE;


	return CDialogEx::PreTranslateMessage(pMsg);
}





void CSingleLensDlg::OnDestroy()
{
	CDialogEx::OnDestroy();

	g_objDispatcher.Set_StatusUpdate(0);	// 0:Stop, 1:Run, 2:Error
	
	g_dlgVersion.DestroyWindow();
	g_dlgAlarm.DestroyWindow();
	g_dlgError.DestroyWindow();
	g_dlgMonitor.DestroyWindow();
	g_dlgProhibit.DestroyWindow();
	g_dlgSetup.DestroyWindow();
	g_dlgManual.DestroyWindow();
	g_dlgWork.DestroyWindow();
	g_dlgInitial.DestroyWindow();
	g_dlgOperator.DestroyWindow();
	g_objMesAgent.DestroyWindow();
	g_objInspector.DestroyWindow();
	g_objBarcodeLot_Cognex.DestroyWindow();
	
	g_objCommon.DestroyWindow();
	g_dlgNoWork.DestroyWindow();
	g_objDispatcher.DestroyWindow();
	
		
}

void CSingleLensDlg::OnShowWindow(BOOL bShow, UINT nStatus)
{
	CDialogEx::OnShowWindow(bShow, nStatus);

	if (!bShow) return;

	Global_Initial();

	CSplashDlg dlgSplash;
	dlgSplash.Create(IDD_SPLASH_DLG, NULL);
	dlgSplash.ShowWindow(SW_SHOW);
	
	char myCom[256];
	gethostname(myCom, sizeof(myCom));
	gData.sComName.Format("%s", myCom);

	g_objLogFile.Save_Interlock(0);

	g_objDataManager.Read_EquipData();
	g_objDataManager.Read_MoveData();
	g_objDataManager.Read_RosData();	

	EQUIP_DATA *pEquipData = g_objDataManager.Get_pEquipData();
	CIniFileCS INI(gsCurrentDir + "\\System\\EquipData.ini");
	if (INI.Check_File())
	{
		
	}
	else 
	{
		AfxMessageBox("EquipData.ini File Not Found!!!");
	}

	if (!g_objAJinAXL.Initialize()) { Exit_System(EXIT_SYSTEM_AJIN); return; }

	g_objInspector.Initialize();
	g_objMesAgent.Initialize();
	g_objDispatcher.Initialize();
		
	CString strVersion;
	strVersion.Format("%s", MAIN_VERSION);
	m_stcMainVer.SetWindowText(strVersion);
	m_stcMainEquip.SetWindowText(pEquipData->sEquipName);

	/*if (gData.bDryRunTest) {
		m_stcMainEquip.Set_Color(RGB(0xFF, 0xFF, 0xFF), RGB(0xFF, 0x00, 0x00));
	} else {
		m_stcMainEquip.Set_Color(RGB(0x00, 0x00, 0x00), RGB(0xE6, 0xE6, 0xE6));
	}*/

	//g_objInspector.Set_StatusUpdate(0);
	//g_objInspector.Set_LightOff();

	g_objDispatcher.Set_StatusUpdate(0);	// 0:Stop, 1:Run, 2:Error

	if (!g_objBarcodeLot_Cognex.Initialize()) {
		g_objCommon.Show_MsgBox(1, "Fail to barcode(Cognex) initialization.");
	}
	theApp.uSleep(3000);

	dlgSplash.DestroyWindow();

	Set_CurrentMode(MODE_INITIAL);
	Set_CurrentState(STATE_NONE);		

	m_dwEquipProcTime = GetTickCount();
	Set_LotErrorLog("PROGRAM BEGIN", 900, "Program Begin");
	g_dlgWork.MachineStopLog("PROGRAM_BEGIN");
}

void CSingleLensDlg::OnTimer(UINT_PTR nIDEvent)
{
	switch (nIDEvent) {
	case TIMER_DATE_TIME:
		Display_DateTime();
		Set_InsideLight();
		Set_NoWork();
		//Set_MarkerTimeout();
		Set_OperMode();
		Set_ToastMsg();
		break;
	case TIMER_TOWER_FLKR:
		Set_TowerFlicker(TRUE);
		break;
	case TIMER_BUZZER_FLKR:
		Set_BuzzerFlicker(TRUE);
		break;
	
	case TIMER_DOOR_LOCK:
		Set_DoorLock();
		break;
	}

	CDialogEx::OnTimer(nIDEvent);
}

void CSingleLensDlg::OnBnClickedBtnMainOperator()
{
	int nMode = theApp.Get_MainMode();
	if (nMode == MODE_OPERATOR) 
	{
		if (gData.nUserLevel < (int)eUserLevel::Enginneer) 
		{
			CString strKey;
			if (g_objCommon.Show_KeyPad(strKey) != IDOK) return;
			User_Login(strKey);

		}
		else
		{
			if (g_objCommon.Show_MsgBox(2, "Do you want to User Log Out?\n로그아웃 하시겠습니까?") != IDOK) return;

			CString strLog;
			strLog.Format("[OP Mode] Engineer Mode Exit");
			g_objLogFile.Save_HandlerLog(strLog);

			gData.nUserLevel = eUserLevel::None;
			gData.sUserName = "";
			gData.sOperID = "";

			m_btnMainOperator.SetWindowText("Operator");
			m_stcMainOpEng.SetWindowText("Operator Mode");
			if (g_dlgOperator.IsWindowVisible()) g_dlgOperator.m_stcOperOperId.SetWindowText("");

			Visible_ModeButton();
			g_dlgOperator.Visible_OpModeButton();

			Set_CurrentMode(MODE_OPERATOR);
		}
	}
	else Set_CurrentMode(MODE_OPERATOR);
}

void CSingleLensDlg::OnBnClickedRdoMainParam()
{
#ifdef DRY_RUN_TEST
	g_dlgSetup.Set_LoginUser(2);	// SI
	Set_CurrentMode(MODE_SETUP);
#else
	int nUser = 0;
	if (g_objCommon.Show_Password(nUser) == IDOK) {
		theApp.bParamMode = TRUE;	
		Set_CurrentMode(MODE_PARAM);

	} else {
		int nMode = theApp.Get_MainMode();
		if (nMode == MODE_WORK) m_rdoMainWork.SetCheck(TRUE);
		if (nMode == MODE_MANUAL) m_rdoMainManual.SetCheck(TRUE);
		if (nMode == MODE_SETUP) m_rdoMainSetup.SetCheck(TRUE);
		if (nMode == MODE_PROHIBIT) m_rdoMainProhibit.SetCheck(TRUE);
		if (nMode == MODE_PARAM) m_rdoMainParm.SetCheck(TRUE);
	}
#endif
}

void CSingleLensDlg::OnBnClickedRdoMainWork()
{
	Set_CurrentMode(MODE_WORK);
}

void CSingleLensDlg::OnBnClickedRdoMainManual()
{
	Set_CurrentMode(MODE_MANUAL);
	gData.nTowerState = 7;
	Set_CurrentState(gData.nTowerState);

}

void CSingleLensDlg::OnBnClickedRdoMainSetup()
{
	Set_CurrentMode(MODE_SETUP);
}

void CSingleLensDlg::OnBnClickedRdoMainProhibit()
{
	Set_CurrentMode(MODE_PROHIBIT);
}

void CSingleLensDlg::OnBnClickedBtnMainMonitor()
{
	theApp.bIoMode = FALSE;
	theApp.bAlarmMode = TRUE;
	if (g_dlgMonitor.IsWindowVisible()) g_dlgMonitor.ShowWindow(SW_HIDE);
	else g_dlgMonitor.ShowWindow(SW_SHOW);	
}

void CSingleLensDlg::OnBnClickedBtnMainIO()
{
	theApp.bIoMode = TRUE;
	theApp.bAlarmMode = FALSE;
	if (g_dlgMonitor.IsWindowVisible()) g_dlgMonitor.ShowWindow(SW_HIDE);
	g_dlgMonitor.ShowWindow(SW_SHOW);	
}

void CSingleLensDlg::OnBnClickedBtnMainAlarm()
{
	theApp.bIoMode = FALSE;
	theApp.bAlarmMode = TRUE;
	if (g_dlgMonitor.IsWindowVisible()) g_dlgMonitor.ShowWindow(SW_HIDE);
	g_dlgMonitor.ShowWindow(SW_SHOW);	
}

void CSingleLensDlg::OnBnClickedBtnMainExit()
{
	if (g_objCommon.Show_MsgBox(2, "Do you want to exit the program?") != IDOK) return;
	Exit_System(EXIT_SYSTEM_NONE);
}

void CSingleLensDlg::OnStnClickedStcMainVer()
{
	if (g_dlgVersion.IsWindowVisible()) {
		g_dlgVersion.ShowWindow(FALSE);

	} else {
		int nMode = theApp.Get_MainMode();
		int nState = theApp.Get_MainState();
		if (nMode != MODE_WORK) return;
		if (nState != STATE_NONE && nState != STATE_STOP) return;
		g_dlgVersion.ShowWindow(TRUE);
	}
}

void CSingleLensDlg::OnDblclkStcMainEquip()
{
	CWnd *pDeskTopWnd = GetDesktopWindow();
	if (!pDeskTopWnd) return;
	CWindowDC DeskTopDC(pDeskTopWnd);

	CImage imgScreen;
	int nX = GetSystemMetrics(SM_CXSCREEN);
	int nY = GetSystemMetrics(SM_CYSCREEN);
	if (!imgScreen.Create(nX, nY, 32)) return;

	SYSTEMTIME time;
	GetLocalTime(&time);

	CString strLog, strMsg, strFile, strPath = "D:\\Screen";
	g_objLogFile.Create_Folder(strPath);
	strFile.Format("%s\\%04d%02d%02d_%02d%02d%02d.png", strPath, time.wYear, time.wMonth, time.wDay, time.wHour, time.wMinute, time.wSecond);

	HDC hDC = imgScreen.GetDC();
	BitBlt(hDC, 0, 0, nX, nY, DeskTopDC, 0, 0, SRCCOPY);

	imgScreen.Save(strFile, Gdiplus::ImageFormatPNG);
	imgScreen.ReleaseDC();

	strLog.Format("%s Screen Capture Completed.", strFile);
	g_objLogFile.Save_HandlerLog(strLog);

	strMsg.Format("%s\n\nScreen Capture Completed.", strFile);
	g_objCommon.Show_MsgBox(1, strMsg);
}

/////////////////////////////////////////////////////////////////////////////
// User Functions

void CSingleLensDlg::Hide_ModeWindows(int nMode, int nPreMode)
{
	m_rdoMainParm.Set_Color(RGB(0x00, 0x00, 0x00), COLOR_DEFAULT);
	m_rdoMainWork.Set_Color(RGB(0x00, 0x00, 0x00), COLOR_DEFAULT);
	m_rdoMainManual.Set_Color(RGB(0x00, 0x00, 0x00), COLOR_DEFAULT);
	m_rdoMainSetup.Set_Color(RGB(0x00, 0x00, 0x00), COLOR_DEFAULT);
	m_rdoMainProhibit.Set_Color(RGB(0x00, 0x00, 0x00), COLOR_DEFAULT);

	int nShow = (nMode == MODE_OPERATOR ? SW_HIDE : SW_SHOW);
	if (nShow == SW_SHOW) nShow = (nMode == MODE_INITIAL ? SW_HIDE : SW_SHOW);

	
	m_rdoMainWork.ShowWindow(nShow);
	m_rdoMainManual.ShowWindow(nShow);
	m_rdoMainSetup.ShowWindow(nShow);
	m_rdoMainProhibit.ShowWindow(nShow);
	m_btnMainMonitor.ShowWindow(nShow);
	m_btnMainIO.ShowWindow(nShow);
	
	
	if (nMode == MODE_OPERATOR) m_btnMainExit.ShowWindow(FALSE);
	else						m_btnMainExit.ShowWindow(TRUE);

	if (nPreMode == MODE_OPERATOR) g_dlgOperator.ShowWindow(SW_HIDE);
	if (nPreMode == MODE_INITIAL) g_dlgInitial.ShowWindow(SW_HIDE);
	if (nPreMode == MODE_PARAM) g_dlgSetup.ShowWindow(SW_HIDE);
	if (nPreMode == MODE_WORK) g_dlgWork.ShowWindow(SW_HIDE);
	if (nPreMode == MODE_MANUAL) g_dlgManual.ShowWindow(SW_HIDE);
	if (nPreMode == MODE_SETUP) g_dlgSetup.ShowWindow(SW_HIDE);
	if (nPreMode == MODE_PROHIBIT) g_dlgProhibit.ShowWindow(SW_HIDE);
}

///////////////////////////////////////////////////////////////////////////////

void CSingleLensDlg::Set_CurrentMode(int nMode)
{
	int nUser = 0;
	int nPreMode = theApp.Get_MainMode();

	//Safety Switch 조작 시점 갱신 
	gData.dwTouched = GetTickCount();

	gData.nTowerState = 0;

	if (nMode == nPreMode) return;

	if (nPreMode == MODE_OPERATOR) m_btnMainOperator.SetWindowText("OPERATOR");

	if (nPreMode == MODE_PROHIBIT) 
	{
		if (g_objCommon.Show_Password(gData.nUserLevel) != IDOK)
		{
			m_rdoMainProhibit.SetCheck(TRUE); return;
		} 
	}

	Hide_ModeWindows(nMode, nPreMode);

	if (nMode == MODE_OPERATOR) {
		g_dlgOperator.ShowWindow(SW_SHOW);
		CString strTemp;
		strTemp = (gData.nUserLevel < eUserLevel::Enginneer) ? "ENGINEER" : "OPERATOR";
		m_btnMainOperator.SetWindowText(strTemp);
		m_stcMainMode.SetWindowText("Operator");
		g_objLogFile.Save_HandlerLog("[Main Dialog] Operator Mode start");

	} else if (nMode == MODE_INITIAL) {
		g_dlgInitial.ShowWindow(SW_SHOW);
		m_stcMainMode.SetWindowText("Initial");
		m_stcMainOpEng.SetWindowText("Operator Mode");
		g_objLogFile.Save_HandlerLog("[Main Dialog] Initial Mode start");

	} else if (nMode == MODE_WORK) {
		g_dlgWork.ShowWindow(SW_SHOW);
		m_stcMainMode.SetWindowText("Work");
		m_rdoMainWork.Set_Color(RGB(0xFF, 0x00, 0x00), COLOR_DEFAULT);
		if (!m_rdoMainWork.GetCheck()) m_rdoMainWork.SetCheck(TRUE);
		g_objLogFile.Save_HandlerLog("[Main Dialog] Work Mode start");

	} else if (nMode == MODE_MANUAL) {
		g_dlgManual.ShowWindow(SW_SHOW);
		m_stcMainMode.SetWindowText("Manual");
		m_rdoMainManual.Set_Color(RGB(0xFF, 0x00, 0x00), COLOR_DEFAULT);
		if (!m_rdoMainManual.GetCheck()) m_rdoMainManual.SetCheck(TRUE);
		g_objLogFile.Save_HandlerLog("[Main Dialog] Manual Mode start");

	} else if (nMode == MODE_SETUP) {
		g_dlgSetup.ShowWindow(SW_SHOW);
		m_stcMainMode.SetWindowText("Setup");
		m_rdoMainSetup.Set_Color(RGB(0xFF, 0x00, 0x00), COLOR_DEFAULT);
		if (!m_rdoMainSetup.GetCheck()) m_rdoMainSetup.SetCheck(TRUE);
		g_objLogFile.Save_HandlerLog("[Main Dialog] Setup Mode start");

	} else if (nMode == MODE_PROHIBIT) {
		g_dlgProhibit.ShowWindow(SW_SHOW);
		m_stcMainMode.SetWindowText("Prohibit");
		m_rdoMainProhibit.Set_Color(RGB(0xFF, 0x00, 0x00), COLOR_DEFAULT);
		if (!m_rdoMainProhibit.GetCheck()) m_rdoMainProhibit.SetCheck(TRUE);
		g_objLogFile.Save_HandlerLog("[Main Dialog] Prohibit Start");
	}

	theApp.Set_MainMode(nMode);
}

void CSingleLensDlg::Set_CurrentState(int nState)
{
	KillTimer(TIMER_TOWER_FLKR);
	KillTimer(TIMER_BUZZER_FLKR);
	//	KillTimer(TIMER_LAMP_FLKR);

	EQUIP_DATA *pEquipData = g_objDataManager.Get_pEquipData();
	DY_DATA_03 *pDY03 = g_objAJinAXL.Get_pDY03();

	// Start, Stop, Reset SW
	switch (nState) {
	case STATE_NONE:
		gData.nTowerState = 0;
		pDY03->oStartLamp1 = pDY03->oStartLamp2 = FALSE;
		pDY03->oStopLamp1  = pDY03->oStopLamp2 = FALSE;
		pDY03->oResetLamp1 = pDY03->oResetLamp2 = FALSE;
		break;
	case STATE_INIT:
		gData.nTowerState = 0;
		pDY03->oStartLamp1 = pDY03->oStartLamp2 = TRUE;
		pDY03->oStopLamp1  = pDY03->oStopLamp2 = TRUE;
		pDY03->oResetLamp1 = pDY03->oResetLamp2 = FALSE;
		break;
	case STATE_RUN:
		gData.nTowerState = 0;
		pDY03->oStartLamp1 = pDY03->oStartLamp2 = TRUE;
		pDY03->oStopLamp1  = pDY03->oStopLamp2 = FALSE;
		pDY03->oResetLamp1 = pDY03->oResetLamp2 = FALSE;
		break;
	case STATE_STOP:
		gData.nTowerState = 0;
		pDY03->oStartLamp1 = pDY03->oStartLamp2 = FALSE;
		pDY03->oStopLamp1  = pDY03->oStopLamp2 = TRUE;
		pDY03->oResetLamp1 = pDY03->oResetLamp2 = FALSE;
		break;
	case STATE_ALARM:
	case STATE_ERROR:
	case STATE_LOTEND:
		gData.nTowerState = 0;
		pDY03->oStartLamp1 = pDY03->oStartLamp2 = FALSE;
		pDY03->oStopLamp1  = pDY03->oStopLamp2 = FALSE;
		pDY03->oResetLamp1 = pDY03->oResetLamp2 = TRUE;
		break;
	}
	g_objAJinAXL.Write_Output(3);
	Set_LotStateTime();
	// Tower
	if(gData.nTowerState == 8) // In Out 
	{
		
		m_bTowerOn = TRUE;
		pDY03->oTowerGreen = TRUE;
		pDY03->oTowerYellow = TRUE;
		pDY03->oTowerRed = FALSE;
	}
	else if(gData.nTowerState == 7) // Manual 
	{		
		m_bTowerOn = TRUE;
		pDY03->oTowerGreen = FALSE;
		pDY03->oTowerYellow = TRUE;
		pDY03->oTowerRed = FALSE;
	}
	else
	{
		m_bTowerOn = TRUE;
		pDY03->oTowerGreen = pEquipData->bTower[nState][0];
		pDY03->oTowerYellow = pEquipData->bTower[nState][1];
		pDY03->oTowerRed = pEquipData->bTower[nState][2];
	}
	

	// Tower Flicker
	if (pEquipData->bTower[nState][3]) SetTimer(TIMER_TOWER_FLKR, 500, NULL);

	// Buzzer
	if (nState == STATE_ALARM || nState == STATE_ERROR ||
		nState == STATE_LOTEND ) {
			m_bBuzzerOn = TRUE;
#ifndef DRY_RUN_TEST	// 시끄러워서 막음
			EQUIP_DATA *pEquipData = g_objDataManager.Get_pEquipData();
			
			pDY03->oBuzzerBit0 = pEquipData->bBuzzer[nState - STATE_ALARM][0];
			pDY03->oBuzzerBit1 = pEquipData->bBuzzer[nState - STATE_ALARM][1];
			pDY03->oBuzzerBit2 = pEquipData->bBuzzer[nState - STATE_ALARM][2];
			pDY03->oBuzzerBit3 = pEquipData->bBuzzer[nState - STATE_ALARM][3];
			pDY03->oBuzzerBit4 = pEquipData->bBuzzer[nState - STATE_ALARM][4];
		
#endif
			// Buzzer Flicker
			if (pEquipData->bBuzzer[nState - STATE_ALARM][5]) SetTimer(TIMER_BUZZER_FLKR, 500, NULL);
	}
	g_objAJinAXL.Write_Output(3);

	// Load/Unload Lamp
	if (nState == STATE_RUN) {
		SetTimer(TIMER_LOAD_OPEN_FLKR, 500, NULL);
		SetTimer(TIMER_LOAD_RUN_FLKR, 500, NULL);
		SetTimer(TIMER_UNLOAD_OPEN_FLKR, 500, NULL);
		SetTimer(TIMER_UNLOAD_RUN_FLKR, 500, NULL);
		
	}

	theApp.Set_MainState(nState);
	g_dlgWork.Set_State(nState);
}

void CSingleLensDlg::Set_InsideLight()
{
	DX_DATA_03 *pDX03 = g_objAJinAXL.Get_pDX03();
	DY_DATA_03 *pDY03 = g_objAJinAXL.Get_pDY03();

	int nDoorState = (pDX03->nValue >> 22);


	if(nDoorState == 0 || gData.bLdMZWait && nDoorState == 8)
	{
		if (m_bInsideLight) {
			m_bInsideLight = FALSE;
			pDY03->oInsideLight = FALSE;
			g_objAJinAXL.Write_Output(13);
		}
	}
	else
	{
		if (!m_bInsideLight) {
			m_bInsideLight = TRUE;
			pDY03->oInsideLight = TRUE;
			g_objAJinAXL.Write_Output(13);
		}
	}
	


}

void CSingleLensDlg::Set_TowerFlicker(BOOL bEnable)
{
	EQUIP_DATA *pEquipData = g_objDataManager.Get_pEquipData();
	DY_DATA_03 *pDY03 = g_objAJinAXL.Get_pDY03();

	if (m_bTowerOn || !bEnable) {
		m_bTowerOn = FALSE;
		pDY03->oTowerGreen = FALSE;
		pDY03->oTowerYellow = FALSE;
		pDY03->oTowerRed = FALSE;
		if (!bEnable) KillTimer(TIMER_TOWER_FLKR);

	} else {
		m_bTowerOn = TRUE;
		int nState = theApp.Get_MainState();
		pDY03->oTowerGreen = pEquipData->bTower[nState][0];
		pDY03->oTowerYellow = pEquipData->bTower[nState][1];
		pDY03->oTowerRed = pEquipData->bTower[nState][2];
	}
	g_objAJinAXL.Write_Output(3);
}

void CSingleLensDlg::Set_BuzzerFlicker(BOOL bEnable)
{
	EQUIP_DATA *pEquipData = g_objDataManager.Get_pEquipData();
	DY_DATA_03 *pDY03 = g_objAJinAXL.Get_pDY03();

	if (m_bBuzzerOn || !bEnable) {
		m_bBuzzerOn = FALSE;
		pDY03->oBuzzerBit0 = FALSE;
		pDY03->oBuzzerBit1 = FALSE;
		pDY03->oBuzzerBit2 = FALSE;
		pDY03->oBuzzerBit3 = FALSE;
		pDY03->oBuzzerBit4 = FALSE;
		if (!bEnable) KillTimer(TIMER_BUZZER_FLKR);

	} else {
		m_bBuzzerOn = TRUE;
		//if (!gData.bDryRunTest) {	// 시끄러워서 막음
			int nState = theApp.Get_MainState();
			pDY03->oBuzzerBit0 = pEquipData->bBuzzer[nState-STATE_ALARM][0];
			pDY03->oBuzzerBit1 = pEquipData->bBuzzer[nState-STATE_ALARM][1];
			pDY03->oBuzzerBit2 = pEquipData->bBuzzer[nState-STATE_ALARM][2];
			pDY03->oBuzzerBit3 = pEquipData->bBuzzer[nState-STATE_ALARM][3];
			pDY03->oBuzzerBit4 = pEquipData->bBuzzer[nState-STATE_ALARM][4];
		//}
	}
	g_objAJinAXL.Write_Output(3);
}

void CSingleLensDlg::Set_LampFlicker_LdOpen(BOOL bEnable)
{
	DY_DATA_03 *pDY03 = g_objAJinAXL.Get_pDY03();

	if (m_bLampOnLdOpen || !bEnable) {
		m_bLampOnLdOpen = FALSE;
		pDY03->oLdOpenLamp = FALSE;
		gData.nTowerState = 0;
		//		if (!bEnable) KillTimer(TIMER_LOAD_LAMP_FLKR);

	} else {
		m_bLampOnLdOpen = TRUE;
		pDY03->oLdOpenLamp = TRUE;
		gData.nTowerState = 8;
		Set_CurrentState(gData.nTowerState);
	}
	g_objAJinAXL.Write_Output(3);
}

void CSingleLensDlg::Set_LampFlicker_LdRun(BOOL bEnable)
{
	DY_DATA_03 *pDY03 = g_objAJinAXL.Get_pDY03();

	if (m_bLampOnLdRun || !bEnable) 
	{
		m_bLampOnLdRun = FALSE;
		pDY03->oLdRunLamp = FALSE;
		//		if (!bEnable) KillTimer(TIMER_LOAD_LAMP_FLKR);
	}
	else
	{
		m_bLampOnLdRun = TRUE;
		pDY03->oLdRunLamp = TRUE;
	}
	g_objAJinAXL.Write_Output(3);
}

void CSingleLensDlg::Set_LampFlicker_UldRun(BOOL bEnable)
{
	DY_DATA_03 *pDY03 = g_objAJinAXL.Get_pDY03();
	if (m_bLampOnUldRun || !bEnable) {
		m_bLampOnUldRun = FALSE;
		pDY03->oUldRunLamp = FALSE;
		//		if (!bEnable) KillTimer(TIMER_LOAD_LAMP_FLKR);

	} else {
		m_bLampOnUldRun = TRUE;
		pDY03->oUldRunLamp = TRUE;
	}
	g_objAJinAXL.Write_Output(3);
}

void CSingleLensDlg::Set_LampFlicker_UldOpen(BOOL bEnable)
{
	DY_DATA_03 *pDY03 = g_objAJinAXL.Get_pDY03();
	if (m_bLampOnUldOpen || !bEnable) {
		m_bLampOnUldOpen = FALSE;
		pDY03->oUldOpenLamp = FALSE;
		//		if (!bEnable) KillTimer(TIMER_LOAD_LAMP_FLKR);
		gData.nTowerState = 0;
	} else {
		m_bLampOnUldOpen = TRUE;
		pDY03->oUldOpenLamp = TRUE;
		gData.nTowerState = 8;
		Set_CurrentState(gData.nTowerState);
	}
	g_objAJinAXL.Write_Output(3);
}


void CSingleLensDlg::Enable_ModeButton(BOOL bEnable)
{
	m_btnMainOperator.EnableWindow(bEnable);
	m_rdoMainWork.EnableWindow(bEnable);
	m_rdoMainManual.EnableWindow(bEnable);
	m_rdoMainSetup.EnableWindow(bEnable);
	m_rdoMainProhibit.EnableWindow(bEnable);
	//m_rdoMainParm.EnableWindow(bEnable);
}

void CSingleLensDlg::Display_EquipName()
{
	EQUIP_DATA *pEquipData = g_objDataManager.Get_pEquipData();
	CString str;
	str.Format("%s / %s", pEquipData->sEquipName, pEquipData->sModelName);
	m_stcMainEquip.SetWindowText(str);
}

void CSingleLensDlg::Display_DateTime()
{
	CTime datetime = CTime::GetCurrentTime();

	CString strDate = datetime.Format("%Y-%m-%d");
	m_stcMainDate.SetWindowText(strDate);

	CString strTime = datetime.Format("%H:%M:%S");
	m_stcMainTime.SetWindowText(strTime);

	DY_DATA_03 *pDY03 = g_objAJinAXL.Get_pDY03();
	COLORREF crTowerR = (pDY03->oTowerRed ? RGB(0xFF, 0x00, 0x00) : RGB(0xF0, 0xF0, 0xF0));
	COLORREF crTowerY = (pDY03->oTowerYellow ? RGB(0xFF, 0xFF, 0x00) : RGB(0xF0, 0xF0, 0xF0));
	COLORREF crTowerG = (pDY03->oTowerGreen ? RGB(0x00, 0xFF, 0x00) : RGB(0xF0, 0xF0, 0xF0));
	m_stcMainTower[0].Set_Color(COLOR_DEFAULT, crTowerR);
	m_stcMainTower[1].Set_Color(COLOR_DEFAULT, crTowerY);
	m_stcMainTower[2].Set_Color(COLOR_DEFAULT, crTowerG);

	static int nUphClear = 0;
	if (datetime.GetHour() == 7) {	// 클리어
		if (nUphClear == 1) return;
		nUphClear = 1;
		for (int i = 0; i < 24; i++) gUph.nLotCount[i] = 0;
		for (int i = 0; i < 2; i++) gUph.nLensCount[i] = 0;
		Save_EquipRunTime();
		Clear_EquipRunTime();
	} else nUphClear = 0;

	EQUIP_DATA *pEquipData = g_objDataManager.Get_pEquipData();
	if (pEquipData->bUseDoorLock) { m_stcDoorLock.Set_Text("Door Lock"); m_stcDoorLock.Set_Color(RGB(0x00, 0x00, 0x00), RGB(0x00, 0xFF, 0x00)); }
	else						  { m_stcDoorLock.Set_Text("Door Unlock"); m_stcDoorLock.Set_Color(RGB(0xFF, 0xFF, 0x00), RGB(0xFF, 0x00, 0x00)); }
	
	int nHour = datetime.GetHour();
	
	if (gIt.nLogMM >=1 && gIt.nLogMM <=12 && gIt.nLogHH != nHour) 
	{
		g_objLogFile.Save_Interlock(1);
		nHour++;
	}

}

void CSingleLensDlg::Exit_System(int nExitNo)
{
	if (nExitNo == EXIT_SYSTEM_AJIN) g_objCommon.Show_MsgBox(1, "Fail to motion initialization.");
	if (nExitNo == EXIT_SYSTEM_BARCODE) g_objCommon.Show_MsgBox(1, "Fail to barcode initialization.");
	if (nExitNo == EXIT_SYSTEM_MODEL) g_objCommon.Show_MsgBox(1, "Fail to Model Load.");

	KillTimer(TIMER_BUZZER_FLKR);
	KillTimer(TIMER_TOWER_FLKR);
	KillTimer(TIMER_DATE_TIME);

	KillTimer(TIMER_LOAD_OPEN_FLKR);
	KillTimer(TIMER_LOAD_RUN_FLKR);
	KillTimer(TIMER_UNLOAD_OPEN_FLKR);
	KillTimer(TIMER_UNLOAD_RUN_FLKR);
	KillTimer(TIMER_DOOR_LOCK);
		
	g_objLogFile.Save_HandlerLog("[Main Dialog] Program Exit");
	g_dlgWork.MachineStopLog("PROGRAM_EXIT");

	Set_LotErrorLog("PROGRAM EXIT", 909, "Program Exit");	// 종료시 마지막 로그 기록하기 위해...

	Set_CurrentState(STATE_NONE);

	g_objInspector.Set_StatusUpdate(0);
	

	DY_DATA_03 *pDY03 = g_objAJinAXL.Get_pDY03();
	pDY03->oInsideLight = FALSE;
	g_objAJinAXL.Write_Output(3);

	g_objSequenceMain.End_MainRunThread(2000);

#ifndef AJIN_BOARD_USE
	proc.Stop();
#endif
		
	g_objInspector.Terminate();
	g_objAJinAXL.Terminate();
	g_objBarcodeLot_Cognex.Terminate();
	g_objMesAgent.Terminate();
	g_objDispatcher.Terminate();

	EndDialog(IDOK);
}

void CSingleLensDlg::Global_Initial()
{
	gUph.dTaktTime = 0.0;
	for (int i = 0; i < 24; i++) for (int j = 0; j < 50; j++) gUph.dTakt[i][j] = 0.0;
	for (int i = 0; i < 24; i++) gUph.nLotCount[i] = 0;
	for (int i = 0; i < 2; i++) gUph.nLensCount[i] = 0;
}

void CSingleLensDlg::Set_EquipRunStart()
{
	m_dwEquipRunStart = GetTickCount();
	g_objLogFile.Save_HandlerLog("[Equipment Run Time] Start Run Time");
}

void CSingleLensDlg::Save_EquipRunTime()
{
	if (m_dwEquipRunStart == 0) return;

	CString strTemp;
	DWORD dwTime;
	int nRunTime = 0;
	
	strTemp = "\\System\\EquipData.ini";
	CIniFileCS INIA(gsCurrentDir + strTemp);
	nRunTime = INIA.Get_Integer("EQUIPMENT", "RUN_TIME", 0);
	dwTime = GetTickCount() - m_dwEquipRunStart;
	nRunTime += (int)(dwTime);
	INIA.Set_Integer("EQUIPMENT", "RUN_TIME", nRunTime);	

	CString strLog;
	int nHour = nRunTime / 3600000;
	int nMin = (nRunTime - nHour * 3600000) / 60000;
	int nSec = (nRunTime - nHour * 3600000 - nMin * 60000) / 1000;
	strLog.Format("[Equipment Run Time] Save Run Time ==> %02d:%02d:%02d", nHour, nMin, nSec);
	g_objLogFile.Save_HandlerLog(strLog);
	g_objLogFile.Save_SaveRunTimeLog(strLog);

	m_dwEquipRunStart = 0;
}

void CSingleLensDlg::Clear_EquipRunTime()
{
	CString strTemp;
	strTemp = "\\System\\EquipData.ini";
	CIniFileCS INI(gsCurrentDir + strTemp);
	INI.Set_Integer("EQUIPMENT", "RUN_TIME", 0);
	
	m_dwEquipRunStart = 0;

	g_objLogFile.Save_HandlerLog("[Equipment Run Time] Clear Run Time");
}



void CSingleLensDlg::Set_LotErrorLog(CString sEvent, int nErrCode, CString sMessage, int nPNo)
{
	
}

///////////////////////////////////////////////////////////////////////////////
void CSingleLensDlg::Set_LotStateTime()
{
	// 	if (!g_objSequenceMain.Get_IsAutoRun())return;
	if (m_dwSetTimer == 0) { m_dwSetTimer = GetTickCount(); return; }

	int nPreState = theApp.Get_MainState();
	DWORD dwTime = GetTickCount() - m_dwSetTimer;

	switch(nPreState) {
	case STATE_RUN:
		{
			for(int i = 0; i < 7 ; i++)
			{
				gLot.dwTime_RunTime[i] += dwTime; 
			}
			break;
		}
		
	case STATE_ALARM:
	case STATE_ERROR:
	default:
		if (!gAlm.bBegin)
		{
		}
	}
	m_dwSetTimer = GetTickCount();
}


void CSingleLensDlg::Set_DoorLock()
{
	EQUIP_DATA *pEquipData = g_objDataManager.Get_pEquipData();
	if (pEquipData->bUseDoorLock) return;
	if (gData.dwDoorStartTime <= 0) gData.dwDoorStartTime = GetTickCount();

	DWORD dwCurrentTime = GetTickCount();
	DWORD dwDoorEndTime = DWORD(gData.nDoorLockTime) * 1000;	//분
	if (dwCurrentTime - gData.dwDoorStartTime >= dwDoorEndTime) 
	{
		CString sPathSource;
		sPathSource = gsCurrentDir + "\\System\\Model\\";
		sPathSource += pEquipData->sModelName;
		sPathSource += _T("\\");
		sPathSource += "EquipData.ini";

		CIniFileCS INI(sPathSource);
		if (!INI.Check_File()) return;

		pEquipData->bUseDoorLock = TRUE;
		INI.Set_Bool("EQUIPMENT", "DOOR_LOCK", TRUE);

		g_objLogFile.Save_HandlerLog("Door Lock을 Auto로 설정 하였습니다...");

		gData.dwDoorStartTime = 0;
		g_objDataManager.Read_EquipData();

		g_dlgWork.Set_BmpDoorLock(TRUE);

		g_dlgWork.PostMessage(UM_SHOW_MSG, 99, NULL);
	}
}

void CSingleLensDlg::Set_NoWork()
{
	//if (gData.bDryRunTest) return;

	static DWORD dwNoWorkBegin = GetTickCount();

	EQUIP_DATA *pEquipData = g_objDataManager.Get_pEquipData();
	if (pEquipData->nNoWorkTime < 1) { dwNoWorkBegin = GetTickCount(); return; }

	int nState = theApp.Get_MainState();
	if (nState != STATE_STOP) { dwNoWorkBegin = GetTickCount(); return; }

	if (g_dlgNoWork.IsWindowVisible()) { dwNoWorkBegin = GetTickCount(); return; }

	int nTerm = (int)(GetTickCount() - dwNoWorkBegin);
	if (nTerm < pEquipData->nNoWorkTime * 1000) return;	// 초 -> 밀리초

	g_dlgNoWork.Set_NoWorkAuto(TRUE);
	g_dlgNoWork.ShowWindow(SW_SHOW);
}

void CSingleLensDlg::Set_MarkerTimeout()
{
	static DWORD dwMarkBegin = GetTickCount();
	EQUIP_DATA *pEquipData = g_objDataManager.Get_pEquipData();

	int nTerm = (int)(GetTickCount() - dwMarkBegin);
	if (nTerm < pEquipData->nMarkTimeout * 60 * 60 * 1000) return;	// 초 -> 밀리초

	dwMarkBegin = GetTickCount();
	g_objCommon.Show_Alarm("Need to Change Marker");
}

void CSingleLensDlg::Set_OperMode()
{
	EQUIP_DATA* pEquipData = g_objDataManager.Get_pEquipData();

	int nSafetySwitchTime = pEquipData->nSafetySwitchTime;

	
	if (nSafetySwitchTime <= 0)
		return;
		
	DWORD dwTerm = static_cast<DWORD>(nSafetySwitchTime) * 1000UL;

	if (dwTerm < 10UL * 1000UL)
		dwTerm = 10UL * 1000UL;

	DWORD dwElapsed = GetTickCount() - gData.dwTouched;

	if (dwElapsed > dwTerm)
	{
		int nMode = theApp.Get_MainMode();

		if (nMode == MODE_PARAM ||
			nMode == MODE_SETUP ||
			nMode == MODE_MANUAL)
		{
			Set_CurrentMode(MODE_WORK);
		}
	}
}

void CSingleLensDlg::Set_ToastMsg()
{
	EQUIP_DATA *pEquipData = g_objDataManager.Get_pEquipData();

	if(!pEquipData->bUseDoorLock)
	{
		int nMode = theApp.Get_MainMode();
		if(nMode == MODE_PARAM || nMode == MODE_SETUP || nMode == MODE_MANUAL)
		{
			if(!m_toast.IsWindowVisible()) m_toast.ShowToast("Safety Unlocked", 120,0);
		}
	}
	else
	{
		if(m_toast.IsWindowVisible()) m_toast.ShowWindow(SW_HIDE);
	}
}



void CSingleLensDlg::User_Login(CString strId)
{
	CIniFileCS INI(gsCurrentDir + "\\System\\User.ini");
	if (!INI.Check_File()) { AfxMessageBox("User.ini File Not Found!!!"); return; }

	EQUIP_DATA *pEquipData = g_objDataManager.Get_pEquipData();
	int nLevel = INI.Get_Integer(strId, "LEVEL", 0);
	CString strName = INI.Get_String(strId, "NAME", "");

	CString strLog, strInfo;

	if (nLevel == eUserLevel::Enginneer) 
	{
		if (g_objCommon.Show_Password(nLevel) != IDOK) return;	// Password 추가

		m_btnMainOperator.SetWindowText("OPERATOR");
		m_stcMainOpEng.SetWindowText("Engineer Mode");
		
		gData.sOperID = strId;
		gData.nUserLevel = eUserLevel::Enginneer;		
		gData.sUserName = strName;
		g_objMesAgent.Set_OperUpdate(gData.sOperID);

		strInfo.Format("%s / %s", strName, strId);
		g_dlgOperator.m_stcOperOperId.SetWindowText(strInfo);
		//g_dlgWork.m_str.SetWindowText(strInfo);

		strLog.Format("[OP Mode] User Log In [Engineer] - [%s]", gData.sUserName);
		g_objLogFile.Save_HandlerLog(strLog);
	} else {
		m_btnMainOperator.SetWindowText("ENGINEER");
		m_stcMainOpEng.SetWindowText("Operator Mode");

		if (nLevel == eUserLevel::Operator) 
		{
			gData.sOperID = strId;
			gData.nUserLevel = eUserLevel::Operator;
			gData.sUserName = strName;
			g_objMesAgent.Set_OperUpdate(gData.sOperID);
			strInfo.Format("%s / %s", strName, strId);
			//g_dlgWork.m_stcOperOperId.SetWindowText(strInfo);
			g_dlgOperator.m_stcOperOperId.SetWindowText(strInfo);

			strLog.Format("[OP Mode] User Log In [Engineer] - [%s]", gData.sUserName);
			g_objLogFile.Save_HandlerLog(strLog);
		} else {
			AfxMessageBox("User not registered.\n등록되지 않은 유저입니다.");
			gData.sOperID = "";
			gData.nUserLevel = eUserLevel::None;
			gData.sUserName = "";
			//g_dlgWork.m_stcMesUserId.SetWindowText("");
			g_dlgOperator.m_stcOperOperId.SetWindowText("");
		}

		int nPreMode = theApp.Get_MainMode();
		if (nPreMode == MODE_SETUP || nPreMode == MODE_MANUAL) Set_CurrentMode(MODE_PROHIBIT);
	}
	Visible_ModeButton();
	g_dlgOperator.Visible_OpModeButton();

	//if (gData.sOperID == "SY") return;	// SY모드에서는 DoorLock 변경 안함.

	//if (!gData.bDryRunTest) {
	//	pEquipData->bUseDoorLock = TRUE;	// CSKIM(2022.12.21)
	//	CIniFileCS INI2(gsCurrentDir + "\\System\\EquipData.ini");
	//	INI2.Set_Bool("EQUIPMENT", "DOOR_LOCK", TRUE);
	//}
}


void CSingleLensDlg::Visible_ModeButton()
{
	int nVisible = (gData.nUserLevel > eUserLevel::None) ? SW_SHOW : SW_HIDE;
	m_rdoMainWork.ShowWindow(nVisible);
	m_rdoMainManual.ShowWindow(nVisible);
	m_rdoMainSetup.ShowWindow(nVisible);
	m_btnMainMonitor.ShowWindow(nVisible);
	m_btnMainIO.ShowWindow(nVisible);
	//m_rdoMain.ShowWindow(nVisible);

	nVisible = (gData.nUserLevel > eUserLevel::Operator) ? SW_SHOW : SW_HIDE;
	m_rdoMainProhibit.ShowWindow(nVisible);
	m_btnMainExit.ShowWindow(nVisible);
}
