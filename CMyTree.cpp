// CMyTree.cpp: файл реализации
//

#include "pch.h"
#include "CMyTree.h"
#include "kursovaya2Doc.h"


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
