/*******************************************************************************************
*
* ©2016 Symbol Technologies LLC. All rights reserved.
*
********************************************************************************************/
// ScannerSDK_SampleApp_OPOS_Scanner_Dlg.h : header file
//
#include "Opos.h"
#include <vector>
/////////////////////////////////////////////////////////////////////
// OPOS "OpenResult" Property Constants
/////////////////////////////////////////////////////////////////////

// The following can be set by the control object.
const LONG OPOSOPENERR  = 300;
const LONG EOPEN_ALREADYOPEN    =  1 + OPOSOPENERR;
    // Control Object already open.
const LONG EOPEN_REGBADNAME     =  2 + OPOSOPENERR;
    // The registry does not contain a key for the specified
    // device name.
const LONG EOPEN_REGPROGID      =  3 + OPOSOPENERR;
    // Could not read the device name key's default value, or
    // could not convert this Prog ID to a valid Class ID.
const LONG EOPEN_CREATE         =  4 + OPOSOPENERR;
    // Could not create a service object instance, or
    // could not get its IDispatch interface.
const LONG EOPEN_BADIF          =  5 + OPOSOPENERR;
    // The service object does not support one or more of the
    // method required by its release.
const LONG EOPEN_FAILEDOPEN     =  6 + OPOSOPENERR;
    // The service object returned a failure status from its
    // open call, but doesn't have a more specific failure code.
const LONG EOPEN_BADVERSION     =  7 + OPOSOPENERR;
    // The service object major version number is not 1.

// The following can be returned by the service object if it
// returns a failure status from its open call.
const LONG OPOSOPENERRSO  = 400;
const LONG EOPENS_NOPORT        =  1 + OPOSOPENERRSO;
    // Port access required at open, but configured port
    // is invalid or inaccessible.
const LONG EOPENS_NOTSUPPORTED  =  2 + OPOSOPENERRSO;
    // Service Object does not support the specified device.
const LONG EOPENS_CONFIG        =  3 + OPOSOPENERRSO;
    // Configuration information error.
const LONG EOPENS_SPECIFIC      = 50 + OPOSOPENERRSO;
    // Errors greater than this value are SO-specific.




// One dimensional symbologies
const LONG SCAN_SDT_UPCA        = 101;  // Digits
const LONG SCAN_SDT_UPCE        = 102;  // Digits
const LONG SCAN_SDT_JAN8        = 103;  // = EAN 8
const LONG SCAN_SDT_EAN8        = 103;  // = JAN 8 (added in 1.2)
const LONG SCAN_SDT_JAN13       = 104;  // = EAN 13
const LONG SCAN_SDT_EAN13       = 104;  // = JAN 13 (added in 1.2)
const LONG SCAN_SDT_TF          = 105;  // (Discrete 2 of 5) Digits
const LONG SCAN_SDT_ITF         = 106;  // (Interleaved 2 of 5) Digits
const LONG SCAN_SDT_Codabar     = 107;  // Digits, -, $, :, /, ., +;
                                        //   4 start/stop characters
                                        //   (a, b, c, d)
const LONG SCAN_SDT_Code39      = 108;  // Alpha, Digits, Space, -, .,
                                        //   $, /, +, %; start/stop (*)
                                        // Also has Full ASCII feature
const LONG SCAN_SDT_Code93      = 109;  // Same characters as Code 39
const LONG SCAN_SDT_Code128     = 110;  // 128 data characters

const LONG SCAN_SDT_UPCA_S      = 111;  // UPC-A with supplemental
                                        //   barcode
const LONG SCAN_SDT_UPCE_S      = 112;  // UPC-E with supplemental
                                        //   barcode
const LONG SCAN_SDT_UPCD1       = 113;  // UPC-D1
const LONG SCAN_SDT_UPCD2       = 114;  // UPC-D2
const LONG SCAN_SDT_UPCD3       = 115;  // UPC-D3
const LONG SCAN_SDT_UPCD4       = 116;  // UPC-D4
const LONG SCAN_SDT_UPCD5       = 117;  // UPC-D5
const LONG SCAN_SDT_EAN8_S      = 118;  // EAN 8 with supplemental
                                        //   barcode
const LONG SCAN_SDT_EAN13_S     = 119;  // EAN 13 with supplemental
                                        //   barcode
const LONG SCAN_SDT_EAN128      = 120;  // EAN 128
const LONG SCAN_SDT_OCRA        = 121;  // OCR "A"
const LONG SCAN_SDT_OCRB        = 122;  // OCR "B"

//  - One dimensional symbologies (added in 1.8)
const LONG SCAN_SDT_RSS14       = 131;  // Reduced Space Symbology - 14 digit GTIN
const LONG SCAN_SDT_RSS_EXPANDED= 132;  // RSS - 14 digit GTIN plus additional fields

// - One dimensional symbologies (added in 1.12)
const LONG SCAN_SDT_GS1DATABAR = 131;  // GS1 DataBar Omnidirectional (normal or stacked)
const LONG SCAN_SDT_GS1DATABAR_E = 132;  // GS1 DataBar Expanded (normal or stacked)

// - One dimensional symbologies (added in Release 1.14)
const LONG SCAN_SDT_ITF_CK      = 133;  // Interleaved 2 of 5 check digit verified and transmitted
const LONG SCAN_SDT_GS1DATABAR_TYPE2 = 134;  // GS1 DataBar Limited
const LONG SCAN_SDT_AMES        = 135;  // Ames Code
const LONG SCAN_SDT_TFMAT       = 136;  // Matrix 2 of 5
const LONG SCAN_SDT_Code39_CK   = 137;  // Code 39 with check character verified and transmitted
const LONG SCAN_SDT_Code32      = 138;  // Code 39 with Mod 32 check character
const LONG SCAN_SDT_CodeCIP     = 139;  // Code 39 CIP
const LONG SCAN_SDT_TRIOPTIC39  = 140;  // Tri-Optic Code 39
const LONG SCAN_SDT_ISBT128     = 141;  // ISBT-128
const LONG SCAN_SDT_Code11      = 142;  // Code 11
const LONG SCAN_SDT_MSI         = 143;  // MSI Code
const LONG SCAN_SDT_PLESSEY     = 144;  // Plessey Code
const LONG SCAN_SDT_TELEPEN     = 145;  // Telepen

//  - Composite Symbologies (added in 1.8)
const LONG SCAN_SDT_CCA         = 151;  // Composite Component A.
const LONG SCAN_SDT_CCB         = 152;  // Composite Component B.
const LONG SCAN_SDT_CCC         = 153;  // Composite Component C.

// - Composite Symbologies (Added in Release 1.14)
const LONG SCAN_SDT_TLC39 = 154;  // TLC-39

// Two dimensional symbologies
const LONG SCAN_SDT_PDF417      = 201;
const LONG SCAN_SDT_MAXICODE    = 202;

//  - Two dimensional symbologies (added in 1.11)
const LONG SCAN_SDT_DATAMATRIX  = 203;  // Data Matrix
const LONG SCAN_SDT_QRCODE      = 204;  // QR Code
const LONG SCAN_SDT_UQRCODE     = 205;  // Micro QR Code
const LONG SCAN_SDT_AZTEC       = 206;  // Aztec
const LONG SCAN_SDT_UPDF417     = 207;  // Micro PDF 417

// - Two dimensional symbologies (Added in Release 1.14)
const LONG SCAN_SDT_GS1DATAMATRIX = 208;  // GS1 DataMatrix
const LONG SCAN_SDT_GS1QRCODE	= 209;	// GS1 QR
const LONG SCAN_SDT_Code49      = 210;  // Code 49
const LONG SCAN_SDT_Code16k     = 211;  // Code 16K
const LONG SCAN_SDT_CodablockA  = 212;  // Codablock A
const LONG SCAN_SDT_CodablockF  = 213;  // Codablock F
const LONG SCAN_SDT_Codablock256 = 214;  // Codablock 256
const LONG SCAN_SDT_HANXIN      = 215;  // Han Xin Code

// - Postal Code Symbologies (Added in Release 1.14)
const LONG SCAN_SDT_AusPost     = 250;  // Australian Post
const LONG SCAN_SDT_CanPost     = 251;  // Canada Post
const LONG SCAN_SDT_ChinaPost   = 252;  // China Post
const LONG SCAN_SDT_DutchKix    = 253;  // Dutch Post
const LONG SCAN_SDT_InfoMail    = 254;  // InfoMail
const LONG SCAN_SDT_JapanPost   = 255;  // Japan Post
const LONG SCAN_SDT_KoreanPost  = 256;  // Korean Post
const LONG SCAN_SDT_SwedenPost  = 257;  // Sweden Post
const LONG SCAN_SDT_UkPost      = 258;  // UK Post BPO
const LONG SCAN_SDT_UsIntelligent = 259;  // US Intelligent Mail
const LONG SCAN_SDT_UsPlanet    = 260;  // US Planet Code
const LONG SCAN_SDT_PostNet     = 261;  // US Postnet

//Zebra Custom Symbologies
const LONG ZEBRA_RFID_RAW		= 601;  
const LONG ZEBRA_RFID_URI		= 602;  
const LONG ZEBRA_MULTICODE		= 701; 
const LONG ZEBRA_UDI_CODE		= 702;  
const LONG ZEBRA_PARSED_DL		= 703; 
const LONG ZEBRA_PARSED_UID		= 704;
const LONG ZEBRA_DIGIMARC_NATIVE = 705;

// Special cases
const LONG SCAN_SDT_OTHER       = 501;  // Start of Scanner-Specific bar
                                        //   code symbologies
const LONG SCAN_SDT_UNKNOWN     =   0;  // Cannot determine the barcode
                                        //   symbology.

#define DIO_GET_SCANNERS            1
#define DIO_RSM_ATTR_GETALL         5000
#define DIO_RSM_ATTR_GET            5001
#define DIO_RSM_ATTR_GETNEXT        5002
#define DIO_RSM_ATTR_SET            5004
#define DIO_RSM_ATTR_STORE          5005
#define NCR_DIO_SCANNER_NOT_ON_FILE 508
#define NCR_DIO_SCANNER_RESET       502
#define NCR_DIO_SCANNER_STATUS      503
#define NCR_DIO_SCANNER_DIRECT      507
#define NCR_DIO_SCANNER_TONE        501
#define DIO_SCANNER_NOT_ON_FILE 4
#define DIO_SCANNER_NOF     12

//RTA Event Configuration OpCodes 
#define DIO_RTA_GET_SUPPORTED       5500
#define DIO_RTA_UNREGISTER          5502
#define DIO_RTA_GET_EVENT_STATUS    5503
#define DIO_RTA_SET_EVENT_STATUS    5504
#define DIO_RTA_SUSPEND             5505
#define DIO_RTA_GETSTATE            5506

//Firmware Update
#define DIO_SCANNER_UPDATE_FW_DAT            5016
#define DIO_SCANNER_UPDATE_FW_PLUGIN            5017

// Load .SCNCFG file to the scanner
#define DIO_SCANNER_LOAD_CONFIG			5020	

// Get contact status of a scanner
#define DIO_GET_CONTACT_STATUS			5200

//----- Firmware download events ----//	 // SDKCC Ref #8.00
#define RMD_SCANNER_UF_SESS_START		11 // Triggered when flash download session starts 
#define RMD_SCANNER_UF_DL_START			12 // Triggered when component download starts 
#define RMD_SCANNER_UF_DL_PROGRESS		13 // Triggered when block(s) of flash completed 
#define RMD_SCANNER_UF_DL_END			14 // Triggered when component download ends 
#define RMD_SCANNER_UF_SESS_END			15 // Triggered when flash download session ends 
#define RMD_SCANNER_UF_STATUS			16 // Triggered when update error or status
//------FW---------------------------//

//------Configuration Load-----------//
#define RMD_SCANNER_UC_SESS_START		17 // Triggered when configuration load session starts 
#define RMD_SCANNER_UC_PROGRESS			18 // Triggered when configuration load in progress
#define RMD_SCANNER_UC_SESS_END			19 // Triggered when configuration load is completed 
//------CL---------------------------//

//---- PNP Events ----// 	
#define SCANNER_ATTACHED	0	// The system has detected a new device
#define SCANNER_DETACHED	1	// The device has been removed from the system.

typedef struct _DIO_OPCODES
{
	wchar_t* m_opcode_name;
	int m_opcode_value;
	wchar_t* m_inxml;
}DIO_OPCODES,*PDIO_OPCODES;

static  std::vector< DIO_OPCODES> DIOOpCodes = {
	{L"DIO_GET_SCANNERS" , DIO_GET_SCANNERS ,L""},
	{L"DIO_RSM_ATTR_GETALL" , DIO_RSM_ATTR_GETALL ,L"<inArgs>\r\n <scannerID>1</scannerID>\r\n</inArgs>"},
	{L"DIO_RSM_ATTR_GET" , DIO_RSM_ATTR_GET ,L"<inArgs>\r\n <scannerID>1</scannerID>\r\n <cmdArgs>\r\n  <arg-xml>\r\n   <attrib_list>1</attrib_list>\r\n  </arg-xml>\r\n </cmdArgs>\r\n</inArgs>"},
	{L"DIO_RSM_ATTR_GETNEXT" , DIO_RSM_ATTR_GETNEXT , L"<inArgs>\r\n <scannerID>1</scannerID>\r\n <cmdArgs>\r\n  <arg-xml>\r\n   <attrib_list>1</attrib_list>\r\n  </arg-xml>\r\n </cmdArgs>\r\n</inArgs>"},
	{L"DIO_RSM_ATTR_SET" , DIO_RSM_ATTR_SET , L"<inArgs>\r\n <scannerID>1</scannerID>\r\n <cmdArgs>\r\n  <arg-xml>\r\n   <attrib_list>\r\n    <attribute>\r\n     <id>6000</id>\r\n     <datatype>X</datatype>\r\n     <value>2</value>\r\n    </attribute>\r\n   </attrib_list>\r\n  </arg-xml>\r\n </cmdArgs>\r\n</inArgs>"},
	{L"DIO_RSM_ATTR_STORE" , DIO_RSM_ATTR_STORE , L"<inArgs>\r\n <scannerID>1</scannerID>\r\n <cmdArgs>\r\n  <arg-xml>\r\n   <attrib_list>\r\n    <attribute>\r\n     <id>1</id>\r\n     <datatype>F</datatype>\r\n     <value>True</value>\r\n    </attribute>\r\n   </attrib_list>\r\n  </arg-xml>\r\n </cmdArgs>\r\n</inArgs>"},
	{L"DIO_SCANNER_NOT_ON_FILE" , DIO_SCANNER_NOT_ON_FILE , L""},
	{L"DIO_SCANNER_NOF" , DIO_SCANNER_NOF , L""},
	{L"NCR_DIO_SCANNER_NOT_ON_FILE" , NCR_DIO_SCANNER_NOT_ON_FILE , L""},
	{L"NCR_DIO_SCANNER_RESET" , NCR_DIO_SCANNER_RESET , L""},
	{L"NCR_DIO_SCANNER_STATUS" , NCR_DIO_SCANNER_STATUS , L""},
	{L"NCR_DIO_SCANNER_DIRECT", NCR_DIO_SCANNER_DIRECT ,L"<inArgs>\r\n <scannerID>1</scannerID>\r\n <opcode>5004</opcode>\r\n <cmdArgs>\r\n  <arg-xml>\r\n   <attrib_list>\r\n    <attribute>\r\n     <id>6000</id>\r\n     <datatype>X</datatype>\r\n     <value>2</value>\r\n    </attribute>\r\n   </attrib_list>\r\n  </arg-xml>\r\n </cmdArgs>\r\n</inArgs>"},
	{L"NCR_DIO_SCANNER_TONE" , NCR_DIO_SCANNER_TONE ,L"1001" },
	{L"DIO_RTA_GET_SUPPORTED", DIO_RTA_GET_SUPPORTED , L"<inArgs>\r\n <scannerID>1</scannerID>\r\n</inArgs>"},
	{L"DIO_RTA_UNREGISTER", DIO_RTA_UNREGISTER ,L"<inArgs>\r\n <scannerID>1</scannerID>\r\n <cmdArgs>\r\n <arg-xml>\r\n  <rtaevent_list>\r\n   <rtaevent>\r\n    <id>30012</id>\r\n    <stat>7</stat>\r\n   </rtaevent>\r\n   <rtaevent>\r\n    <id>616</id>\r\n    <stat>2</stat>\r\n   </rtaevent>\r\n  </rtaevent_list>\r\n </arg-xml>\r\n </cmdArgs>\r\n</inArgs>"},
	{L"DIO_RTA_GET_EVENT_STATUS", DIO_RTA_GET_EVENT_STATUS ,L"<inArgs>\r\n <scannerID>1</scannerID>\r\n</inArgs>"},
	{L"DIO_RTA_SET_EVENT_STATUS", DIO_RTA_SET_EVENT_STATUS ,L"<inArgs>\r\n <scannerID>1</scannerID>\r\n <cmdArgs>\r\n <arg-xml>\r\n  <rtaevent_list>\r\n   <rtaevent>\r\n    <id>30012</id>\r\n    <stat>7</stat>\r\n    <reported>1</reported>\r\n   </rtaevent>\r\n   <rtaevent>\r\n    <id>616</id>\r\n    <stat>2</stat>\r\n    <reported>0</reported>\r\n   </rtaevent>\r\n  </rtaevent_list>\r\n </arg-xml>\r\n </cmdArgs>\r\n</inArgs>"},
	{L"DIO_RTA_SUSPEND", DIO_RTA_SUSPEND ,L"<inArgs>\r\n <scannerID>1</scannerID>\r\n <cmdArgs>\r\n  <arg-bool>false</arg-bool>\r\n </cmdArgs>\r\n</inArgs>"},
	{L"DIO_RTA_GETSTATE", DIO_RTA_GETSTATE ,L"<inArgs>\r\n <scannerID>1</scannerID>\r\n</inArgs>"},
	{L"DIO_SCANNER_UPDATE_FW_DAT", DIO_SCANNER_UPDATE_FW_DAT ,L"<inArgs>\r\n <scannerID>1</scannerID>\r\n  <cmdArgs>\r\n   <arg-string>C:\\NBRPUCAF.DAT</arg-string>\r\n   <arg-int>2</arg-int>\r\n  </cmdArgs>\r\n</inArgs>"},
	{L"DIO_SCANNER_UPDATE_FW_PLUGIN", DIO_SCANNER_UPDATE_FW_PLUGIN ,L"<inArgs>\r\n <scannerID>1</scannerID>\r\n  <cmdArgs>\r\n   <arg-string>C:\\NBRPUCAF.SCNPLG</arg-string>\r\n   <arg-int>2</arg-int>\r\n  </cmdArgs>\r\n</inArgs>"},
	{L"DIO_SCANNER_LOAD_CONFIG", DIO_SCANNER_LOAD_CONFIG ,L"<inArgs>\r\n <scannerID>1</scannerID>\r\n  <cmdArgs>\r\n   <arg-string>Path to .scncfg file</arg-string>\r\n  </cmdArgs>\r\n </inArgs>"},
	{L"DIO_GET_CONTACT_STATUS", DIO_GET_CONTACT_STATUS, L"<inArgs>\r\n <scannerID>1</scannerID>\r\n</inArgs>"}
};

/////////////////////////////////////////////////////////////////////////////
// CScannerSDK_SampleApp_OPOS_Scanner_Dlg dialog
//{{AFX_INCLUDES()
#include "scanner.h"
#include "oposscanner.h"
#include "afxwin.h"
//}}AFX_INCLUDES

class CScannerSDK_SampleApp_OPOS_Scanner_Dlg : public CDialog
{
// Construction
public:
	short UpdateState();
	short LoadProtocolList();
	CScannerSDK_SampleApp_OPOS_Scanner_Dlg(CWnd* pParent = NULL);	// standard constructor
    short LoadPropertyList();
	CString GetErrorString( long lVal );
// Dialog Data
	//{{AFX_DATA(CScannerSDK_SampleApp_OPOS_Scanner_Dlg)
	enum { IDD = IDD_SCANNERSDK_SAMPLEAPP_OPOS_SCANNER_DIALOG };
	CComboBox	m_ctProp;
	CEdit	m_editScanData;
	CString	m_strProperty;
	CString	m_strReturnValue;
	CString	m_strResultCode;
	long m_ResultCodeExtended;
	CString	m_strScanDataLabel;
	CString m_strScanData;
	long	m_nUIEventCount;
	COPOSScanner	m_ctrlScanner;
	long	m_nGoodScanCount;
	CString m_statisticsFilter; 
	//}}AFX_DATA

	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CScannerSDK_SampleApp_OPOS_Scanner_Dlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	BOOL m_bIsOpen;
	HICON m_hIcon;

	// Generated message map functions
	//{{AFX_MSG(CScannerSDK_SampleApp_OPOS_Scanner_Dlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	afx_msg void OnDataEventScanner1(long lStatus);
	afx_msg void OnOpenSO();
	afx_msg void OnUpdateEdit(CCmdUI *pCmdUI);
	afx_msg void OnDeviceEnableButton();
	afx_msg void OnDeviceDisableButton();
	afx_msg void OnSelchangePropertiesCombo();
	afx_msg void OnSetButton();
	afx_msg void OnClaimButton();
	afx_msg void OnReleaseButton();
	afx_msg void OnCheckHealthButton();
	afx_msg void OnClearInputButton();
	afx_msg void OnEventEnableButton();
	afx_msg void OnClButton();
	afx_msg void OnDecodeButton();
	afx_msg void OnRetrievButton();
	afx_msg void OnUpdateStatisButton();
	afx_msg void OnResetStatButton();
	afx_msg void OnInputButton();
	afx_msg void OnCancelOverride(); 
	DECLARE_EVENTSINK_MAP()
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
private:
	long m_nEventCount;
	CString GetScanDataType(long p_nLabelType);
	CString GetStringWithNonPrintable(CString str);
	void ClearGUI();
	long m_nReturnValue;
	long m_nResultCode;
	CString Action;
	CString value;
	BOOL IsOpen;
    int m_iScanCount;
public:
	// DataEvent auto enablec check box
	CButton m_check_DataEventAutoenable;
	afx_msg void OnBnClickedCheckAutoevtenable();
	// Tex box to hold the scan count
	CEdit m_edit_ScanCount;
private:
	int SetupDirectIO(void);
	PDIO_OPCODES m_pdioSelectedItem;
	void PrintLog(CString logMessage);
	CString CurrentTime();
	CString scannerProfile; 
public:
	afx_msg void OnCbnSelchangeComboDioOpcodes();
	// Default Scanner ID XML for DIO commands
	char* m_defaultScannerIDXML;
	int m_iFirstScannerID;
	afx_msg void OnBnClickedButtonExecute();
	CEdit m_editOutXML;
	CEdit m_editInXml;
	CEdit m_editLogView;
	afx_msg void OnBnClickedButtonClear();
	CEdit m_editCSstatus;
	afx_msg void OnBnClickedButtonCheckhealth();
	afx_msg void OnBnClickedButtonChIntercative();
	void StatusUpdateEventScanner1(long Data);
	afx_msg void OnEnChangeStatisticsFilter(); 
	void DirectIOEventScanner1(long EventNumber, long* pData, BSTR* pString);
	afx_msg void OnBnClickedClearLog();
	afx_msg void OnBnClickedButtonCopy();
	CEdit m_editHealthCheckText;
	afx_msg void OnBnClickedButtonCheckHealthText();
	CEdit m_copyButton;
	afx_msg void OnEnChangeEditClaimTimeout();
	// Last valid claim timeout value entered by the user
	CString m_lastValidClaimTimeout;
	afx_msg void OnBnClickedClearDecodedData();
};



