#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static const char *S[]={"DiagTrack","dmwappushservice","WerSvc","PcaSvc","MapsBroker","lfsvc",
"RetailDemo","wisvc","Fax","Spooler","RemoteRegistry","WMPNetworkSvc","PhoneSvc","icssvc",
"WalletService","SEMgrSvc","SCardSvr","ScDeviceEnum","SCPolicySvc","TrkWks","WSearch",
"XblAuthManager","XblGameSave","XboxNetApiSvc","XboxGipSvc","bthserv",
"SysMain","CDPSvc","DPS","WdiSystemHost","whesvc","StiSvc","lmhosts","LanmanServer",
"AMD Crash Defender Service","ss_conn_service","ss_conn_service2"};
#define N (int)(sizeof S/sizeof *S)

static int setStart(SC_HANDLE m,const char *n,DWORD type,int stop){
  SC_HANDLE s=OpenServiceA(m,n,SERVICE_CHANGE_CONFIG|(stop?SERVICE_STOP:0));
  if(!s) return 0;
  int ok=ChangeServiceConfigA(s,SERVICE_NO_CHANGE,type,SERVICE_NO_CHANGE,0,0,0,0,0,0,0);
  if(ok&&stop){SERVICE_STATUS st;ControlService(s,SERVICE_CONTROL_STOP,&st);}
  CloseServiceHandle(s);return ok;
}
static int getStart(const char *n,DWORD *v){
  char k[256];DWORD sz=4;
  snprintf(k,256,"SYSTEM\\CurrentControlSet\\Services\\%s",n);
  return RegGetValueA(HKEY_LOCAL_MACHINE,k,"Start",RRF_RT_REG_DWORD,0,v,&sz)==0;
}
static void listele(void){
  static BYTE buf[256*1024];DWORD need,count=0,res=0;
  SC_HANDLE m=OpenSCManagerA(0,0,SC_MANAGER_ENUMERATE_SERVICE);
  if(!m||!EnumServicesStatusExW(m,SC_ENUM_PROCESS_INFO,SERVICE_WIN32,SERVICE_ACTIVE,buf,sizeof buf,&need,&count,&res,0)){puts("Liste alınamadı.");return;}
  wchar_t p[MAX_PATH];GetModuleFileNameW(0,p,MAX_PATH);
  wcscpy(wcsrchr(p,L'\\')+1,L"calisan_hizmetler.txt");
  FILE *f=_wfopen(p,L"wb");
  if(!f){puts("Dosya yazılamadı.");return;}
  ENUM_SERVICE_STATUS_PROCESSW *e=(void*)buf;
  for(DWORD i=0;i<count;i++){char a[512]="",b[1024]="";
    WideCharToMultiByte(CP_UTF8,0,e[i].lpServiceName,-1,a,512,0,0);
    WideCharToMultiByte(CP_UTF8,0,e[i].lpDisplayName,-1,b,1024,0,0);
    fprintf(f,"%s | %s\r\n",a,b);}
  fclose(f);CloseServiceHandle(m);
  printf("%lu hizmet calisan_hizmetler.txt dosyasına yazıldı (exe'nin yanında).\n",count);
}
int main(void){
  SetConsoleOutputCP(65001);
  char path[MAX_PATH],line[128];
  snprintf(path,MAX_PATH,"%s\\servis_yedek.txt",getenv("ProgramData"));
  SC_HANDLE m=OpenSCManagerA(0,0,SC_MANAGER_CONNECT);
  if(!m){puts("Yönetici olarak çalıştır.");getchar();return 1;}
  puts("1 - Gereksiz hizmetleri kapat\n2 - Geri al\n3 - Çalışan hizmetleri listele\nSeçim:");
  if(!fgets(line,128,stdin)) return 0;
  if(line[0]=='3'){listele();CloseServiceHandle(m);getchar();return 0;}
  if(line[0]=='1'){
    puts("Bluetooth kullanıyor musun (kulaklık, mouse, kol)? e/h:");
    if(!fgets(line,128,stdin)) return 0;
    int noBt=(line[0]=='h'||line[0]=='H');
    char have[N]={0};
    FILE *f=fopen(path,"r");
    if(f){
      while(fgets(line,128,f)){char *sp=strrchr(line,' ');if(!sp)continue;*sp=0;
        for(int i=0;i<N;i++) if(!strcmp(line,S[i])) have[i]=1;}
      fclose(f);
    }
    f=fopen(path,"a");
    if(!f){puts("Yedek yazılamadı, hiçbir şey değiştirilmedi.");getchar();return 1;}
    DWORD v0;for(int i=0;i<N;i++) if(!have[i]&&getStart(S[i],&v0)) fprintf(f,"%s %lu\n",S[i],v0);
    fclose(f);
    for(int i=0;i<N;i++){
      if(!noBt&&!strcmp(S[i],"bthserv")) continue;
      DWORD v;if(!getStart(S[i],&v)){printf("yok       %s\n",S[i]);continue;}
      printf("%s %s\n",setStart(m,S[i],SERVICE_DISABLED,1)?"kapatıldı":"OLMADI   ",S[i]);
    }
  }else if(line[0]=='2'){
    FILE *f=fopen(path,"r");DWORD v;
    if(!f) puts("Yedek bulunamadı.");
    else{
      while(fgets(line,128,f)){
        char *sp=strrchr(line,' ');if(!sp)continue;*sp=0;v=strtoul(sp+1,0,10);
        if(v<2||v>4)continue;
        for(int i=0;i<N;i++) if(!strcmp(line,S[i]))
          printf("%s %s\n",setStart(m,line,v,0)?"geri alındı":"OLMADI",line);
      }
      fclose(f);
    }
  }
  CloseServiceHandle(m);
  puts("\nBitti. Bilgisayarı yeniden başlat. (Enter)");getchar();return 0;
}
