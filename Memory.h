#pragma once
#include <Windows.h>
#include <cstdint>
#include <vector>
#include <string>

// ---------------------------------------------------------------------------
// 모듈 베이스 주소 획득
// ---------------------------------------------------------------------------
inline uintptr_t GetModuleBase(const char* moduleName)
{
    return reinterpret_cast<uintptr_t>(GetModuleHandleA(moduleName));
}

// ---------------------------------------------------------------------------
// 메모리 읽기 (안전: 접근 불가 시 기본값 반환)
// ---------------------------------------------------------------------------
template<typename T>
T ReadMemory(uintptr_t address, T fallback = T{})
{
    if (address == 0)
        return fallback;

    __try
    {
        return *reinterpret_cast<T*>(address);
    }
    __except (EXCEPTION_EXECUTE_HANDLER)
    {
        return fallback;
    }
}

// ---------------------------------------------------------------------------
// 포인터 체인 역참조
// 예) ResolvePointerChain(base + 0x05A1F2C0, { 0x10, 0x08, 0x3C })
// ---------------------------------------------------------------------------
inline uintptr_t ResolvePointerChain(uintptr_t base, const std::vector<uintptr_t>& offsets)
{
    uintptr_t addr = base;
    for (size_t i = 0; i < offsets.size(); ++i)
    {
        addr = ReadMemory<uintptr_t>(addr);
        if (addr == 0)
            return 0;
        addr += offsets[i];
    }
    return addr;
}

// ---------------------------------------------------------------------------
// AOB (Array of Bytes) 패턴 스캔
// pattern 예시: "\x48\x89\x5C\x24\x00\x57" + mask "xxxx?x"
// '?' 위치는 와일드카드
// ---------------------------------------------------------------------------
inline uintptr_t AOBScan(uintptr_t start, size_t size,
                         const char* pattern, const char* mask)
{
    const size_t maskLen = strlen(mask);
    const auto end = start + size - maskLen;

    for (uintptr_t addr = start; addr < end; ++addr)
    {
        bool found = true;
        for (size_t i = 0; i < maskLen; ++i)
        {
            if (mask[i] == '?' )
                continue;
            if (*reinterpret_cast<uint8_t*>(addr + i) != static_cast<uint8_t>(pattern[i]))
            {
                found = false;
                break;
            }
        }
        if (found)
            return addr;
    }
    return 0;
}

// ---------------------------------------------------------------------------
// 모듈 전체 범위에서 AOB 스캔
// ---------------------------------------------------------------------------
inline uintptr_t AOBScanModule(const char* moduleName,
                               const char* pattern, const char* mask)
{
    const auto base = GetModuleBase(moduleName);
    if (base == 0)
        return 0;

    const auto* dosHeader = reinterpret_cast<IMAGE_DOS_HEADER*>(base);
    const auto* ntHeaders = reinterpret_cast<IMAGE_NT_HEADERS*>(
        base + dosHeader->e_lfanew);
    const size_t moduleSize = ntHeaders->OptionalHeader.SizeOfImage;

    return AOBScan(base, moduleSize, pattern, mask);
}
