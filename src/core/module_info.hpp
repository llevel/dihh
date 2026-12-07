#pragma once

#ifndef ORION_VERSION
#define ORION_VERSION "1.1.4"
#endif

namespace ModuleInfo
{
// Executor & branding identity
inline constexpr const char* ExecutorName = "Orion";
inline constexpr const wchar_t* ExecutorNameW = L"Orion";
inline constexpr const char* BrandTitle = "ORION";
inline constexpr const char* Version = ORION_VERSION;
inline constexpr const char* VersionLabel = "v" ORION_VERSION;

// Build & release artifacts
inline constexpr const char* ModuleAssetName = "Module.dll";
inline constexpr const wchar_t* ModuleFileNameW = L"Module.dll";
inline constexpr const char* DecompilerAssetName = "decompiler.exe";
inline constexpr const wchar_t* DecompilerFileNameW = L"decompiler.exe";
inline constexpr const char* ChecksumsAssetName = "SHA256SUMS.txt";

// Auto-update configuration
inline constexpr const char* RepoSlug = "llevel/dihh";
inline constexpr const char* AutoUpdateUrl = "https://api.github.com/repos/llevel/dihh/releases/latest";
inline constexpr const char* UpdaterUserAgent = "Orion-Updater";

// HTTP identity headers
inline constexpr const char* ExecutorUserAgent = "Orion/1.0";
inline constexpr const char* FingerprintHeader = "Orion-Fingerprint";
inline constexpr const char* UserIdentifierHeader = "Orion-User-Identifier";

// Local services & endpoints
inline constexpr const char* CommHost = "127.0.0.1";
inline constexpr const char* CommPort = "6969";
inline constexpr const char* DecompilerUrl = "http://127.0.0.1:3000/decompile/raw";
inline constexpr const char* DecompilerProbeUrl = "http://127.0.0.1:3000/";

// Environment & paths
inline constexpr const char* HiddenGuiName = "OrionHiddenGui";
inline constexpr const char* WorkspaceSubdir = "workspace";
} // namespace ModuleInfo
