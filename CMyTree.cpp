// CMyTree.cpp: файл реализации
//

#include "pch.h"
#include "CMyTree.h"



// CMyTree

IMPLEMENT_DYNCREATE(CMyTree, CTreeView)

CMyTree::CMyTree()
{

}

CMyTree::~CMyTree()
{
}

BEGIN_MESSAGE_MAP(CMyTree, CTreeView)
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

    
    HTREEITEM h1 = tree.InsertItem(L"Полумуфта", hRoot);
    tree.SetItemData(h1, 1);

    HTREEITEM h2 = tree.InsertItem(L"Болт по ГОСТ 7796", hRoot);
    tree.SetItemData(h2, 2);

    HTREEITEM h3 = tree.InsertItem(L"Гайка по ГОСТ 15521", hRoot);
    tree.SetItemData(h3, 3);

    HTREEITEM h4 = tree.InsertItem(L"Болт по ГОСТ 7817", hRoot);
    tree.SetItemData(h4, 4);

    HTREEITEM h5 = tree.InsertItem(L"Шайба по ГОСТ 6402", hRoot);
    tree.SetItemData(h5, 5);

    tree.Expand(hRoot, TVE_EXPAND);
    tree.SelectItem(hRoot);
}
