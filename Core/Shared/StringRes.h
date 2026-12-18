#if !defined(AFX_STRING_RESOURCES_H__5951FDE6_508A_4A9D_A55D_D16EB026AEF7__INCLUDED_)
#define AFX_STRING_RESOURCES_H__5951FDE6_508A_4A9D_A55D_D16EB026AEF7__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// stringres.h : header file
//

static CString BTN_OK(_T("OK"));
static CString BTN_CANCEL(_T("Cancel"));
static CString BTN_CLOSE(_T("Close"));

static CString ABOUT_TITLE(_T("About"));

static CString MISC_ELLIPSIS(_T("..."));

static CString FILTER_ALLFILES(_T("All Files (*.*)|*.*||"));

static CString TIME_YEARS(_T("Y (years)"));
static CString TIME_MONTHS(_T("M (months)"));
static CString TIME_WEEKS(_T("W (weeks)"));
static CString TIME_WEEKDAYS(_T("d (weekdays)"));
static CString TIME_DAYS(_T("D (days)"));
static CString TIME_HOURS(_T("H (hours)"));
static CString TIME_MINS(_T("m (minutes)"));
static CString TIME_UNITS(_T("Time Units"));

static const TCHAR TIME_YEAR_ABBREV = 'Y';
static const TCHAR TIME_MONTH_ABBREV = 'M';
static const TCHAR TIME_WEEK_ABBREV = 'W';
static const TCHAR TIME_DAY_ABBREV = 'D';
static const TCHAR TIME_WEEKDAY_ABBREV = 'd';
static const TCHAR TIME_HOUR_ABBREV = 'H';
static const TCHAR TIME_MIN_ABBREV = 'm';

static CString FILEEDIT_ASSOCAPPFAILURE(_T("The application associated with '%s'\ncould not be launched.\n\nPlease check the file associations in Explorer before trying again."));
static CString FILEEDIT_FILEOPENFAILED(_T("'%s' could not be opened (%d).\n\nPlease check that the file exists and that you have the appropriate access rights before trying again."));
static CString FILEEDIT_FILENOTFOUND(_T("'%s' could not be found."));
static CString FILEEDIT_BROWSE(_T("Browse"));
static CString FILEEDIT_BROWSE_TITLE(_T("Select File"));
static CString FILEEDIT_SELECTFOLDER(_T("Select Folder"));
static CString FILEEDIT_VIEW(_T("View"));
static CString FILEEDIT_VIEWFOLDER(_T("View Folder"));

static CString PASSWORD_ENTERPWD(_T("Enter Password:"));
static CString PASSWORD_CONFIRMPWD(_T("Confirm Password:"));
static CString PASSWORD_TITLE(_T("Password Required"));
static CString PASSWORD_CONFIRMFAILED(_T("Unfortunately the confirmation did not match the password.\n\nPlease try again."));
static CString PASSWORD_CONFIRMFAILED_TITLE(_T("Password Confirmation Incorrect"));

static CString ENCRYPT_NOTINSTALLED(_T("The file '%s' is encrypted, but you do not have the necessary components installed to decrypt it."));
static CString ENCRYPT_ENTERPWD(_T("The file '%s' is encrypted.\n\nPlease enter your password below."));
static CString ENCRYPT_DECRYPTFAILED(_T("The file '%s' could not be decrypted using the supplied password.\n\nWound you like to try again?"));

// static CString (_T(""));
// static CString (_T(""));
// static CString (_T(""));
// static CString (_T(""));
// static CString (_T(""));


#endif // AFX_SHARED_STRING_RESOURCES_H__5951FDE6_508A_4A9D_A55D_D16EB026AEF7__INCLUDED_