#include "dll_proxy.hpp"
#include <string>

namespace big
{
	static HMODULE dll_proxies[MODULE_MAX]{};
	static LPCWSTR dll_proxy_names[MODULE_MAX]{
	    L"version_orig.dll",
	};

	static FARPROC get_function(dll_proxy index, const char* name)
	{
		if (dll_proxies[index] == nullptr)
		{
			BOOL wow64 = FALSE;
			WCHAR path[MAX_PATH * 2]{};

			DWORD sys_dir_len = 0;
			if (IsWow64Process(GetCurrentProcess(), &wow64) && wow64)
			{
				sys_dir_len = GetSystemWow64DirectoryW(path, MAX_PATH * 2);
			}
			else
			{
				sys_dir_len = GetSystemDirectoryW(path, MAX_PATH * 2);
			}

			if (sys_dir_len == 0 || sys_dir_len >= MAX_PATH * 2 - 16)
			{
				OutputDebugStringW(L"dll_proxy: system directory path too long or empty\n");
				return nullptr;
			}

			path[sys_dir_len] = L'\\';
			path[sys_dir_len + 1] = L'\0';
			lstrcatW(path, dll_proxy_names[index]);

			dll_proxies[index] = LoadLibraryExW(path, nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
			if (dll_proxies[index] == nullptr)
			{
				OutputDebugStringW((L"dll_proxy: failed to load " + std::wstring(dll_proxy_names[index]) +
					L", error: " + std::to_wstring(GetLastError()) + L"\n").c_str());
				return nullptr;
			}
		}

		if (dll_proxies[index] == nullptr)
		{
			return nullptr;
		}

		return GetProcAddress(dll_proxies[index], name);
	}

	template<typename T>
	static T forward_version_call_internal(dll_proxy index, const char* funcName, T)
	{
		static T proc = nullptr;
		if (proc != nullptr)
		{
			return proc;
		}
		return proc = reinterpret_cast<T>(get_function(index, funcName));
	}

#define forward_version_call(F) forward_version_call_internal(VERSION_DLL, #F, F)

	EXTERN_C BOOL WINAPI GetFileVersionInfoA(LPCSTR lptstrFilename, DWORD dwHandle, DWORD dwLen, LPVOID lpData)
	{
		return forward_version_call(GetFileVersionInfoA)(lptstrFilename, dwHandle, dwLen, lpData);
	}

	EXTERN_C int WINAPI GetFileVersionInfoByHandle(int hMem, LPCWSTR lpFileName, int v2, int v3)
	{
		return forward_version_call(GetFileVersionInfoByHandle)(hMem, lpFileName, v2, v3);
	}

	EXTERN_C BOOL WINAPI GetFileVersionInfoExA(DWORD dwFlags, LPCSTR lpwstrFilename, DWORD dwHandle, DWORD dwLen, LPVOID lpData)
	{
		return forward_version_call(GetFileVersionInfoExA)(dwFlags, lpwstrFilename, dwHandle, dwLen, lpData);
	}

	EXTERN_C BOOL WINAPI GetFileVersionInfoExW(DWORD dwFlags, LPCWSTR lpwstrFilename, DWORD dwHandle, DWORD dwLen, LPVOID lpData)
	{
		return forward_version_call(GetFileVersionInfoExW)(dwFlags, lpwstrFilename, dwHandle, dwLen, lpData);
	}

	EXTERN_C DWORD WINAPI GetFileVersionInfoSizeA(LPCSTR lptstrFilename, LPDWORD lpdwHandle)
	{
		return forward_version_call(GetFileVersionInfoSizeA)(lptstrFilename, lpdwHandle);
	}

	EXTERN_C DWORD WINAPI GetFileVersionInfoSizeExA(DWORD dwFlags, LPCSTR lpwstrFilename, LPDWORD lpdwHandle)
	{
		return forward_version_call(GetFileVersionInfoSizeExA)(dwFlags, lpwstrFilename, lpdwHandle);
	}

	EXTERN_C DWORD WINAPI GetFileVersionInfoSizeExW(DWORD dwFlags, LPCWSTR lpwstrFilename, LPDWORD lpdwHandle)
	{
		return forward_version_call(GetFileVersionInfoSizeExW)(dwFlags, lpwstrFilename, lpdwHandle);
	}

	EXTERN_C DWORD WINAPI GetFileVersionInfoSizeW(LPCWSTR lptstrFilename, LPDWORD lpdwHandle)
	{
		return forward_version_call(GetFileVersionInfoSizeW)(lptstrFilename, lpdwHandle);
	}

	EXTERN_C BOOL WINAPI GetFileVersionInfoW(LPCWSTR lptstrFilename, DWORD dwHandle, DWORD dwLen, LPVOID lpData)
	{
		return forward_version_call(GetFileVersionInfoW)(lptstrFilename, dwHandle, dwLen, lpData);
	}

	EXTERN_C DWORD WINAPI VerLanguageNameA(DWORD wLang, LPSTR szLang, DWORD cchLang)
	{
		return forward_version_call(VerLanguageNameA)(wLang, szLang, cchLang);
	}

	EXTERN_C DWORD WINAPI VerLanguageNameW(DWORD wLang, LPWSTR szLang, DWORD cchLang)
	{
		return forward_version_call(VerLanguageNameW)(wLang, szLang, cchLang);
	}

	EXTERN_C BOOL WINAPI VerQueryValueA(LPCVOID pBlock, LPCSTR lpSubBlock, LPVOID* lplpBuffer, PUINT puLen)
	{
		return forward_version_call(VerQueryValueA)(pBlock, lpSubBlock, lplpBuffer, puLen);
	}

	EXTERN_C BOOL WINAPI VerQueryValueW(LPCVOID pBlock, LPCWSTR lpSubBlock, LPVOID* lplpBuffer, PUINT puLen)
	{
		return forward_version_call(VerQueryValueW)(pBlock, lpSubBlock, lplpBuffer, puLen);
	}
} // namespace big
