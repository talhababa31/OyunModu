#define _WIN32_WINNT 0x0A00
#include <windows.h>
#include <windowsx.h>
#include <tlhelp32.h>
#include <dwmapi.h>
#include <powrprof.h>
#include <wchar.h>
#define N 6
static const wchar_t *T[N]={L"Gezgini kapat",L"Aramayı durdur",L"Arka plan uygulamaları",L"Yüksek performans",L"Güncelleme ve SysMain",L"Agresif mod"};
static const wchar_t *D[N]={L"explorer.exe, görev çubuğu gider",L"Arama ve indeksleme",L"OneDrive, Widget, Telefon Bağlantısı",L"Güç planını değiştirir",L"Oyun sırasında geçici durur",L"Tarayıcı ve Teams kapanır, kaydet!"};
static int on[N]={1,1,1,1,1,0},active,dpi=96,stopped[8];
static const wchar_t *SV[8]={L"WSearch",L"SysMain",L"wuauserv",L"BITS",L"DoSvc",L"Spooler",L"DPS",L"WdiSystemHost"};
static HANDLE tok;static HWND W;static GUID oldPlan;static int planSaved;
static const GUID HIGH={0x8c5e7fda,0xe8bf,0x4a96,{0x9a,0x85,0xa6,0xe2,0x3a,0x8c,0x63,0x5c}};
#define S(x) MulDiv(x,dpi,96)

static void killName(const wchar_t *n){
  HANDLE s=CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS,0);PROCESSENTRY32W e={sizeof e};
  DWORD me,ses;ProcessIdToSessionId(GetCurrentProcessId(),&me);
  if(Process32FirstW(s,&e))do{
    if(_wcsicmp(e.szExeFile,n)||!ProcessIdToSessionId(e.th32ProcessID,&ses)||ses!=me)continue;
    HANDLE p=OpenProcess(PROCESS_TERMINATE,0,e.th32ProcessID);
    if(p){TerminateProcess(p,1);CloseHandle(p);}
  }while(Process32NextW(s,&e));
  CloseHandle(s);
}
static int grabShellToken(void){
  DWORD pid=0;GetWindowThreadProcessId(GetShellWindow(),&pid);if(!pid)return 0;
  HANDLE p=OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION,0,pid),t;if(!p)return 0;
  int ok=0;
  if(OpenProcessToken(p,TOKEN_DUPLICATE|TOKEN_QUERY,&t)){
    ok=DuplicateTokenEx(t,MAXIMUM_ALLOWED,0,SecurityImpersonation,TokenPrimary,&tok);CloseHandle(t);}
  CloseHandle(p);return ok;
}
static void startShell(void){
  if(!tok||GetShellWindow())return;
  wchar_t path[MAX_PATH];GetWindowsDirectoryW(path,MAX_PATH);wcscat(path,L"\\explorer.exe");
  STARTUPINFOW si={sizeof si};PROCESS_INFORMATION pi;
  if(CreateProcessWithTokenW(tok,0,path,0,0,0,0,&si,&pi)){CloseHandle(pi.hThread);CloseHandle(pi.hProcess);}
  else MessageBoxW(W,L"Gezgin açılamadı. Ctrl+Shift+Esc > Yeni görev > explorer.exe",L"Oyun Modu",0);
}
static void service(int i,int stop){
  SC_HANDLE m=OpenSCManagerW(0,0,SC_MANAGER_CONNECT),s=OpenServiceW(m,SV[i],SERVICE_STOP|SERVICE_START);
  if(s){SERVICE_STATUS st;
    if(stop)stopped[i]=ControlService(s,SERVICE_CONTROL_STOP,&st);
    else if(stopped[i]){StartServiceW(s,0,0);stopped[i]=0;}
    CloseServiceHandle(s);}
  CloseServiceHandle(m);
}
#define KEY L"Software\\OyunModu"
static void restorePlan(void){
  GUID g;DWORD n=sizeof g;
  if(RegGetValueW(HKEY_CURRENT_USER,KEY,L"Plan",RRF_RT_REG_BINARY,0,&g,&n))return;
  PowerSetActiveScheme(0,&g);RegDeleteKeyValueW(HKEY_CURRENT_USER,KEY,L"Plan");
}
static void boost(void){
  if(on[3]){GUID *g;if(!PowerGetActiveScheme(0,&g)){
    RegSetKeyValueW(HKEY_CURRENT_USER,KEY,L"Plan",REG_BINARY,g,sizeof *g);LocalFree(g);
    PowerSetActiveScheme(0,&HIGH);}}
  if(on[1])service(0,1);
  if(on[4])for(int i=1;i<5;i++)service(i,1);
  if(on[2]){killName(L"OneDrive.exe");killName(L"Widgets.exe");killName(L"PhoneExperienceHost.exe");}
  if(on[5]){
    static const wchar_t *K[]={L"chrome.exe",L"msedge.exe",L"firefox.exe",L"opera.exe",L"brave.exe",L"ms-teams.exe",L"Copilot.exe",L"msedgewebview2.exe"};
    for(int i=0;i<8;i++)killName(K[i]);
    for(int i=5;i<8;i++)service(i,1);
  }
  if(on[0]&&grabShellToken())killName(L"explorer.exe");
  if(on[1]){killName(L"SearchHost.exe");}
  active=1;
}
static void restore(void){
  if(!active)return;
  for(int i=0;i<8;i++)service(i,0);
  restorePlan();startShell();
  if(tok){CloseHandle(tok);tok=0;}
  active=0;
}
static void box(HDC d,int x,int y,int w,int h,int r,COLORREF c){
  HBRUSH b=CreateSolidBrush(c);SelectObject(d,b);SelectObject(d,GetStockObject(NULL_PEN));
  RoundRect(d,S(x),S(y),S(x+w),S(y+h),S(r),S(r));SelectObject(d,GetStockObject(WHITE_BRUSH));DeleteObject(b);
}
static void text(HDC d,int x,int y,int w,int h,const wchar_t *t,int size,int weight,COLORREF c,UINT fl){
  HFONT f=CreateFontW(-S(size),0,0,0,weight,0,0,0,DEFAULT_CHARSET,0,0,CLEARTYPE_QUALITY,0,L"Segoe UI Variable Display");
  HGDIOBJ o=SelectObject(d,f);SetTextColor(d,c);RECT r={S(x),S(y),S(x+w),S(y+h)};
  DrawTextW(d,t,-1,&r,fl|DT_SINGLELINE|DT_VCENTER);SelectObject(d,o);DeleteObject(f);
}
static void grad(HDC d,int x,int y,int w,int h,int r,int red){
  HRGN g=CreateRoundRectRgn(S(x),S(y),S(x+w)+1,S(y+h)+1,S(r),S(r));SelectClipRgn(d,g);
  TRIVERTEX v[2]={{S(x),S(y),red?0xb000:0x5500,0x1c00,red?0x6000:0xff00,0},{S(x+w),S(y+h),red?0xf000:0xb000,red?0x4000:0x6800,red?0x8800:0xff00,0}};
  GRADIENT_RECT gr={0,1};GradientFill(d,v,2,&gr,1,GRADIENT_FILL_RECT_H);
  SelectClipRgn(d,0);DeleteObject(g);
}
static void paint(HDC d){
  MEMORYSTATUSEX m={sizeof m};GlobalMemoryStatusEx(&m);wchar_t b[80];
  box(d,-10,-10,420,720,0,RGB(11,8,24));
  DrawIconEx(d,S(20),S(14),(HICON)LoadImageW(GetModuleHandleW(0),MAKEINTRESOURCEW(2),IMAGE_ICON,S(58),S(58),LR_SHARED),S(58),S(58),0,0,DI_NORMAL);
  text(d,90,14,290,34,L"Oyun Modu",26,700,RGB(245,246,250),0);
  text(d,90,48,290,22,active?L"● Açık  ·  Geri almak için Ctrl+Alt+G":L"● Kapalı",13,400,active?RGB(74,222,128):RGB(160,146,200),0);
  box(d,20,80,360,64,18,RGB(24,17,50));
  double top=m.ullTotalPhys/1073741824.0,kul=(m.ullTotalPhys-m.ullAvailPhys)/1073741824.0;
  swprintf(b,80,L"RAM  %.2f / %.2f GB   %%%lu",kul,top,m.dwMemoryLoad);
  text(d,36,88,320,24,b,14,600,RGB(220,222,230),0);
  box(d,36,120,328,8,8,RGB(48,34,90));grad(d,36,120,328*m.dwMemoryLoad/100,8,8,0);
  for(int i=0;i<N;i++){int y=156+i*68;
    box(d,20,y,360,60,18,RGB(24,17,50));
    text(d,36,y+7,270,24,T[i],15,600,RGB(235,237,243),0);
    text(d,36,y+31,280,20,D[i],12,400,RGB(160,146,200),0);
    box(d,318,y+18,46,24,24,on[i]?RGB(124,58,255):RGB(62,48,104));
    box(d,on[i]?343:321,y+21,18,18,18,RGB(255,255,255));
  }
  grad(d,20,576,360,56,22,active);
  text(d,20,576,360,56,active?L"Her şeyi geri aç":L"Oyun modunu başlat",17,700,RGB(255,255,255),DT_CENTER);
}
static void toggleMode(void){if(active)restore();else boost();InvalidateRect(W,0,0);}
static LRESULT CALLBACK proc(HWND h,UINT msg,WPARAM wp,LPARAM lp){
  switch(msg){
  case WM_PAINT:{PAINTSTRUCT ps;HDC d=BeginPaint(h,&ps),mem=CreateCompatibleDC(d);RECT r;GetClientRect(h,&r);
    HBITMAP bm=CreateCompatibleBitmap(d,r.right,r.bottom);HGDIOBJ o=SelectObject(mem,bm);SetBkMode(mem,TRANSPARENT);paint(mem);
    BitBlt(d,0,0,r.right,r.bottom,mem,0,0,SRCCOPY);SelectObject(mem,o);DeleteObject(bm);DeleteDC(mem);EndPaint(h,&ps);return 0;}
  case WM_LBUTTONUP:{int x=MulDiv(GET_X_LPARAM(lp),96,dpi),y=MulDiv(GET_Y_LPARAM(lp),96,dpi);
    if(x<20||x>380)return 0;
    if(y>=576&&y<632)toggleMode();
    else if(!active&&y>=156&&y<156+N*68){on[(y-156)/68]^=1;InvalidateRect(h,0,0);}
    return 0;}
  case WM_HOTKEY:if(active)toggleMode();ShowWindow(h,SW_RESTORE);SetForegroundWindow(h);return 0;
  case WM_TIMER:InvalidateRect(h,0,0);return 0;
  case WM_ENDSESSION:if(wp)restore();return 0;
  case WM_DESTROY:restore();PostQuitMessage(0);return 0;
  }
  return DefWindowProcW(h,msg,wp,lp);
}
int WINAPI WinMain(HINSTANCE hi,HINSTANCE p,LPSTR c,int show){
  CreateMutexW(0,0,L"OyunModuTek");if(GetLastError()==ERROR_ALREADY_EXISTS)return 0;
  restorePlan();dpi=GetDpiForSystem();
  WNDCLASSW wc={0};wc.lpfnWndProc=proc;wc.hInstance=hi;wc.lpszClassName=L"OyunModu";wc.hIcon=LoadIconW(hi,MAKEINTRESOURCEW(2));wc.hCursor=LoadCursor(0,IDC_ARROW);RegisterClassW(&wc);
  DWORD st=WS_OVERLAPPED|WS_CAPTION|WS_SYSMENU|WS_MINIMIZEBOX;RECT r={0,0,S(400),S(652)};AdjustWindowRectExForDpi(&r,st,0,0,dpi);
  W=CreateWindowW(L"OyunModu",L"Oyun Modu",st,CW_USEDEFAULT,CW_USEDEFAULT,r.right-r.left,r.bottom-r.top,0,0,hi,0);
  BOOL dark=1;COLORREF cap=RGB(11,8,24),edge=RGB(124,58,255);DwmSetWindowAttribute(W,35,&cap,sizeof cap);DwmSetWindowAttribute(W,34,&edge,sizeof edge);DwmSetWindowAttribute(W,20,&dark,sizeof dark);
  RegisterHotKey(W,1,MOD_CONTROL|MOD_ALT,'G');SetTimer(W,1,1000,0);ShowWindow(W,show);
  MSG m;while(GetMessageW(&m,0,0,0)>0){TranslateMessage(&m);DispatchMessageW(&m);}
  return 0;
}
