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

BOOL CShaibaDlg::OnInitDialog()
{
    CDialogEx::OnInitDialog();

    // d (из твоей таблицы)
    Fill(m_combo_d, { L"5",L"8",L"10",L"12",L"14",L"16",L"18",L"20",L"22",L"24",L"26",L"28",L"30",L"32" });

    UpdateD();
    return TRUE;
}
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

void CShaibaDlg::Updated()
{
    if (m_lock) return;
    m_lock = true;

    CString keepd = Cur(m_combo_d);
    CString D = Cur(m_combo_D);

    if (D == L"14")
        FillKeep(m_combo_d, { L"8" }, keepd);

    else if (D == L"24")
        FillKeep(m_combo_d, { L"12", L"14", L"16" }, keepd);

    else if (D == L"38")
        FillKeep(m_combo_d, { L"20", L"22", L"24", L"26", L"28", L"18" }, keepd);

    else if (D == L"48")
        FillKeep(m_combo_d, { L"30", L"32", L"38" }, keepd);

    m_lock = false;
}

// d -> D + s
void CShaibaDlg::UpdateD()
{
    if (m_lock) return;
    m_lock = true;

    CString d = Cur(m_combo_d);
    CString keepD = Cur(m_combo_D);

    if (((d == L"5") + (d == L"8") + (d == L"10")) == 1)  FillKeep(m_combo_D, { L"14" }, keepD);

    else if (d == L"12") FillKeep(m_combo_D, { L"18", L"20", L"24" }, keepD);

    else if (d == L"14") FillKeep(m_combo_D, { L"20", L"24" }, keepD);

    else if (d == L"16") FillKeep(m_combo_D, { L"24" }, keepD);

    else if (d == L"18") FillKeep(m_combo_D, { L"24", L"30" }, keepD);

    else if (d == L"20") FillKeep(m_combo_D, { L"38" }, keepD);

    else if (d == L"22") FillKeep(m_combo_D, { L"34", L"38" }, keepD);

    else if (d == L"24") FillKeep(m_combo_D, { L"34", L"38" }, keepD);

    else if ((d == L"28") + (d == L"26")>=1) FillKeep(m_combo_D, { L"38" }, keepD);

    else if (d == L"30") FillKeep(m_combo_D, { L"38", L"44", L"48" }, keepD);

    else if (d == L"32") FillKeep(m_combo_D, { L"48" }, keepD);

    else m_combo_D.ResetContent();

    //UpdateS();       // после обновления D пересчитать s (по твоей логике)
    m_lock = false;
    UpdateS();

}


// (d,D) -> s
void CShaibaDlg::UpdateS()
{
    if (m_lock) return;
    m_lock = true;

    CString d = Cur(m_combo_d);
    CString keeps = Cur(m_combo_s);

    if ((d == L"5") || (d == L"8"))
        FillKeep(m_combo_s, { L"1.5" }, keeps);
    else if ((d == L"10") || (d == L"12") || (d == L"14") || (d == L"16") || (d == L"18") ||
        (d == L"20") || (d == L"22") || (d == L"24") || (d == L"26") || (d == L"28"))
        FillKeep(m_combo_s, { L"2.0" }, keeps);
    else if ((d == L"30") || (d == L"32"))
        FillKeep(m_combo_s, { L"3.0" }, keeps);
    else
        m_combo_s.ResetContent();

    m_lock = false;
}

void CShaibaDlg::OnCbnSelchangeCombo_d() { UpdateD(); }
void CShaibaDlg::OnCbnSelchangeCombo_D() { if (!m_lock) { m_lock = true; UpdateS(); m_lock = false; } }



void CShaibaDlg::OnBnClickedButton1()
{
    UpdateData(TRUE); // забираем данные из edit-полей в переменные

    int d = ReadIntFromCombo(m_combo_d);
    int D = ReadIntFromCombo(m_combo_D);
    double s = ReadDoubleFromCombo(m_combo_s);

    if (!BuildShaibaInKompas(d, D, s, false))
        return;
}

void CShaibaDlg::SetSForParam(const CString& D, const CString& d, double& s)
{
    int id = m_combo_d.FindStringExact(-1, d);
    if (id != CB_ERR) m_combo_d.SetCurSel(id);

    int iD = m_combo_D.FindStringExact(-1, D);
    if (iD != CB_ERR) m_combo_D.SetCurSel(iD);

    UpdateS();
    m_combo_s.SetCurSel(0);
    s = ReadDoubleFromCombo(m_combo_s);
}

static std::vector<int> GetAllowed_d_For_D(int D)
{
    switch (D)
    {
    case 14: return { 8 };                     
    case 24: return { 12, 14, 16 };
    case 38: return { 18, 20, 22, 24, 26, 28 };
    case 48: return { 30, 32, 38 };              
    default: return {};
    }
}

static double GetS_For_d(int d)
{
    if (d == 5 || d == 8) return 1.5;
    if (d == 10 || d == 12 || d == 14 || d == 16 || d == 18 || d == 20 ||
        d == 22 || d == 24 || d == 26 || d == 28) return 2.0;
    if (d == 30 || d == 32) return 3.0;
    return 0.0;
}

bool CShaibaDlg::ShaibaForSborka(int D, ksDocument3DPtr& outDoc3D1, ksDocument3DPtr& outDoc3D2)
{
    auto ds = GetAllowed_d_For_D(D);
    if (ds.empty())
    {
        AfxMessageBox(L"Для этого D нет допустимых d.");
        return false;
    }

    // нужны “два первых”
    int d0 = ds[0];
    int d1 = (ds.size() >= 2) ? ds[1] : ds[0];

    // шайба 1
    double s0 = GetS_For_d(d0);
    if (s0 <= 0.0)
    {
        AfxMessageBox(L"Не удалось определить s по d0.");
        return false;
    }
    if (!BuildShaibaInKompas(d0, D, s0, true, outDoc3D1))
        return false;

    // шайба 2
    double s1 = GetS_For_d(d1);
    if (s1 <= 0.0)
    {
        AfxMessageBox(L"Не удалось определить s по d1.");
        return false;
    }
    if (!BuildShaibaInKompas(d1, D, s1, true, outDoc3D2))
        return false;

    return true;
}
