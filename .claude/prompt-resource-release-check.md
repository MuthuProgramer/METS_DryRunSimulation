# Code Review Prompt: Resource Release on All Branches

## Critical: Pre-Implementation Checklist (MANDATORY)

Before implementing any changes described in this document, you MUST complete the following steps:

1. **Complete Resource Scan** — Scan the ENTIRE source file from beginning to end, identifying ALL resource acquisitions
2. **Create Complete Resource Inventory** — Document every resource with file name, line number, function name, resource type, variable, and all return paths
3. **Verify with Regex** — Use regex searches (`fopen\s*\(`, `malloc\s*\(`, `pthread_mutex_lock\s*\(`, `socket\s*\(`, `fclose\s*\(`, `free\s*\(`, `pthread_mutex_unlock\s*\(`) to cross-reference with manual scan
4. **Implementation Verification** — After adding resource releases, cross-verify each function against the inventory and perform a final scan

**Failure to complete this checklist may result in missed operations that need updates.**

---

## Overview

This document defines the standard for ensuring all acquired resources (FILE pointers, allocated memory, locks, sockets, etc.) are properly released on **every possible code path** including early returns, error conditions, and normal execution. This prevents resource leaks, deadlocks, and system instability in long-running firmware systems.

**Key Principle:** Every resource acquired must be released on ALL code paths before returning from a function.

---

## Common Resource Leak Issues

### Issue 1: FILE Pointer Not Closed on Error Path

```c
// BAD - File not closed on error path
short ProcessFile(const char *filename)
{
    short sRetVal = NBRPE_SUCCESS;
    FILE *pfFile = NULL;
    char acBuffer[256] = {0};

    pfFile = fopen(filename, "r");
    if(pfFile == NULL)
    {
        printf("ERROR \t: NULL pointer access in function %s \r\n", __func__);
        return DP_HFRPE_NULL_PTR_ACCESS;  /* OK - file never opened */
    }

    if(fread(acBuffer, 1, sizeof(acBuffer), pfFile) == 0)
    {
        printf("ERROR \t: Read failed in function %s \r\n", __func__);
        return DP_RPE_FILE_ERROR;  /* BUG: File not closed! */
    }

    fclose(pfFile);  /* Only closed on success path */
    return sRetVal;
}

// GOOD - File closed on ALL return paths
short ProcessFile(const char *filename)
{
    short sRetVal = NBRPE_SUCCESS;
    FILE *pfFile = NULL;
    char acBuffer[256] = {0};

    pfFile = fopen(filename, "r");
    if(pfFile == NULL)
    {
        printf("ERROR \t: NULL pointer access in function %s \r\n", __func__);
        return DP_HFRPE_NULL_PTR_ACCESS;
    }

    if(fread(acBuffer, 1, sizeof(acBuffer), pfFile) == 0)
    {
        printf("ERROR \t: Read failed in function %s \r\n", __func__);
        fclose(pfFile);  /* Close before return */
        pfFile = NULL;
        return DP_RPE_FILE_ERROR;
    }

    fclose(pfFile);
    pfFile = NULL;
    return sRetVal;
}
```

### Issue 2: Memory Not Freed on Error Path

```c
// BAD - Memory leak on error path
short ProcessData(unsigned int uiSize)
{
    short sRetVal = NBRPE_SUCCESS;
    char *pBuffer = NULL;

    pBuffer = malloc(uiSize);
    if(pBuffer == NULL)
    {
        printf("ERROR \t: NULL pointer access in function %s \r\n", __func__);
        return DP_HFRPE_NULL_PTR_ACCESS;
    }

    if(ValidationFailed(uiSize))
    {
        printf("ERROR \t: Validation failed in function %s \r\n", __func__);
        return DP_HFRPE_VALIDATION_ERROR;  /* BUG: pBuffer not freed! */
    }

    free(pBuffer);
    return sRetVal;
}

// GOOD - Memory freed on ALL return paths
short ProcessData(unsigned int uiSize)
{
    short sRetVal = NBRPE_SUCCESS;
    char *pBuffer = NULL;

    pBuffer = malloc(uiSize);
    if(pBuffer == NULL)
    {
        printf("ERROR \t: Memory allocation failed in function %s \r\n", __func__);
        return DP_HFRPE_NULL_PTR_ACCESS;
    }

    if(ValidationFailed(uiSize))
    {
        printf("ERROR \t: Validation failed in function %s \r\n", __func__);
        free(pBuffer);  /* Free before return */
        pBuffer = NULL;
        return DP_HFRPE_VALIDATION_ERROR;
    }

    free(pBuffer);
    pBuffer = NULL;
    return sRetVal;
}
```

### Issue 3: Lock Not Released on Early Return (Deadlock)

```c
// BAD - Lock not released on error path (deadlock!)
short UpdateSharedData(unsigned int uiValue)
{
    short sRetVal = NBRPE_SUCCESS;

#ifdef linux
    sRetVal = pthread_mutex_lock(&g_data_mutex);
    if(sRetVal != 0)
    {
        printf("ERROR \t: Mutex lock failed in function %s \r\n", __func__);
        return DP_RPE_PROCESSING_ERROR;
    }
#endif

    if(ValidationFailed(uiValue))
    {
#ifdef linux
        pthread_mutex_unlock(&g_data_mutex);  /* Released */
#endif
        return DP_HFRPE_VALIDATION_ERROR;  /* BUG: Missing unlock above! */
    }

    g_sharedData = uiValue;
#ifdef linux
    pthread_mutex_unlock(&g_data_mutex);
#endif
    return sRetVal;
}

// GOOD - Lock released on ALL paths
short UpdateSharedData(unsigned int uiValue)
{
    short sRetVal = NBRPE_SUCCESS;

#ifdef linux
    sRetVal = pthread_mutex_lock(&g_data_mutex);
    if(sRetVal != 0)
    {
        printf("ERROR \t: Mutex lock failed in function %s \r\n", __func__);
        return DP_RPE_PROCESSING_ERROR;
    }
#endif

    if(ValidationFailed(uiValue))
    {
#ifdef linux
        pthread_mutex_unlock(&g_data_mutex);  /* Released on error path */
#endif
        return DP_HFRPE_VALIDATION_ERROR;
    }

    g_sharedData = uiValue;
#ifdef linux
    pthread_mutex_unlock(&g_data_mutex);
#endif
    return sRetVal;
}
```

### Issue 4: Multiple Resources — Cleanup Label Pattern

```c
// BAD - Multiple early returns, easy to miss cleanup
short ProcessMultipleResources(const char *filename, unsigned int uiSize)
{
    short sRetVal = NBRPE_SUCCESS;
    FILE *pfFile = NULL;
    char *pBuffer = NULL;
    int *piData = NULL;

    pBuffer = malloc(uiSize);
    if(pBuffer == NULL)
    {
        return DP_HFRPE_NULL_PTR_ACCESS;
    }

    piData = malloc(sizeof(int) * 100);
    if(piData == NULL)
    {
        free(pBuffer);
        pBuffer = NULL;
        return DP_HFRPE_NULL_PTR_ACCESS;
    }

    pfFile = fopen(filename, "r");
    if(pfFile == NULL)
    {
        free(pBuffer);
        pBuffer = NULL;
        free(piData);
        piData = NULL;
        return DP_RPE_FILE_ERROR;
    }

    if(ProcessingFailed())
    {
        fclose(pfFile);
        pfFile = NULL;
        free(pBuffer);
        pBuffer = NULL;
        free(piData);
        piData = NULL;
        return DP_RPE_PROCESSING_ERROR;
    }

    fclose(pfFile);
    pfFile = NULL;
    free(pBuffer);
    pBuffer = NULL;
    free(piData);
    piData = NULL;
    return sRetVal;
}

// GOOD - Single cleanup label pattern
short ProcessMultipleResources(const char *filename, unsigned int uiSize)
{
    short sRetVal = NBRPE_SUCCESS;
    FILE *pfFile = NULL;
    char *pBuffer = NULL;
    int *piData = NULL;

    pBuffer = malloc(uiSize);
    if(pBuffer == NULL)
    {
        printf("ERROR \t: Memory allocation failed in function %s \r\n", __func__);
        sRetVal = DP_HFRPE_NULL_PTR_ACCESS;
        goto cleanup;
    }

    piData = malloc(sizeof(int) * 100);
    if(piData == NULL)
    {
        printf("ERROR \t: Memory allocation failed in function %s \r\n", __func__);
        sRetVal = DP_HFRPE_NULL_PTR_ACCESS;
        goto cleanup;
    }

    pfFile = fopen(filename, "r");
    if(pfFile == NULL)
    {
        printf("ERROR \t: Invalid file pointer access in function %s \r\n", __func__);
        sRetVal = DP_RPE_FILE_ERROR;
        goto cleanup;
    }

    if(ProcessingFailed())
    {
        printf("ERROR \t: Processing failed in function %s \r\n", __func__);
        sRetVal = DP_RPE_PROCESSING_ERROR;
        goto cleanup;
    }

cleanup:
    /* Single cleanup point — release in reverse order of acquisition */
    if(pfFile != NULL)
    {
        fclose(pfFile);
        pfFile = NULL;
    }
    if(piData != NULL)
    {
        free(piData);
        piData = NULL;
    }
    if(pBuffer != NULL)
    {
        free(pBuffer);
        pBuffer = NULL;
    }

    return sRetVal;
}
```

### Issue 5: Incorrect Cleanup — Double Resource Release Attempt

```c
// BAD - Attempting to release already-failed resource
short DP_Drone_Init(void)
{
    int iResult = 0;
    short sRetVal = NBRPE_SUCCESS;

#ifdef linux
    g_DroneHandle.iDroneMsgQueueId = msgget(DP_DRONE_MSG_QUEUE_KEY, 0666 | IPC_CREAT);
    if(g_DroneHandle.iDroneMsgQueueId == NBRPE_FAILURE)
    {
        perror("msgget failed");
        return DP_RPE_PROCESSING_ERROR;
    }

    sRetVal = msgctl(g_DroneHandle.iDroneMsgQueueId, IPC_RMID, NULL);
    if(sRetVal == -1)
    {
        printf("\n\rError on queue delete in function %s \r\n", __func__);
        msgctl(g_DroneHandle.iDroneMsgQueueId, IPC_RMID, NULL);  /* BUG: Already called above! */
        return DP_RPE_PROCESSING_ERROR;
    }
#endif

    iResult = InitializeDJIDecoder();
    if (iResult != KDJI_SUCCESS)
    {
        printf("Error: Failed to initialize DJI decoder in function %s \r\n", __func__);
#ifdef linux
        msgctl(g_DroneHandle.iDroneMsgQueueId, IPC_RMID, NULL);  /* BUG: Queue already deleted! */
#endif
        return 1;
    }
    return NBRPE_SUCCESS;
}

// GOOD - Proper resource management — no double cleanup
short DP_Drone_Init(void)
{
    int iResult = 0;
    short sRetVal = NBRPE_SUCCESS;

#ifdef linux
    g_DroneHandle.iDroneMsgQueueId = msgget(DP_DRONE_MSG_QUEUE_KEY, 0666 | IPC_CREAT);
    if(g_DroneHandle.iDroneMsgQueueId == NBRPE_FAILURE)
    {
        perror("msgget failed");
        return DP_RPE_PROCESSING_ERROR;
    }

    sRetVal = msgctl(g_DroneHandle.iDroneMsgQueueId, IPC_RMID, NULL);
    if(sRetVal == -1)
    {
        printf("\n\rError on queue delete in function %s \r\n", __func__);
        return DP_RPE_PROCESSING_ERROR;  /* Just return — no second cleanup attempt */
    }

    g_DroneHandle.iDroneMsgQueueId = msgget(DP_DRONE_MSG_QUEUE_KEY, 0666 | IPC_CREAT);
    if(g_DroneHandle.iDroneMsgQueueId == NBRPE_FAILURE)
    {
        perror("msgget failed");
        return DP_RPE_PROCESSING_ERROR;
    }
#endif

    iResult = InitializeDJIDecoder();
    if (iResult != KDJI_SUCCESS)
    {
        printf("Error: Failed to initialize DJI decoder in function %s \r\n", __func__);
        /* No cleanup needed — queue will be cleaned up by system on process exit */
        return DP_RPE_PROCESSING_ERROR;
    }
    return NBRPE_SUCCESS;
}
```

---

## Validation Patterns

### Pattern 1: Single Resource Release

```c
short FunctionWithSingleResource(const char *filename)
{
    short sRetVal = NBRPE_SUCCESS;
    FILE *pfFile = NULL;

    pfFile = fopen(filename, "r");
    if(pfFile == NULL)
    {
        printf("ERROR \t: Invalid file pointer access in function %s \r\n", __func__);
        return DP_HFRPE_NULL_PTR_ACCESS;
    }

    if(ProcessingFailed())
    {
        printf("ERROR \t: Processing failed in function %s \r\n", __func__);
        fclose(pfFile);  /* Release on error */
        pfFile = NULL;
        return DP_RPE_PROCESSING_ERROR;
    }

    fclose(pfFile);  /* Release on success */
    pfFile = NULL;
    return sRetVal;
}
```

### Pattern 2: Two Resources (Reverse Order Release)

```c
short FunctionWithTwoResources(const char *filename, unsigned int uiSize)
{
    short sRetVal = NBRPE_SUCCESS;
    FILE *pfFile = NULL;
    char *pBuffer = NULL;

    pBuffer = malloc(uiSize);
    if(pBuffer == NULL)
    {
        printf("ERROR \t: Memory allocation failed in function %s \r\n", __func__);
        return DP_HFRPE_NULL_PTR_ACCESS;
    }

    pfFile = fopen(filename, "r");
    if(pfFile == NULL)
    {
        printf("ERROR \t: Invalid file pointer access in function %s \r\n", __func__);
        free(pBuffer);  /* Release earlier resource first */
        pBuffer = NULL;
        return DP_RPE_FILE_ERROR;
    }

    if(ProcessingFailed())
    {
        printf("ERROR \t: Processing failed in function %s \r\n", __func__);
        fclose(pfFile);  /* Release in reverse order of acquisition */
        pfFile = NULL;
        free(pBuffer);
        pBuffer = NULL;
        return DP_RPE_PROCESSING_ERROR;
    }

    /* Success cleanup in reverse order */
    fclose(pfFile);
    pfFile = NULL;
    free(pBuffer);
    pBuffer = NULL;
    return sRetVal;
}
```

### Pattern 3: Three or More Resources (Cleanup Label)

```c
short FunctionWithMultipleResources(const char *filename, unsigned int uiSize)
{
    short sRetVal = NBRPE_SUCCESS;
    FILE *pfFile = NULL;
    char *pBuffer1 = NULL;
    char *pBuffer2 = NULL;
    int *piData = NULL;

    pBuffer1 = malloc(256);
    if(pBuffer1 == NULL)
    {
        printf("ERROR \t: Memory allocation failed in function %s \r\n", __func__);
        sRetVal = DP_HFRPE_NULL_PTR_ACCESS;
        goto cleanup;
    }

    pBuffer2 = malloc(512);
    if(pBuffer2 == NULL)
    {
        printf("ERROR \t: Memory allocation failed in function %s \r\n", __func__);
        sRetVal = DP_HFRPE_NULL_PTR_ACCESS;
        goto cleanup;
    }

    piData = malloc(sizeof(int) * 100);
    if(piData == NULL)
    {
        printf("ERROR \t: Memory allocation failed in function %s \r\n", __func__);
        sRetVal = DP_HFRPE_NULL_PTR_ACCESS;
        goto cleanup;
    }

    pfFile = fopen(filename, "r");
    if(pfFile == NULL)
    {
        printf("ERROR \t: Invalid file pointer access in function %s \r\n", __func__);
        sRetVal = DP_RPE_FILE_ERROR;
        goto cleanup;
    }

    /* Processing with potential early returns */
    if(ProcessingStep1Failed())
    {
        printf("ERROR \t: Processing step 1 failed in function %s \r\n", __func__);
        sRetVal = DP_RPE_PROCESSING_ERROR;
        goto cleanup;
    }

cleanup:
    /* Single cleanup point — release in reverse order of acquisition */
    if(pfFile != NULL)
    {
        fclose(pfFile);
        pfFile = NULL;
    }
    if(piData != NULL)
    {
        free(piData);
        piData = NULL;
    }
    if(pBuffer2 != NULL)
    {
        free(pBuffer2);
        pBuffer2 = NULL;
    }
    if(pBuffer1 != NULL)
    {
        free(pBuffer1);
        pBuffer1 = NULL;
    }

    return sRetVal;
}
```

### Pattern 4: Lock Release with Flag

```c
short FunctionWithLock(unsigned int uiValue)
{
    short sRetVal = NBRPE_SUCCESS;

#ifdef linux
    sRetVal = pthread_mutex_lock(&g_data_mutex);
    if(sRetVal != 0)
    {
        printf("ERROR \t: Mutex lock failed in function %s \r\n", __func__);
        return DP_RPE_PROCESSING_ERROR;
    }
#endif

    if(ValidationFailed(uiValue))
    {
#ifdef linux
        pthread_mutex_unlock(&g_data_mutex);
#endif
        return DP_HFRPE_VALIDATION_ERROR;
    }

    g_sharedData = uiValue;
#ifdef linux
    pthread_mutex_unlock(&g_data_mutex);
#endif
    return sRetVal;
}

/* Alternative: Use flag to track lock state */
short FunctionWithLockFlag(unsigned int uiValue)
{
    short sRetVal = NBRPE_SUCCESS;

#ifdef linux
    sRetVal = pthread_mutex_lock(&g_data_mutex);
    if(sRetVal != 0)
    {
        printf("ERROR \t: Mutex lock failed in function %s \r\n", __func__);
        return DP_RPE_PROCESSING_ERROR;
    }
    /* Lock held — ensure unlock on all paths */
#endif

    if(ValidationFailed(uiValue))
    {
#ifdef linux
        pthread_mutex_unlock(&g_data_mutex);
#endif
        return DP_HFRPE_VALIDATION_ERROR;
    }

    g_sharedData = uiValue;
#ifdef linux
    pthread_mutex_unlock(&g_data_mutex);
#endif
    return sRetVal;
}
```

---

## Key Rules

### Rule 1: FILE Pointer Release
Close all FILE pointers (including `dp_rpe_fclose`) before EVERY return statement, including error paths and early returns.

### Rule 2: Memory Release
Free all `malloc`/`calloc`/`realloc` allocations before EVERY return statement, including error paths and early returns.

### Rule 3: Lock Release
Always release mutex/locks before returning from the function — prevents deadlocks. Check all `#ifdef linux` and `#ifdef WIN32` blocks.

### Rule 4: Socket Release
Close all sockets before EVERY return statement. Use `close()` on Linux, `closesocket()` on Windows.

### Rule 5: NULL Check Before Release
Always check for NULL before releasing resources:
```c
if(pfFile != NULL)
{
    fclose(pfFile);
    pfFile = NULL;
}
```

### Rule 6: Set to NULL After Release
Always set resource handles to NULL after releasing:
- Prevents double-close/double-free
- Prevents use-after-free bugs
- Makes cleanup code safe to call multiple times

### Rule 7: Reverse Order Release
Release resources in **reverse order** of acquisition:
- Last acquired = First released
- Example: If allocated A, then B, then C → Release C, then B, then A

### Rule 8: Cleanup Label Pattern
For functions with 3+ resources or multiple error paths, use a single cleanup label:
```c
goto cleanup;  /* On any error or early return */

cleanup:
    if(pfFile != NULL) { fclose(pfFile); pfFile = NULL; }
    if(pBuffer != NULL) { free(pBuffer); pBuffer = NULL; }
    return sRetVal;
```

### Rule 9: Check All Return Paths
Verify every `return` statement releases all acquired resources. Count every return in the function.

### Rule 10: Early Returns
Pay special attention to early returns inside `if`/`else`/`switch`/`case` blocks — these are the most common source of resource leaks.

### Rule 11: Do Not Attempt Cleanup on Already-Failed Operations
- Do not call cleanup functions on resources that failed to acquire
- Do not call cleanup functions multiple times on the same resource
- Example: If `msgctl(..., IPC_RMID, ...)` fails, do not call it again — just return

### Rule 12: Understand Resource Lifecycle Before Cleanup
- Identify if a resource was actually acquired before attempting cleanup
- Track the state of resources through initialization sequences
- Consider whether cleanup is necessary — some resources are cleaned up by the OS on process exit

### Rule 13: Error Code Standard
- For **memory allocation failures** (malloc/calloc NULL): return `DP_HFRPE_NULL_PTR_ACCESS`
- For **FILE pointer failures** (fopen NULL): return `DP_HFRPE_NULL_PTR_ACCESS`
- For **general resource leak/processing failures**: return `DP_HFRPE_VALIDATION_ERROR` or `DP_RPE_PROCESSING_ERROR`

### Rule 14: Error Message Format
All error messages MUST follow this format:
```c
printf("ERROR \t: <descriptive message> in function %s \r\n", __func__);
```

### Rule 15: C89 Compliance — Variable Declarations
All variable declarations MUST be at the beginning of the function scope (immediately after the opening brace `{`).

### Rule 16: C89 Compliance — Parentheses for Multiple Conditions
Use explicit parentheses around each condition in logical AND/OR statements:
```c
if((pBuffer1 == NULL) && (pBuffer2 == NULL))
```

### Rule 17: No Extra Comments
Do NOT add compliance/validation comments above resource operations. The code should remain clean.

### Rule 18: Preserve Existing Comments
Do NOT delete existing comments other than resource release error comments.

### Rule 19: Macros/Inline Functions
Do NOT modify code. Add comment `FIXME:RESOURCE_LEAK_MACROS` **above** the function/macro definition.

### Rule 20: Callback Functions
If found, add comment `FIXME:RESOURCE_LEAK_CALLBACK` **above** the function definition.

### Rule 21: Custom FILE Wrappers
Treat `dp_rpe_fopen`/`dp_rpe_fclose`/`dp_rpe_fread`/`dp_rpe_fwrite` identically to standard C FILE functions for validation purposes.

---

## FIXME Comment Flags

| Flag | When to Use |
|------|-------------|
| `FIXME:RESOURCE_LEAK` | Resource not released on all paths |
| `FIXME:RESOURCE_LEAK_MACROS` | Resource operations in macros (do not modify code) |
| `FIXME:RESOURCE_LEAK_CALLBACK` | Resource operations in callback functions (do not modify code) |

---

## Tool Constraints

**IMPORTANT: The Edit tool strips trailing whitespace (tabs/spaces) from every line in `old_string`.** If a line in your target text has a trailing tab or spaces, the Edit tool will NOT match it.

**When the Edit tool repeatedly fails for a file:**
1. Verify the actual line endings with `sed -n '<line>p' <file> | cat -A` — look for `\t` (tab) or `\r` (carriage return) at the end
2. If the file has trailing whitespace that prevents matching, switch to `sed` or `awk` with line-number targeting
3. Apply all edits for a single file in one batch using `sed`/`awk` to avoid line number shifts

**Before attempting any Edit, always read the exact target lines with `cat -A` to verify the precise whitespace.**

---

## Files to Modify

- All `.c` files in `FW_SRC/` and `HAL_SRC/` directories

---

## Summary of All Checks

| Check | Location | Description |
|-------|----------|-------------|
| FILE Pointer | Before each return | fclose on ALL code paths |
| Memory (malloc) | Before each return | free on ALL code paths |
| Lock (mutex) | Before each return | unlock on ALL code paths |
| Socket | Before each return | close/closesocket on ALL code paths |
| Reverse Order | Cleanup block | Last acquired = First released |
| Set to NULL | After release | Prevent double-free/use-after-close |
| NULL Check | Before release | Check resource is not NULL |
| Double Release | Cleanup code | Do not release already-released resources |
| Cleanup Label | 3+ resources | Use goto cleanup pattern |

---

## Two-Pass Review Workflow (MANDATORY)

### Pass 1: Initial Review and Fix
1. Read the **entire file** upfront with `Read`
2. From the file content, identify all resource acquisitions and all return paths
3. Before applying edits, verify the exact target lines using `sed -n '<start>,<end>p' <file> | cat -A`
4. **Apply all edits for a single file in one batch** using `sed` or `awk` with line-number targeting, NOT individual Edit tool calls
5. For each function with resource acquisitions, check ALL applicable conditions:
   - All resources released on ALL return paths?
   - Resources released in reverse order?
   - Handles set to NULL after release?
   - No double-release attempts?
6. Fix any that fail any condition — add missing releases, add FIXME flags where needed

### Pass 2: Recheck (MANDATORY)
After completing Pass 1 on a file, **immediately re-read the same file from disk** and repeat the full check:

1. Re-read the file from disk — do not rely on the previous read
2. Re-scan every function using the same criteria
3. Verify ALL return paths release ALL resources
4. Compare the current file with the original to ensure:
   - No existing logic was accidentally modified or removed
   - Only resource releases were added (no logic changes)
   - Correct error codes used
5. If anything was missed during Pass 1, fix it now
6. Re-scan once more to confirm no more issues

### Final Summary Report
At the end of both passes, provide a summary listing:
- Total number of files reviewed
- Total number of functions with resource leaks fixed
- Total number of calls with FIXME flags added (and why)
- Total number of functions already clean (no issues found)
- Any files or functions where changes could not be completed

---

*This document is part of the DP-ECM firmware security validation framework.*
