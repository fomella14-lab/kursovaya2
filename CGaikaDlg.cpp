// CGaikaDlg.cpp: файл реализации
//

#include "pch.h"
#include "kursovaya2.h"
#include "afxdialogex.h"
#include "CGaikaDlg.h"
#include "KompasBuilder.h"

// Диалоговое окно CGaikaDlg

IMPLEMENT_DYNAMIC(CGaikaDlg, CDialogEx)

CGaikaDlg::CGaikaDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_GAIKA_DLG, pParent)
    , m_exec(1)
    , m_d(10)
{

}

CGaikaDlg::~CGaikaDlg()
{
}

void CGaikaDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_COMBO1, m_combo_d);
	DDX_Control(pDX, IDC_LIST1, m_listParams);
}


BEGIN_MESSAGE_MAP(CGaikaDlg, CDialogEx)
    ON_BN_CLICKED(IDOK, &CGaikaDlg::OnBnClickedOk)
    ON_CBN_SELCHANGE(IDC_COMBO1, &CGaikaDlg::OnCbnSelchangeCombo1)
    ON_BN_CLICKED(IDC_BUILD, &CGaikaDlg::OnBnClickedBuild)
END_MESSAGE_MAP()


// Обработчики сообщений CGaikaDlg

BOOL CGaikaDlg::OnInitDialog()
{
    CDialogEx::OnInitDialog();

    // 1. Заполняем ComboBox значениями d
    m_combo_d.ResetContent();

    m_combo_d.AddString(L"10");
    m_combo_d.AddString(L"14");
    m_combo_d.AddString(L"20");
    m_combo_d.AddString(L"25");
    m_combo_d.AddString(L"32");
    m_combo_d.AddString(L"40");
    m_combo_d.AddString(L"45");
    m_combo_d.AddString(L"60");
    m_combo_d.AddString(L"80");

    

    // 3. Выбираем в ComboBox значение m_d
    CString s;
    s.Format(L"%d", m_d);

    int index = m_combo_d.FindStringExact(-1, s);
    if (index >= 0)
        m_combo_d.SetCurSel(index);
    else
        m_combo_d.SetCurSel(0);

    // 4. Заполняем список параметров
    FillParamsList();

    return TRUE;
}

void CGaikaDlg::FillParamsList()
{
    // Считать выбранный d из ComboBox
    int sel = m_combo_d.GetCurSel();
    if (sel < 0)
        return;

    CString text;
    m_combo_d.GetLBText(sel, text);
    m_d = _wtoi(text);

    m_listParams.ResetContent();

    if (!ApplyTableCommon())
    {
        m_listParams.AddString(L"Нет данных для выбранного d");
        return;
    }

    CString line;

    line.Format(L"Исполнение: %d", m_exec);
    m_listParams.AddString(line);

    line.Format(L"d = %d", m_d);
    m_listParams.AddString(line);

    line.Format(L"Обозначение резьбы: %s", (LPCTSTR)m_thread);
    m_listParams.AddString(line);

    line.Format(L"D = %.1f", m_D);
    m_listParams.AddString(line);

    line.Format(L"s = %.1f", m_s);
    m_listParams.AddString(line);

    line.Format(L"l = %.1d", m_l);
    m_listParams.AddString(line);
}

void CGaikaDlg::OnBnClickedOk()
{
    int sel = m_combo_d.GetCurSel();
    if (sel >= 0)
    {
        CString text;
        m_combo_d.GetLBText(sel, text);
        m_d = _wtoi(text);
    }

    if (!ApplyTableCommon())
    {
        AfxMessageBox(L"Нет данных таблицы для выбранного d.");
        return;
    }

    CDialogEx::OnOK();
}


void CGaikaDlg::OnCbnSelchangeCombo1()
{
    FillParamsList();
}

bool CGaikaDlg::ApplyTableCommon()
{
    // По m_d заполняем: m_thread, m_D, m_s, а m_l берём по m_exec (1/2)
    // Если d не найден — return false

    double l1 = 0.0;
    double l2 = 0.0;

    switch (m_d)
    {
    case 10: m_thread = L"M16x1";   m_m = 16; m_D = 21.9;  m_s = 19; l1 = 17; l2 = 21; break;
    case 14: m_thread = L"M20x1";   m_m = 20; m_D = 25.4;  m_s = 22; l1 = 19; l2 = 23; break;
    case 20: m_thread = L"M27x1,5"; m_m = 27; m_D = 36.9;  m_s = 32; l1 = 23; l2 = 28; break;
    case 25: m_thread = L"M33x1,5"; m_m = 33; m_D = 41.6;  m_s = 36; l1 = 23; l2 = 28; break;
    case 32: m_thread = L"M42x2";   m_m = 42; m_D = 53.0;  m_s = 46; l1 = 32; l2 = 37; break;
    case 40: m_thread = L"M52x2";   m_m = 52; m_D = 63.5;  m_s = 55; l1 = 34; l2 = 41; break;
    case 45: m_thread = L"M60x3";   m_m = 60; m_D = 75.0;  m_s = 65; l1 = 37; l2 = 46; break;
    case 60: m_thread = L"M76x3";   m_m = 76; m_D = 92.4;  m_s = 80; l1 = 40; l2 = 49; break;
    case 80: m_thread = L"M90x3";   m_m = 90; m_D = 103.9; m_s = 90; l1 = 41; l2 = 50; break;
    default:
        return false;
    }

    if (m_exec == 1)
        m_l = l1;
    else
        m_l = l2;

    return true;
}

void CGaikaDlg::OnBnClickedBuild()
{
    // 1) Считываем d из ComboBox
    int sel = m_combo_d.GetCurSel();
    if (sel < 0)
    {
        AfxMessageBox(L"Выберите значение d.");
        return;
    }

    CString text;
    m_combo_d.GetLBText(sel, text);
    m_d = _wtoi(text);

    // 2) Подставляем остальные параметры по таблице (резьба, D, s, l)
    if (!ApplyTableCommon())
    {
        AfxMessageBox(L"Нет данных таблицы для выбранного d.");
        return;
    }

    // 3) Запуск построения в KOMPAS
    bool ok = BuildGaikaInKompas(m_exec, m_m, m_d, m_thread, m_D, m_s, m_l, false);
    if (!ok)
    {
        AfxMessageBox(L"Построение не выполнено (ошибка запуска KOMPAS или создания документа).");
    }
}

bool CGaikaDlg::GailkaForSborka(int sb_d1, ksDocument3DPtr& outDoc3D, int isp)
{
    switch (sb_d1)
    {
    case 16: m_d = 10; break;
    case 27: m_d = 20; break;
    case 42: m_d = 32; break;
    case 52: m_d = 40; break;

    default:
        AfxMessageBox(L"неправильный параметр d.");
        return false;
    }
    ApplyTableCommon();
    bool ok = BuildGaikaInKompas(isp, m_m, m_d, m_thread, m_D, m_s, m_l, true, outDoc3D);
    if (!ok)
    {
        AfxMessageBox(L"Построение не выполнено (ошибка запуска KOMPAS или создания документа).");
    }
    return true;
}