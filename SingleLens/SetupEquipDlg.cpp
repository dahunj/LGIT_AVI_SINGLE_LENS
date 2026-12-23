// SetupEquipDlg.cpp : ±¸Çö ÆÄÀÏÀÔ´Ï´Ù.
//
#include "stdafx.h"
#include "SingleLens.h"
#include "SingleLensDlg.h"
#include "SetupEquipDlg.h"
#include "afxdialogex.h"

#include "LogFile.h"
#include "DataManager.h"
#include "Common.h"
#include "SetupDlg.h"
#include "Dispatcher.h"

// CSetupEquipDlg ´ëÈ­ »óÀÚÀÔ´Ï´Ù.

IMPLEMENT_DYNAMIC(CSetupEquipDlg, CDialogEx)

CSetupEquipDlg::CSetupEquipDlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(CSetupEquipDlg::IDD, pParent)
{
}

CSetupEquipDlg::~CSetupEquipDlg()
{
}

void CSetupEquipDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	/*for (int i = 0; i < 12; i++) DDX_Control(pDX, IDC_GROUP_0 + i, m_Group[i]);
	for (int i = 0; i < 7; i++) DDX_Control(pDX, IDC_LABEL_0 + i,  m_Label[i]);
	*/
	DDX_Control(pDX, IDC_STC_EQUIP_NAME, m_stcEquipName);
	DDX_Control(pDX, IDC_STC_EQUIP_MODEL, m_stcEquipModel);
	DDX_Control(pDX, IDC_CBO_MODEL_CHANGE, m_cboModelChange);

	DDX_Control(pDX, IDC_STC_NO_WORK_TIME, m_stcNoWorkTime);
	DDX_Control(pDX, IDC_STC_SAFETY_SWITCH, m_stcSafetySwitch);


	DDX_Control(pDX, IDC_STC_MOTION_CHECK, m_stcMotionCheck);
	DDX_Control(pDX, IDC_LBL_DOOR_LOCK, m_lblDoorLock);	
	DDX_Control(pDX, IDC_LBL_DOOR_LOCK2, m_lblDoorLock2);
	DDX_Control(pDX, IDC_STC_DOORLOCK_TIME, m_stcDoorLockTime);

	DDX_Control(pDX, IDC_STC_INSPECT_WAIT, m_stcInspectWait);
	DDX_Control(pDX, IDC_STC_ROS_WAIT, m_stcRosWait);

	for (int i = 0; i < 2; i++) DDX_Control(pDX, IDC_RDO_DOOR_LOCK_0 + i, m_rdoDoorLock[i]);		

	for (int i = 0; i < 8; i++) DDX_Control(pDX, IDC_LBL_DELAY_ADD_0 + i,  m_lblDelayAdd[i]);
	for (int i = 0; i < 8; i++) DDX_Control(pDX, IDC_STC_DELAY_ADD_0 + i, m_stcDelayAdd[i]);


	DDX_Control(pDX, IDC_GRP_TOWER, m_grpTower);
	for (int i = 0; i < 10; i++) DDX_Control(pDX, IDC_LBL_TOWER_0 + i,  m_lblTower[i]);
	for (int i = 0; i < 6; i++) for (int j = 0; j < 4; j++) DDX_Control(pDX, IDC_CHK_TOWER_0_0 + i * 4 + j,  m_chkTower[i][j]);
	DDX_Control(pDX, IDC_GRP_BUZZER, m_grpBuzzer);
	for (int i = 0; i < 11; i++) DDX_Control(pDX, IDC_LBL_BUZZER_0 + i,  m_lblBuzzer[i]);
	for (int i = 0; i < 5; i++) for (int j = 0; j < 6; j++) DDX_Control(pDX, IDC_CHK_BUZZER_0_0 + i * 6 + j,  m_chkBuzzer[i][j]);

	DDX_Control(pDX, IDC_GRP_HIDDEN, m_grpHidden);
	DDX_Control(pDX, IDC_LBL_PASSWORD_MT, m_lblPasswordOp);
	DDX_Control(pDX, IDC_STC_PASSWORD_MT, m_stcPasswordOp);
	DDX_Control(pDX, IDC_LBL_PASSWORD_ENGR, m_lblPasswordEngr);
	DDX_Control(pDX, IDC_EDT_PASSWORD_ENGR, m_edtPasswordEngr);

	DDX_Control(pDX, IDC_GRP_RESULT_TEST, m_grpResultTest);
	DDX_Control(pDX, IDC_LBL_RESULT_TEST, m_lblResultTest);
	DDX_Control(pDX, IDC_CHK_RESULT_TEST_USE, m_chkResultTestUse);
	DDX_Control(pDX, IDC_EDT_RESULT_TEST, m_edtResultTest);

	for (int i = 0; i < 4; i++) DDX_Control(pDX, IDC_STC_ZIG_DATA_0 + i, m_stcZigData[i]);
	for (int i = 0; i < 8; i++) DDX_Control(pDX, IDC_STC_TRIGGER_TOP_0 + i, m_stcTriggerTop[i]);
	for (int i = 0; i < 8; i++) DDX_Control(pDX, IDC_STC_TRIGGER_BTM_0 + i, m_stcTriggerBtm[i]);
	for (int i = 0; i < 8; i++) DDX_Control(pDX, IDC_STC_TRIGGER_TOP2_0 + i, m_stcTriggerTop2[i]);

	DDX_Control(pDX, IDC_STC_ELV_DATA_0, m_stcElvData[0]);
	DDX_Control(pDX, IDC_STC_CLEANER_DATA_0, m_stcCleanerData);

	DDX_Control(pDX, IDC_STC_MARK_COUNT, m_stcMarkCount);
	DDX_Control(pDX, IDC_STC_MARK_TIMEOUT, m_stcMarkTimeout);

	DDX_Control(pDX, IDC_CHK_TOP_VISION, m_chkTopVision);
	DDX_Control(pDX, IDC_CHK_BTM_VISION, m_chkBtmVision);
	DDX_Control(pDX, IDC_CHK_MARK_USE, m_chkMarkUse);
	DDX_Control(pDX, IDC_CHK_TOP_VISION2, m_chkTop2Vision);

	DDX_Control(pDX, IDC_CHK_USE_MES, m_chkUseMES);
	DDX_Control(pDX, IDC_CHK_USE_ROS, m_chkUseROS);

	DDX_Control(pDX, IDC_CHK_MES_LOTEND_SELECT, m_chkUseMESLotEndSelect);


	DDX_Control(pDX, IDC_CHK_USE_BARCODE_MGZ, m_chkUseBarcodeMGZ);
	DDX_Control(pDX, IDC_CHK_USE_BARCODE_CTZIG, m_chkUseBarcodeCtZig);

	DDX_Control(pDX, IDC_CHK_RECIPE_CHANGE, m_chkAutoRecipeChange);

	DDX_Control(pDX, IDC_LBL_INSPECT_WAIT, m_lblInspectTimeOut);
	DDX_Control(pDX, IDC_LBL_ROS_WAIT, m_lblRosTimeOut);

	DDX_Control(pDX, IDC_LBL_MOTIONCHECK, m_lblMotionCheck);
	DDX_Control(pDX, IDC_LBL_NO_WORK_TIME, m_lblNoWorkTime);
	DDX_Control(pDX, IDC_LBL_SAFETY_SWITCH, m_lblSafetySwitch);

	DDX_Control(pDX, IDC_LBL_PITCHZ, m_lblPitchZ);
	DDX_Control(pDX, IDC_LBL_REPEAT, m_lblRepeat);
	for (int i = 0; i < 2; i++) DDX_Control(pDX, IDC_LBL_MARK_0 + i, m_lblMarking[i]);

	for (int i = 0; i < 4; i++) DDX_Control(pDX, IDC_LBL_CTZIG_0 + i, m_lblCtZig[i]);
	for (int i = 0; i < 8; i++) DDX_Control(pDX, IDC_LBL_TRIGTOP_0 + i, m_lblTriggerTop[i]);
	for (int i = 0; i < 8; i++) DDX_Control(pDX, IDC_LBL_TRIGBTM_0 + i, m_lblTriggerBtm[i]);
	for (int i = 0; i < 8; i++) DDX_Control(pDX, IDC_LBL_TRIGTOP2_0 + i, m_lblTriggerTop2[i]);
	
	DDX_Control(pDX, IDC_CHK_DELAY_BETWEEN_TOP, m_chkDelayAllTop);
	DDX_Control(pDX, IDC_CHK_DELAY_BETWEEN_TOP2, m_chkDelayAllTop2);
	DDX_Control(pDX, IDC_CHK_DELAY_BETWEEN_BTM, m_chkDelayAllBtm);

	DDX_Control(pDX, IDC_LST_MDJ_IP, m_lstMdjIp);
	DDX_Control(pDX, IDC_BTN_MDJ_DELETE, m_btnMdjDelete);
	DDX_Control(pDX, IDC_BTN_MDJ_REFRESH, m_btnMdjRefresh);

	DDX_Control(pDX, IDC_GRP_USER, m_grpUser);
	for (int i = 0; i < 3; i++) DDX_Control(pDX, IDC_LBL_USER_0 + i, m_lblUser[i]);
	DDX_Control(pDX, IDC_EDT_USER_ID, m_edtUserId);
	DDX_Control(pDX, IDC_EDT_USER_NAME, m_edtUserName);
	for (int i = 0; i < 2; i++) DDX_Control(pDX, IDC_RDO_USER_0 + i, m_rdoUser[i]);
	DDX_Control(pDX, IDC_BTN_SAVE_USER, m_btnSaveUser);

	DDX_Control(pDX, IDC_CHK_NG_RATE_ALARM, m_chkNgRate);
	DDX_Control(pDX, IDC_LBL_NG_RATE, m_lblNgRate[0]);
	DDX_Control(pDX, IDC_LBL_MIN_LENS_CNT, m_lblNgRate[1]);
	DDX_Control(pDX, IDC_STC_NG_RATE, m_stcNgRate[0]);
	DDX_Control(pDX, IDC_STC_MIN_LENS_CNT, m_stcNgRate[1]);
}

BEGIN_MESSAGE_MAP(CSetupEquipDlg, CDialogEx)
	ON_WM_SHOWWINDOW()
	ON_STN_CLICKED(IDC_STC_EQUIP_NAME, &CSetupEquipDlg::OnStnClickedStcEquipName)
	ON_STN_CLICKED(IDC_STC_NO_WORK_TIME, &CSetupEquipDlg::OnStnClickedStcNoWorkTime)
	ON_STN_CLICKED(IDC_STC_MOTION_CHECK, &CSetupEquipDlg::OnStnClickedStcMotionCheck)
	ON_CONTROL_RANGE(STN_CLICKED, IDC_STC_DELAY_ADD_0, IDC_STC_DELAY_ADD_7, OnStcDelayAddClick)
	ON_STN_CLICKED(IDC_STC_SHOW_HIDDEN, &CSetupEquipDlg::OnStnClickedStcShowHidden)
	ON_STN_CLICKED(IDC_STC_PASSWORD_MT, &CSetupEquipDlg::OnStnClickedStcPasswordMt)	
	ON_STN_CLICKED(IDC_STC_DOORLOCK_TIME, &CSetupEquipDlg::OnStnClickedStcDoorlockTime)
	ON_CONTROL_RANGE(STN_CLICKED, IDC_STC_ZIG_DATA_0, IDC_STC_ZIG_DATA_3, OnStcZigDataClick)
	ON_CONTROL_RANGE(STN_CLICKED, IDC_STC_TRIGGER_TOP_0, IDC_STC_TRIGGER_TOP_7, OnStcTriggerTopClick)
	ON_CONTROL_RANGE(STN_CLICKED, IDC_STC_TRIGGER_BTM_0, IDC_STC_TRIGGER_BTM_7, OnStcTriggerBtmClick)
	ON_CONTROL_RANGE(STN_CLICKED, IDC_STC_TRIGGER_TOP2_0, IDC_STC_TRIGGER_TOP2_7, OnStcTriggerTop2Click)
	ON_CONTROL_RANGE(STN_CLICKED, IDC_STC_ELV_DATA_0, IDC_STC_ELV_DATA_0, OnStcElvDataClick)
	ON_BN_CLICKED(IDC_BTN_MODEL_ADD, &CSetupEquipDlg::OnBnClickedBtnModelAdd)
	ON_STN_CLICKED(IDC_STC_EQUIP_MODEL, &CSetupEquipDlg::OnStnClickedStcEquipModel)
	ON_CBN_SELCHANGE(IDC_CBO_MODEL_CHANGE, &CSetupEquipDlg::OnCbnSelchangeCboModelChange)
	ON_CBN_DROPDOWN(IDC_CBO_MODEL_CHANGE, &CSetupEquipDlg::OnCbnDropdownCboModelChange)
	ON_CONTROL_RANGE(STN_CLICKED, IDC_STC_CLEANER_DATA_0, IDC_STC_CLEANER_DATA_0, OnStnClickedStcCleanerData0)	
	ON_BN_CLICKED(IDC_CHK_USE_BARCODE_MGZ, &CSetupEquipDlg::OnBnClickedChkUseBarcodeMgz)
	ON_BN_CLICKED(IDC_CHK_USE_BARCODE_CTZIG, &CSetupEquipDlg::OnBnClickedChkUseBarcodeCtzig)
	ON_BN_CLICKED(IDC_CHK_USE_MES, &CSetupEquipDlg::OnBnClickedChkUseMes)
	ON_CONTROL_RANGE(STN_CLICKED, IDC_STC_MARK_TIMEOUT, IDC_STC_MARK_TIMEOUT, OnStnClickedStcMarkTimeout)
	ON_STN_CLICKED(IDC_STC_SAFETY_SWITCH, &CSetupEquipDlg::OnStnClickedStcSafetySwitch)
	ON_BN_CLICKED(IDC_CHK_DELAY_BETWEEN_TOP2, &CSetupEquipDlg::OnBnClickedChkDelayBetweenTop2)
	ON_BN_CLICKED(IDC_CHK_DELAY_BETWEEN_BTM, &CSetupEquipDlg::OnBnClickedChkDelayBetweenBtm)
	ON_BN_CLICKED(IDC_CHK_DELAY_BETWEEN_TOP, &CSetupEquipDlg::OnBnClickedChkDelayBetweenTop)
	ON_BN_CLICKED(IDC_CHK_USE_ROS, &CSetupEquipDlg::OnBnClickedChkUseRos)
	ON_STN_CLICKED(IDC_STC_INSPECT_WAIT, &CSetupEquipDlg::OnStnClickedStcInspectWait)
	ON_STN_CLICKED(IDC_STC_ROS_WAIT, &CSetupEquipDlg::OnStnClickedStcRosWait)
	ON_BN_CLICKED(IDC_BTN_MDJ_DELETE, &CSetupEquipDlg::OnBnClickedBtnMdjDelete)
	ON_BN_CLICKED(IDC_BTN_MDJ_REFRESH, &CSetupEquipDlg::OnBnClickedBtnMdjRefresh)
	ON_BN_CLICKED(IDC_BTN_SAVE_USER, &CSetupEquipDlg::OnBnClickedBtnSaveUser)
	ON_STN_CLICKED(IDC_STC_NG_RATE, &CSetupEquipDlg::OnStnClickedStcNgRate)
	ON_STN_CLICKED(IDC_STC_MIN_LENS_CNT, &CSetupEquipDlg::OnStnClickedStcMinLensCnt)
	ON_BN_CLICKED(IDC_CHK_RECIPE_CHANGE, &CSetupEquipDlg::OnBnClickedChkRecipeChange)
END_MESSAGE_MAP()

// CSetupEquipDlg ¸Þ½ÃÁö Ã³¸®±âÀÔ´Ï´Ù.

void CSetupEquipDlg::Initial_Controls() 
{
	CString strText;
	//for (int i = 0; i < 12; i++) m_Group[i].Init_Ctrl("¹ÙÅÁ", 12, TRUE, COLOR_DEFAULT, COLOR_DEFAULT);
	//m_Label[0].Init_Ctrl("¹ÙÅÁ", 11, TRUE, RGB(0xFF, 0xFF, 0xFF), RGB(0x00, 0x10, 0xC0));	// Equip Name
	//m_Label[1].Init_Ctrl("¹ÙÅÁ", 11, TRUE, RGB(0x00, 0x00, 0x00), RGB(0xFF, 0xA0, 0x00));	// Model
	//for (int i = 2; i < 5; i++) m_Label[i].Init_Ctrl("¹ÙÅÁ", 11, FALSE, RGB(0xFF, 0xFF, 0xFF), RGB(0x00, 0x10, 0xC0));	// Port
	//m_Label[5].Init_Ctrl("¹ÙÅÁ", 11, TRUE, RGB(0xFF, 0xFF, 0xFF), RGB(0x00, 0x10, 0xC0));	// Motin Check
	//m_Label[6].Init_Ctrl("¹ÙÅÁ", 11, FALSE, RGB(0xFF, 0xFF, 0xFF), RGB(0x40, 0x20, 0x20)); // Vendor Selection 

	EQUIP_DATA *pEquipData = g_objDataManager.Get_pEquipData();
	m_stcEquipName.Init_Ctrl("¹ÙÅÁ", 11, TRUE, RGB(0x00, 0x00, 0x80), RGB(0xE0, 0xFF, 0xE0));
	m_stcEquipModel.Init_Ctrl("¹ÙÅÁ", 11, TRUE, RGB(0x00, 0x00, 0x80), RGB(0xE0, 0xFF, 0xE0));
	m_cboModelChange.Init_Ctrl("¹ÙÅÁ", 11, TRUE, RGB(0x00, 0x00, 0x00), RGB(0xFF, 0xE0, 0x00));

	m_lblNoWorkTime.Init_Ctrl("¹ÙÅÁ", 11, TRUE, RGB(0xFF, 0xFF, 0xFF), RGB(0x00, 0x40, 0x80));	
	m_stcNoWorkTime.Init_Ctrl("¹ÙÅÁ", 11, TRUE, RGB(0x00, 0x00, 0x00), RGB(0xF0, 0xE0, 0x00));
	
	m_lblSafetySwitch.Init_Ctrl("¹ÙÅÁ", 11, TRUE, RGB(0xFF, 0xFF, 0xFF), RGB(0x00, 0x40, 0x80));	
	m_stcSafetySwitch.Init_Ctrl("¹ÙÅÁ", 11, TRUE, RGB(0x00, 0x00, 0x00), RGB(0xF0, 0xE0, 0x00));

	m_lblMotionCheck.Init_Ctrl("¹ÙÅÁ", 11, TRUE, RGB(0xFF, 0xFF, 0xFF), RGB(0x00, 0x40, 0x80));	
	m_stcMotionCheck.Init_Ctrl("¹ÙÅÁ", 11, TRUE, RGB(0x00, 0x00, 0x00), RGB(0xF0, 0xE0, 0x00));

	m_lblInspectTimeOut.Init_Ctrl("¹ÙÅÁ", 11, TRUE, RGB(0xFF, 0xFF, 0xFF), RGB(0x00, 0x40, 0x80));	
	m_lblRosTimeOut.Init_Ctrl("¹ÙÅÁ", 11, TRUE, RGB(0xFF, 0xFF, 0xFF), RGB(0x00, 0x40, 0x80));	

	m_stcInspectWait.Init_Ctrl("¹ÙÅÁ", 11, TRUE, RGB(0x00, 0x00, 0x00), RGB(0xF0, 0xE0, 0x00));
	m_stcRosWait.Init_Ctrl("¹ÙÅÁ", 11, TRUE, RGB(0x00, 0x00, 0x00), RGB(0xF0, 0xE0, 0x00));

	m_lblPitchZ.Init_Ctrl("¹ÙÅÁ", 11, TRUE, RGB(0xFF, 0xFF, 0xFF), RGB(0xDF, 0x00, 0xC0));	
	m_lblRepeat.Init_Ctrl("¹ÙÅÁ", 11, TRUE, RGB(0xFF, 0xFF, 0xFF), RGB(0x9F, 0x00, 0xB0));
	for (int i = 0; i < 2; i++) m_lblMarking[i].Init_Ctrl("¹ÙÅÁ", 11, TRUE, RGB(0xFF, 0xFF, 0xFF), RGB(0x6F, 0x00, 0xA0));

	for (int i = 0; i < 4; i++) m_lblCtZig[i].Init_Ctrl("¹ÙÅÁ", 11, TRUE, RGB(0xFF, 0xFF, 0xFF), RGB(0x00, 0xC0, 0xAF));
	for (int i = 0; i < 8; i++) m_lblTriggerTop[i].Init_Ctrl("¹ÙÅÁ", 11, TRUE, RGB(0xFF, 0xFF, 0xFF), RGB(0x00, 0xB0, 0xBF));
	for (int i = 0; i < 8; i++) m_lblTriggerBtm[i].Init_Ctrl("¹ÙÅÁ", 11, TRUE, RGB(0xFF, 0xFF, 0xFF), RGB(0x00, 0xA0, 0xCF));
	for (int i = 0; i < 8; i++) m_lblTriggerTop2[i].Init_Ctrl("¹ÙÅÁ", 11, TRUE, RGB(0xFF, 0xFF, 0xFF), RGB(0xB0, 0x00, 0xA0));

	m_lblDoorLock.Init_Ctrl("¹ÙÅÁ", 11, TRUE, RGB(0xFF, 0xFF, 0xFF), RGB(0x60, 0x60, 0x60));
	for (int i = 0; i < 2; i++) m_rdoDoorLock[i].Init_Ctrl("¹ÙÅÁ", 11, FALSE, COLOR_DEFAULT, RGB(0xC0, 0xC0, 0xC0), CRadioCS::emRed, 0);
	m_lblDoorLock2.Init_Ctrl("¹ÙÅÁ", 11, TRUE, RGB(0xFF, 0xFF, 0xFF), RGB(0x60, 0x60, 0x60));
	m_stcDoorLockTime.Init_Ctrl("¹ÙÅÁ", 11, TRUE, RGB(0x00, 0x00, 0x00), RGB(0xF0, 0xE0, 0x00));
	
	for (int i = 0; i < 8; i++) m_lblDelayAdd[i].Init_Ctrl("¹ÙÅÁ", 11, FALSE, RGB(0xFF, 0xFF, 0xFF), RGB(0x40, 0x60, 0x40));
	for (int i = 0; i < 8; i++) m_stcDelayAdd[i].Init_Ctrl("¹ÙÅÁ", 11, TRUE, COLOR_DEFAULT, RGB(0xFF, 0xFF, 0xE0));

	
		
	m_grpTower.Init_Ctrl("¹ÙÅÁ", 12, TRUE, COLOR_DEFAULT, COLOR_DEFAULT);
	for (int i = 0; i < 10; i++) m_lblTower[i].Init_Ctrl("¹ÙÅÁ", 11, FALSE, RGB(0xFF, 0xFF, 0xFF), RGB(0x40, 0x40, 0x40));
	for (int i = 0; i < 6; i++) for (int j = 0; j < 4; j++) m_chkTower[i][j].Init_Ctrl("¹ÙÅÁ", 11, FALSE, COLOR_DEFAULT, RGB(0x00, 0xF0, 0x00), CCheckCS::emRed, 0);
	m_grpBuzzer.Init_Ctrl("¹ÙÅÁ", 12, TRUE, COLOR_DEFAULT, COLOR_DEFAULT);
	for (int i = 0; i < 11; i++) m_lblBuzzer[i].Init_Ctrl("¹ÙÅÁ", 11, FALSE, RGB(0xFF, 0xFF, 0xFF), RGB(0x40, 0x40, 0x40));
	for (int i = 0; i < 5; i++) for (int j = 0; j < 6; j++) m_chkBuzzer[i][j].Init_Ctrl("¹ÙÅÁ", 11, FALSE, COLOR_DEFAULT, RGB(0x00, 0xE0, 0xF0), CCheckCS::emRed, 0);

	m_grpHidden.Init_Ctrl("¹ÙÅÁ", 10, TRUE, COLOR_DEFAULT, COLOR_DEFAULT);
	m_lblPasswordOp.Init_Ctrl("¹ÙÅÁ", 11, FALSE, RGB(0xFF, 0xFF, 0xFF), RGB(0x60, 0x60, 0x60));
	m_stcPasswordOp.Init_Ctrl("¹ÙÅÁ", 11, TRUE, RGB(0xFF, 0xFF, 0xFF), RGB(0xC0, 0xC0, 0xC0));
	m_lblPasswordEngr.Init_Ctrl("¹ÙÅÁ", 11, FALSE, RGB(0xFF, 0xFF, 0xFF), RGB(0x60, 0x60, 0x60));
	m_edtPasswordEngr.Init_Ctrl("¹ÙÅÁ", 11, TRUE, COLOR_DEFAULT, COLOR_DEFAULT);
		
	m_grpResultTest.Init_Ctrl("¹ÙÅÁ", 12, TRUE, COLOR_DEFAULT, COLOR_DEFAULT);
	m_lblResultTest.Init_Ctrl("¹ÙÅÁ", 11, FALSE, RGB(0xFF, 0xFF, 0xFF), RGB(0x60, 0x60, 0x60));
	m_chkResultTestUse.Init_Ctrl("¹ÙÅÁ", 10, FALSE, RGB(0xFF, 0xFF, 0xFF), RGB(0x60, 0x60, 0x60), CCheckCS::emRed, 0);
	m_edtResultTest.Init_Ctrl("¹ÙÅÁ", 11, TRUE, COLOR_DEFAULT, COLOR_DEFAULT);

	for (int i = 0; i < 2; i++) m_stcZigData[i].Init_Ctrl("¹ÙÅÁ", 11, TRUE, COLOR_DEFAULT, RGB(0xD0, 0xD0, 0xD0));
	for (int i = 2; i < 4; i++) m_stcZigData[i].Init_Ctrl("¹ÙÅÁ", 11, TRUE, COLOR_DEFAULT, RGB(0xFF, 0xFF, 0xE0));

	for (int i = 0; i < 8; i++) m_stcTriggerTop[i].Init_Ctrl("¹ÙÅÁ", 11, TRUE, COLOR_DEFAULT, RGB(0xFF, 0xFF, 0xE0));
	for (int i = 0; i < 8; i++) m_stcTriggerBtm[i].Init_Ctrl("¹ÙÅÁ", 11, TRUE, COLOR_DEFAULT, RGB(0xFF, 0xFF, 0xE0));
	for (int i = 0; i < 8; i++) m_stcTriggerTop2[i].Init_Ctrl("¹ÙÅÁ", 11, TRUE, COLOR_DEFAULT, RGB(0xFF, 0xFF, 0xE0));

	m_stcElvData[0].Init_Ctrl("¹ÙÅÁ", 11, TRUE, COLOR_DEFAULT, RGB(0xD0, 0xD0, 0xD0));
	m_stcCleanerData.Init_Ctrl("¹ÙÅÁ", 11, TRUE, COLOR_DEFAULT, RGB(0xD0, 0xD0, 0xD0));

	m_stcMarkCount.Init_Ctrl("¹ÙÅÁ", 11, TRUE, COLOR_DEFAULT, RGB(0xD0, 0xD0, 0xD0));
	m_stcMarkTimeout.Init_Ctrl("¹ÙÅÁ", 11, TRUE, COLOR_DEFAULT, RGB(0xD0, 0xD0, 0xD0));
	
	m_chkTopVision.Init_Ctrl("¹ÙÅÁ", 11, TRUE, COLOR_DEFAULT, RGB(0x60, 0xF0, 0x80), CCheckCS::emRed, 0);
	m_chkBtmVision.Init_Ctrl("¹ÙÅÁ", 11, TRUE, COLOR_DEFAULT, RGB(0x60, 0xF0, 0x80), CCheckCS::emRed, 0);
	m_chkMarkUse.Init_Ctrl("¹ÙÅÁ", 11, TRUE, COLOR_DEFAULT, RGB(0x60, 0xF0, 0x80), CCheckCS::emRed, 0);
	m_chkTop2Vision.Init_Ctrl("¹ÙÅÁ", 11, TRUE, COLOR_DEFAULT, RGB(0x60, 0xF0, 0x80), CCheckCS::emRed, 0);

	m_chkUseMES.Init_Ctrl("¹ÙÅÁ", 11, TRUE, COLOR_DEFAULT, RGB(0xFF, 0xC0, 0x20), CCheckCS::emRed, 0);
	m_chkUseROS.Init_Ctrl("¹ÙÅÁ", 11, TRUE, COLOR_DEFAULT, RGB(0xFF, 0xC0, 0x20), CCheckCS::emRed, 0);
	m_chkUseMESLotEndSelect.Init_Ctrl("¹ÙÅÁ", 11, TRUE, COLOR_DEFAULT, RGB(0xFF, 0xC0, 0x20), CCheckCS::emRed, 0);
	
	m_chkUseBarcodeMGZ.Init_Ctrl("¹ÙÅÁ", 11, TRUE, COLOR_DEFAULT, RGB(0xFF, 0xC0, 0x20), CCheckCS::emRed, 0);
	m_chkUseBarcodeCtZig.Init_Ctrl("¹ÙÅÁ", 11, TRUE, COLOR_DEFAULT, RGB(0xFF, 0xC0, 0x20), CCheckCS::emRed, 0);

	m_chkAutoRecipeChange.Init_Ctrl("¹ÙÅÁ", 11, TRUE, COLOR_DEFAULT, RGB(0x90, 0x90, 0xF0), CCheckCS::emRed, 0);

	m_lstMdjIp.Init_Ctrl("¹ÙÅÁ", 11, TRUE, COLOR_DEFAULT, COLOR_DEFAULT);
	m_btnMdjDelete.Init_Ctrl("¹ÙÅÁ", 11, FALSE, COLOR_DEFAULT, COLOR_DEFAULT, 0, 0);
	m_btnMdjRefresh.Init_Ctrl("¹ÙÅÁ", 11, FALSE, COLOR_DEFAULT, COLOR_DEFAULT, 0, 0);

	m_grpUser.Init_Ctrl("¹ÙÅÁ", 11, TRUE, COLOR_DEFAULT, COLOR_DEFAULT);
	for (int i = 0; i < 3; i++) m_lblUser[i].Init_Ctrl("¹ÙÅÁ", 11, TRUE, RGB(0xFF, 0xFF, 0xFF), RGB(0x00, 0x10, 0xC0));
	m_edtUserId.Init_Ctrl("¹ÙÅÁ", 11, TRUE, RGB(0xFF, 0x00, 0x00), COLOR_DEFAULT);
	m_edtUserName.Init_Ctrl("¹ÙÅÁ", 11, TRUE, RGB(0x00, 0x00, 0xFF), COLOR_DEFAULT);
	for (int i = 0; i < 2; i++) m_rdoUser[i].Init_Ctrl("¹ÙÅÁ", 11, FALSE, RGB(0x00, 0x00, 0x00), RGB(0xC0, 0xC0, 0xC0), CRadioCS::emRed, 0);	// User
	m_btnSaveUser.Init_Ctrl("¹ÙÅÁ", 11, TRUE, COLOR_DEFAULT, COLOR_DEFAULT, 0, 0);

	m_chkNgRate.Init_Ctrl("¹ÙÅÁ", 11, TRUE, COLOR_DEFAULT, RGB(0xFF, 0xC0, 0x20), CCheckCS::emRed, 0);
	for (int i = 0; i < 2; i++) m_lblNgRate[i].Init_Ctrl("¹ÙÅÁ", 11, TRUE, RGB(0xFF, 0xFF, 0xFF), RGB(0xDF, 0x00, 0xC0));	
	for (int i = 0; i < 2; i++) m_stcNgRate[i].Init_Ctrl("¹ÙÅÁ", 11, TRUE, COLOR_DEFAULT, RGB(0xFF, 0xFF, 0xE0));
}


void CSetupEquipDlg::InitModelComboBox()
{

	CString sPathSource;
	sPathSource = gsCurrentDir + "\\System\\Model";

	for(int i=m_cboModelChange.GetCount()-1; i>=0; i--)
	{
		m_cboModelChange.DeleteString(i);
	}

	if (GetFileAttributes(sPathSource) == -1) return;	// µð·ºÅä¸® ¾øÀ½

	int nIndex = 0 ;

	CFileFind ff;

	BOOL bFile = ff.FindFile(sPathSource + _T("\\*.*"));

	while(bFile)
	{
		bFile = ff.FindNextFile();

		CString str;	// = ff.GetFileName();

		if(ff.IsDots()) continue;

		if(ff.IsDirectory()){
			str = ff.GetFileName();
			m_cboModelChange.AddString(str);
		}

		//str = str.Left(str.ReverseFind(_T('.')));

		//m_cboModelChange.AddString(str);

	}
	ff.Close();
}

BOOL CSetupEquipDlg::OnInitDialog() 
{
	CDialogEx::OnInitDialog();

	// TODO:  ¿©±â¿¡ Ãß°¡ ÃÊ±âÈ­ ÀÛ¾÷À» Ãß°¡ÇÕ´Ï´Ù.
	SetWindowPos(this, 0, 0, 0, 0, SWP_NOSIZE | SWP_NOZORDER);

	Initial_Controls();

	return TRUE;  // return TRUE unless you set the focus to a control
	// ¿¹¿Ü: OCX ¼Ó¼º ÆäÀÌÁö´Â FALSE¸¦ ¹ÝÈ¯ÇØ¾ß ÇÕ´Ï´Ù.
}

BOOL CSetupEquipDlg::PreTranslateMessage(MSG* pMsg) 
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

void CSetupEquipDlg::OnShowWindow(BOOL bShow, UINT nStatus) 
{
	CDialogEx::OnShowWindow(bShow, nStatus);

	if (!bShow) return;

	Display_EquipData();

	m_grpHidden.ShowWindow(SW_HIDE);
	m_lblPasswordOp.ShowWindow(SW_HIDE);
	m_stcPasswordOp.ShowWindow(SW_HIDE);
	m_lblPasswordEngr.ShowWindow(SW_HIDE);
	m_edtPasswordEngr.ShowWindow(SW_HIDE);

	m_grpResultTest.ShowWindow(SW_HIDE);
	m_lblResultTest.ShowWindow(SW_HIDE);
	m_chkResultTestUse.ShowWindow(SW_HIDE);
	m_edtResultTest.ShowWindow(SW_HIDE);

	m_chkDelayAllTop.ShowWindow(SW_HIDE);
	m_chkDelayAllTop2.ShowWindow(SW_HIDE);
	m_chkDelayAllBtm.ShowWindow(SW_HIDE);

	Disable_Ctrl(gData.nUserLevel != (int)eUserLevel::Enginneer);

}

void CSetupEquipDlg::OnStnClickedStcEquipName()
{
	CString strKey;
	if (g_objCommon.Show_KeyPad(strKey) != IDOK) return;

	m_stcEquipName.SetWindowText(strKey);

	m_strLog.Format("[Equip Mode] EquipName - %s ", strKey);
	g_objLogFile.Save_HandlerLog(m_strLog);
}

void CSetupEquipDlg::OnStnClickedStcMotionCheck()
{
	CString strOld, strNew;
	m_stcMotionCheck.GetWindowText(strOld);
	if (g_objCommon.Show_NumPad(strOld, strNew) != IDOK) return;

	m_stcMotionCheck.SetWindowText(strNew);
	
	m_strLog.Format("[Equip Mode] Motion Check Changed - %s ", strNew);
	g_objLogFile.Save_HandlerLog(m_strLog);

}


void CSetupEquipDlg::OnStcDelayAddClick(UINT nID)
{
	int ID = nID - IDC_STC_DELAY_ADD_0;

	CString strOld, strNew;
	m_stcDelayAdd[ID].GetWindowText(strOld);
	if (g_objCommon.Show_NumPad(strOld, strNew) != IDOK) return;
		
	m_stcDelayAdd[ID].SetWindowText(strNew);

	m_strLog.Format("[Equip Mode] Delay Add - %s ", strNew);
	g_objLogFile.Save_HandlerLog(m_strLog);	
}



void CSetupEquipDlg::OnStnClickedStcPasswordMt()
{
	CString strTemp, strData;

	if (g_objCommon.Show_NumPad("", strData) != IDOK) return;

	int nLen = strData.GetLength();
	if (nLen < 1) return;

	for (int i = 0; i < nLen; i++ ) {
		strTemp = strData.Mid(i, 1);
		if (strTemp < "0" || strTemp > "9") { AfxMessageBox("Password Input Error......"); return; }
	}
	m_stcPasswordOp.SetWindowText(strData);
}

void CSetupEquipDlg::OnStnClickedStcShowHidden()
{
	if (m_grpHidden.IsWindowVisible()) 
	{
		m_grpResultTest.ShowWindow(SW_HIDE);
		m_lblResultTest.ShowWindow(SW_HIDE);
		m_chkResultTestUse.ShowWindow(SW_HIDE);
		m_edtResultTest.ShowWindow(SW_HIDE);

		m_grpHidden.ShowWindow(SW_HIDE);
		m_lblPasswordOp.ShowWindow(SW_HIDE);
		m_stcPasswordOp.ShowWindow(SW_HIDE);

		if (gData.nUserLevel < eUserLevel::Maint) return;
		m_lblPasswordEngr.ShowWindow(SW_HIDE);
		m_edtPasswordEngr.ShowWindow(SW_HIDE);

		m_chkDelayAllTop.ShowWindow(SW_HIDE);
		m_chkDelayAllTop2.ShowWindow(SW_HIDE);
		m_chkDelayAllBtm.ShowWindow(SW_HIDE);
	} 
	else 
	{
		m_grpResultTest.ShowWindow(SW_SHOW);
		m_lblResultTest.ShowWindow(SW_SHOW);
		m_chkResultTestUse.ShowWindow(SW_SHOW);
		m_edtResultTest.ShowWindow(SW_SHOW);
		
		m_grpHidden.ShowWindow(SW_SHOW);
		m_lblPasswordOp.ShowWindow(SW_SHOW);
		m_stcPasswordOp.ShowWindow(SW_SHOW);
		if (gData.nUserLevel < eUserLevel::Maint) return;
		m_lblPasswordEngr.ShowWindow(SW_SHOW);
		m_edtPasswordEngr.ShowWindow(SW_SHOW);

		m_chkDelayAllTop.ShowWindow(SW_SHOW);
		m_chkDelayAllTop2.ShowWindow(SW_SHOW);
		m_chkDelayAllBtm.ShowWindow(SW_SHOW);
	}
}

///////////////////////////////////////////////////////////////////////////////
// User Functions

void CSetupEquipDlg::Display_EquipData()
{
	CString strData;
	EQUIP_DATA *pEquipData = g_objDataManager.Get_pEquipData();

	m_chkDelayAllTop.SetCheck(pEquipData->bDelayTop_All);
	m_chkDelayAllTop2.SetCheck(pEquipData->bDelayTop2_All);
	m_chkDelayAllBtm.SetCheck(pEquipData->bDelayBtm_All);

	m_stcEquipName.SetWindowText(pEquipData->sEquipName);
	m_stcEquipModel.SetWindowText(pEquipData->sModelName);
	
	strData.Format("%d", pEquipData->nNoWorkTime); m_stcNoWorkTime.SetWindowText(strData);

	strData.Format("%d", pEquipData->nSafetySwitchTime); m_stcSafetySwitch.SetWindowText(strData);

	m_rdoDoorLock[(int)pEquipData->bUseDoorLock].SetCheck(TRUE);
	strData.Format("%d", gData.nDoorLockTime);	m_stcDoorLockTime.SetWindowText(strData);

	strData.Format("%0.3lf", gAlm.dMotionChkPos);	 m_stcMotionCheck.SetWindowText(strData);

	strData.Format("%d", pEquipData->nInspectTimeOut);	 m_stcInspectWait.SetWindowText(strData);
	strData.Format("%d", pEquipData->nRosTimeOut);	 m_stcRosWait.SetWindowText(strData);

	
	strData.Format("%d", pEquipData->nZigArrayX); m_stcZigData[0].SetWindowText(strData);
	strData.Format("%d", pEquipData->nZigArrayY); m_stcZigData[1].SetWindowText(strData);
	strData.Format("%0.2lf", pEquipData->dZigPitchX); m_stcZigData[2].SetWindowText(strData);
	strData.Format("%0.2lf", pEquipData->dZigPitchY); m_stcZigData[3].SetWindowText(strData);
	
	strData.Format("%0.2lf",	pEquipData->dTopStartZ); m_stcTriggerTop[0].SetWindowText(strData);
	strData.Format("%02d",		pEquipData->nTopCount); m_stcTriggerTop[1].SetWindowText(strData);
	strData.Format("%0.2lf",	pEquipData->dTopPeriod); m_stcTriggerTop[2].SetWindowText(strData);
	strData.Format("%0.2lf",	pEquipData->dTopVelocity); m_stcTriggerTop[3].SetWindowText(strData);
	strData.Format("%0.2lf",	pEquipData->dTopStartX); m_stcTriggerTop[4].SetWindowText(strData);
	strData.Format("%0.2lf",	pEquipData->dTopStartY); m_stcTriggerTop[5].SetWindowText(strData);
	strData.Format("%0.2lf",	pEquipData->dTopPitchX); m_stcTriggerTop[6].SetWindowText(strData);
	strData.Format("%0.2lf",	pEquipData->dTopPitchY); m_stcTriggerTop[7].SetWindowText(strData);
	
	strData.Format("%0.2lf",	pEquipData->dBtmStartZ);	m_stcTriggerBtm[0].SetWindowText(strData);
	strData.Format("%02d",		pEquipData->nBtmCount);		m_stcTriggerBtm[1].SetWindowText(strData);
	strData.Format("%0.2lf",	pEquipData->dBtmPeriod);	m_stcTriggerBtm[2].SetWindowText(strData);
	strData.Format("%0.2lf",	pEquipData->dBtmVelocity);	m_stcTriggerBtm[3].SetWindowText(strData);
	strData.Format("%0.2lf",	pEquipData->dBtmStartX);	m_stcTriggerBtm[4].SetWindowText(strData);
	strData.Format("%0.2lf",	pEquipData->dBtmStartY);	m_stcTriggerBtm[5].SetWindowText(strData);
	strData.Format("%0.2lf",	pEquipData->dBtmPitchX);	m_stcTriggerBtm[6].SetWindowText(strData);
	strData.Format("%0.2lf",	pEquipData->dBtmPitchY);	m_stcTriggerBtm[7].SetWindowText(strData);
		
	strData.Format("%0.2lf",	pEquipData->dTop2StartZ); m_stcTriggerTop2[0].SetWindowText(strData);
	strData.Format("%02d",		pEquipData->nTop2Count); m_stcTriggerTop2[1].SetWindowText(strData);
	strData.Format("%0.2lf",	pEquipData->dTop2Period); m_stcTriggerTop2[2].SetWindowText(strData);
	strData.Format("%0.2lf",	pEquipData->dTop2Velocity); m_stcTriggerTop2[3].SetWindowText(strData);
	strData.Format("%0.2lf",	pEquipData->dTop2StartX); m_stcTriggerTop2[4].SetWindowText(strData);
	strData.Format("%0.2lf",	pEquipData->dTop2StartY); m_stcTriggerTop2[5].SetWindowText(strData);
	strData.Format("%0.2lf",	pEquipData->dTop2PitchX); m_stcTriggerTop2[6].SetWindowText(strData);
	strData.Format("%0.2lf",	pEquipData->dTop2PitchY); m_stcTriggerTop2[7].SetWindowText(strData);

	strData.Format("%0.2lf", pEquipData->dElevPitchZ); m_stcElvData[0].SetWindowText(strData);
	strData.Format("%02d", pEquipData->nCleanRepeat); m_stcCleanerData.SetWindowText(strData);

	strData.Format("%02d", pEquipData->nMarkCount); m_stcMarkCount.SetWindowText(strData);
	strData.Format("%02d", pEquipData->nMarkTimeout); m_stcMarkTimeout.SetWindowText(strData);
	
	strData.Format("%0.2lf", pEquipData->dNgRate); m_stcNgRate[0].SetWindowText(strData);
	strData.Format("%02d", pEquipData->nMinLensCount); m_stcNgRate[1].SetWindowText(strData);
	
	m_chkTopVision.SetCheck(pEquipData->bUseTopVision);
	m_chkBtmVision.SetCheck(pEquipData->bUseBtmVision);
	m_chkTop2Vision.SetCheck(pEquipData->bUseTop2Vision);
	m_chkMarkUse.SetCheck(pEquipData->bUseMark);
	
	for (int i = 0; i < 6; i++) for (int j = 0; j < 4; j++) m_chkTower[i][j].SetCheck(pEquipData->bTower[i][j]);
	for (int i = 0; i < 5; i++) for (int j = 0; j < 6; j++) m_chkBuzzer[i][j].SetCheck(pEquipData->bBuzzer[i][j]);
		
	
	m_chkUseMES.SetCheck(pEquipData->bUseMES);
	m_chkUseROS.SetCheck(pEquipData->bUseROS);
	m_chkUseMESLotEndSelect.SetCheck(pEquipData->bLotEndSelect);
	m_chkUseBarcodeMGZ.SetCheck(pEquipData->bUseBarcodeMGZ);
	m_chkUseBarcodeCtZig.SetCheck(pEquipData->bUseBarcodeCtZig);
		
	m_chkNgRate.SetCheck(pEquipData->bUseNgRateAlarm);

	m_chkAutoRecipeChange.SetCheck(pEquipData->bUseAutoRecipeChange);
	
	for (int i = 0; i < 8; i++) 
	{
		strData.Format("%d", pEquipData->nDelayAdd[i]);
		m_stcDelayAdd[i].SetWindowText(strData);
	}

	m_chkResultTestUse.SetCheck(pEquipData->bResultTestUse);
	strData.Format("%d", pEquipData->nResultTestNg); m_edtResultTest.SetWindowText(strData);
	
	m_edtPasswordEngr.SetWindowText(pEquipData->sPassword);

	
}

void CSetupEquipDlg::Save_EquipData()
{
	EQUIP_DATA *pEquipData = g_objDataManager.Get_pEquipData();

	CString strKey, strData, strModel;
	int nData;
	double dData;

	CIniFileCS INI(gsCurrentDir + "\\System\\EquipData.ini");
	if (!INI.Check_File()) { AfxMessageBox("EquipData.ini File Not Found!!!"); return ; }

	
	m_stcEquipName.GetWindowText(strData); INI.Set_String("EQUIPMENT", "NAME", strData);
	m_stcEquipModel.GetWindowText(strModel); INI.Set_String("EQUIPMENT", "MODEL", strModel);
	pEquipData->sModelName = strModel;


	CSingleLensDlg *pMainDlg = (CSingleLensDlg*)AfxGetMainWnd();
	pMainDlg->Display_EquipName();

	if(m_rdoDoorLock[0].GetCheck())
	{
		pEquipData->bUseDoorLock = FALSE;
		INI.Set_Bool("EQUIPMENT", "DOOR_LOCK", FALSE);
		g_objCommon.Locking_MainDoor(FALSE);
	}
	else
	{
		pEquipData->bUseDoorLock = TRUE;
		INI.Set_Bool("EQUIPMENT", "DOOR_LOCK", TRUE);
		g_objCommon.Locking_MainDoor(TRUE);
	}

	m_stcMotionCheck.GetWindowText(strData); dData = atof(strData); INI.Set_Double("EQUIPMENT", "MOTION_CHECK", dData, "%0.3lf");

	m_stcInspectWait.GetWindowText(strData); nData = atoi(strData); INI.Set_Integer("EQUIPMENT", "INSPECT_TIMEOUT", nData); pEquipData->nInspectTimeOut = nData;
	m_stcRosWait.GetWindowText(strData); nData = atoi(strData); INI.Set_Integer("EQUIPMENT", "ROS_TIMEOUT", nData); pEquipData->nRosTimeOut = nData;
	
	m_stcDoorLockTime.GetWindowText(strData); gData.nDoorLockTime = atoi(strData);
	INI.Set_Integer("EQUIPMENT", "DOOR_LOCK_TIME", gData.nDoorLockTime);

	m_stcMotionCheck.GetWindowText(strData); dData = atof(strData); INI.Set_Double("EQUIPMENT", "MOTION_CHECK", dData); gAlm.dMotionChkPos = dData;

	m_stcInspectWait.GetWindowText(strData); nData = atoi(strData); INI.Set_Integer("EQUIPMENT", "INSPECT_TIMEOUT", nData); pEquipData->nInspectTimeOut = nData;
	m_stcRosWait.GetWindowText(strData); nData = atoi(strData); INI.Set_Integer("EQUIPMENT", "ROS_TIMEOUT", nData); pEquipData->nRosTimeOut = nData;

	
	m_stcZigData[0].GetWindowText(strData); nData = atoi(strData); INI.Set_Integer ("COAT_ZIG", "ARRAY_X", nData);pEquipData->nZigArrayX = nData; gData.nLensCntX = pEquipData->nZigArrayX;
	m_stcZigData[1].GetWindowText(strData); nData = atoi(strData); INI.Set_Integer ("COAT_ZIG", "ARRAY_Y", nData);pEquipData->nZigArrayY = nData; gData.nLensCntY = pEquipData->nZigArrayY;
	
	m_stcZigData[2].GetWindowText(strData); dData = atof(strData); INI.Set_Double ("COAT_ZIG", "PITCH_X", dData, "%0.2lf");pEquipData->dZigPitchX = dData;
	m_stcZigData[3].GetWindowText(strData); dData = atof(strData); INI.Set_Double ("COAT_ZIG", "PITCH_Y", dData, "%0.2lf");pEquipData->dZigPitchY = dData;
	
	m_stcTriggerTop[0].GetWindowText(strData); dData = atof(strData); INI.Set_Double ("TRIGGER", "TOP_START_Z",		dData, "%0.2lf");pEquipData->dTopStartZ = dData;
	m_stcTriggerTop[1].GetWindowText(strData); nData = atoi(strData); INI.Set_Integer("TRIGGER", "TOP_COUNT",		nData);			 pEquipData->nTopCount = nData;
	m_stcTriggerTop[2].GetWindowText(strData); dData = atof(strData); INI.Set_Double ("TRIGGER", "TOP_PERIOD",		dData, "%0.2lf");pEquipData->dTopPeriod = dData;
	m_stcTriggerTop[3].GetWindowText(strData); dData = atof(strData); INI.Set_Double ("TRIGGER", "TOP_VEL",			dData, "%0.2lf");pEquipData->dTopVelocity = dData;
	m_stcTriggerTop[4].GetWindowText(strData); dData = atof(strData); INI.Set_Double ("TRIGGER", "TOP_START_X",		dData, "%0.2lf");pEquipData->dTopStartX = dData;
	m_stcTriggerTop[5].GetWindowText(strData); dData = atof(strData); INI.Set_Double ("TRIGGER", "TOP_START_Y",		dData, "%0.2lf");pEquipData->dTopStartY = dData;
	m_stcTriggerTop[6].GetWindowText(strData); dData = atof(strData); INI.Set_Double ("TRIGGER", "TOP_PITCH_X",		dData, "%0.2lf");pEquipData->dTopPitchX = dData;
	m_stcTriggerTop[7].GetWindowText(strData); dData = atof(strData); INI.Set_Double ("TRIGGER", "TOP_PITCH_Y",		dData, "%0.2lf");pEquipData->dTopPitchY = dData;
	
	m_stcTriggerBtm[0].GetWindowText(strData); dData = atof(strData); INI.Set_Double ("TRIGGER", "BTM_START_Z",  dData, "%0.2lf");pEquipData->dBtmStartZ = dData;
	m_stcTriggerBtm[1].GetWindowText(strData); nData = atoi(strData); INI.Set_Integer("TRIGGER", "BTM_COUNT",	 nData);		  pEquipData->nBtmCount = nData;
	m_stcTriggerBtm[2].GetWindowText(strData); dData = atof(strData); INI.Set_Double ("TRIGGER", "BTM_PERIOD",   dData, "%0.2lf");pEquipData->dBtmPeriod = dData;
	m_stcTriggerBtm[3].GetWindowText(strData); dData = atof(strData); INI.Set_Double ("TRIGGER", "BTM_VEL",		 dData, "%0.2lf");pEquipData->dBtmVelocity = dData;
	m_stcTriggerBtm[4].GetWindowText(strData); dData = atof(strData); INI.Set_Double ("TRIGGER", "BTM_START_X",  dData, "%0.2lf");pEquipData->dBtmStartX = dData;
	m_stcTriggerBtm[5].GetWindowText(strData); dData = atof(strData); INI.Set_Double ("TRIGGER", "BTM_START_Y",	 dData, "%0.2lf");pEquipData->dBtmStartY = dData;
	m_stcTriggerBtm[6].GetWindowText(strData); dData = atof(strData); INI.Set_Double ("TRIGGER", "BTM_PITCH_X",  dData, "%0.2lf");pEquipData->dBtmPitchX = dData;
	m_stcTriggerBtm[7].GetWindowText(strData); dData = atof(strData); INI.Set_Double ("TRIGGER", "BTM_PITCH_Y",	 dData, "%0.2lf");pEquipData->dBtmPitchY = dData;
	
	m_stcTriggerTop2[0].GetWindowText(strData); dData = atof(strData); INI.Set_Double ("TRIGGER", "TOP2_START_Z",		dData, "%0.2lf");pEquipData->dTop2StartZ = dData;
	m_stcTriggerTop2[1].GetWindowText(strData); nData = atoi(strData); INI.Set_Integer("TRIGGER", "TOP2_COUNT",		nData);				 pEquipData->nTop2Count = nData;
	m_stcTriggerTop2[2].GetWindowText(strData); dData = atof(strData); INI.Set_Double ("TRIGGER", "TOP2_PERIOD",		dData, "%0.2lf");pEquipData->dTop2Period = dData;
	m_stcTriggerTop2[3].GetWindowText(strData); dData = atof(strData); INI.Set_Double ("TRIGGER", "TOP2_VEL",			dData, "%0.2lf");pEquipData->dTop2Velocity = dData;
	m_stcTriggerTop2[4].GetWindowText(strData); dData = atof(strData); INI.Set_Double ("TRIGGER", "TOP2_START_X",		dData, "%0.2lf");pEquipData->dTop2StartX = dData;
	m_stcTriggerTop2[5].GetWindowText(strData); dData = atof(strData); INI.Set_Double ("TRIGGER", "TOP2_START_Y",		dData, "%0.2lf");pEquipData->dTop2StartY = dData;
	m_stcTriggerTop2[6].GetWindowText(strData); dData = atof(strData); INI.Set_Double ("TRIGGER", "TOP2_PITCH_X",		dData, "%0.2lf");pEquipData->dTop2PitchX = dData;
	m_stcTriggerTop2[7].GetWindowText(strData); dData = atof(strData); INI.Set_Double ("TRIGGER", "TOP2_PITCH_Y",		dData, "%0.2lf");pEquipData->dTop2PitchY = dData;
	
	m_stcElvData[0].GetWindowText(strData); dData = atof(strData); INI.Set_Double ("ELEVATOR", "PITCH_Z", dData, "%0.2lf"); pEquipData->dElevPitchZ = dData;
	
	m_stcCleanerData.GetWindowText(strData); nData = atoi(strData); INI.Set_Integer ("CLEAN", "REPEAT", nData); pEquipData->nCleanRepeat = nData;
	
	m_stcNgRate[0].GetWindowText(strData); dData = atof(strData); INI.Set_Double ("NG_ALARM", "RATE", dData, "%0.2lf"); pEquipData->dNgRate = dData;
	m_stcNgRate[1].GetWindowText(strData); nData = atoi(strData); INI.Set_Integer ("NG_ALARM", "MIN_LENS_COUNT", nData); pEquipData->nMinLensCount = nData;


		
	pEquipData->bUseTopVision = m_chkTopVision.GetCheck();INI.Set_Bool("OPTION", "TOP_VISION", pEquipData->bUseTopVision);	 
	pEquipData->bUseBtmVision = m_chkBtmVision.GetCheck();INI.Set_Bool("OPTION", "BTM_VISION", pEquipData->bUseBtmVision);
	pEquipData->bUseMark = m_chkMarkUse.GetCheck(); INI.Set_Bool("OPTION", "MARK_USE", pEquipData->bUseMark);
	pEquipData->bUseTop2Vision = m_chkTop2Vision.GetCheck();INI.Set_Bool("OPTION", "TOP2_VISION", pEquipData->bUseTop2Vision);	 

	pEquipData->bUseAutoRecipeChange = m_chkAutoRecipeChange.GetCheck();INI.Set_Bool("OPTION", "AUTO_RECIPE_CHANGE", pEquipData->bUseAutoRecipeChange);	 

	pEquipData->bUseMES = m_chkUseMES.GetCheck();INI.Set_Bool("OPTION", "MES_USE", pEquipData->bUseMES);
	pEquipData->bUseROS = m_chkUseROS.GetCheck();INI.Set_Bool("OPTION", "ROS_USE", pEquipData->bUseROS);

	pEquipData->bUseNgRateAlarm = m_chkNgRate.GetCheck();INI.Set_Bool("OPTION", "NG_RATE_ALARM", pEquipData->bUseNgRateAlarm);


	pEquipData->bLotEndSelect = m_chkUseMESLotEndSelect.GetCheck();INI.Set_Bool("OPTION", "LOT_END_SELECT", pEquipData->bLotEndSelect);
	pEquipData->bUseBarcodeMGZ = m_chkUseBarcodeMGZ.GetCheck();INI.Set_Bool("OPTION", "BARCODE_MGZ_USE", pEquipData->bUseBarcodeMGZ);
	pEquipData->bUseBarcodeCtZig = m_chkUseBarcodeCtZig.GetCheck(); INI.Set_Bool("OPTION", "BARCODE_ZIG_USE", pEquipData->bUseBarcodeCtZig);
	
	m_stcDelayAdd[0].GetWindowText(strData); nData = atoi(strData); INI.Set_Integer("DELAY_ADD", "FEEDER_CLOSE", nData);
	m_stcDelayAdd[1].GetWindowText(strData); nData = atoi(strData); INI.Set_Integer("DELAY_ADD", "FEEDER_OPEN", nData);
	m_stcDelayAdd[2].GetWindowText(strData); nData = atoi(strData); INI.Set_Integer("DELAY_ADD", "TRAY_PICKER_CLOSE", nData);
	m_stcDelayAdd[3].GetWindowText(strData); nData = atoi(strData); INI.Set_Integer("DELAY_ADD", "TRAY_PICKER_OPEN", nData);
	m_stcDelayAdd[4].GetWindowText(strData); nData = atoi(strData); INI.Set_Integer("DELAY_ADD", "INDEX_ALIGN_IN", nData);
	m_stcDelayAdd[5].GetWindowText(strData); nData = atoi(strData); INI.Set_Integer("DELAY_ADD", "INDEX_ALIGN_OUT", nData);
	m_stcDelayAdd[6].GetWindowText(strData); nData = atoi(strData); INI.Set_Integer("DELAY_ADD", "TOP_START", nData);
	m_stcDelayAdd[7].GetWindowText(strData); nData = atoi(strData); INI.Set_Integer("DELAY_ADD", "BTM_START", nData);
	
	for (int i = 0; i < 6; i++) for (int j = 0; j < 4; j++) { strKey.Format("%d%d", i, j); INI.Set_Bool("TOWER", strKey, m_chkTower[i][j].GetCheck()); }
	for (int i = 0; i < 5; i++) for (int j = 0; j < 6; j++) { strKey.Format("%d%d", i, j); INI.Set_Bool("BUZZER", strKey, m_chkBuzzer[i][j].GetCheck()); }
	
	
	m_edtPasswordEngr.GetWindowText(strData); INI.Set_String("HIDDEN", "PASSWORD", strData); pEquipData->sPassword = strData;
		
	pEquipData->bResultTestUse = m_chkResultTestUse.GetCheck();
	m_edtResultTest.GetWindowText(strData); nData = atoi(strData); INI.Set_Integer("RESULT_TEST", "RESULT_NG", nData);
	
	CString sPathSource;
	sPathSource = gsCurrentDir + "\\System\\Model\\";
	sPathSource += strModel;
	sPathSource += _T("\\");
	Save_ModelEquipData(sPathSource);

	Cancel_EquipData();

	g_objCommon.Backup_File(gsCurrentDir + "\\System", "EquipData");

}



void CSetupEquipDlg::Save_ModelEquipData(CString sPath)
{
	CString strKey, strData;
	int nData;
	double dData;

	EQUIP_DATA *pEquipData = g_objDataManager.Get_pEquipData();

	CIniFileCS INI(sPath + "EquipData.ini");
	if (!INI.Check_File()) {
		AfxMessageBox("EquipData.ini File Not Found!!");
		return;
	}

	m_stcEquipName.GetWindowText(strData); INI.Set_String("EQUIPMENT", "NAME", strData);
	m_stcEquipModel.GetWindowText(strData); INI.Set_String("EQUIPMENT", "MODEL", strData);
	pEquipData->sModelName = strData;		

	m_stcNoWorkTime.GetWindowText(strData); nData = atoi(strData); INI.Set_Integer("EQUIPMENT", "NO_WORK_TIME", nData);
	m_stcSafetySwitch.GetWindowText(strData); nData = atoi(strData); INI.Set_Integer("EQUIPMENT", "SAFETY_SWITCH_TIME", nData);
	m_stcMotionCheck.GetWindowText(strData); dData = atof(strData); INI.Set_Double("EQUIPMENT", "MOTION_CHECK", dData); gAlm.dMotionChkPos = dData;

	m_stcInspectWait.GetWindowText(strData); nData = atoi(strData); INI.Set_Integer("EQUIPMENT", "INSPECT_TIMEOUT", nData); pEquipData->nInspectTimeOut = nData;
	m_stcRosWait.GetWindowText(strData); nData = atoi(strData); INI.Set_Integer("EQUIPMENT", "ROS_TIMEOUT", nData); pEquipData->nRosTimeOut = nData;
		
	m_stcZigData[0].GetWindowText(strData); nData = atoi(strData); INI.Set_Integer ("COAT_ZIG", "ARRAY_X", nData);pEquipData->nZigArrayX = nData;
	m_stcZigData[1].GetWindowText(strData); nData = atoi(strData); INI.Set_Integer ("COAT_ZIG", "ARRAY_Y", nData);pEquipData->nZigArrayY = nData;
	m_stcZigData[2].GetWindowText(strData); dData = atof(strData); INI.Set_Double ("COAT_ZIG", "PITCH_X", dData, "%0.2lf");pEquipData->dZigPitchX = dData;
	m_stcZigData[3].GetWindowText(strData); dData = atof(strData); INI.Set_Double ("COAT_ZIG", "PITCH_Y", dData, "%0.2lf");pEquipData->dZigPitchY = dData;

	m_stcTriggerTop[0].GetWindowText(strData); dData = atof(strData); INI.Set_Double ("TRIGGER", "TOP_START_Z",		dData, "%0.2lf");pEquipData->dTopStartZ = dData;
	m_stcTriggerTop[1].GetWindowText(strData); nData = atoi(strData); INI.Set_Integer("TRIGGER", "TOP_COUNT",		nData);			 pEquipData->nTopCount = nData;
	m_stcTriggerTop[2].GetWindowText(strData); dData = atof(strData); INI.Set_Double ("TRIGGER", "TOP_PERIOD",		dData, "%0.2lf");pEquipData->dTopPeriod = dData;
	m_stcTriggerTop[3].GetWindowText(strData); dData = atof(strData); INI.Set_Double ("TRIGGER", "TOP_VEL",			dData, "%0.2lf");pEquipData->dTopVelocity = dData;
	m_stcTriggerTop[4].GetWindowText(strData); dData = atof(strData); INI.Set_Double ("TRIGGER", "TOP_START_X",		dData, "%0.2lf");pEquipData->dTopStartX = dData;
	m_stcTriggerTop[5].GetWindowText(strData); dData = atof(strData); INI.Set_Double ("TRIGGER", "TOP_START_Y",		dData, "%0.2lf");pEquipData->dTopStartY = dData;
	m_stcTriggerTop[6].GetWindowText(strData); dData = atof(strData); INI.Set_Double ("TRIGGER", "TOP_PITCH_X",		dData, "%0.2lf");pEquipData->dTopPitchX = dData;
	m_stcTriggerTop[7].GetWindowText(strData); dData = atof(strData); INI.Set_Double ("TRIGGER", "TOP_PITCH_Y",		dData, "%0.2lf");pEquipData->dTopPitchY = dData;

	m_stcTriggerBtm[0].GetWindowText(strData); dData = atof(strData); INI.Set_Double ("TRIGGER", "BTM_START_Z",  dData, "%0.2lf");pEquipData->dBtmStartZ = dData;
	m_stcTriggerBtm[1].GetWindowText(strData); nData = atoi(strData); INI.Set_Integer("TRIGGER", "BTM_COUNT",	 nData);		  pEquipData->nBtmCount = nData;
	m_stcTriggerBtm[2].GetWindowText(strData); dData = atof(strData); INI.Set_Double ("TRIGGER", "BTM_PERIOD",   dData, "%0.2lf");pEquipData->dBtmPeriod = dData;
	m_stcTriggerBtm[3].GetWindowText(strData); dData = atof(strData); INI.Set_Double ("TRIGGER", "BTM_VEL",		 dData, "%0.2lf");pEquipData->dBtmVelocity = dData;
	m_stcTriggerBtm[4].GetWindowText(strData); dData = atof(strData); INI.Set_Double ("TRIGGER", "BTM_START_X",  dData, "%0.2lf");pEquipData->dBtmStartX = dData;
	m_stcTriggerBtm[5].GetWindowText(strData); dData = atof(strData); INI.Set_Double ("TRIGGER", "BTM_START_Y",	 dData, "%0.2lf");pEquipData->dBtmStartY = dData;
	m_stcTriggerBtm[6].GetWindowText(strData); dData = atof(strData); INI.Set_Double ("TRIGGER", "BTM_PITCH_X",  dData, "%0.2lf");pEquipData->dBtmPitchX = dData;
	m_stcTriggerBtm[7].GetWindowText(strData); dData = atof(strData); INI.Set_Double ("TRIGGER", "BTM_PITCH_Y",	 dData, "%0.2lf");pEquipData->dBtmPitchY = dData;
	
	m_stcTriggerTop2[0].GetWindowText(strData); dData = atof(strData); INI.Set_Double ("TRIGGER", "TOP2_START_Z",		dData, "%0.2lf");pEquipData->dTop2StartZ = dData;
	m_stcTriggerTop2[1].GetWindowText(strData); nData = atoi(strData); INI.Set_Integer("TRIGGER", "TOP2_COUNT",		nData);				 pEquipData->nTop2Count = nData;
	m_stcTriggerTop2[2].GetWindowText(strData); dData = atof(strData); INI.Set_Double ("TRIGGER", "TOP2_PERIOD",		dData, "%0.2lf");pEquipData->dTop2Period = dData;
	m_stcTriggerTop2[3].GetWindowText(strData); dData = atof(strData); INI.Set_Double ("TRIGGER", "TOP2_VEL",			dData, "%0.2lf");pEquipData->dTop2Velocity = dData;
	m_stcTriggerTop2[4].GetWindowText(strData); dData = atof(strData); INI.Set_Double ("TRIGGER", "TOP2_START_X",		dData, "%0.2lf");pEquipData->dTop2StartX = dData;
	m_stcTriggerTop2[5].GetWindowText(strData); dData = atof(strData); INI.Set_Double ("TRIGGER", "TOP2_START_Y",		dData, "%0.2lf");pEquipData->dTop2StartY = dData;
	m_stcTriggerTop2[6].GetWindowText(strData); dData = atof(strData); INI.Set_Double ("TRIGGER", "TOP2_PITCH_X",		dData, "%0.2lf");pEquipData->dTop2PitchX = dData;
	m_stcTriggerTop2[7].GetWindowText(strData); dData = atof(strData); INI.Set_Double ("TRIGGER", "TOP2_PITCH_Y",		dData, "%0.2lf");pEquipData->dTop2PitchY = dData;
	
	m_stcElvData[0].GetWindowText(strData); dData = atof(strData); INI.Set_Double ("ELEVATOR", "PITCH_Z", dData, "%0.2lf"); pEquipData->dElevPitchZ = dData;
	m_stcCleanerData.GetWindowText(strData); nData = atoi(strData); INI.Set_Integer ("CLEAN", "REPEAT", nData); pEquipData->nCleanRepeat = nData;
	
	m_stcNgRate[0].GetWindowText(strData); dData = atof(strData); INI.Set_Double ("NG_ALARM", "RATE", dData, "%0.2lf"); pEquipData->dNgRate = dData;
	m_stcNgRate[1].GetWindowText(strData); nData = atoi(strData); INI.Set_Integer ("NG_ALARM", "MIN_LENS_COUNT", nData); pEquipData->nMinLensCount = nData;


	pEquipData->bUseTopVision = m_chkTopVision.GetCheck();INI.Set_Bool("OPTION", "TOP_VISION", pEquipData->bUseTopVision);	 
	pEquipData->bUseBtmVision = m_chkBtmVision.GetCheck();INI.Set_Bool("OPTION", "BTM_VISION", pEquipData->bUseBtmVision);
	pEquipData->bUseMark = m_chkMarkUse.GetCheck(); INI.Set_Bool("OPTION", "MARK_USE", pEquipData->bUseMark);
	pEquipData->bUseTop2Vision = m_chkTop2Vision.GetCheck();INI.Set_Bool("OPTION", "TOP2_VISION", pEquipData->bUseTop2Vision);

	pEquipData->bUseNgRateAlarm = m_chkNgRate.GetCheck();INI.Set_Bool("OPTION", "NG_RATE_ALARM", pEquipData->bUseNgRateAlarm);

	pEquipData->bUseMES = m_chkUseMES.GetCheck();INI.Set_Bool("OPTION", "MES_USE", pEquipData->bUseMES);
	pEquipData->bUseROS = m_chkUseROS.GetCheck();INI.Set_Bool("OPTION", "ROS_USE", pEquipData->bUseROS);
	pEquipData->bLotEndSelect = m_chkUseMESLotEndSelect.GetCheck();INI.Set_Bool("OPTION", "LOT_END_SELECT", pEquipData->bLotEndSelect);
	pEquipData->bUseBarcodeMGZ = m_chkUseBarcodeMGZ.GetCheck();INI.Set_Bool("OPTION", "BARCODE_MGZ_USE", pEquipData->bUseBarcodeMGZ);
	pEquipData->bUseBarcodeCtZig = m_chkUseBarcodeCtZig.GetCheck(); INI.Set_Bool("OPTION", "BARCODE_ZIG_USE", pEquipData->bUseBarcodeCtZig);

	pEquipData->bUseAutoRecipeChange = m_chkAutoRecipeChange.GetCheck();INI.Set_Bool("OPTION", "AUTO_RECIPE_CHANGE", pEquipData->bUseAutoRecipeChange);	 
	
	m_stcDelayAdd[0].GetWindowText(strData); nData = atoi(strData); INI.Set_Integer("DELAY_ADD", "FEEDER_CLOSE", nData);
	m_stcDelayAdd[1].GetWindowText(strData); nData = atoi(strData); INI.Set_Integer("DELAY_ADD", "FEEDER_OPEN", nData);
	m_stcDelayAdd[2].GetWindowText(strData); nData = atoi(strData); INI.Set_Integer("DELAY_ADD", "TRAY_PICKER_CLOSE", nData);
	m_stcDelayAdd[3].GetWindowText(strData); nData = atoi(strData); INI.Set_Integer("DELAY_ADD", "TRAY_PICKER_OPEN", nData);
	m_stcDelayAdd[4].GetWindowText(strData); nData = atoi(strData); INI.Set_Integer("DELAY_ADD", "INDEX_ALIGN_IN", nData);
	m_stcDelayAdd[5].GetWindowText(strData); nData = atoi(strData); INI.Set_Integer("DELAY_ADD", "INDEX_ALIGN_OUT", nData);
	m_stcDelayAdd[6].GetWindowText(strData); nData = atoi(strData); INI.Set_Integer("DELAY_ADD", "TOP_START", nData);
	m_stcDelayAdd[7].GetWindowText(strData); nData = atoi(strData); INI.Set_Integer("DELAY_ADD", "BTM_START", nData);
		
	for (int i = 0; i < 6; i++) for (int j = 0; j < 4; j++) { strKey.Format("%d%d", i, j); INI.Set_Bool("TOWER", strKey, m_chkTower[i][j].GetCheck()); }
	for (int i = 0; i < 5; i++) for (int j = 0; j < 6; j++) { strKey.Format("%d%d", i, j); INI.Set_Bool("BUZZER", strKey, m_chkBuzzer[i][j].GetCheck()); }
		
	pEquipData->bResultTestUse = m_chkResultTestUse.GetCheck();
	m_edtResultTest.GetWindowText(strData); nData = atoi(strData); INI.Set_Integer("RESULT_TEST", "RESULT_NG", nData);


	CIniFileCS INI2(gsCurrentDir + "\\System\\MarkData"+".ini");
	if (!INI2.Check_File()) { AfxMessageBox("MarkData.ini File Not Found!!!"); return; }

	m_stcMarkCount.GetWindowText(strData); nData = atoi(strData); INI2.Set_Integer ("MARKER", "COUNT", nData); pEquipData->nMarkCount = nData;
	m_stcMarkTimeout.GetWindowText(strData); nData = atoi(strData); INI2.Set_Integer ("MARKER", "TIMEOUT", nData); pEquipData->nMarkTimeout = nData;

	g_objLogFile.Save_HandlerLog("[Setup Equip] Model Save");
}


void CSetupEquipDlg::Cancel_EquipData()
{
	g_objDataManager.Read_EquipData();
	g_objDataManager.Read_MoveData();
	g_objDataManager.Read_MarkData();
	g_objDataManager.Read_RosData();	
	
	Display_EquipData();

	g_objLogFile.Save_HandlerLog("[Setup Equip] Cancel Click");
}

///////////////////////////////////////////////////////////////////////////////


void CSetupEquipDlg::OnStcZigDataClick(UINT nID)
{
	int ID = nID - IDC_STC_ZIG_DATA_0;

	CString strOld, strNew;
	m_stcZigData[ID].GetWindowText(strOld);
	if (g_objCommon.Show_NumPad(strOld, strNew) != IDOK) return;

	m_stcZigData[ID].SetWindowText(strNew);

	m_strLog.Format("[Equip Mode] Zig Data Click : %d - %s ", ID, strNew);
	g_objLogFile.Save_HandlerLog(m_strLog);
}



void CSetupEquipDlg::OnStcTriggerTopClick(UINT nID)
{
	int ID = nID - IDC_STC_TRIGGER_TOP_0;

	CString strOld, strNew;
	m_stcTriggerTop[ID].GetWindowText(strOld);
	if (g_objCommon.Show_NumPad(strOld, strNew) != IDOK) return;

	m_stcTriggerTop[ID].SetWindowText(strNew);

	m_strLog.Format("[Equip Mode] Trigger Top Data : %d - %s ", ID, strNew);
	g_objLogFile.Save_HandlerLog(m_strLog);
}


void CSetupEquipDlg::OnStcTriggerTop2Click(UINT nID)
{
	int ID = nID - IDC_STC_TRIGGER_TOP2_0;

	CString strOld, strNew;
	m_stcTriggerTop2[ID].GetWindowText(strOld);
	if (g_objCommon.Show_NumPad(strOld, strNew) != IDOK) return;

	m_stcTriggerTop2[ID].SetWindowText(strNew);

	m_strLog.Format("[Equip Mode] Trigger Top 2 Data : %d - %s ", ID, strNew);
	g_objLogFile.Save_HandlerLog(m_strLog);
}


void CSetupEquipDlg::OnStcTriggerBtmClick(UINT nID)
{
	int ID = nID - IDC_STC_TRIGGER_BTM_0;

	CString strOld, strNew;
	m_stcTriggerBtm[ID].GetWindowText(strOld);
	if (g_objCommon.Show_NumPad(strOld, strNew) != IDOK) return;

	m_stcTriggerBtm[ID].SetWindowText(strNew);

	m_strLog.Format("[Equip Mode] Trigger Btm Data : %d - %s ", ID, strNew);
	g_objLogFile.Save_HandlerLog(m_strLog);
}


void CSetupEquipDlg::OnStcElvDataClick(UINT nID)
{
	int ID = nID - IDC_STC_ELV_DATA_0;

	CString strOld, strNew;
	m_stcElvData[ID].GetWindowText(strOld);
	if (g_objCommon.Show_NumPad(strOld, strNew) != IDOK) return;

	m_stcElvData[ID].SetWindowText(strNew);

	m_strLog.Format("[Equip Mode] Elevator Data : %d - %s ", ID, strNew);
	g_objLogFile.Save_HandlerLog(m_strLog);
}



void CSetupEquipDlg::OnStnClickedStcDoorlockTime()
{
	CString strOld, strNew;

	m_stcDoorLockTime.GetWindowText(strOld);
	if (g_objCommon.Show_NumPad(strOld, strNew) != IDOK) return;

	m_stcDoorLockTime.SetWindowText(strNew);

	m_strLog.Format("[Equip Mode] Door lock Time - %s ", strNew);
	g_objLogFile.Save_HandlerLog(m_strLog);
}


void CSetupEquipDlg::OnBnClickedBtnModelAdd()
{
	CString strModel;
	m_stcEquipModel.GetWindowText(strModel);

	if(!strModel.IsEmpty())
	{
		CString sPathSource;
		sPathSource = gsCurrentDir + "\\System\\Model";
		sPathSource += _T("\\");
		sPathSource += strModel;

		if (GetFileAttributes(sPathSource) == -1) // µð·ºÅä¸® ¾øÀ½
		{	
			g_objLogFile.Create_Folder(sPathSource);

			CString strOriginFile, strTargetFile;

			strOriginFile = gsCurrentDir + "\\System\\EquipData.ini";
			strTargetFile = sPathSource + "\\EquipData.ini";
			if (!CopyFile(strOriginFile, strTargetFile, FALSE)) {
				AfxMessageBox("EquipData.ini File Copy Fail!!!");
				return;
			}

			m_strLog.Format("[Equip Mode] Model Copied");
			g_objLogFile.Save_HandlerLog(m_strLog);
/*
			strOriginFile = gsCurrentDir + "\\System\\MoveData.ini";
			strTargetFile = sPathSource + "\\MoveData.ini";
			if (!CopyFile(strOriginFile, strTargetFile, FALSE)) {
				AfxMessageBox("EquipData.ini File Copy Fail!!!");
				return;
			}
*/
		}
		else
		{
			if (gData.nLanguage == 0) AfxMessageBox("ÀÌ¹Ì °°Àº ¸ðµ¨ÀÌ ÀÖ½À´Ï´Ù.");
			else					  AfxMessageBox("You already have the same model.");
		}
		Save_EquipData();

		Display_EquipData();

		m_strLog.Format("[Equip Mode] Model Added");
		g_objLogFile.Save_HandlerLog(m_strLog);


	}
}


void CSetupEquipDlg::OnStnClickedStcEquipModel()
{
	CString strKey, strMsg;
	if (g_objCommon.Show_KeyPad(strKey) != IDOK) return;
	if (strKey.Find("-") >= 0) {
		strMsg.Format("[%s] Recipe Name ( - ) ÀÔ·ÂºÒ°¡...", strKey);
		g_objCommon.Show_MsgBox(1, strMsg);
		return;
	}
	if (strKey.Find(" ") >= 0) {
		strMsg.Format("[%s] Recipe Name (  ) ÀÔ·ÂºÒ°¡...", strKey);
		g_objCommon.Show_MsgBox(1, strMsg);
		return;
	}

	m_stcEquipModel.SetWindowText(strKey);

	m_strLog.Format("[Setup Equip] Model Input - Data(%s)", strKey);
	g_objLogFile.Save_HandlerLog(m_strLog);
}


void CSetupEquipDlg::OnCbnSelchangeCboModelChange()
{
	CString strModel;
	int nSel = m_cboModelChange.GetCurSel();
	m_cboModelChange.GetLBText(nSel, strModel);

	if(!strModel.IsEmpty())
	{
		CString sPathSource;
		sPathSource = gsCurrentDir + "\\System\\Model";
		sPathSource += _T("\\");
		sPathSource += strModel;
		sPathSource += _T("\\");

		g_objDataManager.Read_ModelEquipData(sPathSource);
		//		g_objDataManager.Read_ModelMoveData(sPathSource);

		Display_EquipData();

		m_strLog.Format("[Equip Mode] Model Changed : %s ", sPathSource);
		g_objLogFile.Save_HandlerLog(m_strLog);


	}
}


void CSetupEquipDlg::OnCbnDropdownCboModelChange()
{
	InitModelComboBox();
}


void CSetupEquipDlg::OnStnClickedStcCleanerData0(UINT nID)
{
	int ID = nID - IDC_STC_CLEANER_DATA_0;

	CString strOld, strNew;
	m_stcCleanerData.GetWindowText(strOld);
	if (g_objCommon.Show_NumPad(strOld, strNew) != IDOK) return;

	m_stcCleanerData.SetWindowText(strNew);

	m_strLog.Format("[Equip Mode] Clenaer Data - %s ", strNew);
	g_objLogFile.Save_HandlerLog(m_strLog);
}


void CSetupEquipDlg::OnBnClickedChkUseBarcodeMgz()
{
	if(m_chkUseBarcodeMGZ.GetCheck()) m_chkUseBarcodeCtZig.SetCheck(TRUE);
	else  m_chkUseBarcodeCtZig.SetCheck(FALSE);

	m_strLog.Format("[Equip Mode] Use MGZ Barcode Checked");
	g_objLogFile.Save_HandlerLog(m_strLog);


}


void CSetupEquipDlg::OnBnClickedChkUseBarcodeCtzig()
{
	if(m_chkUseBarcodeCtZig.GetCheck()) m_chkUseBarcodeMGZ.SetCheck(TRUE);
	else  m_chkUseBarcodeMGZ.SetCheck(FALSE);

	m_strLog.Format("[Equip Mode] Use Tray Barcode Checked");
	g_objLogFile.Save_HandlerLog(m_strLog);

}


void CSetupEquipDlg::OnBnClickedChkUseMes()
{
	m_strLog.Format("[Equip Mode] Use MES Checked");
	g_objLogFile.Save_HandlerLog(m_strLog);

	if(m_chkUseMES.GetCheck())
	{
		m_chkUseBarcodeCtZig.SetCheck(TRUE);
		m_chkUseBarcodeMGZ.SetCheck(TRUE);
		
	}	
	if(!m_chkUseMES.GetCheck())
	{
		m_chkAutoRecipeChange.SetCheck(FALSE);
	}
}

void CSetupEquipDlg::OnStnClickedStcNoWorkTime()
{
	CString strOld, strNew;
	m_stcNoWorkTime.GetWindowText(strOld);

	if (g_objCommon.Show_NumPad(strOld, strNew) != IDOK) return;
	m_stcNoWorkTime.SetWindowText(strNew);

	m_strLog.Format("[Equip Mode] No Work Time Set %s", strNew);
}

void CSetupEquipDlg::OnStnClickedStcMarkTimeout(UINT nID)
{
	int ID = nID - IDC_STC_MARK_TIMEOUT;

	CString strOld, strNew;
	m_stcMarkTimeout.GetWindowText(strOld);
	if (g_objCommon.Show_NumPad(strOld, strNew) != IDOK) return;

	m_stcMarkTimeout.SetWindowText(strNew);

	m_strLog.Format("[Equip Mode] Mark Timeout Data - %s ", strNew);
	g_objLogFile.Save_HandlerLog(m_strLog);
}


void CSetupEquipDlg::OnStnClickedStcSafetySwitch()
{
	CString strOld, strNew;
	m_stcSafetySwitch.GetWindowText(strOld);
	if (g_objCommon.Show_NumPad(strOld, strNew) != IDOK) return;
	m_stcSafetySwitch.SetWindowText(strNew);

	m_strLog.Format("[Equip Mode] Safety Switch Time - %s ", strNew);
	g_objLogFile.Save_HandlerLog(m_strLog);
}


void CSetupEquipDlg::OnBnClickedChkDelayBetweenTop2()
{
	EQUIP_DATA *pEquipData = g_objDataManager.Get_pEquipData();
	pEquipData->bDelayTop2_All = m_chkDelayAllTop2.GetCheck();
}


void CSetupEquipDlg::OnBnClickedChkDelayBetweenBtm()
{
	EQUIP_DATA *pEquipData = g_objDataManager.Get_pEquipData();
	pEquipData->bDelayBtm_All = m_chkDelayAllBtm.GetCheck();
	
}


void CSetupEquipDlg::OnBnClickedChkDelayBetweenTop()
{
	EQUIP_DATA *pEquipData = g_objDataManager.Get_pEquipData();
	pEquipData->bDelayTop_All = m_chkDelayAllTop.GetCheck();
}


void CSetupEquipDlg::OnBnClickedChkUseRos()
{
	m_strLog.Format("[Equip Mode] Use ROS Checked, %d", m_chkUseROS.GetCheck());
	g_objLogFile.Save_HandlerLog(m_strLog);

}


void CSetupEquipDlg::OnStnClickedStcInspectWait()
{
	CString strOld, strNew;
	m_stcInspectWait.GetWindowText(strOld);
	if (g_objCommon.Show_NumPad(strOld, strNew) != IDOK) return;

	m_stcInspectWait.SetWindowText(strNew);

	m_strLog.Format("[Equip Mode] InspectWait Changed - %s ", strNew);
	g_objLogFile.Save_HandlerLog(m_strLog);
}


void CSetupEquipDlg::OnStnClickedStcRosWait()
{
	CString strOld, strNew;
	m_stcRosWait.GetWindowText(strOld);
	if (g_objCommon.Show_NumPad(strOld, strNew) != IDOK) return;

	m_stcRosWait.SetWindowText(strNew);

	m_strLog.Format("[Equip Mode] Ros Wait Changed - %s ", strNew);
	g_objLogFile.Save_HandlerLog(m_strLog);
}


void CSetupEquipDlg::OnBnClickedBtnMdjDelete()
{
	CString strIp;
	int nIdx = m_lstMdjIp.GetCurSel();
	m_lstMdjIp.GetText(nIdx, strIp);

	ROS_DATA *pRosData = g_objDataManager.Get_pRosData();
	POSITION pos = pRosData->lstMdjIp.Find(strIp);
	if (pos) pRosData->lstMdjIp.RemoveAt(pos);

	if (pRosData->lstMdjIp.GetCount() < 1) g_objDispatcher.Set_Connected(FALSE);

	OnBnClickedBtnMdjRefresh();
}


void CSetupEquipDlg::OnBnClickedBtnMdjRefresh()
{
	m_lstMdjIp.ResetContent();

	ROS_DATA *pRosData = g_objDataManager.Get_pRosData();
	POSITION pos = pRosData->lstMdjIp.GetHeadPosition();
	while (pos) {
		CString strIp = pRosData->lstMdjIp.GetNext(pos);
		m_lstMdjIp.AddString(strIp);
	}
}


void CSetupEquipDlg::OnBnClickedBtnSaveUser()
{
	CString strId, strName;
	m_edtUserId.GetWindowText(strId);
	m_edtUserName.GetWindowText(strName);

	if (strId == "") { g_objCommon.Show_MsgBox(1, "Please enter the user id and use it.\n»ç¿ëÀÚ ID¸¦ ÀÔ·ÂÇÑ ÈÄ »ç¿ëÇÏ¼¼¿ä."); return; }
	if (strName == "") { g_objCommon.Show_MsgBox(1, "Please enter the user name and use it.\n»ç¿ëÀÚ ÀÌ¸§À» ÀÔ·ÂÇÑ ÈÄ »ç¿ëÇÏ¼¼¿ä."); return; }

	CIniFileCS INI(gsCurrentDir + "\\System\\User.ini");
	INI.Set_String(strId, "NAME", strName);

	if (m_rdoUser[0].GetCheck()) {
		INI.Set_Integer(strId, "LEVEL", (int)eUserLevel::Operator);
		m_strLog.Format("[Setup Equip] Save User Click. Id[%s], Name[%s], LEVEL[Operator]", strId, strName);
	} else {
		INI.Set_Integer(strId, "LEVEL", (int)eUserLevel::Enginneer);
		m_strLog.Format("[Setup Equip] Save User Click. Id[%s], Name[%s], LEVEL[Engineer]", strId, strName);
	}

	g_objLogFile.Save_HandlerLog(m_strLog);
	g_objCommon.Show_MsgBox(1, "User registration completed.\n»ç¿ëÀÚ µî·ÏÀÌ ¿Ï·á µÇ¾ú½À´Ï´Ù.");
}


void CSetupEquipDlg::Disable_Ctrl(BOOL bDisable)
{
	m_stcEquipName.EnableWindow(!bDisable);	
	m_stcDoorLockTime.EnableWindow(!bDisable);
	m_stcNoWorkTime.EnableWindow(!bDisable);	

	for (int i = 0; i < 6; i++) for (int j = 0; j < 4; j++) m_chkTower[i][j].EnableWindow(!bDisable);
	for (int i = 0; i < 2; i++) for (int j = 0; j < 6; j++) m_chkBuzzer[i][j].EnableWindow(!bDisable);

	m_edtUserId.EnableWindow(!bDisable);
	m_edtUserName.EnableWindow(!bDisable);

	for (int i = 0; i < 2; i++) m_rdoUser[i].EnableWindow(!bDisable);
	m_btnSaveUser.EnableWindow(!bDisable);
}


void CSetupEquipDlg::OnStnClickedStcNgRate()
{	
	CString strOld, strNew;
	m_stcNgRate[0].GetWindowText(strOld);
	if (g_objCommon.Show_NumPad(strOld, strNew) != IDOK) return;

	m_stcNgRate[0].SetWindowText(strNew);

	m_strLog.Format("[Equip Mode] NG Rate : %s ", strNew);
	g_objLogFile.Save_HandlerLog(m_strLog);
}


void CSetupEquipDlg::OnStnClickedStcMinLensCnt()
{
	CString strOld, strNew;
	m_stcNgRate[1].GetWindowText(strOld);
	if (g_objCommon.Show_NumPad(strOld, strNew) != IDOK) return;

	m_stcNgRate[1].SetWindowText(strNew);

	m_strLog.Format("[Equip Mode] Min Lens Count :%s ", strNew);
	g_objLogFile.Save_HandlerLog(m_strLog);
}


void CSetupEquipDlg::OnBnClickedChkRecipeChange()
{
	if(!m_chkUseMES.GetCheck())
	{
		m_chkAutoRecipeChange.SetCheck(FALSE);
		AfxMessageBox("Cannot Use without MES Use");
	}
	
	m_strLog.Format("[Equip Mode] Use Auto RecipeChange Checked");
	g_objLogFile.Save_HandlerLog(m_strLog);
}
