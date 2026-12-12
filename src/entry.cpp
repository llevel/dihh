#include "client/env/libs/raknet/raknet.hpp"
#include "core/communication/communication.hpp"
#include "core/diagnostics/crash_handler.hpp"
#include "core/diagnostics/log.hpp"
#include "core/globals.hpp"
#include "core/module_info.hpp"
#include "core/scheduler/scheduler.hpp"
#include "core/updater/updater.hpp"
#include "handler/tp_handler.hpp"
#include "renderer/graphics.hpp"
#include "utils/utils.hpp"

#include <windows.h>

#include <filesystem>
#include <thread>

bool patch(void* address, const void* bytes, size_t length) {
    DWORD old = 0;

    if (!VirtualProtect(address, length, PAGE_WRITECOPY, &old))
        return false;

    memcpy(address, bytes, length);

    VirtualProtect(address, length, old, &old);
    FlushInstructionCache(GetCurrentProcess(), address, length);

    return true;
}

void LuauLoadDtc() {
    HMODULE rbx = GetModuleHandleA("RobloxPlayerBeta.exe");
    const uint8_t hi[] = { 0xeb }; // jmp
    patch((unsigned char*)rbx + 0x24683b0, hi, sizeof(hi));
}

void raknetwatcher()
{
    while (true)
    {
        uintptr_t RakNet = 0;
        while (!(RakNet = task_scheduler::GetJobByTypeName("Net Peer Send")))
        {
            Sleep(250);
        }

        Raknet::InitializeHook(RakNet);

        while (task_scheduler::GetJobByTypeName("Net Peer Send") != 0)
        {
        }

        Raknet::ResetHook();
    }
}

void MainThread(HMODULE hModule)
{
#ifdef _DEBUG
    LogFile::Init();
    LOGF("Module", "Execution diagnostics build started; pid=%lu", GetCurrentProcessId());
#endif
    Updater::StartBackgroundCheck();
    char appdata[MAX_PATH] = {};
    if (GetEnvironmentVariableA(("APPDATA"), appdata, MAX_PATH) && appdata[0] != '\0')
        Shared::workspace_folder =
            std::filesystem::path(appdata) / ModuleInfo::ExecutorName / ModuleInfo::WorkspaceSubdir;
    else
        Shared::workspace_folder = std::filesystem::path(ModuleInfo::WorkspaceSubdir);

    {
        std::error_code ec;
        if (!std::filesystem::exists(Shared::workspace_folder, ec))
            std::filesystem::create_directories(Shared::workspace_folder, ec);
    }

    Communication::Initialize();

    TpHandler::Initialize();

    module::core::graphics::graphics->initialize();

    // Disabled at startup to test whether RakPeer vtable hook / busy-wait triggers Error 268.
    // std::thread(raknetwatcher).detach();
}


BOOL APIENTRY DllMain(HMODULE hModule, DWORD reason, LPVOID)
{
    LuauLoadDtc();
    switch (reason)
    {
        case DLL_PROCESS_ATTACH:
            DisableThreadLibraryCalls(hModule);
            std::thread(MainThread, hModule).detach();
            #ifdef _DEBUG
                CrashHandler::Initialize();
            #endif
        break;
        
        case DLL_PROCESS_DETACH:
   
        break;
    }
    return TRUE;
}
