#pragma once
#include "afxdialogex.h"


// Диалоговое окно CGaikaDlg

class CGaikaDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CGaikaDlg)

public:
	CGaikaDlg(CWnd* pParent = nullptr);   // стандартный конструктор
	virtual ~CGaikaDlg();

// Данные диалогового окна
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_GAIKA_DLG };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // поддержка DDX/DDV

	BOOL OnInitDialog();

	DECLARE_MESSAGE_MAP()
public:
	int m_exec;
	int m_d;

	CString m_thread; 
	double m_D;
	double m_s;
	int m_l;
	int m_m;

	CComboBox m_combo_d;
	CListBox m_listParams;
	
private:
	void FillParamsList();

	bool ApplyTableCommon(); // находит резьбу, D, s, и ОБА l (или одно l)

public:
	afx_msg void OnBnClickedOk();
	afx_msg void OnCbnSelchangeCombo1();
	afx_msg void OnBnClickedBuild();
	bool GailkaForSborka(int sb_d1, ksDocument3DPtr& outDoc3D, int isp);
};
