#include <jni.h>
#include <pthread.h>
#include <unistd.h>
#include <stdint.h>
#include <cstring>
#include <cstdlib>
#include <cstdint>
#include <time.h>
#include <sys/time.h>
#include <unordered_map>
#include <string>
#include <thread>
#include <atomic>

#include "Main/KittyMemory/MemoryPatch.h"
#include "Main/KittyMemory/KittyMemory.h"
#include "Main/Logger.h"
#include "Main/oxorany.h"
#include "Main/Utils.h"
#include "Main/Macros.h"

#define targetLibName oxorany("libanogs.so")

#define _ReadStatusReg
#define ARM64_SYSREG
typedef uint64_t _QWORD;
typedef long long __int64;

#define _BYTE  uint8_t
#define _WORD  uint16_t
#define _DWORD uint32_t
#define _QWORD uint64_t

// ================= BASIC =================
#define R2F(RET, NAME, ARGS) \
typedef RET (*NAME##_t) ARGS; \
static NAME##_t o##NAME = nullptr; \
static RET h##NAME ARGS

__int64 r2fsunilyt_rs_vip(){ return 0LL; }

int64_t hook_ret_zero()
{
	return 0LL;
}

//===========================[ Get Time ]===============================
static unsigned int rs;
__attribute__((constructor)) static void init_hook(){
    rs = (unsigned)time(NULL) ^ (unsigned)getpid();
}

__int64 __fastcall gettaimeofday_r2f(__int64 a1, __int64 a2, __int64 a3)
{
    if ((rand_r(&rs) % 100) < 5) {
        int delay_ms = 20 + (rand_r(&rs) % 11);
        usleep((useconds_t)delay_ms * 1000);
    }
    return a1;
}
extern "C" void __attribute__((constructor)) init_hook_alias(){}

//==========================================================================================================

__int64 (*osub_239B40)(__int64 a1, const char *a2, char a3);
__int64 hsub_239B40(__int64 a1, const char *a2, char a3){
	
	if ( a2 &&     
	     strstr(a2, "mrsen") ||
         strstr(a2, "mrmoni") ||
         strstr(a2, "ne_loc_m") ||
		 
         strstr(a2, "scan1") ||
         strstr(a2, "opcode_scan") ||
         strstr(a2, "various_opcode") ||
         strstr(a2, "zygisk_module") ||
         strstr(a2, "module_crash") ||
         strstr(a2, "rt_crash") ||
         strstr(a2, "anti_root") ||
         strstr(a2, "property_get") ||
         strstr(a2, "env_chk") ||
         strstr(a2, "filter_by_uid") ||
         strstr(a2, "auto_defence3") ||
         strstr(a2, "screenshot") ||
         strstr(a2,"zygisk_stack") ||
         strstr(a2,"opcode_crash") 
         
	){
       return 0;
    }
    return osub_239B40(a1,a2,a3);
}

using int64 = int64_t;
//bool isAnogs = false;

R2F(void, sub_26AA0C, (int64 table, int index))
{
    osub_26AA0C(table, 17);
}


__int64 (*osub_3251F4)(__int64 a1, __int64 a2, __int64 *a3);
__int64 hsub_3251F4 (__int64 a1, __int64 a2, __int64 *a3)
{
    if (!a2)
        return 0;
    uint8_t old_484 = *(uint8_t*)(a2 + 484);
    uint8_t old_44  = *(uint8_t*)(a2 + 0x44);
    *(uint8_t*)(a2 + 484) = 0; 
    *(uint8_t*)(a2 + 0x44) &= ~1;
    __int64 ret = osub_3251F4(a1, a2, a3);
    *(uint8_t*)(a2 + 484) = old_484;
    *(uint8_t*)(a2 + 0x44) = old_44;

    return ret;
}

static std::pair<std::string, uintptr_t> GetRVA(unsigned long addr) {
	Dl_info dl;
	if (dladdr(reinterpret_cast<void*>(addr), &dl) == 0) return { std::string(), 0 };
	const char* fname = dl.dli_fname ? dl.dli_fname : "";
	std::string full(fname);
	std::string libname = full.substr(full.find_last_of('/') + 1);
	void* base = dl.dli_fbase ? dl.dli_fbase : nullptr;
	uintptr_t rva = base ? (uintptr_t)reinterpret_cast<void*>(addr) - (uintptr_t)base : 0;
	return { libname, rva };
	}
	

R2F(__int64, sub_3AE4DC, (__int64 a1, void *a2, void *a3, __int64 a4, __int64 a5, __int64 a6, __int64 a7, __int64 a8))
{
auto ret = reinterpret_cast<uintptr_t>(__builtin_return_address(0));
auto Thiz = GetRVA(ret); 

	int Case = (int)(intptr_t)a2;
if (Case == 942) 
		return 0;
return osub_3AE4DC(a1, a2, a3, a4, a5, a6, a7, a8);
}


R2F(__int64, sub_45D840, (_BYTE *a1, int a2, __int64 a3, int a4))
{
	auto ret = reinterpret_cast<uintptr_t>(__builtin_return_address(0));
	auto Thiz = GetRVA(ret); 

	return -1LL;
}

void __fastcall (*osub_306AE0)(
    __int64 a1,
    __int64 a2,
    _DWORD *a3,
    __int64 a4,
    char a5
);

void __fastcall hsub_306AE0(
    __int64 a1,
    __int64 a2,
    _DWORD *a3,
    __int64 a4,
    char a5
)
{
    char v26 = 0;

    if ((v26 & 1) != 0)
    {
        if (
            *(_BYTE *)(a1 + 25) == 0 ||
            *(unsigned __int8 *)(a1 + 25) == 0
        )
        {
            // Original condition block
        }
    }

    osub_306AE0(a1, a2, a3, a4, a5);
    return;
}


//===========================================================================
void* main_r2f(void*)
{
    while (!isLibraryLoaded(oxorany("libUE4.so"))) sleep(1);
    while (!isLibraryLoaded(oxorany("libanogs.so"))) sleep(1);
//==========================================================================
HOOK_LIB_NO_ORIG("libanogs.so","0x51D690", gettaimeofday_r2f); // GET TAIME
HOOK_LIB("libanogs.so", "0x239B40", hsub_239B40, osub_239B40); // Case 16
//HOOK_LIB("libanogs.so", "0x26AA0C", hsub_26AA0C, osub_26AA0C); // index table
PATCH_LIB("libanogs.so","0x3379F0","00 00 80 D2 C0 03 5F D6"); // CRC-CL
PATCH_LIB("libanogs.so","0x3A847C","00 00 80 D2 C0 03 5F D6"); // UN
PATCH_LIB("libanogs.so","0x2190A0","C0 03 5F D6");//LOBBYFIX3
HOOK_LIB("libanogs.so","0x3251F4",hsub_3251F4,osub_3251F4);

/*
MemoryPatch::createWithHex("libanogs.so", 0x3B192C, "00 00 80 52 C0 03 5F D6").Modify();//offline 10y
MemoryPatch::createWithHex("libanogs.so", 0x4D376C, "00 00 80 52 C0 03 5F D6").Modify();//Monitor
HOOK_LIB("libanogs.so","0x306AE0", hsub_306AE0, osub_306AE0);//Offline 10Y*/
HOOK_LIB("libanogs.so","0x3AE4DC", hsub_3AE4DC, osub_3AE4DC);//Vtable Check
//HOOK_LIB("libanogs.so","0x45D840", hsub_45D840, osub_45D840);//Block mid-game10y*/

    return NULL;
}

// ================= ENTRY =================
__attribute__((constructor))
void lib_main()
{
    pthread_t ptid;
    pthread_create(&ptid, nullptr, main_r2f, nullptr);
}



