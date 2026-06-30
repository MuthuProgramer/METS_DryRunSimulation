# Code Review Prompt: Memset and Memcpy Validation Check

## Critical: Pre-Implementation Checklist (MANDATORY)

Before implementing any changes described in this document, you MUST complete the following steps:

1. **Complete Memset/Memcpy Scan** — Scan the ENTIRE source file from beginning to end, identifying ALL `memset()` and `memcpy()` calls (not just obvious ones)
2. **Create Complete Memset/Memcpy Inventory** — Document every call with file name, line number, function name, destination/source pointers, size source, and validation status
3. **Verify Inventory Completeness** — Use regex searches (`memset\s*\(`, `memcpy\s*\(`) to cross-reference with manual scan
4. **Implementation Verification** — After adding validations, cross-verify each function against the inventory and perform a final scan

**Failure to complete this checklist may result in missed operations that need updates.**

---

## Overview

This document defines the standards for validating `memset` and `memcpy` usage in the DP-ECM firmware codebase to prevent common security vulnerabilities and bugs.

---

## Memset Validation Rules

### Issue 1: NULL Destination Pointer

```c
// BAD - Potential crash
memset(NULL, 0, size);

// GOOD - Pointer validated before use
if(dest_ptr == NULL)
{
    printf("ERROR \t: Null pointer access in function %s \r\n", __func__);
    return DP_HFRPE_NULL_PTR_ACCESS;
}
memset(dest_ptr, 0, size);
```

### Issue 2: Invalid Size (Zero or Exceeds Buffer)

```c
// BAD - No validation
memset(buffer, 0, in_size);

// GOOD - Validate size just before memset
if((in_size == 0) || (in_size > sizeof(buffer)))
{
    printf("ERROR \t: Invalid size %u in function %s \r\n", in_size, __func__);
    return DP_HFRPE_MEM_SIZE_ERROR;
}
memset(buffer, 0, in_size);
```

### Issue 3: Wrong sizeof Usage (sizeof on Pointer Instead of Array)

```c
// BAD - Wrong size (using sizeof on pointer)
char *buffer = malloc(100);
memset(buffer, 0, sizeof(buffer));  // sizeof returns pointer size (4/8), not 100

// GOOD - Use correct size
memset(buffer, 0, 100);
// OR for stack arrays:
char local_buf[64];
memset(local_buf, 0, sizeof(local_buf));
```

### Issue 4: Integer Overflow in Size Calculation

```c
// BAD - Potential integer overflow
unsigned int size = count * element_size;
memset(buffer, 0, size);

// GOOD - Check for overflow
unsigned int uiMemsetSize;
uiMemsetSize = count * sizeof(unsigned short);
if((count > 0) && (uiMemsetSize / sizeof(unsigned short) != count))
{
    printf("ERROR \t: Integer overflow in size calculation in function %s \r\n", __func__);
    return DP_HFRPE_MEM_SIZE_ERROR;
}
memset(buffer, 0, uiMemsetSize);
```

### Issue 5: Stack Buffer Overflow

```c
// BAD - Size exceeds stack buffer
char local_buf[64];
memset(local_buf, 0, in_size);  // in_size could be > 64

// GOOD - Validate against stack buffer size
if(in_size > sizeof(local_buf))
{
    printf("ERROR \t: Stack buffer overflow in function %s \r\n", __func__);
    return DP_HFRPE_MEM_SIZE_ERROR;
}
memset(local_buf, 0, in_size);
```

### Issue 6: Wrong sizeof for Structure Member Arrays

```c
// BAD - Using sizeof(type) for structure member array
memset(pStruct->arrfTotalAGCAttn_dB, 0, sizeof(DP_DFSRX_RF_AGC_STATE));

// GOOD - Using sizeof(variable) for the actual array member
memset(pStruct->arrfTotalAGCAttn_dB, 0, sizeof(pStruct->arrfTotalAGCAttn_dB));
```

### Issue 7: Value Parameter Validation

```c
// BAD - Non-standard value (not 0, '\0', or 0xFF)
memset(buffer, 0x5A, size);

// GOOD - Only 0, '\0', or 0xFF allowed
memset(buffer, 0, size);          // Clear to zero for structs/integers
memset(charBuffer, '\0', size);   // '\0' for char arrays
memset(buffer, 0xFF, size);       // Set all bits to 1
```

### Issue 8: Missing malloc Check Before Memset

```c
// BAD - malloc result not checked
char *buffer = malloc(size);
memset(buffer, 0, size);  // Crash if malloc failed

// GOOD - Check allocation first
char *buffer = malloc(size);
if(buffer == NULL)
{
    printf("ERROR \t: Memory allocation failed in function %s \r\n", __func__);
    return DP_HFRPE_NULL_PTR_ACCESS;
}
memset(buffer, 0, size);
```

### Issue 9: User Input Size Validation

```c
// BAD - Direct use of user-supplied size
memset(buffer, 0, user_supplied_size);

// GOOD - Validate user input
if((user_supplied_size == 0) || (user_supplied_size > MAX_BUFFER_SIZE))
{
    printf("ERROR \t: Invalid user-supplied size in function %s \r\n", __func__);
    return DP_HFRPE_MEM_SIZE_ERROR;
}
memset(buffer, 0, user_supplied_size);
```

---

## Memcpy Validation Rules

### Issue 1: NULL Destination Pointer

```c
// BAD - Potential crash
memcpy(NULL, source, size);

// GOOD - Pointer validated before use
if(dest_ptr == NULL)
{
    printf("ERROR \t: Null pointer access in function %s \r\n", __func__);
    return DP_HFRPE_NULL_PTR_ACCESS;
}
memcpy(dest_ptr, source, size);
```

### Issue 2: NULL Source Pointer

```c
// BAD - Potential crash
memcpy(dest, NULL, size);

// GOOD - Source pointer validated before use
if(source_ptr == NULL)
{
    printf("ERROR \t: Null pointer access in function %s \r\n", __func__);
    return DP_HFRPE_NULL_PTR_ACCESS;
}
memcpy(dest, source_ptr, size);
```

### Issue 3: Invalid Size (Exceeds Buffer)

```c
// BAD - No validation
memcpy(dest, source, user_supplied_size);

// GOOD - Validate size before memcpy (only upper bound - zero is valid)
if(copy_size > sizeof(dest_buffer))
{
    printf("ERROR \t: Invalid size %u in function %s \r\n", copy_size, __func__);
    return DP_HFRPE_MEM_SIZE_ERROR;
}
memcpy(dest_buffer, source, copy_size);
```

Note: Zero size is valid for memcpy — it safely copies nothing and won't crash.

### Issue 4: Integer Overflow in Size Calculation

```c
// BAD - Potential integer overflow
unsigned int size = count * element_size;
memcpy(buffer, source, size);

// GOOD - Check for overflow before calculation
unsigned int uiCopySize;
uiCopySize = count * sizeof(unsigned short);
if((count > 0) && (uiCopySize / sizeof(unsigned short) != count))
{
    printf("ERROR \t: Integer overflow in size calculation in function %s \r\n", __func__);
    return DP_HFRPE_MEM_SIZE_ERROR;
}
memcpy(buffer, source, uiCopySize);
```

### Issue 5: Destination Buffer Overflow

```c
// BAD - Size exceeds destination buffer
char dest_buf[64];
memcpy(dest_buf, source, in_size);  // in_size could be > 64

// GOOD - Validate against destination buffer size
if((copy_size > sizeof(dest_buf)))
{
    printf("ERROR \t: Destination buffer overflow in function %s \r\n", __func__);
    return DP_HFRPE_MEM_SIZE_ERROR;
}
memcpy(dest_buf, source, copy_size);
```

### Issue 6: Source Buffer Overflow

```c
// BAD - Size exceeds source buffer
char src_buf[128];
memcpy(dest, src_buf, copy_size);  // copy_size could be > 128

// GOOD - Validate against source buffer size
if((copy_size > sizeof(src_buf)))
{
    printf("ERROR \t: Source buffer overflow in function %s \r\n", __func__);
    return DP_HFRPE_MEM_SIZE_ERROR;
}
memcpy(dest, src_buf, copy_size);
```

### Issue 7: Overlapping Buffers

```c
// BAD - Potential overlapping buffers
memcpy(buf, buf + offset, size);  // Buffers may overlap

// GOOD - Use memmove for overlapping buffers, or ensure no overlap
if((buf1 < buf2 && buf1 + size <= buf2) || (buf2 < buf1 && buf2 + size <= buf1))
{
    memcpy(buf1, buf2, size);  // No overlap, safe
}
else
{
    memmove(buf1, buf2, size);  // Overlap exists, use memmove
}
```

### Issue 8: Wrong sizeof Usage (sizeof on Pointer)

```c
// BAD - Wrong size (using sizeof on pointer)
char *buffer = malloc(100);
memcpy(buffer, source, sizeof(buffer));  // sizeof returns pointer size (4/8), not 100

// GOOD - Use correct size
memcpy(buffer, source, 100);
// OR for stack arrays:
char local_buf[64];
memcpy(local_buf, source, sizeof(local_buf));
```

---

## Standard Patterns

### Pattern 1: Memset with Parameter Validation

```c
short FunctionWithMemset(char *out_buffer, unsigned int in_size)
{
    short sRetVal = NBRPE_SUCCESS;

    /* NULL pointer validation */
    if(out_buffer == NULL)
    {
        printf("ERROR \t: Null pointer access in function %s \r\n", __func__);
        return DP_HFRPE_NULL_PTR_ACCESS;
    }

    /* Size validation just before memset */
    if((in_size == 0) || (in_size > sizeof(out_buffer)))
    {
        printf("ERROR \t: Invalid size %u in function %s \r\n", in_size, __func__);
        return DP_HFRPE_MEM_SIZE_ERROR;
    }
    memset(out_buffer, 0, in_size);

    return sRetVal;
}
```

### Pattern 2: Memset with sizeof on Fixed Array (No Size Validation Needed)

```c
short FunctionWithFixedArray(void)
{
    short sRetVal = NBRPE_SUCCESS;
    char local_buf[64];

    /* No size validation needed — sizeof(local_buf) is a compile-time constant (64), never 0 */
    memset(local_buf, 0, sizeof(local_buf));

    return sRetVal;
}
```

### Pattern 3: Memset on Structure Member Array (sizeof Variable)

```c
short FunctionWithStructMember(S_HFRPE_CALIB *pCalib)
{
    short sRetVal = NBRPE_SUCCESS;

    /* NULL pointer validation */
    if(pCalib == NULL)
    {
        printf("ERROR \t: Null pointer access in function %s \r\n", __func__);
        return DP_HFRPE_NULL_PTR_ACCESS;
    }

    /* Use sizeof(variable member), NOT sizeof(type) */
    memset(&pCalib->arrfCalibrationData, 0, sizeof(pCalib->arrfCalibrationData));

    return sRetVal;
}
```

### Pattern 4: Memcpy with NULL Validation and Size Check

```c
short FunctionWithMemcpy(char *dest_buffer, char *source_buffer, unsigned int copy_size)
{
    short sRetVal = NBRPE_SUCCESS;

    /* NULL pointer validation for both source and destination */
    if((dest_buffer == NULL) || (source_buffer == NULL))
    {
        printf("ERROR \t: Null pointer access in function %s \r\n", __func__);
        return DP_HFRPE_NULL_PTR_ACCESS;
    }

    /* Size validation just before memcpy (only upper bound — zero is valid) */
    if(copy_size > sizeof(dest_buffer))
    {
        printf("ERROR \t: Invalid size %u in function %s \r\n", copy_size, __func__);
        return DP_HFRPE_MEM_SIZE_ERROR;
    }
    memcpy(dest_buffer, source_buffer, copy_size);

    return sRetVal;
}
```

### Pattern 5: Memcpy with Size Calculation (count * element_size)

```c
short FunctionWithMemcpyCalc(char *dest_buffer, unsigned short *source_buffer, unsigned int uiElementCount)
{
    short sRetVal = NBRPE_SUCCESS;
    unsigned int uiCopySize;

    /* NULL pointer validation */
    if((dest_buffer == NULL) || (source_buffer == NULL))
    {
        printf("ERROR \t: Null pointer access in function %s \r\n", __func__);
        return DP_HFRPE_NULL_PTR_ACCESS;
    }

    /* Calculate size with overflow check */
    uiCopySize = uiElementCount * sizeof(unsigned short);
    if((uiElementCount > 0) && (uiCopySize / sizeof(unsigned short) != uiElementCount))
    {
        printf("ERROR \t: Integer overflow in size calculation in function %s \r\n", __func__);
        return DP_HFRPE_MEM_SIZE_ERROR;
    }

    /* Validate against destination buffer (only upper bound — zero is valid) */
    if(uiCopySize > sizeof(dest_buffer))
    {
        printf("ERROR \t: Invalid size %u in function %s \r\n", uiCopySize, __func__);
        return DP_HFRPE_MEM_SIZE_ERROR;
    }
    memcpy(dest_buffer, source_buffer, uiCopySize);

    return sRetVal;
}
```

### Pattern 6: Common NULL Check at Function Entry (Pointer Used Multiple Times)

```c
short FunctionName(...)
{
    short sRetVal = NBRPE_SUCCESS;

    GET_TCPCOMM_HANDLE(pSCommandFromECM, pSResponseToECM);

    /* Common NULL check at function entry — covers all uses */
    if(pSResponseToECM == NULL)
    {
        printf("ERROR \t: Null pointer access in function %s \r\n", __func__);
        return DP_HFRPE_NULL_PTR_ACCESS;
    }

    /* No need to check pSResponseToECM again before each use */
    memcpy(&pSResponseToECM->field1, &src1, sizeof(field1));
    memcpy(&pSResponseToECM->field2, &src2, sizeof(field2));

    return sRetVal;
}
```

---

## FIXME Comment Flags

| Flag | When to Use |
|------|-------------|
| `FIXME:MEMSET` | General memset issues requiring review |
| `FIXME:MEMSET_NULL_CHECK` | Missing NULL pointer validation for memset destination |
| `FIXME:MEMSET_SIZE_CHECK` | Missing or invalid size validation |
| `FIXME:MEMSET_OVERFLOW_CHECK` | Potential integer overflow in size calculation |
| `FIXME:MEMSET_STACK_OVERFLOW` | Stack buffer potentially exceeded |
| `FIXME:MEMSET_USER_INPUT` | User-supplied size not validated |
| `FIXME:MEMSET_SIGNED_CHECK` | Signed int used for size |
| `FIXME:MEMSET_MALLOC_CHECK` | malloc result not checked before memset |
| `FIXME:MEMSET_VALUE_CHECK` | Non-standard value (not 0, '\0', or 0xFF) |
| `FIXME:MEMSET_WRONG_SIZESOF` | Using sizeof(type) instead of sizeof(variable) |
| `FIXME:MEMSET_MACROS` | Memset in macros (do not modify code, add FIXME comment) |
| `FIXME:MEMSET_CALLBACK` | Memset in callback functions (do not modify code, add FIXME comment) |
| `FIXME:MEMCPY` | General memcpy issues requiring review |
| `FIXME:MEMCPY_NULL_CHECK` | Missing NULL pointer validation (source or destination) |
| `FIXME:MEMCPY_SIZE_CHECK` | Missing or invalid size validation |
| `FIXME:MEMCPY_OVERFLOW_CHECK` | Potential integer overflow in size calculation |
| `FIXME:MEMCPY_DEST_OVERFLOW` | Destination buffer potentially exceeded |
| `FIXME:MEMCPY_SRC_OVERFLOW` | Source buffer potentially exceeded |
| `FIXME:MEMCPY_USER_INPUT` | User-supplied size not validated |
| `FIXME:MEMCPY_SIGNED_CHECK` | Signed int used for size |
| `FIXME:MEMCPY_MALLOC_CHECK` | malloc result not checked before memcpy |
| `FIXME:MEMCPY_OVERLAP` | Potential buffer overlap |
| `FIXME:MEMCPY_WRONG_SIZESOF` | Using sizeof(type) instead of sizeof(variable) |
| `FIXME:MEMCPY_MACROS` | Memcpy in macros (do not modify code, add FIXME comment) |
| `FIXME:MEMCPY_CALLBACK` | Memcpy in callback functions (do not modify code, add FIXME comment) |

---

## Key Rules

### Rule 1: NULL Pointer Validation
All `memset` destination pointers and `memcpy` source/destination pointers MUST be validated for NULL before the call.

### Rule 2: Size Validation
Size parameter MUST be validated just before each `memset` or `memcpy` call:
- For `memset`: size must be non-zero AND within buffer bounds
- For `memcpy`: size must not exceed destination buffer (only upper bound — zero is valid for memcpy)

### Rule 3: Correct sizeof Usage
- Use `sizeof(array)` for stack arrays
- Use actual allocated size for heap buffers
- **Never** use `sizeof(pointer)` for dynamic memory
- **Always** use `sizeof(variable)` instead of `sizeof(type)` — this applies to ALL calls, including structure member arrays

```c
/* BAD — Using sizeof(type) for structure member */
memset(&g_WBSPU_Handle.S_Amp_CalibrationRecord, 0, sizeof(S_HFRPE_ANT_AMP_CALIB_REC));

/* GOOD — Using sizeof(variable) */
memset(&g_WBSPU_Handle.S_Amp_CalibrationRecord, 0, sizeof(g_WBSPU_Handle.S_Amp_CalibrationRecord));
```

### Rule 4: Value Parameter
- Use `0` for structures, integers, and general buffers
- Use `'\0'` for character arrays (char arrays)
- Use `0xFF` when setting all bits to 1
- Never use other values (e.g., `0x5A`)

### Rule 5: Type Safety
Size should be `unsigned int` or `size_t`, never signed int.

### Rule 6: Integer Overflow Check
When calculating size as `count * element_size`, check for overflow:
```c
if((count > 0) && (uiCalcSize / element_size != count))
{
    return DP_HFRPE_MEM_SIZE_ERROR;
}
```

### Rule 7: User Input Validation
Always validate user-supplied sizes against known maximums.

### Rule 8: Overlapping Buffers
If buffers might overlap, use `memmove` instead of `memcpy`.

### Rule 9: Macros/Inline Functions
Do NOT modify code. Add comment `FIXME:MEMSET_MACROS` or `FIXME:MEMCPY_MACROS` **above** the function/macro definition.

### Rule 10: Callback Functions
If found, add comment `FIXME:MEMSET_CALLBACK` or `FIXME:MEMCPY_CALLBACK` **above** the function definition.

### Rule 11: Skip Size Validation for Fixed-Size Arrays with sizeof()
When `memset` or `memcpy` is used on a fixed-size stack array with `sizeof()` operator, explicit size validation is **NOT required** because:
- `sizeof()` on a fixed array returns a **compile-time constant** that can never be 0
- Fixed arrays cannot have dynamic sizes that could be invalid

```c
/* GOOD — No size validation needed */
char local_buf[64];
memset(local_buf, 0, sizeof(local_buf));
```

### Rule 12: Error Code
- For **NULL pointer validation failures** (dest NULL, source NULL, malloc failure): return `DP_HFRPE_NULL_PTR_ACCESS`
- For **size validation failures** (zero size, size exceeds buffer, integer overflow): return `DP_HFRPE_MEM_SIZE_ERROR`

### Rule 13: No Compliance Comments
Do NOT add compliance/validation comments above `memset` or `memcpy` calls. The code should remain clean.

### Rule 14: C89 Compliance — Variable Declarations
All variable declarations MUST be at the beginning of the function scope (immediately after the opening brace `{`). Do NOT declare variables in the middle of code blocks (C99 style).

**Variable Naming Convention (CamelCase):**

| Data Type | Prefix | Example |
|-----------|--------|---------|
| unsigned int | ui | `uiMemsetSize`, `uiLoopCounter` |
| int | i | `iRetVal`, `iIndex` |
| unsigned short | us | `usChannelNum`, `usStatus` |
| short | s | `sRetVal`, `sValue` |
| float | f | `fValue`, `fRMSValue` |
| char (array) | ac | `acBuffer`, `acName` |
| pointer | p | `pBuffer`, `pData` |
| struct | s | `sStruct`, `sHandle` |

```c
/* BAD — C99 style */
else
{
    unsigned int memset_size = buffer_size * sizeof(unsigned short);
    if(memset_size == 0 || memset_size > MAX_SIZE)
    {
        return DP_HFRPE_MEM_SIZE_ERROR;
    }
    memset(out_ptr, 0, memset_size);
}

/* GOOD — C89 compliant with CamelCase naming */
short FunctionName(...)
{
    short sRetVal = NBRPE_SUCCESS;
    unsigned int uiMemsetSize;  /* Declaration at function start */

    /* ... other code ... */

    else
    {
        uiMemsetSize = buffer_size * sizeof(unsigned short);
        if((uiMemsetSize == 0) || (uiMemsetSize > MAX_SIZE))
        {
            return DP_HFRPE_MEM_SIZE_ERROR;
        }
        memset(out_ptr, 0, uiMemsetSize);
    }
}
```

### Rule 15: C89 Compliance — Parentheses for Multiple Conditions
Use explicit parentheses around each condition in logical AND/OR statements:

```c
/* BAD — Missing parentheses */
if(memset_size == 0 || memset_size > sizeof(buffer))

/* GOOD — C89 compliant */
if((memset_size == 0) || (memset_size > sizeof(buffer)))
```

### Rule 16: Common NULL Check at Function Entry
When a pointer is used throughout a function in multiple `memcpy`/`memset` calls, add a single NULL validation at function entry. Do NOT repeat the NULL check before each use.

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
| Memset NULL Pointer | Before memset | Validate destination pointer |
| Memset Size = 0 | Before memset | Size must be non-zero |
| Memset Size > Buffer | Before memset | Size must not exceed buffer |
| Memset Overflow | Before calculation | Check multiplication overflow |
| Memset Value | At memset | Only 0, '\0', or 0xFF allowed |
| Memset sizeof | At memset | Use sizeof(variable), not sizeof(type) |
| Memcpy NULL Source | Before memcpy | Validate source pointer |
| Memcpy NULL Dest | Before memcpy | Validate destination pointer |
| Memcpy Size > Dest | Before memcpy | Size must not exceed destination buffer |
| Memcpy Size > Src | Before memcpy | Size must not exceed source buffer |
| Memcpy Overflow | Before calculation | Check multiplication overflow |
| Memcpy Overlap | Before memcpy | Ensure buffers don't overlap |
| Memcpy sizeof | At memcpy | Use sizeof(variable), not sizeof(type) |

---

## Two-Pass Review Workflow (MANDATORY)

### Pass 1: Initial Review and Fix
1. Read the **entire file** upfront with `Read`
2. From the file content, identify all `memset()` and `memcpy()` calls and note their exact line numbers
3. Before applying edits, verify the exact target lines using `sed -n '<start>,<end>p' <file> | cat -A`
4. **Apply all edits for a single file in one batch** using `sed` or `awk` with line-number targeting, NOT individual Edit tool calls
5. For each call, check ALL applicable conditions:
   - NULL validation present?
   - Size validation present?
   - Correct sizeof usage?
   - Correct value parameter?
   - Integer overflow checked (for calculated sizes)?
6. Fix any that fail any condition — add missing validations, fix wrong sizeof, add FIXME flags where needed

### Pass 2: Recheck (MANDATORY)
After completing Pass 1 on a file, **immediately re-read the same file from disk** and repeat the full check:

1. Re-read the file from disk — do not rely on the previous read
2. Re-scan every `memset()` and `memcpy()` call using the same criteria
3. Verify ALL conditions are met for every call
4. Compare the current file with the original to ensure:
   - No existing logic was accidentally modified or removed
   - Only validations were added (no logic changes)
   - Correct error codes used
5. If anything was missed during Pass 1, fix it now
6. Re-scan once more to confirm no more issues

### Final Summary Report
At the end of both passes, provide a summary listing:
- Total number of files reviewed
- Total number of `memset` calls validated/fixed
- Total number of `memcpy` calls validated/fixed
- Total number of calls with FIXME flags added (and why)
- Total number of calls already clean (no issues found)
- Any files or functions where changes could not be completed

---

*This document is part of the DP-ECM firmware security validation framework.*
