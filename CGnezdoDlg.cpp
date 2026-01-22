// CGnezdoDlg.cpp: файл реализации
//

#include "pch.h"
#include "kursovaya2.h"
#include "afxdialogex.h"
#include "CGnezdoDlg.h"
#include "KompasBuilder.h"


// Диалоговое окно CGnezdoDlg

IMPLEMENT_DYNAMIC(CGnezdoDlg, CDialogEx)

CGnezdoDlg::CGnezdoDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_DIALOG_GNEZDA, pParent)
{

}

CGnezdoDlg::~CGnezdoDlg()
{
}

void CGnezdoDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_COMBO_L, m_combo_l);
	DDX_Control(pDX, IDC_LIST_OST, m_list_ost);
}


BEGIN_MESSAGE_MAP(CGnezdoDlg, CDialogEx)
	ON_CBN_SELCHANGE(IDC_COMBO_L, &CGnezdoDlg::OnCbnSelchangeComboL)
    ON_BN_CLICKED(IDC_BUILD_BTN, &CGnezdoDlg::OnBnClickedBuildBtn)
END_MESSAGE_MAP()


// Обработчики сообщений CGnezdoDlg

void CGnezdoDlg::OnCbnSelchangeComboL()
{
    FillParamsList();
}

BOOL CGnezdoDlg::OnInitDialog()
{
    CDialogEx::OnInitDialog();

    // 1. Заполняем ComboBox значениями d
     m_combo_l.ResetContent();

     m_combo_l.AddString(L"18");
     m_combo_l.AddString(L"26");
     m_combo_l.AddString(L"35");
     m_combo_l.AddString(L"39");


    // 3. Выбираем в ComboBox значение m_d
    CString s;
    s.Format(L"%d", m_l);

    int index =  m_combo_l.FindStringExact(-1, s);
    if (index >= 0)
         m_combo_l.SetCurSel(index);
    else
         m_combo_l.SetCurSel(0);

    // 4. Заполняем список параметров
    FillParamsList();

    return TRUE;
}

void CGnezdoDlg::FillParamsList()
{
    // Считать выбранный d из ComboBox
    int sel = m_combo_l.GetCurSel();
    if (sel < 0)
        return;

    CString text;
    m_combo_l.GetLBText(sel, text);
    m_l = _wtoi(text);

    m_list_ost.ResetContent();

    if (!ApplyTableCommon())
    {
        m_list_ost.AddString(L"Нет данных для выбранного d");
        return;
    }

    CString line;


    line.Format(L"d = %d", m_d);
    m_list_ost.AddString(line);

    line.Format(L"d1 = %.1f", m_d1);
    m_list_ost.AddString(line);

    line.Format(L"d2 = %d", m_d2);
    m_list_ost.AddString(line);

    line.Format(L"Обозначение резьбы: %s", (LPCTSTR)m_thread);
    m_list_ost.AddString(line);

    line.Format(L"D = %d", m_D);
    m_list_ost.AddString(line);

    line.Format(L"D1 = %d", m_D1);
    m_list_ost.AddString(line);

    line.Format(L"D2 = %d", m_D2);
    m_list_ost.AddString(line);

    line.Format(L"B1 = %d", m_B1);
    m_list_ost.AddString(line);

    line.Format(L"l = %d", m_l);
    m_list_ost.AddString(line);
}

bool CGnezdoDlg::ApplyTableCommon()
{
    // По m_d заполняем: m_thread, m_D, m_s, а m_l берём по m_exec (1/2)
    // Если d не найден — return false



    switch (m_l)
    {
    case 18: m_thread = L"M16x1";   m_d = 8; m_d1 = 4.5; m_d2 = 8; m_D = 20; m_D1 = 34; m_D2 = 46; m_B1 = 42, m_int_thread = 16; break;
    case 26: m_thread = L"M27x1.5";   m_d = 16; m_d1 = 5.5; m_d2 = 10; m_D = 32; m_D1 = 46; m_D2 = 60; m_B1 = 57, m_int_thread = 27; break;
    case 35: m_thread = L"M42x2";   m_d = 28; m_d1 = 6.6; m_d2 = 12; m_D = 46; m_D1 = 62; m_D2 = 78; m_B1 = 73, m_int_thread = 42; break;
    case 39: m_thread = L"M52x2";   m_d = 38; m_d1 = 6.6; m_d2 = 12; m_D = 58; m_D1 = 76; m_D2 = 95; m_B1 = 90, m_int_thread = 52; break;
    
    default:
        return false;
    }

    return true;
}


void CGnezdoDlg::OnBnClickedBuildBtn()
{
    // 1) Считываем l из ComboBox
    int sel = m_combo_l.GetCurSel();
    if (sel < 0)
    {
        AfxMessageBox(L"Выберите значение d.");
        return;
    }

    CString text;
    m_combo_l.GetLBText(sel, text);
    m_l = _wtoi(text);

    // 2) Подставляем остальные параметры по таблице
    if (!ApplyTableCommon())
    {
        AfxMessageBox(L"Нет данных таблицы для выбранного d.");
        return;
    }

     /*3) Запуск построения в KOMPAS*/
    bool ok = BuildGnezdoInKompas(m_thread, m_d, m_d1, m_d2, m_D, m_D1, m_D2, m_B1, m_l, m_int_thread, false);
    if (!ok)
    {
        AfxMessageBox(L"Построение не выполнено (ошибка запуска KOMPAS или создания документа).");
    }

}

bool CGnezdoDlg::GnezdoForSborka(int sb_d1, ksDocument3DPtr& outDoc3D)
{
    switch(sb_d1)
    {
    case 16: m_l = 18; break;
    case 27: m_l = 26; break;
    case 42: m_l = 35; break;
    case 52: m_l = 39; break;
    
    default:
        AfxMessageBox(L"неправильный параметр ml.");
        return false;
    }
    ApplyTableCommon();
    bool ok = BuildGnezdoInKompas(m_thread, m_d, m_d1, m_d2, m_D, m_D1, m_D2, m_B1, m_l, m_int_thread, true, outDoc3D);
    if (!ok)
    {
        AfxMessageBox(L"Построение не выполнено (ошибка запуска KOMPAS или создания документа).");
    }
    return true;

}
