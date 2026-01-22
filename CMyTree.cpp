// CMyTree.cpp: файл реализации
//

#include "pch.h"
#include "CMyTree.h"
#include "kursovaya2Doc.h"
#include "CGaikaDlg.h"
#include "CShaibaDlg.h"
#include "CGnezdoDlg.h"
#include "CSborkaDlg.h"
// CMyTree

IMPLEMENT_DYNCREATE(CMyTree, CTreeView)

CMyTree::CMyTree()
{

}

CMyTree::~CMyTree()
{
}

BEGIN_MESSAGE_MAP(CMyTree, CTreeView)
    ON_NOTIFY_REFLECT(TVN_SELCHANGED, &CMyTree::OnTvnSelchanged)
    ON_NOTIFY_REFLECT(NM_DBLCLK, &CMyTree::OnNMDblclk)
END_MESSAGE_MAP()


// Диагностика CMyTree

#ifdef _DEBUG
void CMyTree::AssertValid() const
{
	CTreeView::AssertValid();
}

#ifndef _WIN32_WCE
void CMyTree::Dump(CDumpContext& dc) const
{
	CTreeView::Dump(dc);
}
#endif
#endif //_DEBUG


// Обработчики сообщений CMyTree

//дерево
void CMyTree::OnInitialUpdate()
{
    CTreeView::OnInitialUpdate();

    CTreeCtrl& tree = GetTreeCtrl();
    tree.DeleteAllItems();


    HTREEITEM hRoot = tree.InsertItem(L"Сборка");
    tree.SetItemData(hRoot, 0);

    
    HTREEITEM h1 = tree.InsertItem(L"Гнездо", hRoot);
    tree.SetItemData(h1, 1);

    HTREEITEM h2 = tree.InsertItem(L"Нажимная гайка (исп. 1)", hRoot);
    tree.SetItemData(h2, 2);

    HTREEITEM h3 = tree.InsertItem(L"Нажимная гайка (исп. 2)", hRoot);
    tree.SetItemData(h3, 3);

    HTREEITEM h4 = tree.InsertItem(L"Шайба", hRoot);
    tree.SetItemData(h4, 4);

    tree.Expand(hRoot, TVE_EXPAND);
    tree.SelectItem(hRoot);
}

void CMyTree::OnTvnSelchanged(NMHDR* pNMHDR, LRESULT* pResult)
{
    LPNMTREEVIEW pTV = (LPNMTREEVIEW)pNMHDR;

    HTREEITEM hItem = pTV->itemNew.hItem;
    DWORD_PTR id = GetTreeCtrl().GetItemData(hItem);

    Ckursovaya2Doc* pDoc = (Ckursovaya2Doc*)GetDocument();
    pDoc->SetSelectedNodeId((int)id);

    *pResult = 0;
}

void CMyTree::OnNMDblclk(NMHDR* pNMHDR, LRESULT* pResult)
{
    HTREEITEM hItem = GetTreeCtrl().GetSelectedItem();
    if (hItem == NULL)
    {
        *pResult = 0;
        return;
    }

    DWORD_PTR id = GetTreeCtrl().GetItemData(hItem);

    if (id == 2 || id == 3)
    {
        Ckursovaya2Doc* pDoc = (Ckursovaya2Doc*)GetDocument();
        CGaikaDlg dlg;

        if (id == 2)
        {
            dlg.m_exec = 1;
            dlg.m_d = pDoc->m_gaika1.d;
        }
        else
        {
            dlg.m_exec = 2;
            dlg.m_d = pDoc->m_gaika2.d;
        }

        if (dlg.DoModal() == IDOK)
        {
            if (id == 2)
            {
                pDoc->m_gaika1.d = dlg.m_d;
                pDoc->m_gaika1.thread = dlg.m_thread;
                pDoc->m_gaika1.D = dlg.m_D;
                pDoc->m_gaika1.s = dlg.m_s;
                pDoc->m_gaika1.l = dlg.m_l;
            }
            else
            {
                pDoc->m_gaika2.d = dlg.m_d;
                pDoc->m_gaika2.thread = dlg.m_thread;
                pDoc->m_gaika2.D = dlg.m_D;
                pDoc->m_gaika2.s = dlg.m_s;
                pDoc->m_gaika2.l = dlg.m_l;
            }

            pDoc->UpdateAllViews(NULL);
        }
    }
        if(id == 4)
        {
            Ckursovaya2Doc* pDoc = (Ckursovaya2Doc*)GetDocument();
            CShaibaDlg dlg;
            if (dlg.DoModal() == IDOK) pDoc->UpdateAllViews(NULL);
        }

        if (id == 1)
        {
            Ckursovaya2Doc* pDoc = (Ckursovaya2Doc*)GetDocument();
            CGnezdoDlg dlg;
            if (dlg.DoModal() == IDOK) pDoc->UpdateAllViews(NULL);
        }
    
        if (id == 0)
        {
            Ckursovaya2Doc* pDoc = (Ckursovaya2Doc*)GetDocument();
            CSborkaDlg dlg;
            if (dlg.DoModal() == IDOK) pDoc->UpdateAllViews(NULL);
        }

    *pResult = 0;
}