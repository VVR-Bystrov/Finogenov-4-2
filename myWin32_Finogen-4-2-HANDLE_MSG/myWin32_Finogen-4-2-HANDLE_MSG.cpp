/*
  Программа 4-2. Макрос HANDLE_MSG
Файл myWin32_Finogen-4-2-HANDLE_MSG
06-01-2019
Программа рабочая
Создает простое окно
В программе 4-2 обрабатывается единственное сообщение WM DESTROY.
Соответственно в программу введена функция обработки этого сообщения OnDestroy
Литература:
Финогенов К.Г стр. 138-139
Настройка проекта:Проект-свойства-ощие-набор символов-использовать многобайтную кодировку
*/



/*Операторы препроцессора*/
#include <windows.h>                                              // Два файла с определениями, макросами 
#include <windowsx.h>                                             // прототипами функций Windows 

/*Прототипы используемых в программе функций пользователя*/ 
LRESULT CALLBACK WndProc (HWND, UINT, WPARAM, LPARAM) ;            // Оконная функция 
void OnDestroy(HWND);		    		                           // Прототип функции OnDestroy

/*'Главная функция WinMain*/ 
int WINAPI WinMain(HINSTANCE hlnst,HINSTANCE,LPSTR,int){
	char szClassName[]="MainWindow";                               //Произвольное имя класса главного окна 
	char szTitle[]="Программа 4-2";                                //Произвольный заголовок окна 
	MSG Msg;                                                       //Структура Msg типа MSG для временного хранения сообщений Windows 
	WNDCLASS wc;                                                   //Структура wc типа WNDCLASS для задания характеристик окна 
	
/*3арегистрируем класс главного окна*/ 
	ZeroMemory (&wc,sizeof(wc));                                   //Обнуление всех членов структуры wc
	wc.lpfnWndProc=WndProc;                                        //Определяем оконную процедуру для главного окна 
	wc.hInstance=hlnst;                                            //Дескриптор приложения 
	wc.hIcon=LoadIcon(NULL,IDI_APPLICATION);                       //Стандартная пиктограмма 
	wc.hCursor=LoadCursor(NULL,IDC_ARROW);                         //Стандартный курсор мыши 
	wc.hbrBackground=GetStockBrush(LTGRAY_BRUSH);                  //Светло-серая кисть фона 
	wc.lpszClassName=szClassName; 	                               //Имя, класса главного главного окна 
	RegisterClass(&wc);                                            //Вызов функции Windows регистрации класса окна 
	
/*Соэдадим главное окно и сделаем его видимым*/ 
	HWND hwnd=CreateWindow(szClassName,szTitle,                    //Класс и заголовок окна 
		WS_OVERLAPPEDWINDOW,10,10,250,100,                         //Стиль окна, координаты и размеры 
		HWND_DESKTOP,NULL,hlnst,NULL);                             //Родитель, меню, другие параметры 
	ShowWindow(hwnd,SW_SHOWNORMAL);                                //Вызов функции Windows показа окна 
	
/*Организуем цикл обнаружения сообщений*/ 
	while(GetMessage(&Msg,NULL,0,0))                               // Если есть сообщение, Получить его Заполнить структуру Msg передать его нам
		DispatchMessage(&Msg);                                     // и вызвать оконную процедуру WndProc 
	return 0;                                                      //После выхода из цикла вернуться в Windows 
}                                                                  //Конец функции WinMaiл. 

/*Оконная функция WndProc главного окна*/ 
LRESULT CALLBACK WndProc(HWND hwnd,UINT msg,WPARAM wParam,LPARAM lParam) {
	switch(msg){                                                   //Переход по значению msg - коду сообщения 
		HANDLE_MSG(hwnd, WM_DESTROY, OnDestroy);                   // При завершении пользователем 
	default:                                                       //В случае всех остальных сообщений Windows обработка их 
		return(DefWindowProc(hwnd,msg,wParam,lParam));             // no умолчанию 
	}                                                              //Конец оператора switch 
}                                                                  //Конец функции WndProc 

/*функция OnDestroy обработки сообщения WM_DESTROY*/ 
void OnDestroy(HWND){
	PostQuitMessage(0);                                            //Вызов функции Windows завершения приложения 
}                                                                  //Конец функции OnDestroy












