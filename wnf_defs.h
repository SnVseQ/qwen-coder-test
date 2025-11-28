/*
 * WNF Definitions Header
 * 
 * This header contains definitions for Windows Notification Facility (WNF) structures
 * and constants used in the WNF callback modification process injection technique.
 */

#ifndef _WNF_DEFS_H_
#define _WNF_DEFS_H_

#include <windows.h>

// WNF State Name structure
typedef struct _WNF_STATE_NAME {
    ULONG Data[2];
} WNF_STATE_NAME, *PWNF_STATE_NAME;

// WNF Type ID structure
typedef struct _WNF_TYPE_ID {
    GUID TypeId;
} WNF_TYPE_ID, *PWNF_TYPE_ID;

// WNF State Name Information
typedef struct _WNF_USER_SUBSCRIPTION_TABLE {
    ULONG Unknown1;
    ULONG Unknown2;
    ULONG Unknown3;
    ULONG Unknown4;
} WNF_USER_SUBSCRIPTION_TABLE, *PWNF_USER_SUBSCRIPTION_TABLE;

// WNF Callback function type
typedef NTSTATUS (NTAPI *PWNF_USER_CALLBACK)(
    PWNF_STATE_NAME StateName,
    ULONG ChangeStamp,
    PWNF_TYPE_ID TypeId,
    PVOID CallbackContext,
    PVOID Buffer,
    ULONG BufferSize
);

// Common WNF state names (these are internal and may vary between Windows versions)
#define WNF_BIOS_BOOT_LOADER_SETTINGS_CHANGED     0x424F4F54  // BOOT
#define WNF_BSTR_SYSTEM_BOOT                      0x74737973  // syst
#define WNF_SHEL_SHELL_MONITOR_POWER_SETTINGS     0x4C454853  // SHEL
#define WNF_SIUF_USER_INFO_CACHE                  0x46554953  // SIUF

// NTAPI function definitions
NTSTATUS NTAPI NtQueryWnfStateData(
    _In_ PWNF_STATE_NAME StateName,
    _In_opt_ PWNF_TYPE_ID TypeId,
    _In_opt_ PVOID ExplicitScope,
    _Out_ PULONG ChangeStamp,
    _Out_ PVOID Buffer,
    _Inout_ PULONG BufferSize
);

NTSTATUS NTAPI NtUpdateWnfStateData(
    _In_ PWNF_STATE_NAME StateName,
    _In_opt_ PVOID Buffer,
    _In_opt_ ULONG BufferSize,
    _In_opt_ PCWNF_TYPE_ID TypeId,
    _In_opt_ PVOID ExplicitScope,
    _In_ ULONG MatchingChangeStamp,
    _In_ ULONG CheckStamp
);

NTSTATUS NTAPI NtSubscribeWnfStateChange(
    _In_ PWNF_STATE_NAME StateName,
    _In_opt_ WNF_TYPE_ID *TypeId,
    _In_opt_ ULONG DesiredAccess,
    _Out_ PWNF_USER_CALLBACK CurrentCallback
);

NTSTATUS NTAPI NtUnsubscribeWnfStateChange(
    _In_ PWNF_STATE_NAME StateName
);

#endif // _WNF_DEFS_H_