/*******************************************************************************************
*
* ©2016 Symbol Technologies LLC. All rights reserved.
*
********************************************************************************************/
// ScannerSDK_SampleApp_OPOS_Scanner_Dlg.cpp : implementation file
// Provides UI controls and event handling for scanner operations including
// device management, data events, DirectIO operations, and statistics.

#include "stdafx.h"
#include "ScannerSDK_SampleApp_OPOS_Scanner.h"
#include "ScannerSDK_SampleApp_OPOS_Scanner_Dlg.h"
#include "OpenSODialog.h"
#include <chrono>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <regex>
#include <map>
#pragma comment(lib, "Version.lib")

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

//===============================================================================================
// Non-Printable Character Representations
// Used to display control characters in a human-readable format

static const CString nonPrintableCharacters[32] = {
	_T("<NULL>"), _T("<SOH>"), _T("<STX>"), _T("<ETX>"),
	_T("<EOT>"), _T("<ENQ>"), _T("<ACK>"), _T("<BEL>"),
	_T("<BS>"), _T("<HT>"), _T("<LF>"), _T("<VT>"),
	_T("<FF>"), _T("<CR>"), _T("<SO>"), _T("<SI>"),
	_T("<DLE>"), _T("<DC1>"), _T("<DC2>"), _T("<DC3>"),
	_T("<DC4>"), _T("<NAK>"), _T("<SYN>"), _T("<ETB>"),
	_T("<CAN>"), _T("<EM>"), _T("<SUB>"), _T("<ESC>"),
	_T("<FS>"), _T("<GS>"), _T("<RS>"), _T("<US>")
};

//===============================================================================================
// OPOS Property Index Constants
// These constants define indices for accessing OPOS scanner properties

// Base property index offset
const LONG PIDX_NUMBER = 0;

// Core Device Properties
const LONG PIDX_Claimed = 1 + PIDX_NUMBER;
const LONG PIDX_DataEventEnabled = 2 + PIDX_NUMBER;
const LONG PIDX_DeviceEnabled = 3 + PIDX_NUMBER;
const LONG PIDX_FreezeEvents = 4 + PIDX_NUMBER;
const LONG PIDX_OutputID = 5 + PIDX_NUMBER;
const LONG PIDX_ResultCode = 6 + PIDX_NUMBER;
const LONG PIDX_ResultCodeExtended = 7 + PIDX_NUMBER;
const LONG PIDX_ServiceObjectVersion = 8 + PIDX_NUMBER;
const LONG PIDX_State = 9 + PIDX_NUMBER;

// Properties Added in Release 1.2
const LONG PIDX_AutoDisable = 10 + PIDX_NUMBER;
const LONG PIDX_BinaryConversion = 11 + PIDX_NUMBER;
const LONG PIDX_DataCount = 12 + PIDX_NUMBER;

// Properties Added in Release 1.3
const LONG PIDX_PowerNotify = 13 + PIDX_NUMBER;
const LONG PIDX_PowerState = 14 + PIDX_NUMBER;

const LONG PISY = 0;
const LONG    PIDX_CapPowerReporting = 15 + PISY;//+PIDX_NUMBER  

const LONG    PIDXScan_DecodeData = 16 + PISY;//+PIDX_NUMBER
const LONG    PIDXScan_ScanDataType = 17 + PISY;//+PIDX_NUMBER 


const LONG PIDX_CheckHealthText = 1 + PISY + 17;
const LONG PIDX_DeviceDescription = 2 + PISY + 17;
const LONG PIDX_DeviceName = 3 + PISY + 17;
const LONG PIDX_ServiceObjectDescription = 4 + PISY + 17;
const LONG PIDXScan_ScanData = 5 + PISY + 17;
const LONG PIDXScan_ScanDataLabel = 6 + PISY + 17;


const LONG PIDXScan_ControlObjectDescription = 7 + PISY + 17;
const LONG PIDXScan_ControlObjectVersion = 8 + PISY + 17;

const LONG PIDX_CapStatisticsReporting = 9 + PISY + 17;
const LONG PIDX_CapUpdateStatistics = 10 + PISY + 17;

const LONG PIDX_CapCompareFirmwareVersion = 11 + PISY + 17;
const LONG PIDX_CapUpdateFirmware = 12 + PISY + 17;

//===============================================================================================
// DataBinder Class - Provides type-safe binding between UI controls and OPOS scanner
//					  properties using member function pointers for getters and setters.
class DataBinder
{
public:
	// Type Definitions for OPOS Property Accessor Function Pointers
	typedef BOOL(COPOSScanner::* fpTypeOPOSGetterBool)(void);
	typedef void (COPOSScanner::* fpTypeOPOSSetterBool)(BOOL);
	typedef long (COPOSScanner::* fpTypeOPOSGetterLong)(void);
	typedef void (COPOSScanner::* fpTypeOPOSSetterLong)(long);
	typedef CString(COPOSScanner::* fpTypeOPOSGetterString)(void);
	typedef CY(COPOSScanner::* fpTypeOPOSGetterCurrency)(void);
	typedef void (COPOSScanner::* fpTypeOPOSSetterCurrency)(CY);

	// Supported Data Types for Property Binding
	enum OPOSDataTypes
	{
		dtBool,
		dtLong,
		dtString,
		dtCurrency,
	};

	// Member Variables
	COPOSScanner* pCScale_;

	fpTypeOPOSGetterBool fpGetterBool_;
	fpTypeOPOSSetterBool fpSetterBool_;
	fpTypeOPOSGetterLong fpGetterLong_;
	fpTypeOPOSSetterLong fpSetterlong_;
	fpTypeOPOSGetterString fpGetterString_;
	fpTypeOPOSGetterCurrency fpGetterCurrency_;
	fpTypeOPOSSetterCurrency fpSetterCurrency_;


	OPOSDataTypes dt;
	BOOL bIsReadOnly;

	//-------------------------------------------------------------------------
	// Constructors for Different Property Types

	/**
	 * @brief Constructor for BOOL type properties.
	 * @param pScaleObj Pointer to the OPOS scanner control object.
	 * @param fpGetterBool Function pointer for the getter method.
	 * @param fpSetterBool Function pointer for the setter method (optional).
	 */
	DataBinder(COPOSScanner* pScaleObj,
		fpTypeOPOSGetterBool fpGetterBool,
		fpTypeOPOSSetterBool fpSetterBool = NULL)
		: pCScale_(pScaleObj)
		, fpGetterBool_(fpGetterBool)
		, fpSetterBool_(fpSetterBool)
		, fpGetterLong_(NULL)
		, fpSetterlong_(NULL)
		, fpGetterString_(NULL)
		, fpGetterCurrency_(NULL)
		, fpSetterCurrency_(NULL)
		, dt(dtBool)
		, bIsReadOnly(fpSetterBool == NULL)
	{
	}

	/**
	 * @brief Constructor for LONG type properties.
	 * @param pScaleObj Pointer to the OPOS scanner control object.
	 * @param fpGetterLong Function pointer for the getter method.
	 * @param fpSetterLong Function pointer for the setter method (optional).
	 */
	DataBinder(COPOSScanner* pScaleObj,
		fpTypeOPOSGetterLong fpGetterLong,
		fpTypeOPOSSetterLong fpSetterLong = NULL)
		: pCScale_(pScaleObj)
		, fpGetterBool_(NULL)
		, fpSetterBool_(NULL)
		, fpGetterLong_(fpGetterLong)
		, fpSetterlong_(fpSetterLong)
		, fpGetterString_(NULL)
		, fpGetterCurrency_(NULL)
		, fpSetterCurrency_(NULL)
		, dt(dtLong)
		, bIsReadOnly(fpSetterLong == NULL)
	{
	}

	/**
	 * @brief Constructor for Currency type properties.
	 * @param pScaleObj Pointer to the OPOS scanner control object.
	 * @param fpGetterCurrency Function pointer for the getter method.
	 * @param fpSetterCurrency Function pointer for the setter method (optional).
	 */
	DataBinder(COPOSScanner* pScaleObj,
		fpTypeOPOSGetterCurrency fpGetterCurrency,
		fpTypeOPOSSetterCurrency fpSetterCurrency = NULL)
		: pCScale_(pScaleObj)
		, fpGetterBool_(NULL)
		, fpSetterBool_(NULL)
		, fpGetterLong_(NULL)
		, fpSetterlong_(NULL)
		, fpGetterString_(NULL)
		, fpGetterCurrency_(fpGetterCurrency)
		, fpSetterCurrency_(fpSetterCurrency)
		, dt(dtCurrency)
		, bIsReadOnly(fpSetterCurrency == NULL)
	{
	}

	/**
	 * @brief Constructor for String type properties (read-only).
	 * @param pScaleObj Pointer to the OPOS scanner control object.
	 * @param fpGetterString Function pointer for the getter method.
	 */
	DataBinder(COPOSScanner* pScaleObj,
		fpTypeOPOSGetterString fpGetterString)
		: pCScale_(pScaleObj)
		, fpGetterBool_(NULL)
		, fpSetterBool_(NULL)
		, fpGetterLong_(NULL)
		, fpSetterlong_(NULL)
		, fpGetterString_(fpGetterString)
		, fpGetterCurrency_(NULL)
		, fpSetterCurrency_(NULL)
		, dt(dtString)
		, bIsReadOnly(TRUE)
	{
	}

	//-------------------------------------------------------------------------
	// Accessor Methods

	BOOL ExecGetterBool()
	{
		return (pCScale_->*fpGetterBool_)();
	}
	void ExecSetterBool(BOOL param)
	{
		(pCScale_->*fpSetterBool_)(param);
	}
	long ExecGetterLong()
	{
		return (pCScale_->*fpGetterLong_)();
	}
	void ExecSetterLong(long param)
	{
		(pCScale_->*fpSetterlong_)(param);
	}
	CY ExecGetterCurrency()
	{
		return (pCScale_->*fpGetterCurrency_)();
	}
	void ExecSetterCurrency(CY param)
	{
		(pCScale_->*fpSetterCurrency_)(param);
	}
	CString ExecGetterString()
	{
		return (pCScale_->*fpGetterString_)();
	}

};

//=============================================================================
// CScannerSDK_SampleApp_OPOS_Scanner_Dlg Dialog Implementation

/**
 * @brief Constructor for the OPOS Scanner Sample Application dialog.
 * @param pParent Pointer to the parent window (default is NULL).
 */
CScannerSDK_SampleApp_OPOS_Scanner_Dlg::CScannerSDK_SampleApp_OPOS_Scanner_Dlg(CWnd* pParent /*=NULL*/)
	: CDialog(CScannerSDK_SampleApp_OPOS_Scanner_Dlg::IDD, pParent)
	, m_defaultScannerIDXML(NULL)
{
	//{{AFX_DATA_INIT(CScannerSDK_SampleApp_OPOS_Scanner_Dlg)
	m_strProperty = _T("");
	m_strReturnValue = _T("");
	m_strResultCode = _T("");
	m_strScanDataLabel = _T("");
	m_strScanData = _T("");
	m_nUIEventCount = 0;
	m_nGoodScanCount = 0;
	m_statisticsFilter = _T(""); 
	//}}AFX_DATA_INIT
	// Note that LoadIcon does not require a subsequent DestroyIcon in Win32
	m_hIcon = AfxGetApp()->LoadIcon(IDI_ICON_OPOS_MSA);//IDR_MAINFRAME);
	m_nReturnValue = 0;
	m_nEventCount = 0;
	m_iScanCount = 0;
}

void CScannerSDK_SampleApp_OPOS_Scanner_Dlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(CScannerSDK_SampleApp_OPOS_Scanner_Dlg)
	DDX_Control(pDX, IDC_PROPERTIES_COMBO, m_ctProp);
	DDX_Control(pDX, IDC_EDIT1, m_editScanData);
	DDX_Text(pDX, IDC_PRO_EDIT, m_strProperty);
	DDX_Text(pDX, IDC_RETURN_EDIT, m_strReturnValue);
	DDX_Text(pDX, IDC_RESULT_CODE_EDIT, m_strResultCode);
	DDX_Text(pDX, IDC_SCANDATALABE_EDIT, m_strScanDataLabel);
	DDX_Text(pDX, IDC_SCANDATA_EDIT, m_strScanData);
	//DDX_Text(pDX, IDC_EVENT_COUNT_EDIT, m_nUIEventCount);
	DDX_Control(pDX, IDC_SCANNER1, m_ctrlScanner);
	DDX_Text(pDX, IDC_STATISTICS_FILTER, m_statisticsFilter); 
	//}}AFX_DATA_MAP
	DDX_Control(pDX, IDC_CHECK_AutoEvtEnable, m_check_DataEventAutoenable);
	DDX_Control(pDX, IDC_EDIT_Scan_Count, m_edit_ScanCount);
	DDX_Control(pDX, IDC_EDIT_OutXML, m_editOutXML);
	DDX_Control(pDX, IDC_EDIT_InXML, m_editInXml);
	DDX_Control(pDX, IDC_EDIT_CSstatus, m_editCSstatus);
	DDX_Control(pDX, IDC_EDIT_LOGVIEW, m_editLogView);
	DDX_Control(pDX, IDC_EDIT_CHECK_HEALTH_TEXT, m_editHealthCheckText);
	DDX_Control(pDX, IDC_BUTTON_COPY_OUTXML, m_copyButton);
}

BEGIN_MESSAGE_MAP(CScannerSDK_SampleApp_OPOS_Scanner_Dlg, CDialog)
	//{{AFX_MSG_MAP(CScannerSDK_SampleApp_OPOS_Scanner_Dlg)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_BN_CLICKED(IDC_OPENSO, OnOpenSO)
	ON_UPDATE_COMMAND_UI(IDC_EDIT1, OnUpdateEdit)
	ON_BN_CLICKED(IDC_DEVICE_ENABLE_BUTTON, OnDeviceEnableButton)
	ON_BN_CLICKED(IDC_DEVICE_DISABLE_BUTTON, OnDeviceDisableButton)
	ON_CBN_SELCHANGE(IDC_PROPERTIES_COMBO, OnSelchangePropertiesCombo)
	ON_BN_CLICKED(IDC_SET_BUTTON, OnSetButton)
	ON_BN_CLICKED(IDC_CLAIM_BUTTON, OnClaimButton)
	ON_BN_CLICKED(IDC_RELEASE_BUTTON, OnReleaseButton)
	ON_BN_CLICKED(IDC_CHECK_HEALTH_BUTTON, OnCheckHealthButton)
	ON_BN_CLICKED(IDC_CLEAR_INPUT_BUTTON, OnClearInputButton)
	ON_BN_CLICKED(IDC_EVENT_ENABLE_BUTTON, OnEventEnableButton)
	ON_BN_CLICKED(IDC_CLOSE_SO_BUTTON, OnClButton)
	ON_BN_CLICKED(IDC_DECODE_BUTTON, OnDecodeButton)
	ON_BN_CLICKED(IDC_RETRIEVE_STATS_BUTTON, OnRetrievButton)
	ON_BN_CLICKED(IDC_UPDATE_STATIS_BUTTON, OnUpdateStatisButton)
	ON_BN_CLICKED(IDC_RESET_STAT_BUTTON, OnResetStatButton)
	ON_BN_CLICKED(IDC_CLEAR_INPUT_PROPS_BUTTON, OnInputButton)
	//}}AFX_MSG_MAP
	ON_BN_CLICKED(IDC_CHECK_AutoEvtEnable, &CScannerSDK_SampleApp_OPOS_Scanner_Dlg::OnBnClickedCheckAutoevtenable)
	ON_CBN_SELCHANGE(IDC_COMBO_DIO_OpCodes, &CScannerSDK_SampleApp_OPOS_Scanner_Dlg::OnCbnSelchangeComboDioOpcodes)
	ON_BN_CLICKED(IDC_EXECUTE_DIO_BUTTON, &CScannerSDK_SampleApp_OPOS_Scanner_Dlg::OnBnClickedButtonExecute)
	ON_BN_CLICKED(IDC_CLEAR_OUTXML_BUTTON, &CScannerSDK_SampleApp_OPOS_Scanner_Dlg::OnBnClickedButtonClear)
	ON_BN_CLICKED(IDC_CHECK_HEALTH_EXTERNAL_BUTTON, &CScannerSDK_SampleApp_OPOS_Scanner_Dlg::OnBnClickedButtonCheckhealth)
	ON_BN_CLICKED(IDC_CHECK_HEALTH_INTERACTIVE_BUTTON, &CScannerSDK_SampleApp_OPOS_Scanner_Dlg::OnBnClickedButtonChIntercative)
	ON_BN_CLICKED(IDC_CLEAR_LOG_BUTTON, &CScannerSDK_SampleApp_OPOS_Scanner_Dlg::OnBnClickedClearLog)
	ON_COMMAND(IDCANCEL, OnCancelOverride)
	ON_BN_CLICKED(IDC_BUTTON_COPY_OUTXML, &CScannerSDK_SampleApp_OPOS_Scanner_Dlg::OnBnClickedButtonCopy)
	ON_BN_CLICKED(IDC_BUTTON_CHECK_HEALTH_TEXT, &CScannerSDK_SampleApp_OPOS_Scanner_Dlg::OnBnClickedButtonCheckHealthText)
	ON_EN_CHANGE(IDC_EDIT_CLAIM_TIMEOUT, &CScannerSDK_SampleApp_OPOS_Scanner_Dlg::OnEnChangeEditClaimTimeout)
	ON_BN_CLICKED(IDC_BUTTON_CLEAR_DECODED_DATA, &CScannerSDK_SampleApp_OPOS_Scanner_Dlg::OnBnClickedClearDecodedData)
END_MESSAGE_MAP()

/**
 * @brief Retrieves the version string from a file's version information.
 * @param filePath Full path to the file.
 * @return Version string in format "major.minor.build.revision" or empty string on failure.
 */
CString GetFileVersionString(LPCTSTR filePath)
{
	CString versionStr = _T("");
	DWORD verHandle = 0;
	DWORD verSize = GetFileVersionInfoSize(filePath, &verHandle);
	if (verSize > 0)
	{
		std::vector<BYTE> verData(verSize);
		if (GetFileVersionInfo(filePath, verHandle, verSize, verData.data()))
		{
			VS_FIXEDFILEINFO* pFileInfo = nullptr;
			UINT size = 0;
			if (VerQueryValue(verData.data(), _T("\\"), (LPVOID*)&pFileInfo, &size) && pFileInfo)
			{
				WORD major = HIWORD(pFileInfo->dwFileVersionMS);
				WORD minor = LOWORD(pFileInfo->dwFileVersionMS);
				WORD build = HIWORD(pFileInfo->dwFileVersionLS);
				WORD revision = LOWORD(pFileInfo->dwFileVersionLS);
				versionStr.Format(_T("%d.%d.%d.%d"), major, minor, build, revision);
			}
		}
	}
	return versionStr;
}

/**
 * @brief Retrieves the DLL path from the Windows registry using a ProgID.
 * @param progID The programmatic identifier (ProgID) of the COM component.
 * @return Full path to the DLL or empty string if not found.
 */
CString GetDLLPathFromRegistry(LPCOLESTR progID)
{
	CLSID clsid;
	HRESULT hr = CLSIDFromProgID(progID, &clsid);

	if (FAILED(hr))
	{
		return _T("");
	}

	LPOLESTR clsidStr = nullptr;
	hr = StringFromCLSID(clsid, &clsidStr);

	if (FAILED(hr) || !clsidStr)
	{
		return _T("");
	}

	// Build registry path to InProcServer32 key
	CString regPath;
	regPath.Format(L"CLSID\\%s\\InProcServer32", clsidStr);

	CRegKey reg;
	CString exePath;

	if (reg.Open(HKEY_CLASSES_ROOT, regPath, KEY_READ) == ERROR_SUCCESS)
	{
		wchar_t buf[MAX_PATH];
		ULONG len = MAX_PATH;
		if (reg.QueryStringValue(NULL, buf, &len) == ERROR_SUCCESS)
		{
			exePath = buf; 
		}
		reg.Close();
	}

	// Free allocated CLSID string
	if (clsidStr)
	{
		CoTaskMemFree(clsidStr);
	}

	// Remove surrounding quotes if present
	int endquote = exePath.Find('\"', 1);
	if (!exePath.IsEmpty() && exePath[0] == '\"' && endquote > 1)
	{
		exePath = exePath.Mid(1, endquote - 1);
	}
	
	// check if file exists
	if (!exePath.IsEmpty() && !PathFileExists(exePath))
	{
		exePath.Empty();
	}

	return exePath;
}

//=============================================================================
// CScannerSDK_SampleApp_OPOS_Scanner_Dlg message handlers

BOOL CScannerSDK_SampleApp_OPOS_Scanner_Dlg::OnInitDialog()
{
	CDialog::OnInitDialog();

#if defined(_WIN64)
#define MY_CAPTION L"Scanner SDK Sample Application OPOS Scanner (64bit)"
#else
#define MY_CAPTION L"Scanner SDK Sample Application OPOS Scanner (32bit)"
#endif
	SetWindowText(MY_CAPTION);

#pragma region App Info (IDC_STATIC_APP_INFO)
	    
	// Get the version of the registered DLL
	CString dllPath = GetDLLPathFromRegistry(L"ZebraScannerSO.ScannerSO");
	CString dllVersion = GetFileVersionString(dllPath);
	CString dllVersionText;
	if (!dllVersion.IsEmpty()) {
		dllVersionText.Format(L"OPOS v%s", dllVersion);
	}
	// Get the version of the sample application
	TCHAR appPath[MAX_PATH] = { 0 };
	GetModuleFileName(NULL, appPath, MAX_PATH);
	CString appVersion = GetFileVersionString(appPath);
	CString appVersionText;
	if (!appVersion.IsEmpty()) {
		appVersionText.Format(L"Scanner Sample App v%s", appVersion);
	}

	CString appInfo;
	if (!appVersionText.IsEmpty() && !dllVersionText.IsEmpty()) {
		appInfo = appVersionText + L" | " + dllVersionText;
	}
	else if (!appVersionText.IsEmpty()) {
		appInfo = appVersionText;
	}
	else if (!dllVersionText.IsEmpty()) {
		appInfo = dllVersionText;
	}
	else {
		appInfo = L"Version information not found";
	}
	SetDlgItemText(IDC_STATIC_APP_INFO, appInfo);

#pragma endregion


	// Set the icon for this dialog.  The framework does this automatically
	//  when the application's main window is not a dialog
	SetIcon(m_hIcon, TRUE);			// Set big icon
	SetIcon(m_hIcon, FALSE);		// Set small icon

	m_bIsOpen = FALSE;
	UpdateDialogControls(this, FALSE);
	LoadPropertyList();

	//disable the sacn label txt box- first text box

	 //get the hander of control 
	 //ctl0=GetDlgItem(IDC_SCANDATALABE_EDIT);
	 //if (ctl0) ctl0->EnableWindow(FALSE);

	//disable the sacn data type  txt box- second text box
	CWnd* ctl1;
	//get the hander of control 
	ctl1 = GetDlgItem(IDC_EDIT1);
	if (ctl1) ctl1->EnableWindow(FALSE);


	//disable the return value label txt box- third text box
	CWnd* ctl2;
	//get the hander of control 
	ctl2 = GetDlgItem(IDC_RETURN_EDIT);
	if (ctl2) ctl2->EnableWindow(FALSE);

	//disable the result code label txt box- fourth text box
	CWnd* ctl3;
	//get the hander of control 
	ctl3 = GetDlgItem(IDC_RESULT_CODE_EDIT);
	if (ctl3) ctl3->EnableWindow(FALSE);

	//disable  Copy button
	m_copyButton.EnableWindow(false);

	UpdateData(FALSE);
	SetupDirectIO();

	SetDlgItemText(IDC_EDIT_CLAIM_TIMEOUT, _T("1000"));

	m_editLogView.LimitText(-1);

	return TRUE;  // return TRUE  unless you set the focus to a control
}

void CScannerSDK_SampleApp_OPOS_Scanner_Dlg::ClearGUI()
{
	// Clear text boxes
	m_strProperty = _T("");
	m_strReturnValue = _T("");
	m_strResultCode = _T("");
	m_strScanDataLabel = _T("");
	m_strScanData = _T("");

	// Clear edit controls
	m_editScanData.SetWindowText(_T(""));
	m_edit_ScanCount.SetWindowText(_T("0"));
	m_editOutXML.SetWindowText(_T(""));
	m_editInXml.SetWindowText(_T(""));
	m_editCSstatus.SetWindowText(_T(""));
	m_editHealthCheckText.SetWindowText(_T(""));
	SetDlgItemText(IDC_EDIT_CLAIM_TIMEOUT, _T("1000"));

	// Reset counters
	m_nUIEventCount = 0;
	m_nGoodScanCount = 0;
	m_nEventCount = 0;
	m_iScanCount = 0;

	// Clear statistics filter
	m_statisticsFilter = _T("");

	// Reset checkbox
	m_check_DataEventAutoenable.SetCheck(BST_UNCHECKED);
	GetDlgItem(IDC_CHECK_AutoEvtEnable)->EnableWindow(FALSE);

	// Reset combo box selection
	m_ctProp.SetCurSel(-1);

	// Reset DirectIO combo box to first item
	CComboBox* cmbDIOCommands = (CComboBox*)GetDlgItem(IDC_COMBO_DIO_OpCodes);
	if (cmbDIOCommands && cmbDIOCommands->GetCount() > 0)
	{
		cmbDIOCommands->SetCurSel(0);
		m_pdioSelectedItem = (PDIO_OPCODES)cmbDIOCommands->GetItemDataPtr(0);
		if (m_pdioSelectedItem)
		{
			m_editInXml.SetWindowText(m_pdioSelectedItem->m_inxml);
		}
	}

	// Disable copy button
	m_copyButton.EnableWindow(FALSE);

	// Update all controls
	UpdateData(FALSE);
}

void CScannerSDK_SampleApp_OPOS_Scanner_Dlg::OnSysCommand(UINT nID, LPARAM lParam)
{
	CDialog::OnSysCommand(nID, lParam);
}

// If you add a minimize button to your dialog, you will need the code below
//  to draw the icon.  For MFC applications using the document/view model,
//  this is automatically done for you by the framework.

void CScannerSDK_SampleApp_OPOS_Scanner_Dlg::OnPaint()
{
	if (IsIconic())
	{
		CPaintDC dc(this); // device context for painting

		SendMessage(WM_ICONERASEBKGND, (WPARAM)dc.GetSafeHdc(), 0);

		// Center icon in client rectangle
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// Draw the icon
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDialog::OnPaint();
	}
}

// The system calls this to obtain the cursor to display while the user drags
//  the minimized window.
HCURSOR CScannerSDK_SampleApp_OPOS_Scanner_Dlg::OnQueryDragIcon()
{
	return (HCURSOR)m_hIcon;
}

BEGIN_EVENTSINK_MAP(CScannerSDK_SampleApp_OPOS_Scanner_Dlg, CDialog)
	//{{AFX_EVENTSINK_MAP(CScannerSDK_SampleApp_OPOS_Scanner_Dlg)
	ON_EVENT(CScannerSDK_SampleApp_OPOS_Scanner_Dlg, IDC_SCANNER1, 1 /* DataEvent */, OnDataEventScanner1, VTS_I4)
	//}}AFX_EVENTSINK_MAP
	ON_EVENT(CScannerSDK_SampleApp_OPOS_Scanner_Dlg, IDC_SCANNER1, 5, CScannerSDK_SampleApp_OPOS_Scanner_Dlg::StatusUpdateEventScanner1, VTS_I4)
	ON_EVENT(CScannerSDK_SampleApp_OPOS_Scanner_Dlg, IDC_SCANNER1, 2, CScannerSDK_SampleApp_OPOS_Scanner_Dlg::DirectIOEventScanner1, VTS_I4 VTS_PI4 VTS_PBSTR)
END_EVENTSINK_MAP()

/**
 * @brief Handles the Data Event fired by the scanner control.
 *        Updates the UI with scan data, label, and type information.
 * @param lStatus Status code from the data event.
 */
void CScannerSDK_SampleApp_OPOS_Scanner_Dlg::OnDataEventScanner1(long lStatus)
{
	// The control fired an event. Get the new data
	CString strScanDataType = _T("");
	CString strScanData = _T("");
	CString strScanDataLabel = _T("");

	// Increment event counters
	++m_nEventCount;
	m_nUIEventCount = m_nEventCount;

	// Retrieve scan data type and format for display
	strScanDataType = GetScanDataType(m_ctrlScanner.GetScanDataType());
	strScanDataLabel = m_ctrlScanner.GetScanDataLabel();
	strScanData = m_ctrlScanner.GetScanData();

	CString scanDataTypeDigit;
	scanDataTypeDigit.Format(L"%d", m_ctrlScanner.GetScanDataType());

	// Update scan data type display
	m_editScanData.SetWindowText(scanDataTypeDigit + L" (" + strScanDataType + L")");

	// Convert non-printable characters for display
	m_strScanDataLabel = GetStringWithNonPrintable(m_ctrlScanner.GetScanDataLabel());
	m_strScanData = GetStringWithNonPrintable(m_ctrlScanner.GetScanData());
	
	// Auto-enable data events if checkbox is checked
	if (BST_CHECKED == m_check_DataEventAutoenable.GetCheck())
	{
		m_ctrlScanner.SetDataEventEnabled(TRUE);
	}

	// Update scan count display
	CString scanCountStr;
	scanCountStr.Format(L"%d", ++m_iScanCount);
	m_edit_ScanCount.SetWindowText(scanCountStr);

	// Refresh UI with new scanned values
	UpdateData(FALSE);
}

/**
 * @brief Converts a string to a displayable format by replacing non-printable
 *        characters with their symbolic representations.
 * @param str The input string that may contain non-printable characters.
 * @return Formatted string with non-printable characters replaced.
 */
CString CScannerSDK_SampleApp_OPOS_Scanner_Dlg::GetStringWithNonPrintable(CString str) {
	CString formattedString = _T("");

	for (int i = 0; i < str.GetLength(); ++i)
	{
		wchar_t ch = str[i];
		if (ch >= 0 && ch <= 31)
		{
			formattedString += nonPrintableCharacters[ch];
		}
		else
		{
			formattedString += ch;
		}
	}
	return formattedString;
}

/**
 * @brief Opens a connection to the scanner service object.
 *        Displays a dialog for user to select the scanner profile.
 */
void CScannerSDK_SampleApp_OPOS_Scanner_Dlg::OnOpenSO()
{
	COpenSODialog dlg;

	//dlg.m_strSOName = "ZEBRA_SCANNER";

	//Gien a device name, corretly
	if (dlg.DoModal() == IDOK)
	{
		// Close existing connection if open
		if (m_bIsOpen)
		{
			if (m_ctrlScanner.Close() == 0)
				m_bIsOpen = FALSE;
			else
			{
				::AfxMessageBox(IDS_ERROR);
				return;
			}
		}

		scannerProfile = dlg.m_strSOName; 

		// Open connection to the selected scanner
		m_nReturnValue = m_ctrlScanner.Open(dlg.m_strSOName);

		// Reset scan count for new connection
		m_iScanCount = 0;

		if (m_nReturnValue == OPOS_SUCCESS)
		{
			GetDlgItem(IDC_CHECK_AutoEvtEnable)->EnableWindow(TRUE);
		}

		// Update UI with return values
		UpdateState();
		m_check_DataEventAutoenable.SetCheck(BST_UNCHECKED);
		UpdateDialogControls(this, FALSE);

		// Log the operation result
		if (m_nResultCode == OPOS_SUCCESS)
		{
			PrintLog(_T("Device opened successfully"));
		}
		else
		{
			CString errormessage;
			errormessage.Format(_T("Failed to open the device. Error: %d   Return Value: %s   Result Code: %s"),
				m_nResultCode, (LPCTSTR)m_strReturnValue, (LPCTSTR)m_strResultCode);
			PrintLog(errormessage);
		}
	}
}

void CScannerSDK_SampleApp_OPOS_Scanner_Dlg::OnUpdateEdit(CCmdUI* pCmdUI)
{
	pCmdUI->Enable(m_bIsOpen);
}

/**
 * @brief Enables the scanner device.
 */
void CScannerSDK_SampleApp_OPOS_Scanner_Dlg::OnDeviceEnableButton()
{
	m_ctrlScanner.SetDeviceEnabled(TRUE);
	UpdateState();

	if (m_nResultCode == OPOS_SUCCESS)
	{
		PrintLog(_T("Device enabled successfully"));
	}
	else
	{
		CString errormessage;
		errormessage.Format(_T("Failed to enable the device. Error: %d   Result Code: %s"),
			m_nResultCode, (LPCTSTR)m_strResultCode);
		PrintLog(errormessage);
	}
}

/**
 * @brief Disables the scanner device.
 */
void CScannerSDK_SampleApp_OPOS_Scanner_Dlg::OnDeviceDisableButton()
{
	m_ctrlScanner.SetDeviceEnabled(FALSE);
	UpdateState();

	if (m_nResultCode == OPOS_SUCCESS)
	{
		PrintLog(_T("Device disabled successfully"));
	}
	else
	{
		CString errormessage;
		errormessage.Format(_T("Failed to disable the device. Error: %d   Result Code: %s"),
			m_nResultCode, (LPCTSTR)m_strResultCode);
		PrintLog(errormessage);
	}
}

short CScannerSDK_SampleApp_OPOS_Scanner_Dlg::LoadPropertyList()
{
	long nCell = 0;
	CString strProperty = _T("");
	m_ctProp.SetItemData(m_ctProp.AddString(L"PIDX_Claimed"), (DWORD_PTR) new DataBinder(&m_ctrlScanner, &COPOSScanner::GetClaimed));
	m_ctProp.SetItemData(m_ctProp.AddString(L"PIDX_DataEventEnabled"), (DWORD_PTR) new DataBinder(&m_ctrlScanner, &COPOSScanner::GetDataEventEnabled, &COPOSScanner::SetDataEventEnabled));
	m_ctProp.SetItemData(m_ctProp.AddString(L"PIDX_DeviceEnabled"), (DWORD_PTR) new DataBinder(&m_ctrlScanner, &COPOSScanner::GetDeviceEnabled, &COPOSScanner::SetDeviceEnabled));
	m_ctProp.SetItemData(m_ctProp.AddString(L"PIDX_FreezeEvents"), (DWORD_PTR) new DataBinder(&m_ctrlScanner, &COPOSScanner::GetFreezeEvents, &COPOSScanner::SetFreezeEvents));
	m_ctProp.SetItemData(m_ctProp.AddString(L"PIDX_ResultCode"), (DWORD_PTR) new DataBinder(&m_ctrlScanner, &COPOSScanner::GetResultCode));
	m_ctProp.SetItemData(m_ctProp.AddString(L"PIDX_ResultCodeExtended"), (DWORD_PTR) new DataBinder(&m_ctrlScanner, &COPOSScanner::GetResultCodeExtended));
	m_ctProp.SetItemData(m_ctProp.AddString(L"PIDX_ServiceObjectVersion"), (DWORD_PTR) new DataBinder(&m_ctrlScanner, &COPOSScanner::GetServiceObjectVersion));
	m_ctProp.SetItemData(m_ctProp.AddString(L"PIDX_State"), (DWORD_PTR) new DataBinder(&m_ctrlScanner, &COPOSScanner::GetState));

	m_ctProp.SetItemData(m_ctProp.AddString(L"PIDX_AutoDisable"), (DWORD_PTR) new DataBinder(&m_ctrlScanner, &COPOSScanner::GetAutoDisable, &COPOSScanner::SetAutoDisable));
	m_ctProp.SetItemData(m_ctProp.AddString(L"PIDX_BinaryConversion"), (DWORD_PTR) new DataBinder(&m_ctrlScanner, &COPOSScanner::GetBinaryConversion, &COPOSScanner::SetBinaryConversion));
	m_ctProp.SetItemData(m_ctProp.AddString(L"PIDX_DataCount"), (DWORD_PTR) new DataBinder(&m_ctrlScanner, &COPOSScanner::GetDataCount));

	m_ctProp.SetItemData(m_ctProp.AddString(L"PIDX_PowerNotify"), (DWORD_PTR) new DataBinder(&m_ctrlScanner, &COPOSScanner::GetPowerNotify, &COPOSScanner::SetPowerNotify));
	m_ctProp.SetItemData(m_ctProp.AddString(L"PIDX_PowerState"), (DWORD_PTR) new DataBinder(&m_ctrlScanner, &COPOSScanner::GetPowerState));

	m_ctProp.SetItemData(m_ctProp.AddString(L"PIDX_CapPowerReporting"), (DWORD_PTR) new DataBinder(&m_ctrlScanner, &COPOSScanner::GetCapPowerReporting));
	m_ctProp.SetItemData(m_ctProp.AddString(L"PIDXScan_DecodeData"), (DWORD_PTR) new DataBinder(&m_ctrlScanner, &COPOSScanner::GetDecodeData, &COPOSScanner::SetDecodeData));
	m_ctProp.SetItemData(m_ctProp.AddString(L"PIDXScan_ScanDataType"), (DWORD_PTR) new DataBinder(&m_ctrlScanner, &COPOSScanner::GetScanDataType));

	m_ctProp.SetItemData(m_ctProp.AddString(L"PIDX_CheckHealthText"), (DWORD_PTR) new DataBinder(&m_ctrlScanner, &COPOSScanner::GetCheckHealthText));
	m_ctProp.SetItemData(m_ctProp.AddString(L"PIDX_DeviceDescription"), (DWORD_PTR) new DataBinder(&m_ctrlScanner, &COPOSScanner::GetDeviceDescription));
	m_ctProp.SetItemData(m_ctProp.AddString(L"PIDX_DeviceName"), (DWORD_PTR) new DataBinder(&m_ctrlScanner, &COPOSScanner::GetDeviceName));
	m_ctProp.SetItemData(m_ctProp.AddString(L"PIDX_ServiceObjectDescription"), (DWORD_PTR) new DataBinder(&m_ctrlScanner, &COPOSScanner::GetServiceObjectDescription));
	m_ctProp.SetItemData(m_ctProp.AddString(L"PIDXScan_ScanData"), (DWORD_PTR) new DataBinder(&m_ctrlScanner, &COPOSScanner::GetScanData));
	m_ctProp.SetItemData(m_ctProp.AddString(L"PIDXScan_ScanDataLabel"), (DWORD_PTR) new DataBinder(&m_ctrlScanner, &COPOSScanner::GetScanDataLabel));




	m_ctProp.SetItemData(m_ctProp.AddString(L"PIDXScan_ControlObjectDescription"), (DWORD_PTR) new DataBinder(&m_ctrlScanner, &COPOSScanner::GetControlObjectDescription));
	m_ctProp.SetItemData(m_ctProp.AddString(L"PIDXScan_ControlObjectVersion"), (DWORD_PTR) new DataBinder(&m_ctrlScanner, &COPOSScanner::GetControlObjectVersion));

	//for upos 1.11
	m_ctProp.SetItemData(m_ctProp.AddString(L"PIDX_CapStatisticsReporting"), (DWORD_PTR) new DataBinder(&m_ctrlScanner, &COPOSScanner::GetCapStatisticsReporting));
	m_ctProp.SetItemData(m_ctProp.AddString(L"PIDX_CapUpdateStatistics"), (DWORD_PTR) new DataBinder(&m_ctrlScanner, &COPOSScanner::GetCapUpdateStatistics));
	m_ctProp.SetItemData(m_ctProp.AddString(L"PIDX_CapCompareFirmwareVersion"), (DWORD_PTR) new DataBinder(&m_ctrlScanner, &COPOSScanner::GetCapCompareFirmwareVersion));
	m_ctProp.SetItemData(m_ctProp.AddString(L"PIDX_CapUpdateFirmware"), (DWORD_PTR) new DataBinder(&m_ctrlScanner, &COPOSScanner::GetCapUpdateFirmware));



	//m_ctProp.SetCurSel( nCell );
	//OnSelchangePropertiesCombo();
	//strProperty.Format("%d",m_ctrlScanner.GetClaimed ());
	//m_strProperty=strProperty;

	UpdateData(FALSE);
	return 0;

}

void CScannerSDK_SampleApp_OPOS_Scanner_Dlg::OnSelchangePropertiesCombo()
{
	BOOL bValid = TRUE;

	DataBinder* pDB = (DataBinder*)m_ctProp.GetItemData(m_ctProp.GetCurSel());

	CString csPropVal;
	switch (pDB->dt)
	{
	case pDB->dtBool:
		csPropVal.Format(L"%d", pDB->ExecGetterBool());
		break;
	case pDB->dtCurrency:
		csPropVal.Format(L"%d", pDB->ExecGetterCurrency());
		break;
	case pDB->dtLong:
		csPropVal.Format(L"%d", pDB->ExecGetterLong());
		break;
	case pDB->dtString:
		csPropVal.Format(L"%s", pDB->ExecGetterString());
		break;
	}

	GetDlgItem(IDC_SET_BUTTON)->EnableWindow(!pDB->bIsReadOnly);
	m_strProperty = csPropVal;
	((CEdit*)GetDlgItem(IDC_PRO_EDIT))->SetReadOnly(pDB->bIsReadOnly);

	if (bValid == TRUE)
	{
		UpdateState();
	}
	UpdateData(FALSE);

}

void CScannerSDK_SampleApp_OPOS_Scanner_Dlg::OnSetButton()
{
	UpdateData(TRUE);
	int index = m_ctProp.GetCurSel();
	if (index < 0)
	{
		return;
	}
	CString selectedText;
	m_ctProp.GetLBText(index, selectedText);
	DataBinder* pDB = (DataBinder*)m_ctProp.GetItemData(index);
	if (pDB == NULL)
	{
		return;
	}
	if (pDB->bIsReadOnly == FALSE)
	{
		CString csPropVal;
		((CEdit*)GetDlgItem(IDC_PRO_EDIT))->GetWindowText(csPropVal);
		WCHAR* p;
		int x = wcstol(csPropVal, &p, 10);
		if (*p != 0) {
			PrintLog(L" Incorrect Parameter Value :" + selectedText);
			return; // Bad Intiger
		}

		switch (pDB->dt)
		{
		case pDB->dtBool:
			if (x == 0) { 
				pDB->ExecSetterBool(FALSE);
			}
			else if (x == 1) {
				pDB->ExecSetterBool(TRUE);
			}
			else {
				PrintLog(L" Incorrect Parameter Value :" + selectedText);
				return;
			}
			break;
		case pDB->dtCurrency:
		{
			tagCY tc;
			tc.int64 = x;
			pDB->ExecSetterCurrency(tc);
			break;
		}
		case pDB->dtLong:
			pDB->ExecSetterLong(x);
			break;
		}
	}
	UpdateState();
	//Update the log view
	if (m_nResultCode == OPOS_SUCCESS) {
		CString logmessage = "Property changed   :  " + selectedText;
		PrintLog(logmessage);
	}
	else {
		CString errormessage = "Failed to change the property. Error: " + CString(std::to_wstring(m_nResultCode).c_str()) + "   Result Code : " + m_strResultCode;
		PrintLog(errormessage);
	}
}

short CScannerSDK_SampleApp_OPOS_Scanner_Dlg::UpdateState()
{
	m_strReturnValue = GetErrorString(m_nReturnValue);

	CString scanCountStr;
	scanCountStr.Format(L"%d", m_iScanCount);
	m_edit_ScanCount.SetWindowText(scanCountStr);

	//get the result code
    m_nResultCode = m_ctrlScanner.GetResultCode();
	m_ResultCodeExtended = m_ctrlScanner.GetResultCodeExtended();
	m_strResultCode = GetErrorString(m_nResultCode);
	UpdateData(FALSE);
	return OPOS_SUCCESS;
}

/**
 * @brief Converts an OPOS error/status code to its string representation.
 * @param lVal The numeric error or status code.
 * @return Human-readable string representation of the code.
 */
CString CScannerSDK_SampleApp_OPOS_Scanner_Dlg::GetErrorString(long lVal)
{
	CString sRet = _T("");

	switch (lVal)
	{
		// Success
	case OPOS_SUCCESS:          sRet = _T("OPOS_SUCCESS");            break;

		// Status Codes
	case OPOS_S_CLOSED:         sRet = _T("OPOS_S_CLOSED");           break;
	case OPOS_S_IDLE:           sRet = _T("OPOS_S_IDLE");             break;
	case OPOS_S_BUSY:           sRet = _T("OPOS_S_BUSY");             break;
	case OPOS_S_ERROR:          sRet = _T("OPOS_S_ERROR");            break;

		// Error Codes
	case OPOS_E_CLOSED:         sRet = _T("OPOS_E_CLOSED");           break;
	case OPOS_E_CLAIMED:        sRet = _T("OPOS_E_CLAIMED");          break;
	case OPOS_E_NOTCLAIMED:     sRet = _T("OPOS_E_NOTCLAIMED");       break;
	case OPOS_E_NOSERVICE:      sRet = _T("OPOS_E_NOSERVICE");        break;
	case OPOS_E_DISABLED:       sRet = _T("OPOS_E_DISABLED");         break;
	case OPOS_E_ILLEGAL:        sRet = _T("OPOS_E_ILLEGAL");          break;
	case OPOS_E_NOHARDWARE:     sRet = _T("OPOS_E_NOHARDWARE");       break;
	case OPOS_E_OFFLINE:        sRet = _T("OPOS_E_OFFLINE");          break;
	case OPOS_E_NOEXIST:        sRet = _T("OPOS_E_NOEXIST");          break;
	case OPOS_E_EXISTS:         sRet = _T("OPOS_E_EXISTS");           break;
	case OPOS_E_FAILURE:        sRet = _T("OPOS_E_FAILURE");          break;
	case OPOS_E_TIMEOUT:        sRet = _T("OPOS_E_TIMEOUT");          break;
	case OPOS_E_BUSY:           sRet = _T("OPOS_E_BUSY");             break;
	case OPOS_E_EXTENDED:       sRet = _T("OPOS_E_EXTENDED");         break;

		// Open Result Codes (Control Object)
	case EOPEN_ALREADYOPEN:     sRet = _T("EOPEN_ALREADYOPEN");       break;
	case EOPEN_REGBADNAME:      sRet = _T("EOPEN_REGBADNAME");        break;
	case EOPEN_REGPROGID:       sRet = _T("EOPEN_REGPROGID");         break;
	case EOPEN_CREATE:          sRet = _T("EOPEN_CREATE");            break;
	case EOPEN_BADIF:           sRet = _T("EOPEN_BADIF");             break;
	case EOPEN_FAILEDOPEN:      sRet = _T("EOPEN_FAILEDOPEN");        break;
	case EOPEN_BADVERSION:      sRet = _T("EOPEN_BADVERSION");        break;

		// Open Result Codes (Service Object)
	case EOPENS_NOPORT:         sRet = _T("EOPENS_NOPORT");           break;
	case EOPENS_NOTSUPPORTED:   sRet = _T("EOPENS_NOTSUPPORTED");     break;
	case EOPENS_CONFIG:         sRet = _T("EOPENS_CONFIG");           break;
	case EOPENS_SPECIFIC:       sRet = _T("EOPENS_SPECIFIC");         break;

		// Unknown Code
	default:
		sRet.Format(_T("%ld"), lVal);
		break;
	}

	return sRet;
}

/**
 * @brief Validates if a string contains only numeric digits.
 * @param str The string to validate.
 * @return true if the string contains only digits, false otherwise.
 */
bool isValidNumber(const CString& str) {
	return std::all_of(str.GetString(), str.GetString() + str.GetLength(), _istdigit);
}

/**
 * @brief Claims exclusive access to the scanner device.
 */
void CScannerSDK_SampleApp_OPOS_Scanner_Dlg::OnClaimButton()
{
	CString strTimeout;
	CWnd* pEditCtrl = GetDlgItem(IDC_EDIT_CLAIM_TIMEOUT);

	if (pEditCtrl)
	{
		pEditCtrl->GetWindowText(strTimeout);

		if (!strTimeout.IsEmpty())
		{
			if (strTimeout == _T("-1") || isValidNumber(strTimeout))
			{
				long timeoutValue = _ttol(strTimeout);

				m_nReturnValue = m_ctrlScanner.ClaimDevice(timeoutValue);
				m_iScanCount = 0;
				UpdateState();

				if (m_nResultCode == OPOS_SUCCESS)
				{
					PrintLog(_T("Device claimed successfully"));
				}
				else
				{
					CString errormessage;
					errormessage.Format(_T("Failed to claim the device. Error: %d   Return Value: %s   Result Code: %s"),
						m_nResultCode, (LPCTSTR)m_strReturnValue, (LPCTSTR)m_strResultCode);
					PrintLog(errormessage);
				}
			}
			else
			{
				AfxMessageBox(_T("Invalid Timeout"));
			}
		}
		else
		{
			AfxMessageBox(_T("Invalid Timeout"));
		}
	}
}

/**
 * @brief Releases exclusive access to the scanner device.
 */
void CScannerSDK_SampleApp_OPOS_Scanner_Dlg::OnReleaseButton()
{
	m_nReturnValue = m_ctrlScanner.ReleaseDevice();
	m_iScanCount = 0;
	UpdateState();

	if (m_nReturnValue == OPOS_SUCCESS)
	{
		PrintLog(_T("Device released successfully"));
	}
	else
	{
		CString errormessage;
		errormessage.Format(_T("Failed to release the device. Error: %d   Return Value: %s   Result Code: %s"),
			m_nResultCode, (LPCTSTR)m_strReturnValue, (LPCTSTR)m_strResultCode);
		PrintLog(errormessage);
	}
}

void CScannerSDK_SampleApp_OPOS_Scanner_Dlg::OnClearInputButton()
{
	//call the clear input method
	m_nReturnValue = m_ctrlScanner.ClearInput();

	//update the UI with return values	
	UpdateState();

	//Update the Log View
	if (!(Action == "Close")) {
		if (m_nResultCode == OPOS_SUCCESS) {
			CString logmessage = "Input data cleared";
			PrintLog(logmessage);
		}
		else {
			CString errormessage = "Failed to clear the input. Error: " + CString(std::to_wstring(m_nResultCode).c_str()) + "   Return Value: " + m_strReturnValue + "Result Code : " + m_strResultCode;
			PrintLog(errormessage);
		}
	}
}

void CScannerSDK_SampleApp_OPOS_Scanner_Dlg::OnEventEnableButton()
{
	//enable the device
	m_ctrlScanner.SetDataEventEnabled(1);

	//get the return values and update UI with new values
	UpdateState();

	//Update the log view
	if (m_nResultCode == OPOS_SUCCESS) {
		CString logmessage = "Data events enabled";
		PrintLog(logmessage);
		}
	else {
		CString errormessage = "Failed to enable Data Events. Error: " + CString(std::to_wstring(m_nResultCode).c_str()) + "   Result Code : " + m_strResultCode;
		PrintLog(errormessage);
		}
	}

/**
 * @brief Closes the connection to the scanner service object.
 */
void CScannerSDK_SampleApp_OPOS_Scanner_Dlg::OnClButton()
{
	m_nReturnValue = m_ctrlScanner.Close();

	if (m_nReturnValue == OPOS_SUCCESS)
	{
		ClearGUI();
	}

	UpdateState();
	Action = _T("Close");

	if (m_nResultCode == OPOS_E_CLOSED)
	{
		PrintLog(_T("Device closed successfully"));
	}
	else
	{
		CString errormessage;
		errormessage.Format(_T("Failed to close the device. Error: %d   Return Value: %s   Result Code: %s"),
			m_nResultCode, (LPCTSTR)m_strReturnValue, (LPCTSTR)m_strResultCode);
		PrintLog(errormessage);
	}

	Action = _T(" ");
}

void CScannerSDK_SampleApp_OPOS_Scanner_Dlg::OnDecodeButton()
{
	//Set decode data as one(1)
	m_ctrlScanner.SetDecodeData(1);
	UpdateState();

	//Update the log view
	if (m_nResultCode == OPOS_SUCCESS) {
		CString logmessage = "Decode Data enabled";
		PrintLog(logmessage);
	}
	else {
		CString errormessage = "Failed to enable Decode Data. Error: " + CString(std::to_wstring(m_nResultCode).c_str()) + "   Result Code : " + m_strResultCode;
		PrintLog(errormessage);
	}
}

/**
 * @brief Converts a scan data type code to its string representation.
 * @param p_nLabelType The numeric scan data type code.
 * @return String representation of the scan data type.
 */
CString CScannerSDK_SampleApp_OPOS_Scanner_Dlg::GetScanDataType(long p_nLabelType)
{
	static const std::map<long, CString> scanDataTypeMap =
	{
		// One-Dimensional Symbologies - UPC/EAN Family
		{ SCAN_SDT_UPCA,          _T("SCAN_SDT_UPCA") },
		{ SCAN_SDT_UPCE,          _T("SCAN_SDT_UPCE") },
		{ SCAN_SDT_JAN8,          _T("SCAN_SDT_JAN8") },
		{ SCAN_SDT_JAN13,         _T("SCAN_SDT_JAN13") },
		{ SCAN_SDT_UPCA_S,        _T("SCAN_SDT_UPCA_S") },
		{ SCAN_SDT_UPCE_S,        _T("SCAN_SDT_UPCE_S") },
		{ SCAN_SDT_UPCD1,         _T("SCAN_SDT_UPCD") },
		{ SCAN_SDT_UPCD2,         _T("SCAN_SDT_UPCD2") },
		{ SCAN_SDT_UPCD3,         _T("SCAN_SDT_UPCD3") },
		{ SCAN_SDT_UPCD4,         _T("SCAN_SDT_UPCD4") },
		{ SCAN_SDT_UPCD5,         _T("SCAN_SDT_UPCD5") },
		{ SCAN_SDT_EAN8_S,        _T("SCAN_SDT_EAN8_S") },
		{ SCAN_SDT_EAN13_S,       _T("SCAN_SDT_EAN13_S") },
		{ SCAN_SDT_EAN128,        _T("SCAN_SDT_EAN128") },

		// One-Dimensional Symbologies - Industrial Codes
		{ SCAN_SDT_TF,            _T("SCAN_SDT_TF") },
		{ SCAN_SDT_ITF,           _T("SCAN_SDT_ITF") },
		{ SCAN_SDT_Codabar,       _T("SCAN_SDT_Codabar") },
		{ SCAN_SDT_Code39,        _T("SCAN_SDT_Code39") },
		{ SCAN_SDT_Code93,        _T("SCAN_SDT_Code93") },
		{ SCAN_SDT_Code128,       _T("SCAN_SDT_Code128") },
		{ SCAN_SDT_TRIOPTIC39,    _T("SCAN_SDT_TRIOPTIC39") },
		{ SCAN_SDT_ISBT128,       _T("SCAN_SDT_ISBT128") },

		// One-Dimensional Symbologies - GS1 DataBar
		{ SCAN_SDT_RSS14,         _T("SCAN_SDT_GS1DATABAR") },
		{ SCAN_SDT_RSS_EXPANDED,  _T("SCAN_SDT_GS1DATABAR_E") },

		// OCR Symbologies
		{ SCAN_SDT_OCRA,          _T("SCAN_SDT_OCRA") },
		{ SCAN_SDT_OCRB,          _T("SCAN_SDT_OCRB") },

		// Two-Dimensional Symbologies
		{ SCAN_SDT_PDF417,        _T("SCAN_SDT_PDF417") },
		{ SCAN_SDT_MAXICODE,      _T("SCAN_SDT_MAXICODE") },
		{ SCAN_SDT_DATAMATRIX,    _T("SCAN_SDT_DATAMATRIX") },
		{ SCAN_SDT_QRCODE,        _T("SCAN_SDT_QRCODE") },
		{ SCAN_SDT_UQRCODE,       _T("SCAN_SDT_UQRCODE") },
		{ SCAN_SDT_AZTEC,         _T("SCAN_SDT_AZTEC") },
		{ SCAN_SDT_UPDF417,       _T("SCAN_SDT_UPDF417") },
		{ SCAN_SDT_GS1DATAMATRIX, _T("SCAN_SDT_GS1DATAMATRIX") },
		{ SCAN_SDT_GS1QRCODE,     _T("SCAN_SDT_GS1QRCODE") },
		{ SCAN_SDT_HANXIN,        _T("SCAN_SDT_HANXIN") },

		// Postal Code Symbologies
		{ SCAN_SDT_UsPlanet,      _T("SCAN_SDT_UsPlanet") },
		{ SCAN_SDT_PostNet,       _T("SCAN_SDT_PostNet") },
		{ SCAN_SDT_JapanPost,     _T("SCAN_SDT_JapanPost") },
		{ SCAN_SDT_UkPost,        _T("SCAN_SDT_UkPost") },
		{ SCAN_SDT_AusPost,       _T("SCAN_SDT_AusPost") },

		// Zebra Custom Symbologies
		{ ZEBRA_RFID_RAW,         _T("ZEBRA_RFID_RAW") },
		{ ZEBRA_RFID_URI,         _T("ZEBRA_RFID_URI") },
		{ ZEBRA_MULTICODE,        _T("ZEBRA_MULTICODE") },
		{ ZEBRA_UDI_CODE,         _T("ZEBRA_UDI_CODE") },
		{ ZEBRA_PARSED_DL,        _T("ZEBRA_PARSED_DL") },
		{ ZEBRA_PARSED_UID,       _T("ZEBRA_PARSED_UID") },
		{ ZEBRA_DIGIMARC_NATIVE,  _T("ZEBRA_DIGIMARC_NATIVE") },

		// Special Cases
		{ SCAN_SDT_OTHER,         _T("SCAN_SDT_OTHER") },
		{ SCAN_SDT_UNKNOWN,       _T("SCAN_SDT_UNKNOWN") },
	};

	auto it = scanDataTypeMap.find(p_nLabelType);
	return (it != scanDataTypeMap.end()) ? it->second : _T("SCAN_SDT_UNKNOWN");
}

void CScannerSDK_SampleApp_OPOS_Scanner_Dlg::OnRetrievButton()
{
	((CEdit*)GetDlgItem(IDC_STATISTICS_FILTER))->GetWindowText(m_statisticsFilter);

	BSTR  test = m_statisticsFilter.AllocSysString();
	if (m_ctrlScanner.GetCapStatisticsReporting() == TRUE)
	{
		//AfxMessageBox("supporting");
	}
	else
	{
		m_statisticsFilter.Empty();
		AfxMessageBox(L"StatisticsReporting is not supported");
		CString errormessage = "Statistics Reporting is not supported";
		PrintLog(errormessage);
		return;
	}

	long lRetVal = m_ctrlScanner.RetrieveStatistics(&test);

	if (lRetVal == OPOS_SUCCESS)
	{
		CString strTemp;
		strTemp = test;
		AfxMessageBox(strTemp);
		m_statisticsFilter.Empty();
		CString logmessage = "Statistics retrieved successfully";
		PrintLog(logmessage);
	}
	else
	{
		m_statisticsFilter.Empty();
		AfxMessageBox(L"Statistics cannot be retrieved.");
		UpdateState();
		CString errormessage = "Failed to retrieve statistics. Error: " + CString(std::to_wstring(m_nResultCode).c_str()) + "   Result Code : " + m_strResultCode;
		PrintLog(errormessage);
	}
}

void CScannerSDK_SampleApp_OPOS_Scanner_Dlg::OnUpdateStatisButton()
{
	BOOL notErrorOccured = UpdateData(TRUE);
	CString strTemp;

	if (m_ctrlScanner.GetCapUpdateStatistics() == TRUE)
	{
		//AfxMessageBox("supporting");
	}
	else
	{
		AfxMessageBox(L"StatisticsReporting is not supported");
		return;
	}

	if (notErrorOccured)
	{
		strTemp.Format(L"GoodScanCount=%d", m_nGoodScanCount);
	}

	else
	{
		//if error occured, send a Non-nemeric value to SO for identify that an error has occured
		strTemp = "GoodScanCount=Error";
	}

	m_nReturnValue = m_ctrlScanner.UpdateStatistics(strTemp);

	//update the screen with return values
	UpdateState();
}

void CScannerSDK_SampleApp_OPOS_Scanner_Dlg::OnResetStatButton()
{
	long lRetVal = m_ctrlScanner.ResetStatistics(L"GoodScanCount");
	m_iScanCount = 0;
	UpdateState();

	//Update the log view
	if (lRetVal == OPOS_SUCCESS) {
		CString logmessage = "Statistics reset successfully";
		PrintLog(logmessage);
	}
	else {
		AfxMessageBox(L"Statistics reset failed.");
		CString errormessage = "Failed to reset statistics. Error: " + CString(std::to_wstring(m_nResultCode).c_str()) + "   Result Code : " + m_strResultCode;
		PrintLog(errormessage);
	}
}

void CScannerSDK_SampleApp_OPOS_Scanner_Dlg::OnInputButton()
{
	m_nReturnValue = m_ctrlScanner.ClearInputProperties();

	UpdateState();

	//Update the log view
	if (m_nResultCode == OPOS_SUCCESS) {
		CString logmessage = "Input properties cleared";
		PrintLog(logmessage);
	}
	else {
		CString errormessage = "Failed to clear input properties. Error: " + CString(std::to_wstring(m_nResultCode).c_str()) + "   Return Value: " + m_strReturnValue + "Result Code : " + m_strResultCode;
		PrintLog(errormessage);
	}
}

void CScannerSDK_SampleApp_OPOS_Scanner_Dlg::OnBnClickedCheckAutoevtenable()
{
	if (m_check_DataEventAutoenable.GetCheck() == BST_CHECKED)
	{
		m_ctrlScanner.SetDataEventEnabled(TRUE);
		//GetDlgItem(IDC_EVENT_ENABLE_BUTTON)->EnableWindow(FALSE);
		UpdateState();
		CString logmessage = "Data Events Auto Enable is true";
		PrintLog(logmessage);
	}
	else
	{
		//GetDlgItem(IDC_EVENT_ENABLE_BUTTON)->EnableWindow();
		UpdateState();
		CString errormessage = "Data Events Auto Enable is false";
		PrintLog(errormessage);
	}
}

int CScannerSDK_SampleApp_OPOS_Scanner_Dlg::SetupDirectIO(void)
{
	CComboBox* cmbDIOCommands = (CComboBox*)GetDlgItem(IDC_COMBO_DIO_OpCodes);
	for (size_t i = 0; i < DIOOpCodes.size(); i++)
	{
		cmbDIOCommands->SetItemData(cmbDIOCommands->AddString(DIOOpCodes[i].m_opcode_name), (DWORD_PTR)&DIOOpCodes[i]);
	}
	cmbDIOCommands->SetCurSel(0);
	m_pdioSelectedItem = (PDIO_OPCODES)cmbDIOCommands->GetItemDataPtr(cmbDIOCommands->GetCurSel());
	return 0;
}

void CScannerSDK_SampleApp_OPOS_Scanner_Dlg::OnCbnSelchangeComboDioOpcodes()
{
	CComboBox* cmbDIOCommands = (CComboBox*)GetDlgItem(IDC_COMBO_DIO_OpCodes);
	m_pdioSelectedItem = (PDIO_OPCODES)cmbDIOCommands->GetItemDataPtr(cmbDIOCommands->GetCurSel());
	//CEdit* peditInXml = (CEdit*)GetDlgItem(IDC_EDIT_InXML);
	m_editInXml.SetWindowText(m_pdioSelectedItem->m_inxml);
}

void CScannerSDK_SampleApp_OPOS_Scanner_Dlg::OnBnClickedButtonExecute()
{
	LONG retVal;
	CString csInXML;
	m_editInXml.GetWindowText(csInXML);

	BSTR inXML = csInXML.AllocSysString();
	LONG a = -1;
	if (m_pdioSelectedItem->m_opcode_value == NCR_DIO_SCANNER_TONE)
	{
		if (!csInXML.IsEmpty())
		{
			a = _wtol(csInXML);
		}
	}
	retVal = m_ctrlScanner.DirectIO(m_pdioSelectedItem->m_opcode_value, &a, &inXML);
	m_nReturnValue = retVal;
	wchar_t wcstat[10];
	_ltow_s(a, wcstat, 10);
	m_editCSstatus.SetWindowText(wcstat);

	if (retVal == OPOS_SUCCESS)
	{
		CString csOutXml(inXML);
		m_editOutXML.SetWindowText(csOutXml);
		m_copyButton.EnableWindow(!csOutXml.IsEmpty());
	}
	else
	{
		CString csOutXml(L"");
		m_editOutXML.SetWindowText(csOutXml);
		m_copyButton.EnableWindow(false);
	}
	SysFreeString(inXML);
	UpdateState();

	//Update the log view
	if (m_nResultCode == OPOS_SUCCESS) {
		CString logmessage = "DirectIO successful";
		PrintLog(logmessage);
	}
	else {
		CString errormessage = "DirectIO not successful. Error: " + CString(std::to_wstring(m_nResultCode).c_str()) + " | Return Value: " + m_strReturnValue + " | Result Code : " + m_strResultCode + L" | Result Code Extended: " + CString(std::to_wstring(m_ResultCodeExtended).c_str());
		PrintLog(errormessage);
	}
}

void CScannerSDK_SampleApp_OPOS_Scanner_Dlg::OnBnClickedButtonClear()
{
	CString empty(L"");
	m_editOutXML.SetWindowText(empty);
	m_editCSstatus.SetWindowText(empty);
	m_copyButton.EnableWindow(false);
}

void CScannerSDK_SampleApp_OPOS_Scanner_Dlg::OnCheckHealthButton()
{
	m_nReturnValue = m_ctrlScanner.CheckHealth(OPOS_CH_INTERNAL);
	UpdateState();

	//Update the log view
	if (m_nResultCode == OPOS_SUCCESS) {
		CString logmessage = "Check Health Internal enabled";
		PrintLog(logmessage);
	}
	else {
		CString errormessage = "Failed to enable Check Health Internal. Error: " + CString(std::to_wstring(m_nResultCode).c_str()) + "   Return Value: " + m_strReturnValue + "Result Code : " + m_strResultCode;
		PrintLog(errormessage);
	}
}

void CScannerSDK_SampleApp_OPOS_Scanner_Dlg::OnBnClickedButtonCheckhealth()
{
	m_nReturnValue = m_ctrlScanner.CheckHealth(OPOS_CH_EXTERNAL);
	UpdateState();

	//Update the log view
	if (m_nResultCode == OPOS_SUCCESS) {
		CString logmessage = "Check Health External enabled";
		PrintLog(logmessage);
	}
	else {
		CString errormessage = "Failed to enable Check Health External. Error: " + CString(std::to_wstring(m_nResultCode).c_str()) + "   Return Value: " + m_strReturnValue + "Result Code : " + m_strResultCode;
		PrintLog(errormessage);
	}
}

void CScannerSDK_SampleApp_OPOS_Scanner_Dlg::OnBnClickedButtonChIntercative()
{
	m_nReturnValue = m_ctrlScanner.CheckHealth(OPOS_CH_INTERACTIVE);
	UpdateState();

	//Update the log view
	if (m_nResultCode == OPOS_SUCCESS) {
		CString logmessage = "Check Health Interactive enabled";
		PrintLog(logmessage);
	}
	else {
		CString errormessage = "Failed to enable Check Health Interactive. Error: " + CString(std::to_wstring(m_nResultCode).c_str()) + "   Return Value: " + m_strReturnValue + "Result Code : " + m_strResultCode;
		PrintLog(errormessage);
	}
}

/**
 * @brief Handles Status Update Events from the scanner.
 *        Displays power state change notifications to the user.
 * @param Data The status update code indicating the power state.
 */
void CScannerSDK_SampleApp_OPOS_Scanner_Dlg::StatusUpdateEventScanner1(long Data)
{
	switch (Data)
	{
	case OPOS_SUE_POWER_OFF:
		MessageBox(L"Device power off");
		break;
	case OPOS_SUE_POWER_OFFLINE:
		MessageBox(L"Device power offline");
		break;
	case OPOS_SUE_POWER_OFF_OFFLINE:
		MessageBox(L"Device power off or offline");
		break;
	case OPOS_SUE_POWER_ONLINE:
		MessageBox(L"Device power online");
		break;
	default:
		break;
	}
}

void CScannerSDK_SampleApp_OPOS_Scanner_Dlg::DirectIOEventScanner1(long EventNumber, long* pData, BSTR* pString)
{
	CString logMessage;
	std::wstring wsScannerID;

	if (EventNumber >= RMD_SCANNER_UF_SESS_START && EventNumber <= RMD_SCANNER_UC_SESS_END) {
		
		std::wstring ws(*pString, SysStringLen(*pString));
		std::wregex re(L"<scannerID>(\\d+)<\\/scannerID>");
		std::wsmatch match;

		if (std::regex_search(ws, match, re)) {

			wsScannerID = match[1].str();
		}
	}

	switch (EventNumber)
	{	
		case RMD_SCANNER_UF_SESS_START:
			logMessage="[ScannerID :: "+ CString(wsScannerID.c_str()) +"][EventType :: SCANNER_UF_SESS_START]";
			break;
		case RMD_SCANNER_UF_DL_START:
			logMessage = "[ScannerID :: " + CString(wsScannerID.c_str()) + "][EventType :: SCANNER_UF_DL_START]";
			break;
		case RMD_SCANNER_UF_DL_PROGRESS:
		{
			std::wstring wsProgress;
			std::wstring ws(*pString, SysStringLen(*pString));
			std::wregex re(L"<progress>(\\d+)<\\/progress>");
			std::wsmatch match;

			if (std::regex_search(ws, match, re)) {

				wsProgress = match[1].str();
			}
			logMessage = "[ScannerID :: " + CString(wsScannerID.c_str()) + "][EventType :: SCANNER_UF_DL_PROGRESS :: " + CString(wsProgress.c_str()) + "]";
		}
			
			break;
		case RMD_SCANNER_UF_DL_END:
			logMessage = "[ScannerID :: " + CString(wsScannerID.c_str()) + "][EventType :: SCANNER_UF_DL_END]";
			break;
		case RMD_SCANNER_UF_SESS_END:
			logMessage = "[ScannerID :: " + CString(wsScannerID.c_str()) + "][EventType :: SCANNER_UF_SESS_END]";
			break;
		case RMD_SCANNER_UF_STATUS:
		{
			std::wstring wsStatus;
			std::wstring ws(*pString, SysStringLen(*pString));
			std::wregex re(L"<status>(\\d+)<\\/status>");
			std::wsmatch match;

			if (std::regex_search(ws, match, re)) {

				wsStatus = match[1].str();
			}
			logMessage = "[ScannerID :: " + CString(wsScannerID.c_str()) + "][EventType :: SCANNER_UF_STATUS][Status :: "+ CString(wsStatus.c_str()) +"]";
		}
			break;
		case RMD_SCANNER_UC_SESS_START:
			logMessage = "[ScannerID :: " + CString(wsScannerID.c_str()) + "][EventType :: SCANNER_UC_SESS_START]";
			break;
		case RMD_SCANNER_UC_PROGRESS:
		{
			std::wstring wsProgress;
			std::wstring ws(*pString, SysStringLen(*pString));
			std::wregex re(L"<progress>(\\d+)<\\/progress>");
			std::wsmatch match;

			if (std::regex_search(ws, match, re)) {

				wsProgress = match[1].str();
			}
			logMessage = "[ScannerID :: " + CString(wsScannerID.c_str()) + "][EventType :: SCANNER_UC_PROGRESS :: " + CString(wsProgress.c_str()) + "]";
		}
			break;
		case RMD_SCANNER_UC_SESS_END:
			logMessage = "[ScannerID :: " + CString(wsScannerID.c_str()) + "][EventType :: SCANNER_UC_SESS_END]";
			break;
		case SCANNER_ATTACHED:
			logMessage.Format(L"PnP Event Fired [SCANNER_ATTACHED]\r\n%s", *pString);
			break;
		case SCANNER_DETACHED:
			logMessage.Format(L"PnP Event Fired [SCANNER_DETACHED]\r\n%s", *pString);
			break;
		
		default:
		logMessage = *pString;
		break;
	}
	PrintLog(logMessage);
}

/**
 * @brief Appends a log message to the log view control with timestamp.
 * @param logMessage The message to be logged.
 */
void CScannerSDK_SampleApp_OPOS_Scanner_Dlg::PrintLog(CString logMessage)
{
	// Format: [timestamp] : Scanner : [profile] [message]
	logMessage = CurrentTime() + _T(" :  Scanner : ") + scannerProfile + _T("   ") + logMessage + _T("\r\n");

	// Append to end of log view
	int textLength = m_editLogView.GetWindowTextLength();
	m_editLogView.SendMessage(EM_SETSEL, textLength, textLength);
	m_editLogView.SendMessage(EM_REPLACESEL, FALSE, (LPARAM)(LPCTSTR)logMessage);
}

/**
 * @brief Returns the current system time as a formatted string.
 * @return Current time in "YYYY-MM-DD HH:MM:SS" format.
 */
CString CScannerSDK_SampleApp_OPOS_Scanner_Dlg::CurrentTime()
{
	auto now = std::chrono::system_clock::now();
	std::time_t now_time_t = std::chrono::system_clock::to_time_t(now);

	std::tm now_tm;
	localtime_s(&now_tm, &now_time_t);

	std::wostringstream oss;
	oss << std::put_time(&now_tm, L"%Y-%m-%d %H:%M:%S");

	return CString(oss.str().c_str());
}

/**
 * @brief Clears the log view control.
 */
void CScannerSDK_SampleApp_OPOS_Scanner_Dlg::OnBnClickedClearLog()
{
	m_editLogView.SetWindowText(_T(""));
}

void CScannerSDK_SampleApp_OPOS_Scanner_Dlg::OnCancelOverride() 
{
	if ((GetKeyState(VK_ESCAPE) & 0x8000) == 0)
		OnCancel();
}


void CScannerSDK_SampleApp_OPOS_Scanner_Dlg::OnBnClickedButtonCopy()     
{
	CString strText;
	m_editOutXML.GetWindowText(strText); // Get the text from m_editOutXML

	if (OpenClipboard()) {
		EmptyClipboard();
		HGLOBAL hGlob = GlobalAlloc(GMEM_MOVEABLE, (strText.GetLength() + 1) * sizeof(TCHAR));
		if (hGlob != NULL) {
			LPTSTR lpStr = (LPTSTR)GlobalLock(hGlob);
			if (lpStr != NULL) {
				// Copy the text to the global memory
				_tcscpy_s(lpStr, strText.GetLength() + 1, strText);

				GlobalUnlock(hGlob);

				// Set the global memory to clipboard
				SetClipboardData(CF_UNICODETEXT, hGlob);
			}
		}
		CloseClipboard();
	}
}

void CScannerSDK_SampleApp_OPOS_Scanner_Dlg::OnBnClickedButtonCheckHealthText()
{
	m_editHealthCheckText.SetWindowText(L"");
	CString healthText = m_ctrlScanner.GetCheckHealthText();
	m_editHealthCheckText.SetWindowText(healthText);

	UpdateState();

	//Update the log view
	if (m_nResultCode == OPOS_SUCCESS) {
		CString logmessage = L"Get Check Health Text ";
		if (!healthText.IsEmpty()) {
			logmessage += L" - ";
			logmessage += healthText;
		}
		PrintLog(logmessage);
	}
	else {
		CString errormessage = L"Failed to get Check Health Text. Error: " + CString(std::to_wstring(m_nResultCode).c_str()) + L"   Return Value: " + m_strReturnValue + L"   Result Code: " + m_strResultCode;
		PrintLog(errormessage);
	}
}


void CScannerSDK_SampleApp_OPOS_Scanner_Dlg::OnEnChangeEditClaimTimeout()
{
	// TODO:  If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.

	// TODO:  Add your control notification handler code here
	CString strClaimTime;
	CEdit* pEditCtrl = static_cast<CEdit*>(GetDlgItem(IDC_EDIT_CLAIM_TIMEOUT));
	

	if (!pEditCtrl) 
		return;
	pEditCtrl->GetWindowText(strClaimTime);
	// Get the current cursor position
	int cursorPosStart = 0, cursorPosEnd = 0;
	pEditCtrl->GetSel(cursorPosStart, cursorPosEnd);

	if ((!(strClaimTime == _T("-") || strClaimTime == _T("-1") || isValidNumber(strClaimTime))) && !strClaimTime.IsEmpty())
	{
		AfxMessageBox(_T("Invalid Timeout"));
		strClaimTime = "1000";
		SetDlgItemText(IDC_EDIT_CLAIM_TIMEOUT, _T("1000"));
		// Set cursor to the end
		pEditCtrl->SetSel(strClaimTime.GetLength(), strClaimTime.GetLength());
	}

}




void CScannerSDK_SampleApp_OPOS_Scanner_Dlg::OnBnClickedClearDecodedData()
{
	m_strScanData = _T("");
	m_strScanDataLabel = _T("");
	m_editScanData.SetWindowText(_T(""));

	UpdateData(FALSE);
}
