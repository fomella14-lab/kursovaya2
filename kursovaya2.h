
// kursovaya2.h: основной файл заголовка для приложения kursovaya2
//
#pragma once

#ifndef __AFXWIN_H__
	#error "включить pch.h до включения этого файла в PCH"
#endif

#include "resource.h"       // основные символы


// Ckursovaya2App:
// Сведения о реализации этого класса: kursovaya2.cpp
//

class Ckursovaya2App : public CWinApp
{
public:
	Ckursovaya2App() noexcept;


// Переопределение
public:
	virtual BOOL InitInstance();
	virtual int ExitInstance();

// Реализация
	afx_msg void OnAppAbout();
	void TestKompas();
	DECLARE_MESSAGE_MAP()
};

extern Ckursovaya2App theApp;
