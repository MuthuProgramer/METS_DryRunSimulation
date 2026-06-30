# Code Review Prompt: Array Bounds Validation Check

## Critical: Pre-Implementation Checklist (MANDATORY)

Before implementing any changes described in this document, you MUST complete the following steps:

1. **Complete Array Access Scan** — Scan the ENTIRE source file from beginning to end, identifying ALL array accesses
2. **Create Complete Array Access Inventory** — Document every access with file name, line number, function name, array variable, index/size, and validation status
3. **Verify Inventory Completeness** — Use regex searches (`\w+\[\w+\]`, `->\w+\[\w+\]`) to cross-reference with manual scan
4. **Implementation Verification** — After adding validations, cross-verify each function against the inventory and perform a final scan

**Failure to complete this checklist may result in missed operations that need updates.**

---

## Overview

This document defines the standard for adding array bounds validation to the DP-ECM firmware codebase to prevent buffer overflows, buffer underflows, and undefined behavior caused by invalid array index operations.

---

## Common Array Bounds Issues

### Issue 1: Array Index Out of Bounds (Positive Overflow)

```c
// BAD - Array index not validated before access
short ProcessData(unsigned char in_ucIndex, int in_arrData[], unsigned int in_ulSize)
{
    int tempValue = in_arrData[in_ucIndex];  // CRASH if in_ucIndex >= in_ulSize!
    return NBRPE_SUCCESS;
}

// GOOD - Array bounds validation at function entry
short ProcessData(unsigned char in_ucIndex, int in_arrData[], unsigned int in_ulSize)
{
    short sRetVal = NBRPE_SUCCESS;
    int tempValue = 0;

    /* Array bounds validation at function entry */
    if(in_ucIndex >= in_ulSize)
    {
        printf("ERROR \t: Array bounds violation in function %s \r\n", __func__);
        return DP_HFRPE_ARRAY_BOUNDS_ERROR;
    }

    tempValue = in_arrData[in_ucIndex];  // Safe access
    return sRetVal;
}
```

### Issue 2: Negative Array Index Access (Underflow)

```c
// BAD - Signed index not validated for negative values
short ProcessWithSignedIndex(int in_arrData[], int in_sIndex, unsigned int in_ulSize)
{
    int value = in_arrData[in_sIndex];  // CRASH if in_sIndex is negative!
    return NBRPE_SUCCESS;
}

// GOOD - Signed index validated for both negative and upper bounds
short ProcessWithSignedIndex(int in_arrData[], int in_sIndex, unsigned int in_ulSize)
{
    short sRetVal = NBRPE_SUCCESS;
    int value = 0;

    /* Validate signed index is non-negative and within bounds */
    if((in_sIndex < 0) || ((unsigned int)in_sIndex >= in_ulSize))
    {
        printf("ERROR \t: Array bounds violation in function %s \r\n", __func__);
        return DP_HFRPE_ARRAY_BOUNDS_ERROR;
    }

    value = in_arrData[in_sIndex];  // Safe access
    return sRetVal;
}
```

### Issue 3: Index Modified in Loop (Middle-of-Function Validation)

```c
// BAD - Index modified without re-validation
short ProcessWithIndexModify(int in_arrData[], unsigned int in_ulSize)
{
    unsigned int ulIndex = 0;
    unsigned int ulLoop = 0;

    for(ulLoop = 0; ulLoop < in_ulSize; ulLoop++)
    {
        ulIndex = ulLoop * 2;  // Index modified!
        ProcessElement(in_arrData[ulIndex]);  // CRASH if ulIndex >= in_ulSize!
    }
    return NBRPE_SUCCESS;
}

// GOOD - Index re-validated before array access when modified
short ProcessWithIndexModify(int in_arrData[], unsigned int in_ulSize)
{
    short sRetVal = NBRPE_SUCCESS;
    unsigned int ulIndex = 0;
    unsigned int ulLoop = 0;
    unsigned int ulMaxSize = 1024;  // Declared array size

    /* Initial size validation at function entry */
    if(in_ulSize > ulMaxSize)
    {
        printf("ERROR \t: Array bounds violation in function %s \r\n", __func__);
        return DP_HFRPE_ARRAY_BOUNDS_ERROR;
    }

    for(ulLoop = 0; ulLoop < in_ulSize; ulLoop++)
    {
        ulIndex = ulLoop * 2;  // Index modified

        /* Re-validate index before array access */
        if(ulIndex >= in_ulSize)
        {
            printf("ERROR \t: Array bounds violation in function %s \r\n", __func__);
            return DP_HFRPE_ARRAY_BOUNDS_ERROR;
        }

        ProcessElement(in_arrData[ulIndex]);  // Safe access
    }
    return sRetVal;
}
```

### Issue 4: Channel Number Validation (1-based Index)

```c
// BAD - Channel number not validated before array access
short SetChannelConfig(unsigned char in_ucChannelNumber)
{
    g_MRX_Handle.S_ChnHandle[in_ucChannelNumber - 1].usConfig = 1;  // CRASH if invalid!
    return NBRPE_SUCCESS;
}

// GOOD - Channel number validated at function entry
short SetChannelConfig(unsigned char in_ucChannelNumber)
{
    short sRetVal = NBRPE_SUCCESS;

    /* Channel number validation at function entry */
    if((in_ucChannelNumber < MRX_MIN_CHANNEL) || (in_ucChannelNumber > MRX_MAX_CHANNEL))
    {
        printf("ERROR \t: Array bounds violation in function %s \r\n", __func__);
        return DP_HFRPE_ARRAY_BOUNDS_ERROR;
    }

    g_MRX_Handle.S_ChnHandle[in_ucChannelNumber - 1].usConfig = 1;  // Safe access
    return sRetVal;
}
```

### Issue 5: Struct Array Member Access

```c
// BAD - Struct array index not validated
short UpdateChannelRecord(unsigned char in_ucChannelNumber)
{
    g_WBSPU_Handle.S_ChnHandle[in_ucChannelNumber - 1].usConfig = 1;  // CRASH if invalid!
    return NBRPE_SUCCESS;
}

// GOOD - Struct array index validated at function entry
short UpdateChannelRecord(unsigned char in_ucChannelNumber)
{
    short sRetVal = NBRPE_SUCCESS;

    /* Struct array index validation at function entry */
    if((in_ucChannelNumber < MRX_MIN_CHANNEL) || (in_ucChannelNumber > MRX_MAX_CHANNEL))
    {
        printf("ERROR \t: Array bounds violation in function %s \r\n", __func__);
        return DP_HFRPE_ARRAY_BOUNDS_ERROR;
    }

    g_WBSPU_Handle.S_ChnHandle[in_ucChannelNumber - 1].usConfig = 1;  // Safe access
    return sRetVal;
}
```

### Issue 6: Multiple Arrays with Size Parameter

```c
// BAD - Multiple arrays without bounds validation
short CopyArray(int in_arrSource[], int out_arrDest[], unsigned int in_ulSize)
{
    unsigned int ulLoop = 0;
    for(ulLoop = 0; ulLoop < in_ulSize; ulLoop++)
    {
        out_arrDest[ulLoop] = in_arrSource[ulLoop];  // CRASH if size exceeds array bounds!
    }
    return NBRPE_SUCCESS;
}

// GOOD - Size validated against declared array sizes at function entry
short CopyArray(int in_arrSource[], int out_arrDest[], unsigned int in_ulSize)
{
    short sRetVal = NBRPE_SUCCESS;
    unsigned int ulLoop = 0;
    unsigned int ulMaxSize = 1024;  // Declared array size

    /* Size validation at function entry */
    if(in_ulSize > ulMaxSize)
    {
        printf("ERROR \t: Array bounds violation in function %s \r\n", __func__);
        return DP_HFRPE_ARRAY_BOUNDS_ERROR;
    }

    for(ulLoop = 0; ulLoop < in_ulSize; ulLoop++)
    {
        out_arrDest[ulLoop] = in_arrSource[ulLoop];  // Safe access
    }
    return sRetVal;
}
```

### Issue 7: Fixed-Size Internal Array (FFT Size Validation)

```c
// BAD - FFT length not validated against maximum
void MRX_FFTShift(float in_arrfFFTMag[], unsigned int in_ulFFTLen)
{
    unsigned int ulLoop = 0;
    for(ulLoop = 0; ulLoop < in_ulFFTLen / 2; ulLoop++)
    {
        float temp = in_arrfFFTMag[ulLoop];
        in_arrfFFTMag[ulLoop] = in_arrfFFTMag[ulLoop + in_ulFFTLen / 2];
        in_arrfFFTMag[ulLoop + in_ulFFTLen / 2] = temp;
    }
}

// GOOD - FFT length validated against maximum at function entry
void MRX_FFTShift(float in_arrfFFTMag[], unsigned int in_ulFFTLen)
{
    unsigned int ulLoop = 0;
    unsigned int ulMaxFFTLen = 2048;  // Maximum declared FFT size

    /* FFT length validation at function entry */
    if(in_ulFFTLen > ulMaxFFTLen)
    {
        printf("ERROR \t: Array bounds violation in function %s \r\n", __func__);
        return;
    }

    for(ulLoop = 0; ulLoop < in_ulFFTLen / 2; ulLoop++)
    {
        float temp = in_arrfFFTMag[ulLoop];
        in_arrfFFTMag[ulLoop] = in_arrfFFTMag[ulLoop + in_ulFFTLen / 2];
        in_arrfFFTMag[ulLoop + in_ulFFTLen / 2] = temp;
    }
}
```

### Issue 8: Array Pointer Passed Through Call Chain

```c
// BAD - Array passed without size parameter
void LeafFunction(int arr[])
{
    unsigned int ulIndex = 0;
    /* Cannot validate — size unknown */
    int value = arr[ulIndex];
}

// GOOD - Size parameter added and validated
void LeafFunction(int arr[], unsigned int arrSize)
{
    short sRetVal = NBRPE_SUCCESS;
    unsigned int ulIndex = 0;

    /* NULL pointer validation */
    if(arr == NULL)
    {
        printf("ERROR \t: Null pointer access in function %s \r\n", __func__);
        return DP_HFRPE_NULL_PTR_ACCESS;
    }

    /* Array bounds validation at function entry */
    if(ulIndex >= arrSize)
    {
        printf("ERROR \t: Array bounds violation in function %s \r\n", __func__);
        return DP_HFRPE_ARRAY_BOUNDS_ERROR;
    }

    int value = arr[ulIndex];  // Safe access
    return sRetVal;
}
```

---

## Validation Patterns

### Pattern 1: Single Array with Index

```c
short FunctionWithArray(unsigned char in_ucIndex, int in_arrData[], unsigned int in_ulSize)
{
    short sRetVal = NBRPE_SUCCESS;
    int tempValue = 0;

    /* Array bounds validation at function entry */
    if(in_ucIndex >= in_ulSize)
    {
        printf("ERROR \t: Array bounds violation in function %s \r\n", __func__);
        return DP_HFRPE_ARRAY_BOUNDS_ERROR;
    }

    tempValue = in_arrData[in_ucIndex];

    return sRetVal;
}
```

### Pattern 2: Signed Index Validation

```c
short FunctionWithSignedIndex(int in_arrData[], int in_sIndex, unsigned int in_ulSize)
{
    short sRetVal = NBRPE_SUCCESS;
    int tempValue = 0;

    /* Signed index validation at function entry */
    if((in_sIndex < 0) || ((unsigned int)in_sIndex >= in_ulSize))
    {
        printf("ERROR \t: Array bounds violation in function %s \r\n", __func__);
        return DP_HFRPE_ARRAY_BOUNDS_ERROR;
    }

    tempValue = in_arrData[in_sIndex];

    return sRetVal;
}
```

### Pattern 3: Multiple Arrays with Size

```c
short FunctionWithMultipleArrays(int in_arrSource[], int out_arrDest[], unsigned int in_ulSize)
{
    short sRetVal = NBRPE_SUCCESS;
    unsigned int ulLoop = 0;
    unsigned int ulMaxSize = 1024;  // Declared array size

    /* Size validation at function entry */
    if(in_ulSize > ulMaxSize)
    {
        printf("ERROR \t: Array bounds violation in function %s \r\n", __func__);
        return DP_HFRPE_ARRAY_BOUNDS_ERROR;
    }

    for(ulLoop = 0; ulLoop < in_ulSize; ulLoop++)
    {
        out_arrDest[ulLoop] = in_arrSource[ulLoop];
    }

    return sRetVal;
}
```

### Pattern 4: Channel Number Access (1-based Index)

```c
short FunctionWithChannel(unsigned char in_ucChannelNumber)
{
    short sRetVal = NBRPE_SUCCESS;

    /* Channel number validation at function entry */
    if((in_ucChannelNumber < MRX_MIN_CHANNEL) || (in_ucChannelNumber > MRX_MAX_CHANNEL))
    {
        printf("ERROR \t: Array bounds violation in function %s \r\n", __func__);
        return DP_HFRPE_ARRAY_BOUNDS_ERROR;
    }

    g_WBSPU_Handle.S_ChnHandle[in_ucChannelNumber - 1].usConfig = 1;

    return sRetVal;
}
```

### Pattern 5: Struct Array with Count Field

```c
short FunctionWithStructCount(S_Payload *pPayload)
{
    short sRetVal = NBRPE_SUCCESS;

    /* NULL pointer validation */
    if(pPayload == NULL)
    {
        printf("ERROR \t: Null pointer access in function %s \r\n", __func__);
        return DP_HFRPE_NULL_PTR_ACCESS;
    }

    /* Count validation against declared array size */
    if((pPayload->ulCount > 0) && (pPayload->ulCount > MAX_PAYLOAD_ARRAY_SIZE))
    {
        printf("ERROR \t: Array bounds violation in function %s \r\n", __func__);
        return DP_HFRPE_ARRAY_BOUNDS_ERROR;
    }

    // Safe to use pPayload->arrData[0..pPayload->ulCount-1]
    return sRetVal;
}
```

### Pattern 6: Pointer Parameter Without Size (FIXME)

```c
/* FIXME:ARRAY_BOUNDS_NO_SIZE_PARAM
 * Array bounds validation requires size parameter - cannot validate without knowing actual array size */
short ProcessDataPointer(float *in_pfData)
{
    short sRetVal = NBRPE_SUCCESS;
    unsigned short usLoop = 0;

    /* NULL pointer validation */
    if(in_pfData == NULL)
    {
        printf("ERROR \t: Null pointer access in function %s \r\n", __func__);
        return DP_HFRPE_NULL_PTR_ACCESS;
    }

    for(usLoop = 0; usLoop < FIXED_ITERATION_COUNT; usLoop++)
    {
        ProcessValue(in_pfData[usLoop]);
    }

    return sRetVal;
}
```

---

## Key Rules

### Rule 1: NULL Pointer Validation First
Before adding array bounds checks, verify the pointer parameter is NULL-checked (see [prompt-null-pointer-check.md](prompt-null-pointer-check.md)). If NULL check is missing, add it.

### Rule 2: Validation Placement
Array bounds validation must be done **at function beginning** (after all variable declarations, C89 style, before any pointer/array usage).

### Rule 3: Middle-of-Function Validation
Add bounds checks in the middle **only when necessary**:
- When index is modified within the function
- Before critical array access operations
- When index value comes from external source or computation

### Rule 4: Index Validation
Always validate index is within `[0, size)` range before array access:
- For unsigned indices: `if(in_ucIndex >= in_ulSize)`
- For signed indices: `if((in_sIndex < 0) || ((unsigned int)in_sIndex >= in_ulSize))`

### Rule 5: Signed Index Handling
Signed indices require dual validation (negative check + upper bound). Cast to unsigned for upper bound comparison to avoid warnings.

### Rule 6: Channel Number Validation
Validate channel numbers against defined constants:
```c
if((in_ucChannelNumber < MIN_CHANNEL) || (in_ucChannelNumber > MAX_CHANNEL))
```

### Rule 7: Fixed-Size Array Validation
Validate size parameters against declared maximum sizes — use actual declared sizes, not arbitrary thresholds.

### Rule 8: Struct Array Count Validation
When a function receives a structure pointer with a count field indicating valid array elements:
- Validate count against the **declared array size** in the structure definition
- Use logical backtracing to find the structure definition and declared array size
- Validate both minimum (non-zero) and maximum (declared size) bounds

### Rule 9: Struct Pointer vs Array Pointer Distinction
- **Struct pointer parameters** (e.g., `S_STRUCT *ptr`) point to a **single struct instance** — NOT arrays, no array bounds validation needed
- **Array parameters** are declared as `type arr[]` or `type *arr` where the function operates on **multiple elements**
- Do NOT add `FIXME:ARRAY_BOUNDS_NO_SIZE_PARAM` to functions taking pointers to single struct instances

### Rule 10: Error Message Format
All error messages MUST follow this format:
```c
printf("ERROR \t: Array bounds violation in function %s \r\n", __func__);
```

### Rule 11: Return Value
- Non-void functions: return `DP_HFRPE_ARRAY_BOUNDS_ERROR`
- Void functions: plain `return;`

### Rule 12: Avoid Redundant Validation
Once a value is validated at function entry and does not change during execution, do not re-validate the same value.

### Rule 13: Do Not Check Unsigned Types for Zero or Negative
When validating unsigned size/count parameters, do not check for `== 0` or `< 0` — these are meaningless for unsigned types. Only validate upper bounds: `if(ulCount > MAX_SIZE)`. A value of 0 is valid (e.g., empty array).

### Rule 14: Parentheses for Multiple Conditions
Use explicit parentheses around each condition in logical AND/OR statements:
```c
if((in_sIndex < 0) || ((unsigned int)in_sIndex >= in_ulSize))
```

### Rule 15: C89 Compliance — Variable Declarations
All variable declarations MUST be at the beginning of the function scope (immediately after the opening brace `{`).

### Rule 16: Variable Naming Convention
Use CamelCase naming (see [prompt-memset-memcpy-check.md](prompt-memset-memcpy-check.md) Rule 14):

| Data Type | Prefix | Example |
|-----------|--------|---------|
| unsigned int | ui | `uiMaxSize`, `uiLoopCounter` |
| int | i | `iIndex` |
| unsigned short | us | `usChannelNum` |
| short | s | `sRetVal` |
| float | f | `fValue` |
| char (array) | ac | `acBuffer` |
| pointer | p | `pData` |

### Rule 17: Macros/Inline Functions
Do NOT modify code. Add comment `FIXME:ARRAY_BOUNDS_MACROS` **above** the function/macro definition.

### Rule 18: Callback Functions
If found, add comment `FIXME:ARRAY_BOUNDS_CALLBACK` **above** the function definition.

### Rule 19: No Compliance Comments
Do NOT add compliance/validation comments above array operations. The code should remain clean.

### Rule 20: Existing Safe Validation
If array access is already protected by existing conditional checks that ensure safe access, do NOT modify the code. Preserve existing `else if` or `else` branches.

### Rule 21: Dynamic/Runtime Arrays
For runtime-created arrays (malloc, calloc, alloca, stack-allocated with variable size), add comment `FIXME:ARRAY_BOUNDS_DYNAMIC` **above** the function definition.

### Rule 22: Pointer Parameter Without Size
If a function takes a pointer parameter without a corresponding size parameter:
- Do NOT add validation that checks compile-time constants meaninglessly
- Add comment `FIXME:ARRAY_BOUNDS_NO_SIZE_PARAM` **above** the function definition
- Exception: If loop iteration count is bounded by a compile-time constant matching known array size, no FIXME needed

### Rule 23: Use Validated Variables Consistently
Once a value is validated at function entry and stored in a local variable, use that validated variable throughout the function. Do not re-assign the same value later without re-validation.

---

## FIXME Comment Flags

| Flag | When to Use |
|------|-------------|
| `FIXME:ARRAY_BOUNDS_CHECK` | Missing array bounds validation |
| `FIXME:ARRAY_BOUNDS_MACROS` | Array operations in macros (do not modify code) |
| `FIXME:ARRAY_BOUNDS_CALLBACK` | Array operations in callback functions (do not modify code) |
| `FIXME:ARRAY_BOUNDS_DYNAMIC` | Runtime/dynamically created arrays (malloc, calloc, alloca) — size cannot be determined by backtracing |
| `FIXME:ARRAY_BOUNDS_NO_SIZE_PARAM` | Function has pointer parameter without size parameter — meaningful validation cannot be added without API modification |

---

## Key Rules (Summary)

### Rule 1: NULL Pointer Validation
All array pointer parameters MUST be NULL-checked before bounds validation (see [prompt-null-pointer-check.md](prompt-null-pointer-check.md)).

### Rule 2: Array Bounds Validation
All array accesses with external indices or size parameters MUST be validated for bounds before the access.

### Rule 3: Error Code
- For **array bounds violations**: return `DP_HFRPE_ARRAY_BOUNDS_ERROR`
- For **NULL pointer violations on array parameters**: return `DP_HFRPE_NULL_PTR_ACCESS`

### Rule 4: C89 Compliance — Variable Declarations
All variable declarations MUST be at the beginning of the function scope (immediately after `{`).

### Rule 5: C89 Compliance — Parentheses for Multiple Conditions
Use explicit parentheses around each condition in logical AND/OR statements.

### Rule 6: Common NULL Check at Function Entry
When a pointer is used in multiple array accesses throughout a function, add a single NULL validation at function entry.

### Rule 7: Skip Validation for Fixed-Size Arrays with Compile-Time Constant Index
When array access uses a compile-time constant index (e.g., `arr[0]`, `arr[1]`), explicit bounds validation is **NOT required**.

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

- All `.c` files in `FW_SRC/` directory

---

## Summary of All Checks

| Check | Location | Description |
|-------|----------|-------------|
| Index Bounds | Function entry | Validate index is within `[0, size)` range |
| Channel Number | Function entry | Validate against defined MIN/MAX channel constants |
| Signed Index | Function entry | Validate non-negative and within bounds |
| Size Parameter | Function entry | Validate against declared array size |
| Modified Index | Middle of function | Re-validate when index is modified |
| Struct Array Count | Function entry | Validate count against struct array declared size |
| Pointer Without Size | Function definition | Add FIXME flag when size parameter missing |
| Dynamic Array | Function definition | Add FIXME flag for malloc/calloc arrays |

---

## Two-Pass Review Workflow (MANDATORY)

### Pass 1: Initial Review and Fix
1. Read the **entire file** upfront with `Read`
2. From the file content, identify all array accesses and note their exact line numbers
3. Before applying edits, verify the exact target lines using `sed -n '<start>,<end>p' <file> | cat -A`
4. **Apply all edits for a single file in one batch** using `sed` or `awk` with line-number targeting, NOT individual Edit tool calls
5. For each function with array accesses, check ALL applicable conditions:
   - NULL pointer validation present?
   - Array bounds validation present?
   - Correct error code used?
   - C89 compliant variable declarations?
   - Parentheses for multiple conditions?
6. Fix any that fail any condition — add missing validations, add FIXME flags where needed

### Pass 2: Recheck (MANDATORY)
After completing Pass 1 on a file, **immediately re-read the same file from disk** and repeat the full check:

1. Re-read the file from disk — do not rely on the previous read
2. Re-scan every array access using the same criteria
3. Verify ALL conditions are met for every access
4. Compare the current file with the original to ensure:
   - No existing logic was accidentally modified or removed
   - Only validations were added (no logic changes)
   - Correct error codes used
5. If anything was missed during Pass 1, fix it now
6. Re-scan once more to confirm no more issues

### Final Summary Report
At the end of both passes, provide a summary listing:
- Total number of files reviewed
- Total number of array accesses validated/fixed
- Total number of calls with FIXME flags added (and why)
- Total number of accesses already clean (no issues found)
- Any files or functions where changes could not be completed

---

*This document is part of the DP-ECM firmware security validation framework.*
