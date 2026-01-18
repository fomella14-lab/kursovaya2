#pragma once


// Просмотр CPicTree

class CPicTree : public CView
{
	DECLARE_DYNCREATE(CPicTree)
private:
	CImage m_img;
protected:
	CPicTree();           // защищенный конструктор, используемый при динамическом создании
	virtual ~CPicTree();

public:
	virtual void OnDraw(CDC* pDC);      // для отрисовки этого представления
#ifdef _DEBUG
	virtual void AssertValid() const;
#ifndef _WIN32_WCE
	virtual void Dump(CDumpContext& dc) const;
#endif
#endif

protected:
	DECLARE_MESSAGE_MAP()
	virtual void OnUpdate(CView* /*pSender*/, LPARAM /*lHint*/, CObject* /*pHint*/);
};


