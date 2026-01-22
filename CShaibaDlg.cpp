#include "pch.h"
#include "CShaibaDlg.h"
#include "resource.h"
#include <algorithm>
#include "KompasBuilder.h"

IMPLEMENT_DYNAMIC(CShaibaDlg, CDialogEx)

CShaibaDlg::CShaibaDlg(CWnd* pParent) : CDialogEx(IDD_DIALOG_SHAIBA, pParent) {}
CShaibaDlg::~CShaibaDlg() {}

void CShaibaDlg::DoDataExchange(CDataExchange* pDX)
{
    CDialogEx::DoDataExchange(pDX);
    DDX_Control(pDX, IDC_COMBO1, m_combo_d);
    DDX_Control(pDX, IDC_COMBO2, m_combo_D);
    DDX_Control(pDX, IDC_COMBO3, m_combo_s);
}

BEGIN_MESSAGE_MAP(CShaibaDlg, CDialogEx)
    ON_CBN_SELCHANGE(IDC_COMBO1, &CShaibaDlg::OnCbnSelchangeCombo_d)
    ON_CBN_SELCHANGE(IDC_COMBO2, &CShaibaDlg::OnCbnSelchangeCombo_D)
    ON_CBN_SELCHANGE(IDC_COMBO3, &CShaibaDlg::OnCbnSelchangeCombo_s)
    ON_BN_CLICKED(IDC_BUTTON1, &CShaibaDlg::OnBnClickedButton1)
END_MESSAGE_MAP()


int ReadIntFromCombo(CComboBox& combo)
{
    int sel = combo.GetCurSel();
    if (sel == CB_ERR)
        return 0;

    CString text;
    combo.GetLBText(sel, text);

    return _wtoi(text);   // CString → int
}

double ReadDoubleFromCombo(CComboBox& combo)
{
    int sel = combo.GetCurSel();
    if (sel == CB_ERR)
        return 0.0;

    CString text;
    combo.GetLBText(sel, text);

    return _wtof(text);   // CString → double
}
// ---------- helpers ----------
CString CShaibaDlg::Cur(CComboBox& cb)
{
    int i = cb.GetCurSel();
    if (i == CB_ERR) return L"";
    CString s; cb.GetLBText(i, s);
    return s;
}

void CShaibaDlg::Fill(CComboBox& cb, std::initializer_list<LPCWSTR> items)
{
    cb.ResetContent();
    for (auto s : items) cb.AddString(s);
    if (cb.GetCount() > 0) cb.SetCurSel(0);
}

void CShaibaDlg::FillKeep(CComboBox& cb, std::initializer_list<LPCWSTR> items, const CString& keep)
{
    cb.ResetContent();
    int sel = -1, k = 0;
    for (auto s : items)
    {
        int idx = cb.AddString(s);
        if (keep == s) sel = idx;
        k++;
    }
    if (cb.GetCount() > 0) cb.SetCurSel(sel >= 0 ? sel : 0);
}

// d -> D + s
void CShaibaDlg::UpdateD()
{
    if (m_lock) return;
    m_lock = true;

    CString d = Cur(m_combo_d);
    CString keepD = Cur(m_combo_D);

    if (d == L"5")  FillKeep(m_combo_D, { L"14" }, keepD);
    else if (d == L"8")  FillKeep(m_combo_D, { L"14" }, keepD);
    else if (d == L"10") FillKeep(m_combo_D, { L"14" }, keepD);

    else if (d == L"12") FillKeep(m_combo_D, { L"18", L"20", L"24" }, keepD);

    else if (d == L"14") FillKeep(m_combo_D, { L"20", L"24" }, keepD);

    else if (d == L"16") FillKeep(m_combo_D, { L"24" }, keepD);

    else if (d == L"18") FillKeep(m_combo_D, { L"30" }, keepD);

    else if (d == L"20") FillKeep(m_combo_D, { L"38" }, keepD);

    else if (d == L"22") FillKeep(m_combo_D, { L"34", L"38" }, keepD);

    else if (d == L"24") FillKeep(m_combo_D, { L"34", L"38" }, keepD);

    else if (d == L"26") FillKeep(m_combo_D, { L"38" }, keepD);

    else if (d == L"30") FillKeep(m_combo_D, { L"38", L"44", L"48" }, keepD);

    else if (d == L"32") FillKeep(m_combo_D, { L"48" }, keepD);

    else m_combo_D.ResetContent();

    UpdateS();       // после обновления D пересчитать s (по твоей логике)
    m_lock = false;
}


// (d,D) -> s
void CShaibaDlg::UpdateS()
{
    CString d = Cur(m_combo_d);
    CString D = Cur(m_combo_D);
    CString keeps = Cur(m_combo_s);

    // (d,D) -> s (ЗАПОЛНИ ПО ТАБЛИЦЕ)
    if (D == L"14")                      FillKeep(m_combo_s, { L"1.5" }, keeps);
    else if (d == L"12")                 FillKeep(m_combo_s, { L"1.5" }, keeps);
    else if (D == L"20" || D == L"24" ||
        D == L"30" || D == L"34" ||
        D == L"38")                 FillKeep(m_combo_s, { L"2.0" }, keeps);
    else if (D == L"44" || D == L"48")   FillKeep(m_combo_s, { L"3.0" }, keeps);
    else                                 m_combo_s.ResetContent();
}

void CShaibaDlg::OnCbnSelchangeCombo_d() { UpdateD(); }
void CShaibaDlg::OnCbnSelchangeCombo_D() { if (!m_lock) { m_lock = true; UpdateS(); m_lock = false; } }

BOOL CShaibaDlg::OnInitDialog()
{
    CDialogEx::OnInitDialog();

    // d (из твоей таблицы)
    Fill(m_combo_d, { L"5",L"8",L"10",L"12",L"14",L"16",L"18",L"20",L"22",L"24",L"26",L"28",L"30",L"32" });

    UpdateD();
    return TRUE;
}

void CShaibaDlg::OnBnClickedButton1()
{
    UpdateData(TRUE); // забираем данные из edit-полей в переменные

    int d = ReadIntFromCombo(m_combo_d);
    int D = ReadIntFromCombo(m_combo_D);
    double s = ReadDoubleFromCombo(m_combo_s);

    if (!BuildShaibaInKompas(d, D, s, false))
        return;
}
