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
	afx_msg void OnBnClickedBuild();
};
