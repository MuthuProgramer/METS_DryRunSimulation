# Code Review Prompt: String Handling Validation Check

## Critical: Pre-Implementation Checklist (MANDATORY)

Before implementing any changes described in this document, you MUST complete the following steps:

1. **Complete String Operation Scan** — Scan the ENTIRE source file from beginning to end, identifying ALL string operations
2. **Create Complete String Operation Inventory** — Document every operation with file name, line number, function name, destination/source pointers, size source, and validation status
3. **Verify Inventory Completeness** — Use regex searches (`strcpy\s*\(`, `strncpy\s*\(`, `strcat\s*\(`, `strncat\s*\(`, `sprintf\s*\(`, `snprintf\s*\(`) to cross-reference with manual scan
4. **Implementation Verification** — After adding validations, cross-verify each function against the inventory and perform a final scan

**Failure to complete this checklist may result in missed operations that need updates.**

---

## Overview

This document defines the standard for validating `strcpy`, `strncpy`, `strcat`, `strncat`, `sprintf`, and `snprintf` usage in the DP-ECM firmware codebase to prevent buffer overflows, security vulnerabilities, and common string handling bugs.

**Key Principle:** Prefer `strncpy`/`strncat`/`snprintf` over `strcpy`/`strcat`/`sprintf` for all string operations. When `strcpy`/`strcat`/`sprintf` are used, validate buffer sizes first.

---

## Common String Handling Issues

### Issue 1: Buffer Overflow with strcpy

```c
// BAD - No size check, buffer overflow possible
char dest_buf[64];
strcpy(dest_buf, user_input);  // user_input could be > 63 chars

// GOOD - Use strncpy with size validation
if(strlen(user_input) >= sizeof(dest_buf))
{
    printf("ERROR \t: Source string too long for destination buffer in function %s \r\n", __func__);
    return DP_HFRPE_ARRAY_BOUNDS_ERROR;
}
strncpy(dest_buf, user_input, sizeof(dest_buf) - 1);
dest_buf[sizeof(dest_buf) - 1] = '\0';  /* Ensure null termination */
```

### Issue 2: NULL Destination Pointer

```c
// BAD - Potential crash
strcpy(NULL, source);

// GOOD - Pointer validated before use
if(dest_ptr == NULL)
{
    printf("ERROR \t: Null pointer access in function %s \r\n", __func__);
    return DP_HFRPE_NULL_PTR_ACCESS;
}
strncpy(dest_ptr, source, sizeof(dest) - 1);
dest_ptr[sizeof(dest) - 1] = '\0';
```

### Issue 3: NULL Source Pointer

```c
// BAD - Potential crash
strcpy(dest, NULL);

// GOOD - Source pointer validated before use
if(source_ptr == NULL)
{
    printf("ERROR \t: Null pointer access in function %s \r\n", __func__);
    return DP_HFRPE_NULL_PTR_ACCESS;
}
strncpy(dest, source_ptr, sizeof(dest) - 1);
dest[sizeof(dest) - 1] = '\0';
```

### Issue 4: Buffer Overflow with strcat

```c
// BAD - No size check, concatenation could overflow
char dest_buf[64];
strcat(dest_buf, user_input);  // Combined length could exceed 64

// GOOD - Validate remaining space before concatenation
unsigned int uiDestLen;
unsigned int uiSrcLen;

uiDestLen = strlen(dest_buf);
uiSrcLen = strlen(user_input);
if((uiDestLen + uiSrcLen + 1) > sizeof(dest_buf))
{
    printf("ERROR \t: Concatenation would exceed buffer size in function %s \r\n", __func__);
    return DP_HFRPE_ARRAY_BOUNDS_ERROR;
}
strncat(dest_buf, user_input, sizeof(dest_buf) - uiDestLen - 1);
```

### Issue 5: Missing Null Termination

```c
// BAD - strncpy may not null-terminate
char dest_buf[64];
strncpy(dest_buf, source, 64);  /* If source >= 64 chars, no null terminator */

// GOOD - Always ensure null termination
strncpy(dest_buf, source, sizeof(dest_buf) - 1);
dest_buf[sizeof(dest_buf) - 1] = '\0';  /* Force null termination */
```

### Issue 6: Format String Vulnerability (sprintf)

```c
// BAD - sprintf has no buffer size limit
char dest_buf[64];
sprintf(dest_buf, user_format_string, args);  /* Buffer overflow possible */

// GOOD - Use snprintf with size limit
snprintf(dest_buf, sizeof(dest_buf), user_format_string, args);
```

### Issue 7: User Input Size Not Validated

```c
// BAD - Direct use of user-supplied string
strcpy(dest_buf, user_supplied_string);

// GOOD - Validate user input length first
if(user_supplied_string == NULL)
{
    printf("ERROR \t: Null user input in function %s \r\n", __func__);
    return DP_HFRPE_NULL_PTR_ACCESS;
}
if(strlen(user_supplied_string) >= sizeof(dest_buf))
{
    printf("ERROR \t: User input too long in function %s \r\n", __func__);
    return DP_HFRPE_ARRAY_BOUNDS_ERROR;
}
strncpy(dest_buf, user_supplied_string, sizeof(dest_buf) - 1);
dest_buf[sizeof(dest_buf) - 1] = '\0';
```

### Issue 8: Destination Buffer Size Exceeded

```c
// BAD - No check if source fits in destination
char small_buf[16];
strcpy(small_buf, large_source);  /* large_source > 16 chars */

// GOOD - Check source length against destination size
if(strlen(large_source) >= sizeof(small_buf))
{
    printf("ERROR \t: Source exceeds destination buffer in function %s \r\n", __func__);
    return DP_HFRPE_ARRAY_BOUNDS_ERROR;
}
strncpy(small_buf, large_source, sizeof(small_buf) - 1);
small_buf[sizeof(small_buf) - 1] = '\0';
```

### Issue 9: Integer Overflow in Length Calculation

```c
// BAD - Potential integer overflow in length calculation
unsigned int total_len = strlen(str1) + strlen(str2) + 1;
strcpy(buf, str1);
strcat(buf, str2);

// GOOD - Check for overflow
unsigned int uiLen1;
unsigned int uiLen2;

uiLen1 = strlen(str1);
uiLen2 = strlen(str2);
if((uiLen1 > 0) && ((uiLen1 + uiLen2) < uiLen1))
{
    printf("ERROR \t: Integer overflow in length calculation in function %s \r\n", __func__);
    return DP_HFRPE_ARRAY_BOUNDS_ERROR;
}
```

### Issue 10: Using strcpy Instead of strncpy for Fixed Buffers

```c
// BAD - strcpy on fixed-size buffer
char fixed_buf[32];
strcpy(fixed_buf, external_data);  /* external_data could overflow */

// GOOD - Always use strncpy with fixed buffers
strncpy(fixed_buf, external_data, sizeof(fixed_buf) - 1);
fixed_buf[sizeof(fixed_buf) - 1] = '\0';
```

---

## Validation Patterns

### Standard strcpy Replacement Pattern

```c
short FunctionWithStringCopy(char *dest_buffer, const char *source)
{
    short sRetVal = NBRPE_SUCCESS;

    /* NULL pointer validation at function entry */
    if((dest_buffer == NULL) || (source == NULL))
    {
        printf("ERROR \t: Null pointer access in function %s \r\n", __func__);
        return DP_HFRPE_NULL_PTR_ACCESS;
    }

    /* Size validation — source must fit in destination */
    if(strlen(source) >= sizeof(dest_buffer))
    {
        printf("ERROR \t: Source string too long for destination buffer in function %s \r\n", __func__);
        return DP_HFRPE_ARRAY_BOUNDS_ERROR;
    }

    /* Safe copy with null termination guarantee */
    strncpy(dest_buffer, source, sizeof(dest_buffer) - 1);
    dest_buffer[sizeof(dest_buffer) - 1] = '\0';

    return sRetVal;
}
```

### Standard strncpy Pattern

```c
short FunctionWithStrncpy(char *dest_buffer, const char *source, unsigned int uiCopyLen)
{
    short sRetVal = NBRPE_SUCCESS;

    /* NULL pointer validation at function entry */
    if((dest_buffer == NULL) || (source == NULL))
    {
        printf("ERROR \t: Null pointer access in function %s \r\n", __func__);
        return DP_HFRPE_NULL_PTR_ACCESS;
    }

    /* Size validation */
    if((uiCopyLen == 0) || (uiCopyLen > sizeof(dest_buffer)))
    {
        printf("ERROR \t: Invalid copy length %u in function %s \r\n", uiCopyLen, __func__);
        return DP_HFRPE_ARRAY_BOUNDS_ERROR;
    }

    /* Safe copy with null termination guarantee */
    strncpy(dest_buffer, source, uiCopyLen - 1);
    dest_buffer[uiCopyLen - 1] = '\0';

    return sRetVal;
}
```

### Standard strcat Pattern

```c
short FunctionWithStringConcat(char *dest_buffer, const char *source)
{
    short sRetVal = NBRPE_SUCCESS;
    unsigned int uiDestLen;
    unsigned int uiSrcLen;

    /* NULL pointer validation at function entry */
    if((dest_buffer == NULL) || (source == NULL))
    {
        printf("ERROR \t: Null pointer access in function %s \r\n", __func__);
        return DP_HFRPE_NULL_PTR_ACCESS;
    }

    /* Calculate lengths */
    uiDestLen = strlen(dest_buffer);
    uiSrcLen = strlen(source);

    /* Check if concatenation will overflow */
    if((uiDestLen + uiSrcLen + 1) > sizeof(dest_buffer))
    {
        printf("ERROR \t: Concatenation would exceed buffer size in function %s \r\n", __func__);
        return DP_HFRPE_ARRAY_BOUNDS_ERROR;
    }

    /* Safe concatenation */
    strncat(dest_buffer, source, sizeof(dest_buffer) - uiDestLen - 1);

    return sRetVal;
}
```

### Standard snprintf Pattern

```c
short FunctionWithSnprintf(char *dest_buffer, unsigned int uiBufferSize, const char *format, ...)
{
    short sRetVal = NBRPE_SUCCESS;
    int iRetValSnprintf;
    va_list args;

    /* NULL pointer validation at function entry */
    if((dest_buffer == NULL) || (format == NULL))
    {
        printf("ERROR \t: Null pointer access in function %s \r\n", __func__);
        return DP_HFRPE_NULL_PTR_ACCESS;
    }

    /* Size validation */
    if(uiBufferSize == 0)
    {
        printf("ERROR \t: Invalid buffer size in function %s \r\n", __func__);
        return DP_HFRPE_ARRAY_BOUNDS_ERROR;
    }

    va_start(args, format);
    iRetValSnprintf = vsnprintf(dest_buffer, uiBufferSize, format, args);
    va_end(args);

    /* Check for truncation */
    if((iRetValSnprintf < 0) || ((unsigned int)iRetValSnprintf >= uiBufferSize))
    {
        printf("WARNING \t: Output truncated in function %s \r\n", __func__);
    }

    return sRetVal;
}
```

### Multiple String Operations Pattern

```c
short FunctionWithMultipleStringOps(char *out_buf1, char *out_buf2, const char *src1, const char *src2)
{
    short sRetVal = NBRPE_SUCCESS;

    /* NULL pointer validation at function entry */
    if((out_buf1 == NULL) || (out_buf2 == NULL) || (src1 == NULL) || (src2 == NULL))
    {
        printf("ERROR \t: Null pointer access in function %s \r\n", __func__);
        return DP_HFRPE_NULL_PTR_ACCESS;
    }

    /* First string operation with validation */
    if(strlen(src1) >= sizeof(out_buf1))
    {
        printf("ERROR \t: src1 exceeds out_buf1 size in function %s \r\n", __func__);
        return DP_HFRPE_ARRAY_BOUNDS_ERROR;
    }
    strncpy(out_buf1, src1, sizeof(out_buf1) - 1);
    out_buf1[sizeof(out_buf1) - 1] = '\0';

    /* Second string operation with validation */
    if(strlen(src2) >= sizeof(out_buf2))
    {
        printf("ERROR \t: src2 exceeds out_buf2 size in function %s \r\n", __func__);
        return DP_HFRPE_ARRAY_BOUNDS_ERROR;
    }
    strncpy(out_buf2, src2, sizeof(out_buf2) - 1);
    out_buf2[sizeof(out_buf2) - 1] = '\0';

    return sRetVal;
}
```

### Dynamic Buffer Allocation Pattern

```c
short FunctionWithDynamicString(char **out_buffer, const char *source)
{
    short sRetVal = NBRPE_SUCCESS;
    unsigned int uiSourceLen;
    size_t uiAllocSize;

    /* NULL pointer validation at function entry */
    if((out_buffer == NULL) || (source == NULL))
    {
        printf("ERROR \t: Null pointer access in function %s \r\n", __func__);
        return DP_HFRPE_NULL_PTR_ACCESS;
    }

    /* Check if allocation already exists */
    if(*out_buffer != NULL)
    {
        printf("ERROR \t: Buffer already allocated in function %s \r\n", __func__);
        return DP_HFRPE_ARRAY_BOUNDS_ERROR;
    }

    /* Calculate required size */
    uiSourceLen = strlen(source);
    uiAllocSize = uiSourceLen + 1;

    *out_buffer = (char *)malloc(uiAllocSize);
    if(*out_buffer == NULL)
    {
        printf("ERROR \t: Memory allocation failed in function %s \r\n", __func__);
        return DP_HFRPE_NULL_PTR_ACCESS;
    }

    /* Safe copy */
    strncpy(*out_buffer, source, uiAllocSize - 1);
    (*out_buffer)[uiAllocSize - 1] = '\0';

    return sRetVal;
}
```

### Common NULL Check at Function Entry (Pointer Used Multiple Times)

```c
short FunctionName(...)
{
    short sRetVal = NBRPE_SUCCESS;

    GET_TCPCOMM_HANDLE(pSCommandFromECM, pSResponseToECM);

    /* Common NULL check at function entry — covers all uses */
    if((pSCommandFromECM == NULL) || (pSResponseToECM == NULL))
    {
        printf("ERROR \t: Null pointer access in function %s \r\n", __func__);
        return DP_HFRPE_NULL_PTR_ACCESS;
    }

    /* No need to check pointers again before each use */
    strncpy(pSResponseToECM->field1, src1, sizeof(field1));
    strncpy(pSResponseToECM->field2, src2, sizeof(field2));

    return sRetVal;
}
```

---

## Key Rules

### Rule 1: NULL Pointer Validation
Both source and destination pointers MUST be validated for NULL at function entry (after variable declarations).

### Rule 2: Size Validation
String length MUST be validated before copy:
- For strcpy replacement: `strlen(source) < sizeof(destination)`
- For strncpy: copy length must be valid and within destination bounds
- For strcat: `strlen(dest) + strlen(source) + 1 <= sizeof(destination)`

### Rule 3: Always Ensure Null Termination
When using strncpy, always manually null-terminate:
```c
strncpy(dest, source, sizeof(dest) - 1);
dest[sizeof(dest) - 1] = '\0';  /* Force null termination */
```

### Rule 4: Replace sprintf with snprintf
`sprintf` has no size limit — always use `snprintf` with buffer size.

### Rule 5: Replace strcpy with strncpy
Prefer `strncpy` over `strcpy` for all copies on fixed buffers. If `strcpy` is used, validate source length first and convert to `strncpy` with null termination.

### Rule 6: Replace strcat with strncat
Prefer `strncat` over `strcat` for all concatenations. If `strcat` is used, validate remaining space first.

### Rule 7: Use strlen Instead of Hardcoded Limits
Use `strlen()` for validation, not hardcoded character counts.

### Rule 8: User Input Validation
Always validate user-supplied strings against known maximums before copy.

### Rule 9: sizeof(buffer) Validation
Before using `sizeof()` to determine buffer size for string operations, verify the buffer is an actual array and NOT a pointer:
- Local array (`char buf[256]`) — `sizeof()` works
- Struct member array (`sStruct.arrBuf[128]`) — `sizeof()` works
- Function parameter (`void func(char *buf)`) — `sizeof()` does NOT work (returns pointer size)
- Local pointer (`char *buf = malloc(256)`) — `sizeof()` does NOT work (returns pointer size)
- Dynamically allocated memory — track size separately, do NOT use `sizeof()`

### Rule 10: Use sizeof(buffer) Instead of Hardcoded Values
Use `sizeof(buffer)` instead of hardcoded numbers like `64`, `128`, `256`.

### Rule 11: Skip Size Validation for Fixed String Literals
When copying from a fixed string literal to a sufficiently large buffer, explicit size validation is NOT required:
```c
/* GOOD — Fixed string literal, no size validation needed */
char config_name[64];
strncpy(config_name, "DEFAULT_CONFIG", sizeof(config_name) - 1);
config_name[sizeof(config_name) - 1] = '\0';
```

### Rule 12: snprintf Return Value Check
Check the return value of `snprintf`/`vsnprintf` for truncation detection:
```c
int iRetValSnprintf;
iRetValSnprintf = snprintf(dest_buffer, sizeof(dest_buffer), format, args);
if((iRetValSnprintf < 0) || ((unsigned int)iRetValSnprintf >= sizeof(dest_buffer)))
{
    printf("WARNING \t: Buffer %s truncation happened in function %s \r\n", dest_buffer, __func__);
}
```
- Print a warning but continue execution — do NOT return error
- Use `WARNING \t:` prefix for truncation warnings

### Rule 13: Integer Overflow Check
When calculating total length as `strlen(str1) + strlen(str2)`, check for overflow:
```c
if((uiLen1 > 0) && ((uiLen1 + uiLen2) < uiLen1))
{
    return DP_HFRPE_ARRAY_BOUNDS_ERROR;
}
```

### Rule 14: Common NULL Check at Function Entry
When pointers are used throughout a function in multiple string operations, add a single NULL validation at function entry. Do NOT repeat the NULL check before each use.

### Rule 15: Macros/Inline Functions
Do NOT modify code. Add comment `FIXME:STRCPY_MACROS` or `FIXME:STRCAT_MACROS` **above** the function/macro definition.

### Rule 16: Callback Functions
If found, add comment `FIXME:STRCPY_CALLBACK` or `FIXME:STRCAT_CALLBACK` **above** the function definition.

### Rule 17: No Compliance Comments
Do NOT add compliance/validation comments above string operation calls. The code should remain clean.

### Rule 18: Preserve Existing Comments
Do NOT delete existing comments other than string handling error comments.

### Rule 19: C89 Compliance — Variable Declarations
All variable declarations MUST be at the beginning of the function scope (immediately after the opening brace `{`). Do NOT declare variables in the middle of code blocks (C99 style).

### Rule 20: C89 Compliance — Parentheses for Multiple Conditions
Use explicit parentheses around each condition in logical AND/OR statements:
```c
if((strlen(source) == 0) || (strlen(source) >= sizeof(dest_buf)))
```

### Rule 21: Variable Naming Convention (CamelCase)

| Data Type | Prefix | Example |
|-----------|--------|---------|
| unsigned int | ui | `uiSourceLen`, `uiDestSize` |
| int | i | `iRetVal`, `iStrLen` |
| unsigned short | us | `usBufferSize`, `usCopyLen` |
| short | s | `sRetVal`, `sResult` |
| float | f | `fValue`, `fRatio` |
| double | d | `dFrequency`, `dResult` |
| char (single) | c | `cChar`, `cTemp` |
| char (array) | ac | `acBuffer`, `acName` |
| pointer | p | `pBuffer`, `pString` |
| struct | s | `sStruct`, `sHandle` |

### Rule 22: Preserve All Existing Variable Declarations
When refactoring a function to add new variables (such as `iRetValSnprintf` for snprintf truncation check), ALL existing variable declarations MUST be preserved. Do not accidentally remove or overwrite existing declarations.

**Verification checklist before modifying variable declarations:**
- Read the ENTIRE function to identify ALL existing variable declarations
- List all variables that are used throughout the function
- When adding new variables, insert them without removing existing ones
- After refactoring, verify each used variable has a corresponding declaration

---

## FIXME Comment Flags

| Flag | When to Use |
|------|-------------|
| `FIXME:STRCPY` | General strcpy issues requiring review |
| `FIXME:STRCPY_NULL_CHECK` | Missing NULL pointer validation (source or destination) |
| `FIXME:STRCPY_SIZE_CHECK` | Missing or invalid size validation |
| `FIXME:STRCPY_OVERFLOW_CHECK` | Potential buffer overflow |
| `FIXME:STRCPY_USER_INPUT` | User-supplied string not validated |
| `FIXME:STRCPY_MACROS` | String copy in macros (do not modify code) |
| `FIXME:STRCPY_CALLBACK` | String copy in callback functions (do not modify code) |
| `FIXME:STRCAT` | General strcat issues requiring review |
| `FIXME:STRCAT_NULL_CHECK` | Missing NULL pointer validation for strcat |
| `FIXME:STRCAT_OVERFLOW_CHECK` | Potential concatenation buffer overflow |
| `FIXME:STRNCPY` | General strncpy issues requiring review |
| `FIXME:STRNCPY_NULL_CHECK` | Missing NULL pointer validation for strncpy |
| `FIXME:STRNCPY_SIZE_CHECK` | Missing or invalid size validation for strncpy |
| `FIXME:STRNCPY_NO_TERMINATOR` | strncpy used without ensuring null termination |
| `FIXME:STRNCAT` | General strncat issues requiring review |
| `FIXME:STRNCAT_NULL_CHECK` | Missing NULL pointer validation for strncat |
| `FIXME:STRNCAT_OVERFLOW_CHECK` | Potential concatenation buffer overflow |
| `FIXME:SPRINTF` | sprintf usage (should use snprintf instead) |
| `FIXME:SPRINTF_FORMAT` | Format string vulnerability risk |
| `FIXME:SNPRINTF_SIZE_CHECK` | Missing or invalid size validation for snprintf |
| `FIXME:SNPRINTF_TRUNCATION` | Potential truncation not handled |
| `FIXME:STRING_USER_INPUT` | User-supplied string data not validated |
| `FIXME:SIZEOF_POINTER` | sizeof() used on a pointer instead of array |
| `FIXME:SIZEOF_PARAM` | sizeof() used on function parameter |
| `FIXME:SIZEOF_DYNAMIC` | sizeof() used on malloc'd memory |
| `FIXME:VAR_DECL_REMOVED` | Variable declaration accidentally removed during refactoring |

---

## Error Code Standard

| Error Type | Return Code |
|------------|------------|
| NULL pointer access | `DP_HFRPE_NULL_PTR_ACCESS` |
| Buffer overflow / size exceeded | `DP_HFRPE_ARRAY_BOUNDS_ERROR` |
| Integer overflow in length calc | `DP_HFRPE_ARRAY_BOUNDS_ERROR` |

For void functions:
```c
return;
```

---

## Error Message Format

All error messages MUST follow this format:
```c
printf("ERROR \t: <descriptive message> in function %s \r\n", __func__);
```

Truncation warning format:
```c
printf("WARNING \t: Buffer %s truncation happened in function %s \r\n", buffer_name, __func__);
```

Examples:
```c
printf("ERROR \t: Null pointer access in function %s \r\n", __func__);
printf("ERROR \t: Source string too long for destination buffer in function %s \r\n", __func__);
printf("ERROR \t: Concatenation would exceed buffer size in function %s \r\n", __func__);
printf("ERROR \t: Invalid copy length %u in function %s \r\n", uiCopyLen, __func__);
printf("ERROR \t: Integer overflow in length calculation in function %s \r\n", __func__);
printf("WARNING \t: Buffer %s truncation happened in function %s \r\n", buffer_name, __func__);
```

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
| NULL Source | Before operation | Validate source pointer |
| NULL Dest | Before operation | Validate destination pointer |
| Source Length | Before strcpy/strncpy | strlen(source) < sizeof(dest) |
| Combined Length | Before strcat/strncat | strlen(dest) + strlen(src) + 1 <= sizeof(dest) |
| Buffer Size | Before operation | Validate destination buffer size |
| User Input | Before operation | Validate external string input |
| Null Termination | After strncpy | Always ensure dest[n-1] = '\0' |
| Format String | Before sprintf/snprintf | Validate format string source |
| Return Value | After snprintf | Check for truncation |
| Integer Overflow | Before length calc | Check addition overflow |
| sizeof Validity | Before sizeof() | Verify buffer is array, not pointer |
| strcpy → strncpy | At operation | Prefer strncpy, convert strcpy |
| strcat → strncat | At operation | Prefer strncat, convert strcat |
| sprintf → snprintf | At operation | Prefer snprintf, convert sprintf |

---

## Two-Pass Review Workflow (MANDATORY)

### Pass 1: Initial Review and Fix
1. Read the **entire file** upfront with `Read`
2. From the file content, identify all string operations and note their exact line numbers
3. Before applying edits, verify the exact target lines using `sed -n '<start>,<end>p' <file> | cat -A`
4. **Apply all edits for a single file in one batch** using `sed` or `awk` with line-number targeting, NOT individual Edit tool calls
5. For each function with string operations, check ALL applicable conditions:
   - NULL validation present?
   - Size validation present?
   - Null termination ensured after strncpy?
   - sprintf converted to snprintf?
   - Correct sizeof usage (array, not pointer)?
6. Fix any that fail any condition — add missing validations, convert strcpy→strncpy, add FIXME flags where needed

### Pass 2: Recheck (MANDATORY)
After completing Pass 1 on a file, **immediately re-read the same file from disk** and repeat the full check:

1. Re-read the file from disk — do not rely on the previous read
2. Re-scan every string operation using the same criteria
3. Verify ALL conditions are met for every operation
4. Compare the current file with the original to ensure:
   - No existing logic was accidentally modified or removed
   - Only validations were added (no logic changes)
   - Correct error codes used
5. If anything was missed during Pass 1, fix it now
6. Re-scan once more to confirm no more issues

### Final Summary Report
At the end of both passes, provide a summary listing:
- Total number of files reviewed
- Total number of string operations validated/fixed
- Total number of strcpy→strncpy conversions
- Total number of sprintf→snprintf conversions
- Total number of calls with FIXME flags added (and why)
- Total number of operations already clean (no issues found)
- Any files or functions where changes could not be completed

---

*This document is part of the DP-ECM firmware security validation framework.*
