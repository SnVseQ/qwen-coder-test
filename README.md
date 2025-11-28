# WNF Subscription Callback Modification for Process Injection

This project demonstrates a technique for process injection using Windows Notification Facility (WNF) subscription callback modification. This is an advanced Windows internals technique that requires deep understanding of Windows kernel structures.

## Overview

Windows Notification Facility (WNF) is a Windows kernel mechanism that allows components to publish and subscribe to system-wide state changes. The technique described here involves modifying WNF subscription callback functions to achieve process injection.

### Important Notes
- This technique typically requires kernel-level access or a privilege escalation vulnerability
- Direct modification of kernel memory is not possible from user mode without special privileges
- This code is for educational purposes only
- Use only in authorized testing environments

## Components

- `wnf_inject.c`: Main implementation demonstrating the WNF injection technique
- `wnf_defs.h`: Header file containing WNF-related definitions and structures

## How It Works

1. **WNF Subscription Structure**: The Windows kernel maintains a list of WNF subscriptions, each with a callback function pointer
2. **Callback Modification**: By modifying the callback function pointer in a subscription, we can redirect execution flow
3. **Execution**: When the WNF state changes, our modified callback is executed in the context of the subscribing process

## Alternative Approach

Since direct kernel memory modification is not possible from user mode, the implementation demonstrates an alternative approach:

1. **DLL Injection**: Inject a DLL into the target process
2. **API Hooking**: The injected DLL hooks WNF-related API calls
3. **Interception**: The hooked functions intercept WNF operations and redirect execution

## Building

To compile this code, you'll need a Windows development environment with access to Windows SDK:

```bash
cl wnf_inject.c /link /out:wnf_inject.exe
```

## Usage

```bash
wnf_inject.exe <target_pid>
```

Replace `<target_pid>` with the process ID of the target process.

## Technical Details

### WNF Structures

The implementation includes structures that represent internal WNF data structures:

- `_WNF_SUBSCRIPTION_INTERNAL`: Represents a WNF subscription with callback information
- `WNF_STATE_NAME`: Identifies a specific WNF state
- `WNF_TYPE_ID`: Type identifier for WNF data

### NTAPI Functions

The code uses several NTAPI functions:

- `NtQueryWnfStateData`: Queries the current value of a WNF state
- `NtUpdateWnfStateData`: Updates the value of a WNF state
- `NtSubscribeWnfStateChange`: Subscribes to WNF state changes
- `NtUnsubscribeWnfStateChange`: Unsubscribes from WNF state changes

## Limitations

- Requires kernel privileges for direct memory modification
- Windows version-specific implementation details
- Modern Windows security features may prevent some techniques
- Detection by security products is likely

## Security Implications

This technique demonstrates how advanced attackers might bypass traditional security measures. Understanding these techniques helps security professionals better defend against them.

## Legal Disclaimer

This code is provided for educational purposes only. The authors are not responsible for any misuse of this code. Always ensure you have proper authorization before testing on systems you do not own.