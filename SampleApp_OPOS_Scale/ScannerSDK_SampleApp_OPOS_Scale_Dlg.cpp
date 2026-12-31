/*******************************************************************************************
*
* ©2016 Symbol Technologies LLC. All rights reserved.
*
********************************************************************************************/
// Motorola_ScannerSDK_SampleApp_OPOS_Scale_Dlg.cpp : Implementation file for the OPOS Scale Sample Application dialog.
//													  Provides UI controls and event handling for scale operations including
//													  device management, weight reading, DirectIO operations, and statistics.	

#include "stdafx.h"
#include "ScannerSDK_SampleApp_OPOS_Scale.h"
#include "ScannerSDK_SampleApp_OPOS_Scale_Dlg.h"
#include "Windows.h"
#ifdef _DEBUG
#define new DEBUG_NEW
#endif
#include <chrono>
#include <sstream>
#include <iomanip>
#include <algorithm>
#pragma comment(lib, "Version.lib")

//==================================================================================================================
// CMotorola_ScannerSDK_SampleApp_OPOS_Scale_Dlg dialog

/**
 * @brief Constructor for the OPOS Scale Sample Application dialog.
 * @param pParent Pointer to the parent window (default is NULL).
 */
CMotorola_ScannerSDK_SampleApp_OPOS_Scale_Dlg::CMotorola_ScannerSDK_SampleApp_OPOS_Scale_Dlg(CWnd* pParent /*=NULL*/)
	: CDialog(CMotorola_ScannerSDK_SampleApp_OPOS_Scale_Dlg::IDD, pParent)
	, lRc(0)
	, m_ResultCodeExtended(0)
	, m_pdioSelectedItem(nullptr)
	, m_strReturnValue(_T(""))
	, m_strResultCode(_T(""))
	, scaleProfile(_T(""))
{
	// Load the application icon
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CMotorola_ScannerSDK_SampleApp_OPOS_Scale_Dlg::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_SCALE1, OposScale);
	DDX_Control(pDX, IDC_COMBO_SCALE_PROPERTIES, m_cmbProperties);
	//DDX_Control(pDX, IDC_EDIT_LOGICAL_DEVICE, m_editLogicalDeviceName);
	DDX_Control(pDX, IDC_EDIT_READ_WEIGHT, m_editWeghtData);
	DDX_Control(pDX, IDC_EDIT_RESULT_CODE, m_editResultCode);
	DDX_Control(pDX, IDC_EDIT_PROP_VALUE, m_editPropValue);
	DDX_Control(pDX, IDC_EDIT_KG_POUNDS, m_editKgPounds);
	DDX_Control(pDX, IDC_EDIT_RET_VAL, m_editReturnValue);
	DDX_Control(pDX, IDC_EDIT_SATUS, m_editStatus);
	DDX_Control(pDX, IDC_CHECK_FREEZ_EVENTS, m_check_FreezEvents);
	DDX_Control(pDX, IDC_CHECK_DATAEVENT_ENABLE, m_check_DataEventEnable);
	DDX_Control(pDX, IDC_CHECK_ASYNC_MODE, m_check_AsyncMode);
	DDX_Control(pDX, IDC_EDIT_InXml, m_editInXml);
	DDX_Control(pDX, IDC_EDIT_OutXml, m_editOutXML);
	DDX_Control(pDX, IDC_EDIT_LiveWeight, m_edit_LiveWeight);
	DDX_Control(pDX, IDC_CHECK_StatusNotify, m_check_StatusNotify);
	DDX_Control(pDX, IDC_EDIT_CSStatus, m_editCSstatus);
	DDX_Control(pDX, IDC_COMBO_SO_NAMES, m_combo_SONames);
	DDX_Control(pDX, IDC_STATISTICS_FILTER, m_statisticsFilter);
	DDX_Control(pDX, IDC_EDIT_LOGVIEW, m_editLogView);
	DDX_Control(pDX, IDC_EDIT_CHECK_HEALTH_TEXT, m_editHealthCheckText);
	DDX_Control(pDX, IDC_BUTTON_COPY_OUTXML, m_copyButton);
	
}

BEGIN_MESSAGE_MAP(CMotorola_ScannerSDK_SampleApp_OPOS_Scale_Dlg, CDialog)
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	//}}AFX_MSG_MAP
	ON_BN_CLICKED(IDC_BUTTON_OPEN, &CMotorola_ScannerSDK_SampleApp_OPOS_Scale_Dlg::OnBnClickedButtonOpen)
	ON_BN_CLICKED(IDC_BUTTON_CLAIM, &CMotorola_ScannerSDK_SampleApp_OPOS_Scale_Dlg::OnBnClickedButtonClaim)
	ON_BN_CLICKED(IDC_BUTTON_DEVICE_ENABLE, &CMotorola_ScannerSDK_SampleApp_OPOS_Scale_Dlg::OnBnClickedButtonDeviceEnable)
	ON_BN_CLICKED(IDC_BUTTON_READ_WEIGHT, &CMotorola_ScannerSDK_SampleApp_OPOS_Scale_Dlg::OnBnClickedButtonReadWeight)
	ON_CBN_SELCHANGE(IDC_COMBO_SCALE_PROPERTIES, &CMotorola_ScannerSDK_SampleApp_OPOS_Scale_Dlg::OnCbnSelchangeComboScaleProperties)
	ON_BN_CLICKED(IDC_BUTTON_DEVICE_DISABLE, &CMotorola_ScannerSDK_SampleApp_OPOS_Scale_Dlg::OnBnClickedButtonDeviceDisable)
	ON_BN_CLICKED(IDC_BUTTON_RELEASE, &CMotorola_ScannerSDK_SampleApp_OPOS_Scale_Dlg::OnBnClickedButtonRelease)
	ON_BN_CLICKED(IDC_BUTTON_CLOSE, &CMotorola_ScannerSDK_SampleApp_OPOS_Scale_Dlg::OnBnClickedButtonClose)
	ON_BN_CLICKED(IDC_BUTTON_ZERO_SCALE, &CMotorola_ScannerSDK_SampleApp_OPOS_Scale_Dlg::OnBnClickedButtonZeroScale)
	ON_BN_CLICKED(IDC_BUTTON_UPDATE, &CMotorola_ScannerSDK_SampleApp_OPOS_Scale_Dlg::OnBnClickedButtonUpdate)
	ON_BN_CLICKED(IDC_BUTTON_CLEAR_INPUT, &CMotorola_ScannerSDK_SampleApp_OPOS_Scale_Dlg::OnBnClickedButtonClearInput)
	ON_BN_CLICKED(IDC_CHECK_FREEZ_EVENTS, &CMotorola_ScannerSDK_SampleApp_OPOS_Scale_Dlg::OnBnClickedCheckFreezEvents)
	ON_BN_CLICKED(IDC_CHECK_DATAEVENT_ENABLE, &CMotorola_ScannerSDK_SampleApp_OPOS_Scale_Dlg::OnBnClickedCheckDataeventEnable)
	ON_BN_CLICKED(IDC_CHECK_ASYNC_MODE, &CMotorola_ScannerSDK_SampleApp_OPOS_Scale_Dlg::OnBnClickedCheckAsyncMode)
	ON_BN_CLICKED(IDC_BUTTON_EXECUTE_DIO, &CMotorola_ScannerSDK_SampleApp_OPOS_Scale_Dlg::OnBnClickedButtonExecute)
	ON_CBN_SELCHANGE(IDC_COMBO_DIO_OpCodes, &CMotorola_ScannerSDK_SampleApp_OPOS_Scale_Dlg::OnCbnSelchangeCombDioOpcodes)
	ON_BN_CLICKED(IDC_BUTTON_CLEAR_OUTXML, &CMotorola_ScannerSDK_SampleApp_OPOS_Scale_Dlg::OnBnClickedButtonClearOutXml)
	ON_BN_CLICKED(IDC_CHECK_StatusNotify, &CMotorola_ScannerSDK_SampleApp_OPOS_Scale_Dlg::OnBnClickedCheckStatusnotify)
	ON_BN_CLICKED(IDC_BUTTON_CHECK_HEALTH_INTERNAL, &CMotorola_ScannerSDK_SampleApp_OPOS_Scale_Dlg::OnBnClickedButtonCheckHealthInternal)
	ON_BN_CLICKED(IDC_BUTTON_CHECK_HEALTH_EXTERNAL, &CMotorola_ScannerSDK_SampleApp_OPOS_Scale_Dlg::OnBnClickedButtonCheckHealthExternal)
	ON_BN_CLICKED(IDC_BUTTON_CHECK_HEALTH_INTERACTIVE, &CMotorola_ScannerSDK_SampleApp_OPOS_Scale_Dlg::OnBnClickedButtonCheckHealthInteractive)
	ON_BN_CLICKED(IDC_Retrieve_Stats, &CMotorola_ScannerSDK_SampleApp_OPOS_Scale_Dlg::OnBnClickedRetrieveStats)
	ON_BN_CLICKED(IDC_Reset_Stats, &CMotorola_ScannerSDK_SampleApp_OPOS_Scale_Dlg::OnBnClickedResetStats)
	ON_COMMAND(IDCANCEL, OnCancelOverride)
	ON_COMMAND(IDOK, OnOKOverride) 
	ON_BN_CLICKED(IDC_BUTTON_CLEAR_LOG, &CMotorola_ScannerSDK_SampleApp_OPOS_Scale_Dlg::OnBnClickedButtonClearLog)
	ON_BN_CLICKED(IDC_BUTTON_COPY_OUTXML, &CMotorola_ScannerSDK_SampleApp_OPOS_Scale_Dlg::OnBnClickedButtonCopyOutXml)
	ON_BN_CLICKED(IDC_BUTTON_CHECK_HEALTH_TEXT, &CMotorola_ScannerSDK_SampleApp_OPOS_Scale_Dlg::OnBnClickedButtonCheckHealthText)
	ON_EN_CHANGE(IDC_EDIT_CLAIM_TIMEOUT, &CMotorola_ScannerSDK_SampleApp_OPOS_Scale_Dlg::OnEnChangeEditClaimTimeout)
	ON_BN_CLICKED(IDC_BUTTON_CLEAR_WEIGHT, &CMotorola_ScannerSDK_SampleApp_OPOS_Scale_Dlg::OnBnClickedButtonClearWeight)
END_MESSAGE_MAP()

/**
 * @brief Retrieves the version string from a file's version information.
 * @param filePath Full path to the file.
 * @return Version string in format "major.minor.build.revision" or empty string on failure.
 */
CString GetFileVersionString(LPCTSTR filePath)
{
	CString versionStr;
	DWORD verHandle = 0;
	DWORD verSize = GetFileVersionInfoSize(filePath, &verHandle);
	if (verSize == 0)
	{
		return _T("");
	}

	std::vector<BYTE> verData(verSize);
	if (!GetFileVersionInfo(filePath, verHandle, verSize, verData.data()))
	{
		return _T("");
	}

	VS_FIXEDFILEINFO* pFileInfo = nullptr;
	UINT size = 0;
	if (!VerQueryValue(verData.data(), _T("\\"), (LPVOID*)&pFileInfo, &size) || !pFileInfo)
	{
		return _T("");
	}

	versionStr.Format(_T("%d.%d.%d.%d"),
		HIWORD(pFileInfo->dwFileVersionMS),
		LOWORD(pFileInfo->dwFileVersionMS),
		HIWORD(pFileInfo->dwFileVersionLS),
		LOWORD(pFileInfo->dwFileVersionLS));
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
	
	// Verify the file exists
	if (!exePath.IsEmpty() && !PathFileExists(exePath))
	{
		exePath.Empty();
	}

	return exePath;
}

/**
 * @brief Returns the string representation of the current weight unit.
 * @return Weight unit abbreviation (g, kg, oz, lb) or empty string if unknown.
 */
CString CMotorola_ScannerSDK_SampleApp_OPOS_Scale_Dlg::GetWeightUnitString()
{
	long unit = OposScale.get_WeightUnit();

	switch (unit)
	{
	case SCAL_WU_GRAM:     return _T("g");
	case SCAL_WU_KILOGRAM: return _T("kg");
	case SCAL_WU_OUNCE:    return _T("oz");
	case SCAL_WU_POUND:    return _T("lb");
	default:               return _T("");
	}
}

// CMotorola_ScannerSDK_SampleApp_OPOS_Scale_Dlg message handlers

BOOL CMotorola_ScannerSDK_SampleApp_OPOS_Scale_Dlg::OnInitDialog()
{
	CDialog::OnInitDialog();

	// Set the icon for this dialog.  The framework does this automatically
	//  when the application's main window is not a dialog
	SetIcon(m_hIcon, TRUE);			// Set big icon
	SetIcon(m_hIcon, FALSE);		// Set small icon

	// TODO: Add extra initialization here
	#if defined(_WIN64)
		#define MY_CAPTION L"Scanner SDK Sample Application OPOS Scale (64bit)"
	#else
		#define MY_CAPTION L"Scanner SDK Sample Application OPOS Scale (32bit)"
	#endif
	SetWindowText(MY_CAPTION);

#pragma region App Info (IDC_STATIC_APP_INFO)

	// Get the version of the registered DLL
	CString dllPath = GetDLLPathFromRegistry(L"ScaleOPOS.ScalSO");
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
		appVersionText.Format(L"Scale Sample App v%s", appVersion);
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

	LoadProperties();
	GetDlgItem(IDC_BUTTON_UPDATE)->EnableWindow(false);
	m_copyButton.EnableWindow(false);
	UpdateResultCode();
	SetupDirectIO();

	CFont* pNewFont = new CFont();
	pNewFont->CreateFont( 20, 0, 0, 0, FW_HEAVY, false, false,0, ANSI_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, FIXED_PITCH|FF_MODERN, _T("Courier New") );
	m_editWeghtData.SetFont(pNewFont);
	m_edit_LiveWeight.SetFont(pNewFont);

	m_ctrl_tooltip_ext.Create(this);
	m_ctrl_tooltip_ext.DisplayTooltipText(L"Enable Live Weight (before Device Enable). This enables Status Notify Events.", &m_check_StatusNotify);

	SetDlgItemText(IDC_EDIT_CLAIM_TIMEOUT, _T("1000"));
	SetDlgItemText(IDC_EDIT_TIMEOUT_READWEIGHT, _T("2000"));

	m_editLogView.LimitText(-1);

	return TRUE;  // return TRUE  unless you set the focus to a control
}

void CMotorola_ScannerSDK_SampleApp_OPOS_Scale_Dlg::ClearGUI()
{
	// Clear weight displays
	m_editWeghtData.SetWindowText(_T(""));
	m_edit_LiveWeight.SetWindowText(_T(""));

	// Clear result and status fields
	m_editResultCode.SetWindowText(_T(""));
	m_editReturnValue.SetWindowText(_T(""));
	m_editStatus.SetWindowText(_T(""));

	// Clear property value
	m_editPropValue.SetWindowText(_T(""));

	// Clear DirectIO fields
	m_editInXml.SetWindowText(_T(""));
	m_editOutXML.SetWindowText(_T(""));
	m_editCSstatus.SetWindowText(_T(""));

	// Clear health check text
	m_editHealthCheckText.SetWindowText(_T(""));

	// Clear statistics filter
	m_statisticsFilter.SetWindowText(_T(""));

	// Clear unit display
	m_editKgPounds.SetWindowText(_T(""));

	// Reset timeout fields to default values
	SetDlgItemText(IDC_EDIT_CLAIM_TIMEOUT, _T("1000"));
	SetDlgItemText(IDC_EDIT_TIMEOUT_READWEIGHT, _T("2000"));

	// Uncheck all checkboxes
	m_check_FreezEvents.SetCheck(BST_UNCHECKED);
	m_check_DataEventEnable.SetCheck(BST_UNCHECKED);
	m_check_AsyncMode.SetCheck(BST_UNCHECKED);
	m_check_StatusNotify.SetCheck(BST_UNCHECKED);

	// Reset combo boxes
	if (m_cmbProperties.GetCount() > 0)
	{
		m_cmbProperties.SetCurSel(0);
	}

	if (m_combo_SONames.GetCount() > 0)
	{
		m_combo_SONames.SetCurSel(0);
	}

	CComboBox* cmbDIOCommands = (CComboBox*)GetDlgItem(IDC_COMBO_DIO_OpCodes);
	if (cmbDIOCommands && cmbDIOCommands->GetCount() > 0)
	{
		cmbDIOCommands->SetCurSel(0);
		OnCbnSelchangeCombDioOpcodes(); 
	}

	// Disable Set Property button and Copy button
	GetDlgItem(IDC_BUTTON_UPDATE)->EnableWindow(FALSE);
	m_copyButton.EnableWindow(FALSE);

	// Enable the logical device combo box
	m_combo_SONames.EnableWindow(TRUE);

	// Update all controls
	UpdateData(FALSE);
}

// If you add a minimize button to your dialog, you will need the code below
//  to draw the icon.  For MFC applications using the document/view model,
//  this is automatically done for you by the framework.

void CMotorola_ScannerSDK_SampleApp_OPOS_Scale_Dlg::OnPaint()
{
	if (IsIconic())
	{
		CPaintDC dc(this); // device context for painting

		SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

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

// The system calls this function to obtain the cursor to display while the user drags
//  the minimized window.
HCURSOR CMotorola_ScannerSDK_SampleApp_OPOS_Scale_Dlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}

//==============================================================================================================
// DataBinder Class: Provides type-safe binding between UI controls and OPOS scale
//					 properties using member function pointers for getters and setters.

class DataBinder
{
public:
	//-------------------------------------------------------------------------
	// Type Definitions for OPOS Property Accessor Function Pointers

	typedef BOOL(CScale1::* fpTypeOPOSGetterBool)(void);
	typedef void (CScale1::* fpTypeOPOSSetterBool)(BOOL);
	typedef long (CScale1::* fpTypeOPOSGetterLong)(void);
	typedef void (CScale1::* fpTypeOPOSSetterLong)(long);
	typedef CString (CScale1::* fpTypeOPOSGetterString)(void);
	typedef CY(CScale1::* fpTypeOPOSGetterCurrency)(void);
	typedef void (CScale1::* fpTypeOPOSSetterCurrency)(CY);

	//-------------------------------------------------------------------------
	// Supported Data Types for Property Binding

	enum OPOSDataTypes
	{
		dtBool,
		dtLong,
		dtString,
		dtCurrency,
	};

	//-------------------------------------------------------------------------
	// Member Variables

	CScale1* pCScale_;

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
	 * @param pScaleObj Pointer to the OPOS scale control object.
	 * @param fpGetterBool Function pointer for the getter method.
	 * @param fpSetterBool Function pointer for the setter method (optional).
	 */
	DataBinder(CScale1* pScaleObj, fpTypeOPOSGetterBool fpGetterBool, fpTypeOPOSSetterBool fpSetterBool = NULL): pCScale_(pScaleObj), fpGetterBool_(fpGetterBool), fpSetterBool_(fpSetterBool)
	{
		bIsReadOnly = true;
		dt = dtBool;
		if(fpSetterBool)
		{
			bIsReadOnly = false;
		}
	}

	/**
	* @brief Constructor for LONG type properties.
	* @param pScaleObj Pointer to the OPOS scale control object.
	* @param fpGetterLong Function pointer for the getter method.
	* @param fpSetterLong Function pointer for the setter method (optional).
	*/
	DataBinder(CScale1* pScaleObj, fpTypeOPOSGetterLong fpGetterLong, fpTypeOPOSSetterLong fpSetterLong = NULL): pCScale_(pScaleObj), fpGetterLong_(fpGetterLong), fpSetterlong_(fpSetterLong)
	{
		bIsReadOnly = true;
		dt = dtLong;
		if(fpSetterLong)
		{
			bIsReadOnly = false;
		}
	}

	/**
	 * @brief Constructor for Currency type properties.
	 * @param pScaleObj Pointer to the OPOS scale control object.
	 * @param fpGetterCurrency Function pointer for the getter method.
	 * @param fpSetterCurrency Function pointer for the setter method (optional).
	 */
	DataBinder(CScale1* pScaleObj, fpTypeOPOSGetterCurrency fpGetterCurrency, fpTypeOPOSSetterCurrency fpSetterCurrency = NULL): pCScale_(pScaleObj), fpGetterCurrency_(fpGetterCurrency), fpSetterCurrency_(fpSetterCurrency)
	{
		bIsReadOnly = true;
		dt = dtCurrency;
		if(fpSetterCurrency)
		{
			bIsReadOnly = false;
		}
	}	

	/**
	 * @brief Constructor for String type properties (read-only).
	 * @param pScaleObj Pointer to the OPOS scale control object.
	 * @param fpGetterString Function pointer for the getter method.
	 */
	DataBinder(CScale1* pScaleObj, fpTypeOPOSGetterString fpGetterString): pCScale_(pScaleObj), fpGetterString_(fpGetterString)
	{
		dt = dtString;
		bIsReadOnly = true;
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
//-------------------------------------------------------------------------
void CMotorola_ScannerSDK_SampleApp_OPOS_Scale_Dlg::LoadProperties()
{
	HKEY hTestKey;
	if( RegOpenKeyEx( HKEY_LOCAL_MACHINE, TEXT("SOFTWARE\\OLEforRetail\\ServiceOPOS\\Scale"), 0, KEY_READ, &hTestKey) == ERROR_SUCCESS)
	{
		QueryKey(hTestKey);
	}
	RegCloseKey(hTestKey);
	//m_combo_SONames.SetWindowText(L"MOTOROLA_SCALE");
	m_combo_SONames.SetCurSel(0);
	//m_editLogicalDeviceName.UpdateData();
	
	m_cmbProperties.SetItemData(m_cmbProperties.AddString(L"PIDX_BinaryConversion"),(DWORD_PTR)new DataBinder(&OposScale, &CScale1::get_BinaryConversion, &CScale1::put_BinaryConversion));       
	m_cmbProperties.SetItemData(m_cmbProperties.AddString(L"PIDX_Claimed"),(DWORD_PTR)new DataBinder(&OposScale, &CScale1::get_Claimed));       
	m_cmbProperties.SetItemData(m_cmbProperties.AddString(L"PIDX_DataEventEnabled"),(DWORD_PTR)new DataBinder(&OposScale, &CScale1::get_DataEventEnabled, &CScale1::put_DataEventEnabled));       
	m_cmbProperties.SetItemData(m_cmbProperties.AddString(L"PIDX_DeviceEnabled"),(DWORD_PTR)new DataBinder(&OposScale, &CScale1::get_DeviceEnabled, &CScale1::put_DeviceEnabled));       
	m_cmbProperties.SetItemData(m_cmbProperties.AddString(L"PIDX_FreezeEvents"),(DWORD_PTR)new DataBinder(&OposScale, &CScale1::get_FreezeEvents, &CScale1::put_FreezeEvents));       
	m_cmbProperties.SetItemData(m_cmbProperties.AddString(L"PIDX_ServiceObjectDescription"),(DWORD_PTR)new DataBinder(&OposScale, &CScale1::get_ServiceObjectDescription));       
	m_cmbProperties.SetItemData(m_cmbProperties.AddString(L"PIDX_ServiceObjectVersion"),(DWORD_PTR)new DataBinder(&OposScale, &CScale1::get_ServiceObjectVersion));       
	m_cmbProperties.SetItemData(m_cmbProperties.AddString(L"PIDX_State"),(DWORD_PTR)new DataBinder(&OposScale, &CScale1::get_State));       

	m_cmbProperties.SetItemData(m_cmbProperties.AddString(L"PIDX_AutoDisable"),(DWORD_PTR)new DataBinder(&OposScale, &CScale1::get_AutoDisable, &CScale1::put_AutoDisable));       
	m_cmbProperties.SetItemData(m_cmbProperties.AddString(L"PIDX_DataCount"),(DWORD_PTR)new DataBinder(&OposScale, &CScale1::get_DataCount));       

	m_cmbProperties.SetItemData(m_cmbProperties.AddString(L"PIDX_PowerNotify"),(DWORD_PTR)new DataBinder(&OposScale, &CScale1::get_PowerNotify, &CScale1::put_PowerNotify));       
	m_cmbProperties.SetItemData(m_cmbProperties.AddString(L"PIDX_PowerState"),(DWORD_PTR)new DataBinder(&OposScale, &CScale1::get_PowerState));       

	m_cmbProperties.SetItemData(m_cmbProperties.AddString(L"PIDX_CapPowerReporting"),(DWORD_PTR)new DataBinder(&OposScale, &CScale1::get_CapPowerReporting));       

	m_cmbProperties.SetItemData(m_cmbProperties.AddString(L"PIDX_CheckHealthText"),(DWORD_PTR)new DataBinder(&OposScale, &CScale1::get_CheckHealthText));       
	m_cmbProperties.SetItemData(m_cmbProperties.AddString(L"PIDX_DeviceDescription"),(DWORD_PTR)new DataBinder(&OposScale, &CScale1::get_DeviceDescription));       
	m_cmbProperties.SetItemData(m_cmbProperties.AddString(L"PIDX_DeviceName"),(DWORD_PTR)new DataBinder(&OposScale, &CScale1::get_DeviceName));       

	m_cmbProperties.SetItemData(m_cmbProperties.AddString(L"PIDX_ControlObjectDescription"),(DWORD_PTR)new DataBinder(&OposScale, &CScale1::get_ControlObjectDescription));       
	m_cmbProperties.SetItemData(m_cmbProperties.AddString(L"PIDX_ControlObjectVersion"),(DWORD_PTR)new DataBinder(&OposScale, &CScale1::get_ControlObjectVersion));       

	m_cmbProperties.SetItemData(m_cmbProperties.AddString(L"PIDX_CapStatisticsReporting"),(DWORD_PTR)new DataBinder(&OposScale, &CScale1::get_CapStatisticsReporting));       
	m_cmbProperties.SetItemData(m_cmbProperties.AddString(L"PIDX_CapUpdateStatistics"),(DWORD_PTR)new DataBinder(&OposScale, &CScale1::get_CapUpdateStatistics));       
	m_cmbProperties.SetItemData(m_cmbProperties.AddString(L"PIDX_CapCompareFirmwareVersion"),(DWORD_PTR)new DataBinder(&OposScale, &CScale1::get_CapCompareFirmwareVersion));       
	m_cmbProperties.SetItemData(m_cmbProperties.AddString(L"PIDX_CapUpdateFirmware"),(DWORD_PTR)new DataBinder(&OposScale, &CScale1::get_CapUpdateFirmware));       
	m_cmbProperties.SetItemData(m_cmbProperties.AddString(L"PIDX_ResultCodeExtended"),(DWORD_PTR)new DataBinder(&OposScale, &CScale1::get_ResultCodeExtended));
	m_cmbProperties.SetItemData(m_cmbProperties.AddString(L"PIDX_ResultCode"),(DWORD_PTR)new DataBinder(&OposScale, &CScale1::get_ResultCode));
	m_cmbProperties.SetItemData(m_cmbProperties.AddString(L"PIDX_OpenResult"),(DWORD_PTR)new DataBinder(&OposScale, &CScale1::get_OpenResult));
	

	m_cmbProperties.SetItemData(m_cmbProperties.AddString(L"PIDXScal_MaximumWeight"),(DWORD_PTR)new DataBinder(&OposScale, &CScale1::get_MaximumWeight));       
	m_cmbProperties.SetItemData(m_cmbProperties.AddString(L"PIDXScal_AsyncMode"),(DWORD_PTR)new DataBinder(&OposScale, &CScale1::get_AsyncMode, &CScale1::put_AsyncMode));       
	m_cmbProperties.SetItemData(m_cmbProperties.AddString(L"PIDXScal_MaxDisplayTextChars"),(DWORD_PTR)new DataBinder(&OposScale, &CScale1::get_MaxDisplayTextChars));       
	m_cmbProperties.SetItemData(m_cmbProperties.AddString(L"PIDXScal_ScaleLiveWeight"),(DWORD_PTR)new DataBinder(&OposScale, &CScale1::get_ScaleLiveWeight));       
	m_cmbProperties.SetItemData(m_cmbProperties.AddString(L"PIDXScal_StatusNotify"),(DWORD_PTR)new DataBinder(&OposScale, &CScale1::get_StatusNotify, &CScale1::put_StatusNotify));       
	m_cmbProperties.SetItemData(m_cmbProperties.AddString(L"PIDXScal_TarWeight"),(DWORD_PTR)new DataBinder(&OposScale, &CScale1::get_TareWeight, &CScale1::put_TareWeight));       
	m_cmbProperties.SetItemData(m_cmbProperties.AddString(L"PIDXScal_UnitPrice"),(DWORD_PTR)new DataBinder(&OposScale, &CScale1::get_UnitPrice, &CScale1::put_UnitPrice));       
	m_cmbProperties.SetItemData(m_cmbProperties.AddString(L"PIDXScal_SalesPrice"),(DWORD_PTR)new DataBinder(&OposScale, &CScale1::get_SalesPrice));       
	m_cmbProperties.SetItemData(m_cmbProperties.AddString(L"PIDXScal_WeightUnit"),(DWORD_PTR)new DataBinder(&OposScale, &CScale1::get_WeightUnit));       
	m_cmbProperties.SetItemData(m_cmbProperties.AddString(L"PIDXScal_ZeroValid"),(DWORD_PTR)new DataBinder(&OposScale, &CScale1::get_ZeroValid, &CScale1::put_ZeroValid));       
	m_cmbProperties.SetItemData(m_cmbProperties.AddString(L"PIDXScal_CapDisplay"),(DWORD_PTR)new DataBinder(&OposScale, &CScale1::get_CapDisplay));       
	m_cmbProperties.SetItemData(m_cmbProperties.AddString(L"PIDXScal_CapDisplayText"),(DWORD_PTR)new DataBinder(&OposScale, &CScale1::get_CapDisplayText));       
	m_cmbProperties.SetItemData(m_cmbProperties.AddString(L"PIDXScal_CapPriceCalculating"),(DWORD_PTR)new DataBinder(&OposScale, &CScale1::get_CapPriceCalculating));       
	m_cmbProperties.SetItemData(m_cmbProperties.AddString(L"PIDXScal_CapTareWeight"),(DWORD_PTR)new DataBinder(&OposScale, &CScale1::get_CapTareWeight));       
	m_cmbProperties.SetItemData(m_cmbProperties.AddString(L"PIDXScal_CapZeroScale"),(DWORD_PTR)new DataBinder(&OposScale, &CScale1::get_CapZeroScale));       
	m_cmbProperties.SetItemData(m_cmbProperties.AddString(L"PIDXScal_CapStatusUpdate"),(DWORD_PTR)new DataBinder(&OposScale, &CScale1::get_CapStatusUpdate));       
	
}

/**
 * @brief Opens a connection to the scale service object.
 *        Uses the logical device name selected in the combo box.
 */
void CMotorola_ScannerSDK_SampleApp_OPOS_Scale_Dlg::OnBnClickedButtonOpen()
{
	WCHAR wcLogicalName[100];
	//m_editLogicalDeviceName.GetWindowText(wcLogicalName,100);
	m_combo_SONames.GetWindowText(wcLogicalName,100);
	scaleProfile = wcLogicalName;

	m_strReturnValue = GetErrorString(OposScale.Open(wcLogicalName));
	m_editReturnValue.SetWindowText(m_strReturnValue);
	
	long result1 = UpdateResultCode();

	if(0 == result1)
	{
		//m_editLogicalDeviceName.SetReadOnly();
		m_combo_SONames.EnableWindow(FALSE);
	}

	// Log the operation result
	if (lRc == OPOS_SUCCESS)
	{
		PrintLog(_T("Device opened successfully"));
	}
	else
	{
		CString errormessage;
		errormessage.Format(_T("Failed to open the device. Error: %d   Return Value: %s   Result Code: %s"),
			lRc, (LPCTSTR)m_strReturnValue, (LPCTSTR)m_strResultCode);
		PrintLog(errormessage);
	}
}

/**
 * @brief Validates if a string contains only numeric digits.
 * @param str The string to validate.
 * @return true if the string contains only digits, false otherwise.
 */
bool isValidNumber(const CString& str)
{
	return std::all_of(str.GetString(), str.GetString() + str.GetLength(), _istdigit);
}

/**
 * @brief Claims exclusive access to the scale device.
 *        Uses the timeout value specified in the claim timeout edit control.
 */
void CMotorola_ScannerSDK_SampleApp_OPOS_Scale_Dlg::OnBnClickedButtonClaim()
{
	CString strTimeout;
	CWnd* pEditCtrl = GetDlgItem(IDC_EDIT_CLAIM_TIMEOUT);

	if (pEditCtrl == nullptr)
	{
		return;
	}

	pEditCtrl->GetWindowText(strTimeout);

	if (strTimeout.IsEmpty())
	{
		AfxMessageBox(_T("Invalid Timeout"));
		return;
	}

	if (strTimeout != _T("-1") && !isValidNumber(strTimeout))
	{
		AfxMessageBox(_T("Invalid Timeout"));
		return;
	}

	long timeoutValue = _ttol(strTimeout);
	m_strReturnValue = GetErrorString(OposScale.ClaimDevice(timeoutValue));
	m_editReturnValue.SetWindowText(m_strReturnValue);
	UpdateResultCode();

	// Log the operation result
	if (lRc == OPOS_SUCCESS)
	{
		PrintLog(_T("Device claimed successfully"));
	}
	else
	{
		CString errormessage;
		errormessage.Format(_T("Failed to claim the device. Error: %d   Return Value: %s   Result Code: %s"),
			lRc, (LPCTSTR)m_strReturnValue, (LPCTSTR)m_strResultCode);
		PrintLog(errormessage);
	}
}

/**
 * @brief Enables the scale device for operation.
 */
void CMotorola_ScannerSDK_SampleApp_OPOS_Scale_Dlg::OnBnClickedButtonDeviceEnable()
{
	OposScale.put_DeviceEnabled(TRUE);
	m_editReturnValue.SetWindowText(_T(""));
	UpdateResultCode();

	if (lRc == OPOS_SUCCESS)
	{
		PrintLog(_T("Device enabled successfully"));
	}
	else
	{
		CString errormessage;
		errormessage.Format(_T("Failed to enable the device. Error: %d   Result Code: %s"),
			lRc, (LPCTSTR)m_strResultCode);
		PrintLog(errormessage);
	}
}

/**
 * @brief Reads the weight from the scale device.
 *        Supports both synchronous and asynchronous modes.
 */
void CMotorola_ScannerSDK_SampleApp_OPOS_Scale_Dlg::OnBnClickedButtonReadWeight()
{	
	CString strTimeout;
	CWnd* pEditCtrl = GetDlgItem(IDC_EDIT_TIMEOUT_READWEIGHT);

	if (pEditCtrl == nullptr)
	{
		return;
	}

	pEditCtrl->GetWindowText(strTimeout);

	if (strTimeout.IsEmpty() || (strTimeout != _T("-1") && !isValidNumber(strTimeout)))
	{
		pEditCtrl->SetWindowText(_T("2000"));
		AfxMessageBox(_T("Invalid Timeout"));
		return;
	}

	long ltimeoutValue = _ttol(strTimeout);

	// Update weight unit display
	m_editKgPounds.SetWindowText(GetWeightUnitString());
	m_editKgPounds.UpdateData();

	// Read weight from scale
	long lweightData = 0;
	m_strReturnValue = GetErrorString(OposScale.ReadWeight(&lweightData, ltimeoutValue));
	m_editReturnValue.SetWindowText(m_strReturnValue);

	// Convert weight to display format (divide by 1000 for proper decimal placement)
	float fweight_1 = static_cast<float>(lweightData) / 1000.0f;

	// Update weight display for synchronous mode only
	if (!OposScale.get_AsyncMode())
	{
		WCHAR wcWeght[10];
		swprintf_s(wcWeght, 10, L"%4.3f", fweight_1);
		m_editWeghtData.SetWindowText(wcWeght);
		m_editWeghtData.UpdateData();
	}

	UpdateResultCode();

	// Log the operation result
	if (lRc == OPOS_SUCCESS)
	{
		PrintLog(_T("Read weight successful"));
	}
	else
	{
		CString errormessage;
		errormessage.Format(_T("Read Weight unsuccessful. Error: %d   Return Value: %s   Result Code: %s"),
			lRc, (LPCTSTR)m_strReturnValue, (LPCTSTR)m_strResultCode);
		PrintLog(errormessage);
	}
}

void CMotorola_ScannerSDK_SampleApp_OPOS_Scale_Dlg::OnCbnSelchangeComboScaleProperties()
{
	int i = m_cmbProperties.GetCurSel();
	DataBinder* pDB = (DataBinder*)m_cmbProperties.GetItemData(i);
	
	CString csPropVal;
	switch(pDB->dt)
	{
		case pDB->dtBool:
			csPropVal.Format(L"%d",pDB->ExecGetterBool());
			break;
		case pDB->dtCurrency:
			csPropVal.Format(L"%d",pDB->ExecGetterCurrency());
			break;
		case pDB->dtLong:
			csPropVal.Format(L"%d",pDB->ExecGetterLong());
			break;
		case pDB->dtString:
			csPropVal.Format(L"%s",pDB->ExecGetterString());
			break;
	}

	m_editPropValue.SetReadOnly(pDB->bIsReadOnly);
	GetDlgItem(IDC_BUTTON_UPDATE)->EnableWindow(!pDB->bIsReadOnly);
	m_editReturnValue.SetWindowText(L"");
	if(OPOS_SUCCESS != UpdateResultCode())
	{
		//csPropVal = L"";
	}
	m_editPropValue.SetWindowText(csPropVal);
	m_editPropValue.UpdateData();
}

/**
 * @brief Disables the scale device.
 */
void CMotorola_ScannerSDK_SampleApp_OPOS_Scale_Dlg::OnBnClickedButtonDeviceDisable()
{
	OposScale.put_DeviceEnabled(FALSE);
	m_editReturnValue.SetWindowText(_T(""));
	m_edit_LiveWeight.SetWindowText(_T(""));
	UpdateResultCode();

	if (lRc == OPOS_SUCCESS)
	{
		PrintLog(_T("Device disabled successfully"));
	}
	else
	{
		CString errormessage;
		errormessage.Format(_T("Failed to disable the device. Error: %d   Result Code: %s"),
			lRc, (LPCTSTR)m_strResultCode);
		PrintLog(errormessage);
	}
}

/**
 * @brief Releases exclusive access to the scale device.
 */
void CMotorola_ScannerSDK_SampleApp_OPOS_Scale_Dlg::OnBnClickedButtonRelease()
{
	m_strReturnValue = GetErrorString(OposScale.ReleaseDevice());
	m_editReturnValue.SetWindowText(m_strReturnValue);
	m_edit_LiveWeight.SetWindowText(_T(""));
	UpdateResultCode();

	if (lRc == OPOS_SUCCESS)
	{
		PrintLog(_T("Device released successfully"));
	}
	else
	{
		CString errormessage;
		errormessage.Format(_T("Failed to release the device. Error: %d   Return Value: %s   Result Code: %s"),
			lRc, (LPCTSTR)m_strReturnValue, (LPCTSTR)m_strResultCode);
		PrintLog(errormessage);
	}
}

/**
 * @brief Closes the connection to the scale service object.
 */
void CMotorola_ScannerSDK_SampleApp_OPOS_Scale_Dlg::OnBnClickedButtonClose()
{
	m_strReturnValue = GetErrorString(OposScale.Close());
	m_editReturnValue.SetWindowText(m_strReturnValue);

	if(OposScale.get_ResultCode() == OPOS_E_CLOSED)
	{
		ClearGUI();
	}

	UpdateResultCode();

	//Update the log view
	if (lRc == OPOS_E_CLOSED)
	{
		PrintLog(_T("Device closed successfully"));
	}
	else
	{
		CString errormessage;
		errormessage.Format(_T("Failed to close the device. Error: %d   Return Value: %s   Result Code: %s"),
			lRc, (LPCTSTR)m_strReturnValue, (LPCTSTR)m_strResultCode);
		PrintLog(errormessage);
	}
}

LONG CMotorola_ScannerSDK_SampleApp_OPOS_Scale_Dlg::UpdateResultCode()
{   
	lRc = OposScale.get_ResultCode();
	m_ResultCodeExtended = OposScale.get_ResultCodeExtended();
	m_editResultCode.SetWindowText(GetErrorString(lRc));
	m_strResultCode = GetErrorString(lRc);
	m_editStatus.SetWindowText(GetErrorString(OposScale.get_State()));
	m_editResultCode.UpdateData();
	m_check_DataEventEnable.SetCheck(OposScale.get_DataEventEnabled());
	m_check_FreezEvents.SetCheck(OposScale.get_FreezeEvents());
	m_check_AsyncMode.SetCheck(OposScale.get_AsyncMode());
	m_check_StatusNotify.SetCheck((OposScale.get_StatusNotify() == SCAL_SN_ENABLED) ? BST_CHECKED : BST_UNCHECKED);
	return lRc;
}

void CMotorola_ScannerSDK_SampleApp_OPOS_Scale_Dlg::OnBnClickedButtonZeroScale()
{
	m_strReturnValue = GetErrorString(OposScale.ZeroScale()); 
	m_editReturnValue.SetWindowText(m_strReturnValue);
	WCHAR wcWeght[20] = {0};
	swprintf_s(wcWeght, 10, L"%4.3f", 0.000);
	m_editWeghtData.SetWindowText(wcWeght);
	m_editWeghtData.UpdateData();
	UpdateResultCode();

	//Update the log view
	if (lRc == OPOS_SUCCESS) {
		CString logmessage = L"Zero Scale performed";
		PrintLog(logmessage);
	}
	else {
		CString errormessage = L"Failed to perform zero scale. Error: " + CString(std::to_wstring(lRc).c_str()) + L"   Return Value: " + m_strReturnValue + L"   Result Code: " + m_strResultCode;
		PrintLog(errormessage);
	}
}

void CMotorola_ScannerSDK_SampleApp_OPOS_Scale_Dlg::OnBnClickedButtonUpdate()
{
	int index = m_cmbProperties.GetCurSel();
	CString selectedText;
	m_cmbProperties.GetLBText(index, selectedText);
	DataBinder* pDB = (DataBinder*)m_cmbProperties.GetItemData(index);
	if(pDB == NULL)
	{
		return;
	}
	if(pDB->bIsReadOnly == FALSE)
	{
		CString csPropVal;
		m_editPropValue.GetWindowTextW(csPropVal);
		WCHAR * p;
		int x = wcstol ( csPropVal, & p, 10 );
		if ( * p != 0 ) {
		   PrintLog(L"Incorrect Parameter Value :" + selectedText);
		   return; // Bad Intiger
		}
		
		switch(pDB->dt)
		{
			case pDB->dtBool:
				if (x == 0) { 
					pDB->ExecSetterBool(FALSE);
				}
				else if (x == 1) {
					pDB->ExecSetterBool(TRUE);
				}
				else {
					PrintLog(L"Incorrect Parameter Value :" + selectedText);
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
	UpdateResultCode();
	
	//Update the log view
	if (lRc == OPOS_SUCCESS) {
		CString logmessage = L"Property changed   :  " + selectedText;
		PrintLog(logmessage);
	}
	else {
		CString errormessage = L"Failed to change the property. Error: " + CString(std::to_wstring(lRc).c_str()) + L"   Result Code: " + m_strResultCode;
		PrintLog(errormessage);
	}
}

/**
 * @brief Converts an OPOS error/status code to its string representation.
 * @param lVal The numeric error or status code.
 * @return Human-readable string representation of the code.
 */
CString CMotorola_ScannerSDK_SampleApp_OPOS_Scale_Dlg::GetErrorString(long lVal)
{
	switch (lVal)
	{
		// Success
	case OPOS_SUCCESS:             return _T("OPOS_SUCCESS");

		// Status Codes
	case OPOS_S_CLOSED:            return _T("OPOS_S_CLOSED");
	case OPOS_S_IDLE:              return _T("OPOS_S_IDLE");
	case OPOS_S_BUSY:              return _T("OPOS_S_BUSY");
	case OPOS_S_ERROR:             return _T("OPOS_S_ERROR");

		// Error Codes
	case OPOS_E_CLOSED:            return _T("OPOS_E_CLOSED");
	case OPOS_E_CLAIMED:           return _T("OPOS_E_CLAIMED");
	case OPOS_E_NOTCLAIMED:        return _T("OPOS_E_NOTCLAIMED");
	case OPOS_E_NOSERVICE:         return _T("OPOS_E_NOSERVICE");
	case OPOS_E_DISABLED:          return _T("OPOS_E_DISABLED");
	case OPOS_E_ILLEGAL:           return _T("OPOS_E_ILLEGAL");
	case OPOS_E_NOHARDWARE:        return _T("OPOS_E_NOHARDWARE");
	case OPOS_E_OFFLINE:           return _T("OPOS_E_OFFLINE");
	case OPOS_E_NOEXIST:           return _T("OPOS_E_NOEXIST");
	case OPOS_E_EXISTS:            return _T("OPOS_E_EXISTS");
	case OPOS_E_FAILURE:           return _T("OPOS_E_FAILURE");
	case OPOS_E_TIMEOUT:           return _T("OPOS_E_TIMEOUT");
	case OPOS_E_BUSY:              return _T("OPOS_E_BUSY");
	case OPOS_E_EXTENDED:          return _T("OPOS_E_EXTENDED");

		// Scale-Specific Extended Error Codes
	case OPOS_ESCAL_OVERWEIGHT:    return _T("OPOS_ESCAL_OVERWEIGHT");
	case OPOS_ESCAL_SAME_WEIGHT:   return _T("OPOS_ESCAL_SAME_WEIGHT");
	case OPOS_ESCAL_UNDER_ZERO:    return _T("OPOS_ESCAL_UNDER_ZERO");

		// Unknown Code - return numeric value
	default:
		CString sRet;
		sRet.Format(_T("%ld"), lVal);
		return sRet;
	}
}


BEGIN_EVENTSINK_MAP(CMotorola_ScannerSDK_SampleApp_OPOS_Scale_Dlg, CDialog)
	ON_EVENT(CMotorola_ScannerSDK_SampleApp_OPOS_Scale_Dlg, IDC_SCALE1, 1, CMotorola_ScannerSDK_SampleApp_OPOS_Scale_Dlg::DataEventScale1, VTS_I4)
	ON_EVENT(CMotorola_ScannerSDK_SampleApp_OPOS_Scale_Dlg, IDC_SCALE1, 3, CMotorola_ScannerSDK_SampleApp_OPOS_Scale_Dlg::ErrorEventScale1, VTS_I4 VTS_I4 VTS_I4 VTS_PI4)
	ON_EVENT(CMotorola_ScannerSDK_SampleApp_OPOS_Scale_Dlg, IDC_SCALE1, 5, CMotorola_ScannerSDK_SampleApp_OPOS_Scale_Dlg::StatusUpdateEventScale1, VTS_I4)
	ON_EVENT(CMotorola_ScannerSDK_SampleApp_OPOS_Scale_Dlg, IDC_SCALE1, 2, CMotorola_ScannerSDK_SampleApp_OPOS_Scale_Dlg::DirectIOEventScale1, VTS_I4 VTS_PI4 VTS_PBSTR)
END_EVENTSINK_MAP()

/**
 * @brief Handles the Data Event fired by the scale control.
 *        Updates the weight display with the received weight value.
 * @param Status Weight value received from the scale (in thousandths of weight unit).
 */
void CMotorola_ScannerSDK_SampleApp_OPOS_Scale_Dlg::DataEventScale1(long Status)
{
	// Convert weight to display format (divide by 1000)
	float fweight_1 = static_cast<float>(Status) / 1000.0f;

	WCHAR wcWeght[10];
	swprintf_s(wcWeght, 10, L"%4.3f", fweight_1);
	m_editWeghtData.SetWindowText(wcWeght);
	m_editWeghtData.UpdateData();
	UpdateResultCode();

	CString logmessage;
	logmessage.Format(_T("Read Weight in Asynchronous Mode. Weight: %.3f %s"),
		fweight_1, (LPCWSTR)GetWeightUnitString());
	PrintLog(logmessage);
}

/**
 * @brief Handles Error Events from the scale control.
 * @param ResultCode The OPOS result code indicating the error type.
 * @param ResultCodeExtended Extended error code with additional details.
 * @param ErrorLocus Location where the error occurred.
 * @param pErrorResponse Pointer to the error response action.
 */
void CMotorola_ScannerSDK_SampleApp_OPOS_Scale_Dlg::ErrorEventScale1(
	long ResultCode,
	long ResultCodeExtended,
	long ErrorLocus,
	long* pErrorResponse)
{
	CString logmessage;
	logmessage.Format(_T("Error event received. ResultCode: %s [%d] ExtErrorCode: %d ErrorLocus: %d ErrorResponse: %d"),
		(LPCWSTR)GetErrorString(ResultCode), ResultCode, ResultCodeExtended, ErrorLocus, *pErrorResponse);
	PrintLog(logmessage);

	// Clear the weight display after error
	m_editWeghtData.SetWindowText(_T(""));
	UpdateResultCode();
}

void CMotorola_ScannerSDK_SampleApp_OPOS_Scale_Dlg::OnBnClickedButtonClearInput()
{
	m_strReturnValue = GetErrorString(OposScale.ClearInput());
	m_editReturnValue.SetWindowText(m_strReturnValue);
	UpdateResultCode();
	
	if (lRc == OPOS_SUCCESS) {
		CString logmessage = L"Input data cleared";
		PrintLog(logmessage);
	}
	else {
		CString errormessage = L"Failed to clear the input. Error: " + CString(std::to_wstring(lRc).c_str()) + L"   Return Value: " + m_strReturnValue + L"   Result Code: " + m_strResultCode;
		PrintLog(errormessage);
	}
}

void CMotorola_ScannerSDK_SampleApp_OPOS_Scale_Dlg::OnBnClickedCheckFreezEvents()
{
	if(m_check_FreezEvents.GetCheck() == BST_CHECKED)
	{
		OposScale.put_FreezeEvents(true);
		UpdateResultCode();
		if (lRc == OPOS_SUCCESS) {
			CString logmessage = L"Freeze Events is true";
			PrintLog(logmessage);
		}
	}
	else if(m_check_FreezEvents.GetCheck() == BST_UNCHECKED)
	{
		OposScale.put_FreezeEvents(false);
		UpdateResultCode();
		CString logmessage = L"Freeze Events is false";
		PrintLog(logmessage);
	}
}

void CMotorola_ScannerSDK_SampleApp_OPOS_Scale_Dlg::OnBnClickedCheckDataeventEnable()
	{
		if(m_check_DataEventEnable.GetCheck() == BST_CHECKED)
		{
			OposScale.put_DataEventEnabled(true);
			UpdateResultCode();
			if (lRc == OPOS_SUCCESS) {
				CString logmessage = L"Data Event Enable is true";
				PrintLog(logmessage);
			}
		}
		else if(m_check_DataEventEnable.GetCheck() == BST_UNCHECKED)
		{
			OposScale.put_DataEventEnabled(false);
			UpdateResultCode();
			CString logmessage = L"Data Event Enable is false";
			PrintLog(logmessage);
		}
	}

void CMotorola_ScannerSDK_SampleApp_OPOS_Scale_Dlg::OnBnClickedCheckAsyncMode()
{
	if(m_check_AsyncMode.GetCheck() == BST_CHECKED)
	{
		OposScale.put_AsyncMode(true);
		UpdateResultCode();
		if (lRc == OPOS_SUCCESS) {
			CString logmessage = L"Async mode enabled";
			PrintLog(logmessage);
			}
	}
	else if(m_check_AsyncMode.GetCheck() == BST_UNCHECKED)
	{
		OposScale.put_AsyncMode(false);
		UpdateResultCode();
		CString logmessage = L"Async mode disabled";
		PrintLog(logmessage);	
	}
}

void CMotorola_ScannerSDK_SampleApp_OPOS_Scale_Dlg::SetupDirectIO(void)
{
	CComboBox* cmbDIOCommands = (CComboBox*)GetDlgItem(IDC_COMBO_DIO_OpCodes);
	for(size_t i = 0; i < DIOOpCodes.size(); i++)
	{
		cmbDIOCommands->SetItemData(cmbDIOCommands->AddString(DIOOpCodes[i].m_opcode_name),(DWORD_PTR)&DIOOpCodes[i]);
	}
	cmbDIOCommands->SetCurSel(0);
	m_pdioSelectedItem = (PDIO_OPCODES)cmbDIOCommands->GetItemDataPtr(cmbDIOCommands->GetCurSel());
}

void CMotorola_ScannerSDK_SampleApp_OPOS_Scale_Dlg::OnCbnSelchangeCombDioOpcodes()
{
	CComboBox* cmbDIOCommands = (CComboBox*)GetDlgItem(IDC_COMBO_DIO_OpCodes);
	m_pdioSelectedItem = (PDIO_OPCODES)cmbDIOCommands->GetItemDataPtr(cmbDIOCommands->GetCurSel());
	m_editInXml.SetWindowText(m_pdioSelectedItem->m_inxml);
}

void CMotorola_ScannerSDK_SampleApp_OPOS_Scale_Dlg::OnBnClickedButtonExecute()
{
	LONG retVal;
	CString csInXML;
	m_editInXml.GetWindowText(csInXML);
	
	BSTR inXML = csInXML.AllocSysString();
	LONG a = -1;
	
	retVal = OposScale.DirectIO(m_pdioSelectedItem->m_opcode_value, &a, &inXML);
	m_editReturnValue.SetWindowText(GetErrorString(retVal));
	wchar_t wcstat[10];
	_ltow_s(a, wcstat, 10);
	m_editCSstatus.SetWindowText(wcstat);
	
	if(retVal == OPOS_SUCCESS)
	{
		CString csOutXml(inXML);
		m_editOutXML.SetWindowText(csOutXml);
		m_copyButton.EnableWindow(!csOutXml.IsEmpty());
		if (m_pdioSelectedItem->m_opcode_value == NCR_DIO_SCALE_LIVE_WEIGHT)
		{
			m_editOutXML.SetWindowText(wcstat);
			m_editCSstatus.SetWindowText(L"0");
			m_copyButton.EnableWindow(wcstat[0] != L'\0');
			
		}
	}
	else
	{
		CString csOutXml(L"");
		m_editOutXML.SetWindowText(csOutXml);
		if (m_pdioSelectedItem->m_opcode_value == NCR_DIO_SCALE_LIVE_WEIGHT)
		{
			m_editCSstatus.SetWindowText(L"");
		}
		m_copyButton.EnableWindow(false);
	}

	SysFreeString(inXML);
	UpdateResultCode();

	m_strReturnValue = GetErrorString(retVal);

	//Update the log view
	if (lRc == OPOS_SUCCESS) {
		CString logmessage = L"DirectIO successful";
		PrintLog(logmessage);
	}
	else {
		CString errormessage = L"DirectIO not successful. Error: " + CString(std::to_wstring(lRc).c_str()) + L" | Return Value: " + m_strReturnValue + L" | Result Code: " + m_strResultCode + L" | Result Code Extended: " + CString(std::to_wstring(m_ResultCodeExtended).c_str());
		PrintLog(errormessage);
	}
}


/**
 * @brief Handles Status Update Events from the scale control.
 *        Updates the live weight display based on the status type.
 * @param Data The status update code indicating scale state.
 */
void CMotorola_ScannerSDK_SampleApp_OPOS_Scale_Dlg::StatusUpdateEventScale1(long Data)
{
	long lLiveWeightData = 0;
	float fweight_1 = 0.0f;
	WCHAR wcWeght[10];

	switch (Data)
	{
	case SCAL_SUE_STABLE_WEIGHT:
		lLiveWeightData = OposScale.get_ScaleLiveWeight();
		fweight_1 = static_cast<float>(lLiveWeightData) / 1000.0f;
		swprintf_s(wcWeght, 10, L"%4.3f", fweight_1);
		m_edit_LiveWeight.SetWindowText(wcWeght);
		break;

	case SCAL_SUE_WEIGHT_OVERWEIGHT:
		m_edit_LiveWeight.SetWindowText(_T("OW"));
		break;

	case SCAL_SUE_WEIGHT_UNDER_ZERO:
		m_edit_LiveWeight.SetWindowText(_T("UZ"));
		break;

	case SCAL_SUE_WEIGHT_UNSTABLE:
		m_edit_LiveWeight.SetWindowText(_T("US"));
		break;

	case SCAL_SUE_WEIGHT_ZERO:
		m_edit_LiveWeight.SetWindowText(_T("WZ"));
		break;

	case SCAL_SUE_NOT_READY:
		m_edit_LiveWeight.SetWindowText(_T("NR"));
		break;

	case OPOS_SUE_POWER_OFF_OFFLINE:
		AfxMessageBox(_T("Device power off or offline"));
		break;

	case OPOS_SUE_POWER_ONLINE:
		AfxMessageBox(_T("Device power online"));
		break;

	default:
		break;
	}
}

void CMotorola_ScannerSDK_SampleApp_OPOS_Scale_Dlg::OnBnClickedButtonClearOutXml()
{
	m_editOutXML.SetWindowText(L"");
	m_editCSstatus.SetWindowText(L"");
	m_copyButton.EnableWindow(false);

}

void CMotorola_ScannerSDK_SampleApp_OPOS_Scale_Dlg::OnBnClickedCheckStatusnotify()
{
	
	if(m_check_StatusNotify.GetCheck() == BST_CHECKED)
	{
	   OposScale.put_StatusNotify(SCAL_SN_ENABLED);
	   UpdateResultCode();
	   if (lRc == OPOS_SUCCESS) {
		    CString logmessage = L"Live weight enabled";
			PrintLog(logmessage);
		}
	}
	else if(m_check_StatusNotify.GetCheck() == BST_UNCHECKED)
	{
	   OposScale.put_StatusNotify(SCAL_SN_DISABLED);
       UpdateResultCode();
	   if (lRc == OPOS_SUCCESS) {
		    CString logmessage = L"Live weight disabled";
			PrintLog(logmessage);
		}
	}
}

// QueryKey - Enumerates the subkeys of key and its associated values.
//     hKey - Key whose subkeys and values are to be enumerated.

 
void CMotorola_ScannerSDK_SampleApp_OPOS_Scale_Dlg::QueryKey(HKEY hKey) 
{ 
    TCHAR    achKey[MAX_KEY_LENGTH + 1];   // buffer for subkey name (255 + null)
    DWORD    cbName;                   // size of name string 
    TCHAR    achClass[MAX_PATH] = TEXT("");  // buffer for class name 
    DWORD    cchClassName = MAX_PATH;  // size of class string 
    DWORD    cSubKeys=0;               // number of subkeys 
    DWORD    cbMaxSubKey;              // longest subkey size 
    DWORD    cchMaxClass;              // longest class string 
    DWORD    cValues;              // number of values for key 
    DWORD    cchMaxValue;          // longest value name 
    DWORD    cbMaxValueData;       // longest value data 
    DWORD    cbSecurityDescriptor; // size of security descriptor 
    FILETIME ftLastWriteTime;      // last write time 
 
    DWORD i, retCode; 
 
    //TCHAR  achValue[MAX_VALUE_NAME]; 
    DWORD cchValue = MAX_VALUE_NAME; 
 
    // Get the class name and the value count. 
    retCode = RegQueryInfoKey(
        hKey,                    // key handle 
        achClass,                // buffer for class name 
        &cchClassName,           // size of class string 
        NULL,                    // reserved 
        &cSubKeys,               // number of subkeys 
        &cbMaxSubKey,            // longest subkey size 
        &cchMaxClass,            // longest class string 
        &cValues,                // number of values for this key 
        &cchMaxValue,            // longest value name 
        &cbMaxValueData,         // longest value data 
        &cbSecurityDescriptor,   // security descriptor 
        &ftLastWriteTime);       // last write time 
 
    // Enumerate the subkeys, until RegEnumKeyEx fails.
    
    if (cSubKeys)
    {
        printf( "\nNumber of subkeys: %d\n", int(cSubKeys));

        for (i=0; i<cSubKeys; i++) 
        { 
            cbName = MAX_KEY_LENGTH + 1;
            retCode = RegEnumKeyEx(hKey, i,
                     achKey, 
                     &cbName, 
                     NULL, 
                     NULL, 
                     NULL, 
                     &ftLastWriteTime); 
            if (retCode == ERROR_SUCCESS) 
            {
                _tprintf(TEXT("(%d) %s\n"), i+1, achKey);
				m_combo_SONames.AddString(achKey);
            }
        }
    } 
}

void CMotorola_ScannerSDK_SampleApp_OPOS_Scale_Dlg::OnBnClickedButtonCheckHealthInternal()
{
	m_strReturnValue = GetErrorString(OposScale.CheckHealth(OPOS_CH_INTERNAL));
	m_editReturnValue.SetWindowText(m_strReturnValue);
	UpdateResultCode();

	//Update the log view
	if (lRc == OPOS_SUCCESS) {
		CString logmessage = L"Check Health Internal enabled";
		PrintLog(logmessage);
	}
	else {
		CString errormessage = L"Failed to enable Check Health Internal. Error: " + CString(std::to_wstring(lRc).c_str()) + L"   Return Value: " + m_strReturnValue + L"   Result Code: " + m_strResultCode;
		PrintLog(errormessage);
	}
}


//void CMotorola_ScannerSDK_SampleApp_OPOS_Scale_Dlg::OnBnClickedButton4()
//{
//	m_editReturnValue.SetWindowText(GetErrorString(OposScale.CheckHealth(OPOS_CH_INTERACTIVE)));
//	UpdateResultCode();
//}


void CMotorola_ScannerSDK_SampleApp_OPOS_Scale_Dlg::OnBnClickedButtonCheckHealthExternal()
{
	m_strReturnValue = GetErrorString(OposScale.CheckHealth(OPOS_CH_EXTERNAL));
	m_editReturnValue.SetWindowText(m_strReturnValue);
	UpdateResultCode();
	
	//Update the log view
	if (lRc == OPOS_SUCCESS) {
		CString logmessage = L"Check Health External enabled";
		PrintLog(logmessage);
	}
	else {
		CString errormessage = L"Failed to enable Check Health External. Error: " + CString(std::to_wstring(lRc).c_str()) + L"   Return Value: " + m_strReturnValue + L"   Result Code: " + m_strResultCode;
		PrintLog(errormessage);
	}
}


void CMotorola_ScannerSDK_SampleApp_OPOS_Scale_Dlg::OnBnClickedButtonCheckHealthInteractive()
{
	m_strReturnValue = GetErrorString(OposScale.CheckHealth(OPOS_CH_INTERACTIVE)); 
	m_editReturnValue.SetWindowText(m_strReturnValue);
	UpdateResultCode();

	//Update the log view
	if (lRc == OPOS_SUCCESS) {
		CString logmessage = L"Check Health Interactive enabled";
		PrintLog(logmessage);
	}
	else {
		CString errormessage = L"Failed to enable Check Health Interactive. Error: " + CString(std::to_wstring(lRc).c_str()) + L"   Return Value: " + m_strReturnValue + L"   Result Code: " + m_strResultCode;
		PrintLog(errormessage);
	}
}


void CMotorola_ScannerSDK_SampleApp_OPOS_Scale_Dlg::OnBnClickedRetrieveStats()
{
	CString filter;
	m_statisticsFilter.GetWindowTextW(filter);
	BSTR test = filter.AllocSysString();

	if (OposScale.get_CapStatisticsReporting() == FALSE) {
		AfxMessageBox(L"Statistics Reporting is not supported");
		m_statisticsFilter.SetWindowText(L"");
		CString errormessage = L"Statistics reporting is not supported";
		PrintLog(errormessage);
		return;
	}

	long lRetVal = OposScale.RetrieveStatistics(&test);
	UpdateResultCode();

	if (lRetVal == OPOS_SUCCESS)
	{

		CString strTemp;
		strTemp = test;
		AfxMessageBox(strTemp);
		CString logmessage = L"Statistics retrieved successfully";
		PrintLog(logmessage);
	}
	else
	{
		AfxMessageBox(L"Statistics cannot be retrieved.");
		m_statisticsFilter.SetWindowText(L"");
		CString errormessage = L"Failed to retrieve statistics. Error: " + CString(std::to_wstring(lRc).c_str()) + L"   Result Code: " + m_strResultCode;
		PrintLog(errormessage);
	}
}


void CMotorola_ScannerSDK_SampleApp_OPOS_Scale_Dlg::OnBnClickedResetStats()
{
	CString filter;
	m_statisticsFilter.GetWindowTextW(filter);

	if (OposScale.get_CapStatisticsReporting() == FALSE) {
		AfxMessageBox(L"Statistics Reporting is not supported");
		CString errormessage = L"Statistics reporting is not supported. Error: " + CString(std::to_wstring(lRc).c_str()) + L"   Result Code: " + m_strResultCode;
		PrintLog(errormessage);
		return;
	}

	if (OposScale.get_CapUpdateStatistics() == FALSE) {

	}

	long lRetVal = OposScale.ResetStatistics(filter);
	UpdateResultCode();

	if (lRetVal == OPOS_SUCCESS)
	{
		AfxMessageBox(L"Statistics successfully reset.");
		CString logmessage = L"Statistics reset successfully";
		PrintLog(logmessage);
	}
	else
	{
		AfxMessageBox(L"Statistics reset failed.");
		CString errormessage = L"Failed to reset statistics. Error: " + CString(std::to_wstring(lRc).c_str()) + L"   Result Code: " + m_strResultCode;
		PrintLog(errormessage);
	}
}


void CMotorola_ScannerSDK_SampleApp_OPOS_Scale_Dlg::OnCancelOverride() 
{
	if ((GetKeyState(VK_ESCAPE) & 0x8000) == 0)
		OnCancel();
}

void CMotorola_ScannerSDK_SampleApp_OPOS_Scale_Dlg::OnOKOverride() 
{
	if ((GetKeyState(VK_RETURN) & 0x8000) == 0)
		OnOK();
}

void CMotorola_ScannerSDK_SampleApp_OPOS_Scale_Dlg::DirectIOEventScale1(long EventNumber, long* pData, BSTR* pString)
{
	CString logMessage(*pString);
	switch (EventNumber)
	{
		case SCALE_ATTACHED:
			logMessage.Format(_T("PnP Event Fired [SCALE_ATTACHED]\r\n%s"), *pString);
			break;
		case SCALE_DETACHED:
			logMessage.Format(_T("PnP Event Fired [SCALE_DETACHED]\r\n%s"), *pString);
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
void CMotorola_ScannerSDK_SampleApp_OPOS_Scale_Dlg::PrintLog(CString logMessage)
{
	// Format: [timestamp] : Scale : [profile] [message]
	logMessage = CurrentTime() + _T(" :  Scale : ") + scaleProfile + _T("   ") + logMessage + _T("\r\n");

	// Append to end of log view
	int textLength = m_editLogView.GetWindowTextLength();
	m_editLogView.SendMessage(EM_SETSEL, textLength, textLength);
	m_editLogView.SendMessage(EM_REPLACESEL, FALSE, (LPARAM)(LPCTSTR)logMessage);
}

/**
 * @brief Returns the current system time as a formatted string.
 * @return Current time in "YYYY-MM-DD HH:MM:SS" format.
 */
CString CMotorola_ScannerSDK_SampleApp_OPOS_Scale_Dlg::CurrentTime()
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
void CMotorola_ScannerSDK_SampleApp_OPOS_Scale_Dlg::OnBnClickedButtonClearLog()
{
	m_editLogView.SetWindowText(_T(""));
}

/**
 * @brief Copies the output XML content to the system clipboard.
 */
void CMotorola_ScannerSDK_SampleApp_OPOS_Scale_Dlg::OnBnClickedButtonCopyOutXml()
{
	CString strText;
	m_editOutXML.GetWindowText(strText);

	if (!OpenClipboard())
	{
		return;
	}

	EmptyClipboard();

	HGLOBAL hGlob = GlobalAlloc(GMEM_MOVEABLE, (strText.GetLength() + 1) * sizeof(TCHAR));
	if (hGlob != NULL)
	{
		LPTSTR lpStr = static_cast<LPTSTR>(GlobalLock(hGlob));
		if (lpStr != NULL)
		{
			_tcscpy_s(lpStr, strText.GetLength() + 1, strText);
			GlobalUnlock(hGlob);

			// SetClipboardData takes ownership on success
			if (SetClipboardData(CF_UNICODETEXT, hGlob) == NULL)
			{
				GlobalFree(hGlob);
			}
		}
		else
		{
			// GlobalLock failed, free the allocated memory
			GlobalFree(hGlob);
		}
	}

	CloseClipboard();
}


void CMotorola_ScannerSDK_SampleApp_OPOS_Scale_Dlg::OnBnClickedButtonCheckHealthText()
{
	m_editReturnValue.SetWindowText(L"");

	CString healthText = OposScale.get_CheckHealthText();
	m_editHealthCheckText.SetWindowText(healthText);

	UpdateResultCode();

	//Update the log view
	if (lRc == OPOS_SUCCESS) {
		CString logmessage = L"Get Check Health Text";
		if (!healthText.IsEmpty()) {
			logmessage += L" - ";
			logmessage += healthText;
		}
		PrintLog(logmessage);
	}
	else {
		CString errormessage = L"Failed to get Check Health Text. Error: " + CString(std::to_wstring(lRc).c_str()) + L"   Return Value: " + m_strReturnValue + L"   Result Code: " + m_strResultCode;
		PrintLog(errormessage);
	}
}

void CMotorola_ScannerSDK_SampleApp_OPOS_Scale_Dlg::OnEnChangeEditClaimTimeout()
{
	CString strTimeout;
	CWnd* pEditCtrl = GetDlgItem(IDC_EDIT_CLAIM_TIMEOUT);
	pEditCtrl->GetWindowText(strTimeout);

	if (!strTimeout.IsEmpty())
	{
		// -1 is a valid imput
		if (!(strTimeout == _T("-") || strTimeout == _T("-1") || isValidNumber(strTimeout)))
		{
			 AfxMessageBox(_T("Invalid Timeout"));
			 SetDlgItemText(IDC_EDIT_CLAIM_TIMEOUT, _T("1000"));
		}
	}
}

void CMotorola_ScannerSDK_SampleApp_OPOS_Scale_Dlg::OnBnClickedButtonClearWeight()
{
	m_editWeghtData.SetWindowText(_T(""));
	m_editKgPounds.SetWindowText(_T(""));
	m_strReturnValue = _T("");
	UpdateData(FALSE);
}
