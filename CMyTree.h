#pragma once
#include "pch.h"   

// Просмотр CMyTree

class CMyTree : public CTreeView
{
	DECLARE_DYNCREATE(CMyTree)

protected:
	CMyTree();           // защищенный конструктор, используемый при динамическом создании
	virtual ~CMyTree();


public:
#ifdef _DEBUG
	virtual void AssertValid() const;
#ifndef _WIN32_WCE
	virtual void Dump(CDumpContext& dc) const;
#endif
#endif

protected:
	DECLARE_MESSAGE_MAP()
public:
	virtual void OnInitialUpdate();
	afx_msg void OnTvnSelchanged(NMHDR* pNMHDR, LRESULT* pResult);
	afx_msg void OnNMDblclk(NMHDR* pNMHDR, LRESULT* pResult);
};


