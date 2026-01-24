#pragma once
#include "afxdialogex.h"


// Диалоговое окно CSborkaDlg

class CSborkaDlg : public CDialogEx
{
	DECLARE_DYNAMIC(CSborkaDlg)

public:
	CSborkaDlg(CWnd* pParent = nullptr);   // стандартный конструктор
	virtual ~CSborkaDlg();

// Данные диалогового окна
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_SB_DLG };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // поддержка DDX/DDV

	DECLARE_MESSAGE_MAP()
public:
	CComboBox m_combo_size;
	CListBox m_list_param;
	afx_msg void OnCbnSelchangeComboSbIsp();
	afx_msg

	//void SaveSome(ksDocument3DPtr doc3D, CString name, CString format);
	CString SaveSome(ksDocument3DPtr doc3D, const CString& name, const CString& format);
	void OnBnClickedBuild();
	virtual BOOL OnInitDialog();

	CString diam_param;
	int shaiba1, shaiba2, tpsize;
	int d, d1, D1, L_max, B, B1, rez1;
	double d2, D, rez2;
private:
	void FillParamsList();

	bool ApplyTableCommon();
public:
	afx_msg void OnBnClickedOk();
	CComboBox m_combo_gisp;
	afx_msg void OnCbnSelchangeComboGisp();
	int isp = 1;
	CString savePath;
	afx_msg void OnSbMenu();
};
