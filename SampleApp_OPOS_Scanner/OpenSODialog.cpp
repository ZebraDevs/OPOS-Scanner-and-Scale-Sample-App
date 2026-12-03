/*******************************************************************************************
*
* ©2016 Symbol Technologies LLC. All rights reserved.
*
********************************************************************************************/
// OpenSODialog.cpp : implementation file
//

#include "stdafx.h"
#include "ScannerSDK_SampleApp_OPOS_Scanner.h"
#include "OpenSODialog.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

namespace
{
    // Maximum length for registry subkey names
    constexpr DWORD MAX_KEY_LENGTH = 255;

    // Maximum length for registry value names
    constexpr DWORD MAX_VALUE_NAME = 16383;

    // Registry path where OPOS Scanner Service Objects are registered
    constexpr LPCTSTR OPOS_SCANNER_REGISTRY_PATH = TEXT("SOFTWARE\\OLEforRetail\\ServiceOPOS\\Scanner");
}

//===============================================================================
// COpenSODialog dialog

/**
 * @brief Constructor for the Open Service Object dialog
 * @param pParent Pointer to the parent window (NULL for default)
 */
COpenSODialog::COpenSODialog(CWnd* pParent /*=NULL*/)
	: CDialog(COpenSODialog::IDD, pParent)
{
	//{{AFX_DATA_INIT(COpenSODialog)
	m_strSOName = _T("");
	//}}AFX_DATA_INIT
}

/**
 * @brief Performs data exchange between dialog controls and member variables
 * @param pDX Pointer to the data exchange context
 *
 * DDX (Dialog Data Exchange) maps control values to member variables.
 * Called by the framework to initialize controls or retrieve user input.
 */
void COpenSODialog::DoDataExchange(CDataExchange* pDX)
{
	CDialog::DoDataExchange(pDX);
	//{{AFX_DATA_MAP(COpenSODialog)
	//DDX_Text(pDX, IDC_SONAME, m_strSOName);
	DDX_Text(pDX, IDC_COMBO_SO_NAMES, m_strSOName);
	//}}AFX_DATA_MAP

	DDX_Control(pDX, IDC_COMBO_SO_NAMES, CtrlComboSONames);
}



BEGIN_MESSAGE_MAP(COpenSODialog, CDialog)
	//{{AFX_MSG_MAP(COpenSODialog)
	//ON_EN_CHANGE(IDC_SONAME, OnChangeSoname)
	//}}AFX_MSG_MAP
	ON_BN_CLICKED(IDOK, &COpenSODialog::OnBnClickedOk)
END_MESSAGE_MAP()

//==================================================================================
// COpenSODialog message handlers

void COpenSODialog::OnChangeSoname() 
{
	// TODO: If this is a RICHEDIT control, the control will not
	// send this notification unless you override the CDialog::OnInitDialog()
	// function and call CRichEditCtrl().SetEventMask()
	// with the ENM_CHANGE flag ORed into the mask.
	
	// TODO: Add your control notification handler code here
	
}



/**
 * @brief Handler for the OK button click
 *
 * Validates and accepts the dialog, storing the selected Service Object name.
 * The selected name can be retrieved via m_strSOName after the dialog closes.
 */
void COpenSODialog::OnBnClickedOk()
{
	// TODO: Add your control notification handler code here

    // Call base class to perform data exchange and close dialog
	CDialog::OnOK();

}

/**
 * @brief Queries the registry key and populates the combo box with subkey names
 * @param hKey Handle to an open registry key containing Scanner SO entries
 *
 * This function enumerates all subkeys under the provided registry key.
 * Each subkey name represents a registered OPOS Scanner Service Object
 * and is added to the combo box for user selection.
 */
void COpenSODialog::QueryKey(HKEY hKey)
{
    // Variables to receive registry key information
    DWORD cSubKeys = 0;               // Number of subkeys
    DWORD cbMaxSubKey = 0;            // Longest subkey size
    DWORD cchMaxClass = 0;            // Longest class string
    DWORD cValues = 0;                // Number of values for key
    DWORD cchMaxValue = 0;            // Longest value name
    DWORD cbMaxValueData = 0;         // Longest value data
    DWORD cbSecurityDescriptor = 0;   // Size of security descriptor
    FILETIME ftLastWriteTime = {};    // Last write time
    TCHAR achClass[MAX_PATH] = TEXT("");  // Buffer for class name
    DWORD cchClassName = MAX_PATH;    // Size of class string

    // Query the registry key to get information about its subkeys
    // This tells us how many Scanner Service Objects are registered
    const DWORD retCode = RegQueryInfoKey(
        hKey,                    // Key handle
        achClass,                // Buffer for class name
        &cchClassName,           // Size of class string
        NULL,                    // Reserved
        &cSubKeys,               // Number of subkeys
        &cbMaxSubKey,            // Longest subkey size
        &cchMaxClass,            // Longest class string
        &cValues,                // Number of values for this key
        &cchMaxValue,            // Longest value name
        &cbMaxValueData,         // Longest value data
        &cbSecurityDescriptor,   // Security descriptor
        &ftLastWriteTime);       // Last write time

    if (retCode != ERROR_SUCCESS)
    {
        // Failed to query registry key information
        return;
    }
 
    // Enumerate all subkeys and add each Scanner SO name to the combo box
    for (DWORD i = 0; i < cSubKeys; ++i)
    {
        TCHAR achKey[MAX_KEY_LENGTH + 1] = {};  // Buffer for subkey name (255 + null terminator)
        DWORD cbName = MAX_KEY_LENGTH + 1;      // Size of name buffer (255 + null terminator)

        // Get the name of the subkey at index i
        const DWORD enumRetCode = RegEnumKeyEx(
            hKey,
            i,
            achKey,
            &cbName,
            NULL,
            NULL,
            NULL,
            &ftLastWriteTime);

        if (enumRetCode == ERROR_SUCCESS)
        {
            // Add the Scanner Service Object name to the combo box
            CtrlComboSONames.AddString(achKey);
        }
    }
}

/**
 * @brief Initializes the dialog and populates the Scanner SO combo box
 * @return TRUE to let the system set focus; FALSE if focus is set manually
 *
 * Called before the dialog is displayed. Opens the OPOS Scanner registry
 * key and reads all registered Service Object names into the combo box.
 */
BOOL COpenSODialog::OnInitDialog()
{
    CDialog::OnInitDialog();

    HKEY hTestKey = NULL;

    // Open the registry key containing OPOS Scanner Service Objects
    // Located at: HKEY_LOCAL_MACHINE\SOFTWARE\OLEforRetail\ServiceOPOS\Scanner
    const LONG result = RegOpenKeyEx(
        HKEY_LOCAL_MACHINE,
        OPOS_SCANNER_REGISTRY_PATH,
        0,
        KEY_READ,
        &hTestKey);

    if (result == ERROR_SUCCESS && hTestKey != NULL)
    {
        // Enumerate and populate the combo box with available Scanner SOs
        QueryKey(hTestKey);

        // Close the registry key handle when done
        RegCloseKey(hTestKey);
    }

    // Select the first item in the combo box if any items exist
    if (CtrlComboSONames.GetCount() > 0)
    {
        CtrlComboSONames.SetCurSel(0);
    }

    return TRUE;  // Return TRUE unless you set the focus to a control
    // EXCEPTION: OCX Property Pages should return FALSE
}
