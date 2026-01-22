// CSborkaDlg.cpp: файл реализации
//

#include "pch.h"
#include "kursovaya2.h"
#include "afxdialogex.h"
#include "CSborkaDlg.h"


// Диалоговое окно CSborkaDlg

IMPLEMENT_DYNAMIC(CSborkaDlg, CDialogEx)

CSborkaDlg::CSborkaDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_SB_DLG, pParent)
{

}

CSborkaDlg::~CSborkaDlg()
{
}

void CSborkaDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_COMBO_SB_ISP, m_combo_size);
	DDX_Control(pDX, IDC_LIST_SB, m_list_param);
}


BEGIN_MESSAGE_MAP(CSborkaDlg, CDialogEx)
	ON_CBN_SELCHANGE(IDC_COMBO_SB_ISP, &CSborkaDlg::OnCbnSelchangeComboSbIsp)
	ON_BN_CLICKED(IDC_BUTTON_BUILD, &CSborkaDlg::OnBnClickedBuild)
END_MESSAGE_MAP()


// Обработчики сообщений CSborkaDlg

void CSborkaDlg::OnCbnSelchangeComboSbIsp()
{
	// TODO: добавьте свой код обработчика уведомлений
}

void CSborkaDlg::OnBnClickedBuild()
{
	// TODO: добавьте свой код обработчика уведомлений
}
