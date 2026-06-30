# Code Review Prompt: Undefined/Unspecified Behavior Check

## Critical: Pre-Implementation Checklist (MANDATORY)

Before implementing any changes described in this document, you MUST complete the following steps:

1. **Complete Scan** — Scan the ENTIRE source file from beginning to end, identifying ALL unsafe patterns
2. **Create Complete Inventory** — Document every issue with file name, line number, function name, pattern type, and required fix
3. **Verify with Regex** — Use regex searches (`<<`, `>>`, `/`, `%`, `switch\s*\(`, `\(.*\)\s*\w+`) to cross-reference with manual scan
4. **Implementation Verification** — After adding validations, cross-verify each function against the inventory and perform a final scan

**Failure to complete this checklist may result in missed operations that need updates.**

---

## Overview

This document defines the standard for avoiding C undefined and unspecified behavior in the DP-ECM firmware codebase. Undefined behavior can lead to silent data corruption, crashes that are difficult to reproduce, security vulnerabilities, and platform-specific bugs.

This document covers six critical categories:
1. **Shift Operations** — Unsafe bit shift operations
2. **Integer Overflow** — Signed integer overflow and multiplication overflow
3. **Division Safety** — Division by zero and modulo by zero
4. **Type Conversion** — Unsafe type casts and narrowing conversions
5. **Strict Aliasing** — Pointer aliasing violations
6. **Switch Statements** — Missing break statements and fall-through issues

---

## Shift Operations

### Issue 1: Shifting by Negative Amount

```c
// BAD - Shift amount can be negative
unsigned int uiMask = 1 << (in_usIndex - 1);  // If in_usIndex is 0, shifts by -1!

// GOOD - Validate shift amount before shift
unsigned int uiMask = 0;
if(in_usIndex > 0)
{
    uiMask = 1 << (in_usIndex - 1);  // Safe: shift amount is 0 to 30
}
```

### Issue 2: Shifting by >= Width of Type

```c
// BAD - Shift amount can exceed type width
unsigned int uiMask = 1 << in_usShiftAmount;  // If in_usShiftAmount >= 32, undefined!

// GOOD - Validate shift amount is within valid range
unsigned int uiMask = 0;
if((in_usShiftAmount > 0) && (in_usShiftAmount < 32))
{
    uiMask = 1 << in_usShiftAmount;  // Safe: shift amount is 1 to 31
}
```

### Issue 3: Shifting Signed Negative Values

```c
// BAD - Shifting negative signed value
int iValue = -1;
int iResult = iValue << 4;  // Undefined behavior!

// GOOD - Use unsigned types for bit manipulation
unsigned int uiValue = (unsigned int)iValue;
unsigned int uiResult = uiValue << 4;  // Defined behavior
```

### Issue 4: Channel Bit Flag Pattern (Common in Codebase)

```c
// BAD - Channel number not validated before shift
g_ucChannelFlags |= (1 << (usChannelNumber - 1));  // CRASH if usChannelNumber is 0!

// GOOD - Validate channel number before shift
if((usChannelNumber >= 1) && (usChannelNumber <= 32))
{
    g_ucChannelFlags |= (1 << (usChannelNumber - 1));  // Safe
}
```

### Issue 5: Right Shift of Negative Signed Values (Implementation-Defined)

```c
// BAD - Right shift of negative value (implementation-defined)
int iValue = -1000;
int iResult = iValue >> 4;  // Implementation-defined behavior!

// GOOD - Use unsigned for right shift or validate positive
unsigned int uiValue = (iValue < 0) ? 0 : (unsigned int)iValue;
unsigned int uiResult = uiValue >> 4;  // Defined behavior
```

### Standard Shift Validation Pattern

```c
short FunctionWithShift(unsigned short in_usShiftAmount, unsigned int in_ulValue)
{
    short sRetVal = NBRPE_SUCCESS;
    unsigned int uiResult = 0;
    unsigned int uiShift = 0;

    /* Shift amount validation at function entry */
    if(in_usShiftAmount >= 32)
    {
        printf("ERROR \t: Invalid shift amount %u in function %s \r\n", in_usShiftAmount, __func__);
        return DP_HFRPE_UNDEFINED_BEHAVIOR_ERROR;
    }

    uiShift = (unsigned int)in_usShiftAmount;
    uiResult = in_ulValue << uiShift;  // Safe

    return sRetVal;
}
```

---

## Integer Overflow Prevention

### Issue 1: Signed Integer Overflow

```c
// BAD - Signed integer overflow is undefined
int iValue = INT_MAX;
iValue = iValue + 1;  // Undefined behavior!

// GOOD - Check for overflow before addition
int iNewValue = 0;
if(iValue > INT_MAX - 1)
{
    printf("ERROR \t: Integer overflow in addition in function %s \r\n", __func__);
    return DP_HFRPE_UNDEFINED_BEHAVIOR_ERROR;
}
iNewValue = iValue + 1;  // Safe
```

### Issue 2: Multiplication Overflow

```c
// BAD - Multiplication can overflow
unsigned int uiCount = 100000;
unsigned int uiSize = uiCount * sizeof(unsigned short);  // May overflow!

// GOOD - Check for multiplication overflow
unsigned int uiElementCount = 0;
unsigned int uiElementSize = sizeof(unsigned short);
unsigned int uiTotalSize = 0;

if((uiElementCount > 0) && (uiElementSize > 0) && (uiElementCount > UINT_MAX / uiElementSize))
{
    printf("ERROR \t: Integer overflow in size calculation in function %s \r\n", __func__);
    return DP_HFRPE_UNDEFINED_BEHAVIOR_ERROR;
}
uiTotalSize = uiElementCount * uiElementSize;  // Safe
```

### Issue 3: Addition Overflow in Loop

```c
// BAD - Loop counter can overflow
for(i = 0; i < MAX_COUNT; i++)
{
    total = total + values[i];  // total may overflow!
}

// GOOD - Check for overflow in accumulation
unsigned int uiTotal = 0;
for(uiLoop = 0; uiLoop < uiCount; uiLoop++)
{
    if(uiTotal > UINT_MAX - values[uiLoop])
    {
        printf("ERROR \t: Integer overflow in accumulation in function %s \r\n", __func__);
        return DP_HFRPE_UNDEFINED_BEHAVIOR_ERROR;
    }
    uiTotal = uiTotal + values[uiLoop];  // Safe
}
```

### Standard Multiplication Overflow Check Pattern

```c
short CalculateBufferSize(unsigned int in_uiCount, unsigned int in_uiElementSize, unsigned int *out_ulBufferSize)
{
    short sRetVal = NBRPE_SUCCESS;
    unsigned int uiBufferSize = 0;

    /* NULL pointer validation */
    if(out_ulBufferSize == NULL)
    {
        printf("ERROR \t: Null pointer access in function %s \r\n", __func__);
        return DP_HFRPE_NULL_PTR_ACCESS;
    }

    /* Zero count check */
    if(in_uiCount == 0)
    {
        printf("ERROR \t: Invalid count 0 in function %s \r\n", __func__);
        return DP_HFRPE_UNDEFINED_BEHAVIOR_ERROR;
    }

    /* Overflow check before multiplication */
    if((in_uiElementSize > 0) && (in_uiCount > UINT_MAX / in_uiElementSize))
    {
        printf("ERROR \t: Integer overflow in buffer size calculation in function %s \r\n", __func__);
        return DP_HFRPE_UNDEFINED_BEHAVIOR_ERROR;
    }

    uiBufferSize = in_uiCount * in_uiElementSize;  // Safe
    *out_ulBufferSize = uiBufferSize;

    return sRetVal;
}
```

---

## Division Safety

### Issue 1: Division by Zero

```c
// BAD - Division by zero is undefined
unsigned int uiResult = uiNumerator / uiDenominator;  // CRASH if uiDenominator is 0!

// GOOD - Validate divisor is non-zero
unsigned int uiResult = 0;
if(uiDenominator == 0)
{
    printf("ERROR \t: Division by zero in function %s \r\n", __func__);
    return DP_HFRPE_UNDEFINED_BEHAVIOR_ERROR;
}
uiResult = uiNumerator / uiDenominator;  // Safe
```

### Issue 2: Modulo by Zero

```c
// BAD - Modulo by zero is undefined
unsigned int uiRemainder = uiValue % uiModulus;  // CRASH if uiModulus is 0!

// GOOD - Validate modulus is non-zero
unsigned int uiRemainder = 0;
if(uiModulus == 0)
{
    printf("ERROR \t: Modulo by zero in function %s \r\n", __func__);
    return DP_HFRPE_UNDEFINED_BEHAVIOR_ERROR;
}
uiRemainder = uiValue % uiModulus;  // Safe
```

### Standard Division Validation Pattern

```c
short CalculateRatio(unsigned int in_uiNumerator, unsigned int in_uiDenominator, float *out_fRatio)
{
    short sRetVal = NBRPE_SUCCESS;
    float fRatio = 0.0f;

    /* NULL pointer validation */
    if(out_fRatio == NULL)
    {
        printf("ERROR \t: Null pointer access in function %s \r\n", __func__);
        return DP_HFRPE_NULL_PTR_ACCESS;
    }

    /* Division by zero check */
    if(in_uiDenominator == 0)
    {
        printf("ERROR \t: Division by zero in function %s \r\n", __func__);
        return DP_HFRPE_UNDEFINED_BEHAVIOR_ERROR;
    }

    fRatio = (float)in_uiNumerator / (float)in_uiDenominator;  // Safe
    *out_fRatio = fRatio;

    return sRetVal;
}
```

---

## Type Conversion Safety

### Issue 1: Narrowing Conversion (Loss of Data)

```c
// BAD - Double to short without range check
double dValue = 100000.5;
short sResult = (short)dValue;  // Overflow! short max is 32767

// GOOD - Validate range before narrowing
short sResult = 0;
if((dValue < -32768.0) || (dValue > 32767.0))
{
    printf("ERROR \t: Value %f out of range for short conversion in function %s \r\n", dValue, __func__);
    return DP_HFRPE_UNDEFINED_BEHAVIOR_ERROR;
}
sResult = (short)dValue;  // Safe
```

### Issue 2: Float to Integer Conversion

```c
// BAD - Float to short without range check
float fValue = 50000.0f;
short sSample = (short)fValue;  // Overflow!

// GOOD - Validate range before conversion
short sSample = 0;
if((fValue < -32768.0f) || (fValue > 32767.0f))
{
    printf("ERROR \t: Float value %f out of range for short conversion in function %s \r\n", fValue, __func__);
    return DP_HFRPE_UNDEFINED_BEHAVIOR_ERROR;
}
sSample = (short)fValue;  // Safe
```

### Issue 3: Signed to Unsigned Conversion

```c
// BAD - Negative to unsigned without check
int iValue = -100;
unsigned int uiValue = (unsigned int)iValue;  // Wraps to large positive!

// GOOD - Validate non-negative before conversion
unsigned int uiValue = 0;
if(iValue < 0)
{
    printf("ERROR \t: Negative value %d cannot be converted to unsigned in function %s \r\n", iValue, __func__);
    return DP_HFRPE_UNDEFINED_BEHAVIOR_ERROR;
}
uiValue = (unsigned int)iValue;  // Safe
```

### Float to Short Conversion Pattern

```c
short ConvertFloatToShort(float in_fValue, short *out_psResult)
{
    short sRetVal = NBRPE_SUCCESS;
    short sResult = 0;

    /* NULL pointer validation */
    if(out_psResult == NULL)
    {
        printf("ERROR \t: Null pointer access in function %s \r\n", __func__);
        return DP_HFRPE_NULL_PTR_ACCESS;
    }

    /* Range validation before narrowing conversion */
    if((in_fValue < -32768.0f) || (in_fValue > 32767.0f))
    {
        printf("ERROR \t: Float value %f out of range for short conversion in function %s \r\n", in_fValue, __func__);
        return DP_HFRPE_UNDEFINED_BEHAVIOR_ERROR;
    }

    sResult = (short)in_fValue;  // Safe
    *out_psResult = sResult;

    return sRetVal;
}
```

### Double to Unsigned Short Pattern

```c
short ConvertDoubleToUShort(double in_dValue, unsigned short *out_pusResult)
{
    short sRetVal = NBRPE_SUCCESS;
    unsigned short usResult = 0;

    /* NULL pointer validation */
    if(out_pusResult == NULL)
    {
        printf("ERROR \t: Null pointer access in function %s \r\n", __func__);
        return DP_HFRPE_NULL_PTR_ACCESS;
    }

    /* Range validation before narrowing conversion */
    if((in_dValue < 0.0) || (in_dValue > 65535.0))
    {
        printf("ERROR \t: Double value %f out of range for unsigned short in function %s \r\n", in_dValue, __func__);
        return DP_HFRPE_UNDEFINED_BEHAVIOR_ERROR;
    }

    usResult = (unsigned short)in_dValue;  // Safe
    *out_pusResult = usResult;

    return sRetVal;
}
```

---

## Strict Aliasing and Type Punning

### Issue 1: Pointer Type Cast (Strict Aliasing Violation)

```c
// BAD - Accessing float through int pointer (strict aliasing violation)
float fValue = 1.0f;
int *pInt = (int *)&fValue;
int iBits = *pInt;  // Undefined behavior!

// GOOD - Use memcpy for type punning
float fValue = 1.0f;
int iBits = 0;
memcpy(&iBits, &fValue, sizeof(float));  // Safe, defined behavior
```

### Issue 2: Float Bit Manipulation (Common in Codebase)

```c
// BAD - Direct pointer casting for float bit access
float fValue = 1.0f;
unsigned int *pBits = (unsigned int *)&fValue;
unsigned int uiBits = *pBits;  // Undefined behavior!

// GOOD - Use memcpy for safe type punning
float fValue = 1.0f;
unsigned int uiBits = 0;
memcpy(&uiBits, &fValue, sizeof(float));  // Safe
uiBits = htonl(uiBits);  // Byte swap if needed
memcpy(&fValue, &uiBits, sizeof(float));  // Convert back
```

### Issue 3: IEEE 754 Exponent Extraction

```c
// BAD - Direct pointer dereference for float bits
float *exp_ptr = (float *)&numlog;
int x = *exp_ptr;  // May violate strict aliasing!

// GOOD - Use memcpy for IEEE 754 bit extraction
float numlog = 1.0f;
int x = 0;
memcpy(&x, &numlog, sizeof(float));  // Safe type punning
int log_2 = ((x >> 23) & 255) - 127;  // Extract exponent
```

### Safe Type Punning Pattern

```c
short FloatToBits(float in_fValue, unsigned int *out_puiBits)
{
    short sRetVal = NBRPE_SUCCESS;

    /* NULL pointer validation */
    if(out_puiBits == NULL)
    {
        printf("ERROR \t: Null pointer access in function %s \r\n", __func__);
        return DP_HFRPE_NULL_PTR_ACCESS;
    }

    /* Safe type punning using memcpy */
    memcpy(out_puiBits, &in_fValue, sizeof(float));  // Safe

    return sRetVal;
}
```

### BitsToFloat Pattern

```c
short BitsToFloat(unsigned int in_uiBits, float *out_fValue)
{
    short sRetVal = NBRPE_SUCCESS;

    /* NULL pointer validation */
    if(out_fValue == NULL)
    {
        printf("ERROR \t: Null pointer access in function %s \r\n", __func__);
        return DP_HFRPE_NULL_PTR_ACCESS;
    }

    /* Safe type punning using memcpy */
    memcpy(out_fValue, &in_uiBits, sizeof(unsigned int));  // Safe

    return sRetVal;
}
```

---

## Switch Statement Safety

### Issue 1: Missing Break Statement

```c
// BAD - Missing break causes fall-through
switch(radix)
{
    case 4:
        ProcessFour();
        // Missing break! Falls through to case 5
    case 5:
        ProcessFive();
        break;
}

// GOOD - Explicit break after each case
switch(radix)
{
    case 4:
        ProcessFour();
        break;  // Explicit break
    case 5:
        ProcessFive();
        break;
    default:
        ProcessOther(radix);
        break;
}
```

### Issue 2: Missing Default Case

```c
// BAD - No default case for invalid values
switch(in_ucDemodulation)
{
    case 0:  // CW
        ProcessCW();
        break;
    case 1:  // AM
        ProcessAM();
        break;
    // What if in_ucDemodulation is 5?
}

// GOOD - Always include default case
switch(in_ucDemodulation)
{
    case 0:  // CW
        ProcessCW();
        break;
    case 1:  // AM
        ProcessAM();
        break;
    case 2:  // FM
        ProcessFM();
        break;
    default:
        printf("ERROR \t: Invalid demodulation type %u in function %s \r\n", in_ucDemodulation, __func__);
        return DP_HFRPE_UNDEFINED_BEHAVIOR_ERROR;
}
```

### Issue 3: Intentional Fall-through (Document Required)

```c
// BAD - Fall-through without documentation
switch(value)
{
    case 1:
        iCounter++;
    case 2:
        ProcessBoth();
        break;
}

// GOOD - Document intentional fall-through
switch(value)
{
    case 1:
        iCounter++;
        /* FALLTHROUGH - intentional */
    case 2:
        ProcessBoth();
        break;
}
```

### Complete Switch Pattern

```c
short ProcessDemodulation(unsigned short in_usDemodulation)
{
    short sRetVal = NBRPE_SUCCESS;

    switch(in_usDemodulation)
    {
        case 0:  // CW
            ProcessCW();
            break;
        case 1:  // AM
            ProcessAM();
            break;
        case 2:  // FM
            ProcessFM();
            break;
        case 3:  // LSB
            ProcessLSB();
            break;
        case 4:  // USB
            ProcessUSB();
            break;
        default:
            printf("ERROR \t: Invalid demodulation type %u in function %s \r\n", in_usDemodulation, __func__);
            return DP_HFRPE_UNDEFINED_BEHAVIOR_ERROR;
    }

    return sRetVal;
}
```

---

## FIXME Comment Flags

| Flag | When to Use |
|------|-------------|
| `FIXME:SHIFT_UNSAFE` | Unsafe shift operation detected (shift amount not validated) |
| `FIXME:SHIFT_MACROS` | Shift operation in macros (do not modify code) |
| `FIXME:SHIFT_CALLBACK` | Shift operation in callback functions (do not modify code) |
| `FIXME:OVERFLOW_CHECK` | Potential integer overflow in calculation |
| `FIXME:OVERFLOW_MACROS` | Integer arithmetic in macros (do not modify code) |
| `FIXME:DIV_ZERO_CHECK` | Potential division by zero not handled |
| `FIXME:DIV_ZERO_MACROS` | Division in macros (do not modify code) |
| `FIXME:TYPE_CONVERT` | Unsafe type conversion without range validation |
| `FIXME:TYPE_CONVERT_MACROS` | Type conversion in macros (do not modify code) |
| `FIXME:ALIASING_VIOLATION` | Potential strict aliasing violation |
| `FIXME:ALIASING_MACROS` | Pointer casting in macros (do not modify code) |
| `FIXME:SWITCH_FALLTHROUGH` | Missing break statement in switch |
| `FIXME:SWITCH_DEFAULT` | Missing default case in switch |

---

## Key Rules

### Rule 1: Shift Operations
- Validate shift amount is >= 0 and < type width (31 for 32-bit, 15 for 16-bit)
- Use unsigned types for bit manipulation
- Channel bit flag patterns: validate `1 <= channel <= 32`
- Right shifts should use unsigned types

### Rule 2: Integer Overflow
- When calculating size as `count * element_size`, check for overflow:
```c
if((in_uiElementSize > 0) && (in_uiCount > UINT_MAX / in_uiElementSize))
{
    printf("ERROR \t: Integer overflow in size calculation in function %s \r\n", __func__);
    return DP_HFRPE_UNDEFINED_BEHAVIOR_ERROR;
}
```
- Check addition overflow for signed types: `if(accumulator > MAX - value)`
- Validate both operands are non-zero before division-based overflow check

### Rule 3: Division Safety
- Validate divisor != 0 before every division or modulo operation
- Use runtime values only — skip validation for static macro constants

### Rule 4: Type Conversion
- Narrowing conversions (float/double to int/short) must validate range first
- Signed to unsigned conversions must validate non-negative
- Use memcpy for type punning, never direct pointer casting

### Rule 5: Strict Aliasing
- Never cast pointers for type conversion (e.g., `float*` to `int*`)
- Use `memcpy` for safe type punning
- IEEE 754 bit extraction must use memcpy

### Rule 6: Switch Statements
- Every switch statement MUST have a default case
- Every case MUST have an explicit break (or documented `/* FALLTHROUGH - intentional */`)
- Handle invalid enum values in default with error logging

### Rule 7: Static Macro Constant Exclusion
Do not add runtime validation for operations involving static macro constants. Validation is only required for runtime values:
```c
/* GOOD - Static macro constant, no validation needed */
unsigned int uiMask = 1 << (MAX_CHANNELS - 1);

/* BAD - Runtime divisor, validation required */
if(in_uiDenominator == 0)
{
    printf("ERROR \t: Division by zero in function %s \r\n", __func__);
    return DP_HFRPE_UNDEFINED_BEHAVIOR_ERROR;
}
uiResult = uiNumerator / in_uiDenominator;  // Safe
```

### Rule 8: Parentheses for Multiple Conditions
Use explicit parentheses around each condition in logical AND/OR statements:
```c
if((in_usShift >= 0) && (in_usShift < 32))
```

### Rule 9: C89 Compliance — Variable Declarations
All variable declarations MUST be at the beginning of the function scope (immediately after the opening brace `{`).

### Rule 10: Variable Naming Convention
Use CamelCase naming (see [prompt-memset-memcpy-check.md](prompt-memset-memcpy-check.md) Rule 14):

| Data Type | Prefix | Example |
|-----------|--------|---------|
| unsigned int | ui | `uiShift`, `uiMask` |
| int | i | `iValue`, `iResult` |
| unsigned short | us | `usIndex`, `usCount` |
| short | s | `sRetVal`, `sResult` |
| float | f | `fRatio`, `fValue` |
| double | d | `dResult`, `dFrequency` |
| unsigned long | ul | `ulSize`, `ulBits` |

### Rule 11: Error Code
- For undefined behavior violations (shift, overflow, division, type conversion, aliasing, switch): return `DP_HFRPE_UNDEFINED_BEHAVIOR_ERROR`
- For NULL pointer violations on related parameters: return `DP_HFRPE_NULL_PTR_ACCESS`

### Rule 12: Error Message Format
All error messages MUST follow this format:
```c
printf("ERROR \t: <descriptive message> in function %s \r\n", __func__);
```

### Rule 13: No Extra Comments
Do NOT add compliance/validation comments above safe operations. The code should remain clean.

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
| Shift Amount >= 0 | Before shift | Validate shift amount is non-negative |
| Shift Amount < Width | Before shift | Validate shift amount < type width |
| Multiplication Overflow | Before multiply | Check `a > 0 && b > 0 && a > MAX/b` |
| Addition Overflow | Before add (signed) | Check for signed overflow |
| Divisor != 0 | Before divide | Validate divisor is non-zero |
| Modulus != 0 | Before modulo | Validate modulus is non-zero |
| Range Before Narrow | Before cast | Validate source fits in target |
| Non-negative Before Unsigned | Before cast | Validate signed value >= 0 |
| memcpy for Type Punning | Instead of cast | Use memcpy for safe type punning |
| Default Case | In switch | Always include default case |
| Break Statement | After each case | Explicit break or documented fall-through |

---

## Two-Pass Review Workflow (MANDATORY)

### Pass 1: Initial Review and Fix
1. Read the **entire file** upfront with `Read`
2. From the file content, identify all unsafe patterns and note their exact line numbers
3. Before applying edits, verify the exact target lines using `sed -n '<start>,<end>p' <file> | cat -A`
4. **Apply all edits for a single file in one batch** using `sed` or `awk` with line-number targeting, NOT individual Edit tool calls
5. For each function with unsafe patterns, check ALL applicable conditions:
   - Shift amounts validated?
   - Integer overflow checked?
   - Division divisor validated?
   - Type conversions range-checked?
   - Switch statements have default and break?
6. Fix any that fail any condition — add missing validations, add FIXME flags where needed

### Pass 2: Recheck (MANDATORY)
After completing Pass 1 on a file, **immediately re-read the same file from disk** and repeat the full check:

1. Re-read the file from disk — do not rely on the previous read
2. Re-scan every unsafe pattern using the same criteria
3. Verify ALL conditions are met for every pattern
4. Compare the current file with the original to ensure:
   - No existing logic was accidentally modified or removed
   - Only validations were added (no logic changes)
   - Correct error codes used
5. If anything was missed during Pass 1, fix it now
6. Re-scan once more to confirm no more issues

### Final Summary Report
At the end of both passes, provide a summary listing:
- Total number of files reviewed
- Total number of unsafe patterns validated/fixed
- Total number of calls with FIXME flags added (and why)
- Total number of patterns already clean (no issues found)
- Any files or functions where changes could not be completed

---

*This document is part of the DP-ECM firmware security validation framework.*
