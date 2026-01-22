#pragma once
#include "afxdialogex.h"


// Диалоговое окно CGnezdoDlg

class CGnezdoDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CGnezdoDlg)

public:
	CGnezdoDlg(CWnd* pParent = nullptr);   // стандартный конструктор
	virtual ~CGnezdoDlg();

// Данные диалогового окна
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG_GNEZDA };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // поддержка DDX/DDV

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnCbnSelchangeComboL();
	CComboBox m_combo_l;
	CListBox m_list_ost;
	virtual BOOL OnInitDialog();

	void FillParamsList();

	bool ApplyTableCommon();


	int m_d, m_d2, m_D, m_D1, m_D2, m_B1, m_l, m_int_thread;
	double m_d1;
	CString m_thread;

	afx_msg void OnBnClickedBuildBtn();
	bool GnezdoForSborka(int sb_d1, ksDocument3DPtr& outDoc3D);
};
