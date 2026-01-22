#pragma once
#include "afxdialogex.h"
#include <vector>

class CShaibaDlg : public CDialogEx
{
    DECLARE_DYNAMIC(CShaibaDlg)

public:
    CShaibaDlg(CWnd* pParent = nullptr);
    virtual ~CShaibaDlg();

#ifdef AFX_DESIGN_TIME
    enum { IDD = IDD_DIALOG_SHAIBA };
#endif

protected:
    virtual void DoDataExchange(CDataExchange* pDX);
    DECLARE_MESSAGE_MAP()


public:
    CComboBox m_combo_d, m_combo_D, m_combo_s;

    afx_msg void OnCbnSelchangeCombo_d();
    afx_msg void OnCbnSelchangeCombo_D();
    afx_msg void OnCbnSelchangeCombo_s() {} // ничего

    virtual BOOL OnInitDialog();

private:
    bool m_lock = false;

    void UpdateD(); // d -> D + s
    void UpdateS(); // (d,D) -> s

    static CString Cur(CComboBox& cb);
    static void Fill(CComboBox& cb, std::initializer_list<LPCWSTR> items);
    static void FillKeep(CComboBox& cb, std::initializer_list<LPCWSTR> items, const CString& keep);
    void Updated();
public:
    afx_msg void OnBnClickedButton1();
    void SetSForParam(const CString& D, const CString& d, double& s);
    bool ShaibaForSborka(int D, ksDocument3DPtr& outDoc3D1, ksDocument3DPtr& outDoc3D2);
};
