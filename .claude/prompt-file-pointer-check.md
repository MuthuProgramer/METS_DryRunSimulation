# Code Review Prompt: FILE Pointer Validation Check

## Critical: Pre-Implementation Checklist (Mandatory)

Before implementing any changes described in this document, you MUST complete the following steps:

1. **Complete FILE Pointer Scan** — Scan the ENTIRE source file from beginning to end, identifying ALL FILE pointer usages (FILE * declarations, fopen/fclose/fread/fwrite/fprintf/fscanf/fseek/ftell/rewind/dp_rpe_fopen/dp_rpe_fclose/dp_rpe_fread/dp_rpe_fwrite calls)
2. **Create Complete FILE Pointer Inventory** — Document every FILE pointer with file name, line number, function name, pointer variable name, validation status, and operations performed
3. **Verify Inventory Completeness** — Use regex searches (FILE\s+\*, fopen\s*\(), fclose\s*\(), fread\s*\(), fwrite\s*\(), fprintf\s*\(), fscanf\s*\(), dp_rpe_fopen, dp_rpe_fclose, dp_rpe_fread, dp_rpe_fwrite) to cross-reference with manual scan
4. **Implementation Verification** — After adding validations, cross-verify each function against the inventory and perform a final scan

**Failure to complete this checklist may result in missed operations that need updates.**

---

## Overview

This document defines the standard for validating FILE pointers in the DP-ECM firmware codebase to prevent crashes, undefined behavior, and resource leaks caused by invalid or NULL FILE pointer operations.

## Custom File Function Wrappers

The codebase uses custom FILE function wrappers defined in `RPE_PAL.c`:

- `dp_rpe_fopen()` — wrapper around `fopen()`
- `dp_rpe_fclose()` — wrapper around `fclose()`
- `dp_rpe_fread()` — wrapper around `fread()`
- `dp_rpe_fwrite()` — wrapper around `fwrite()`

Treat `dp_rpe_fopen`/`dp_rpe_fclose`/`dp_rpe_fread`/`dp_rpe_fwrite` the same as their standard C library equivalents for validation purposes.

## Common FILE Pointer Issues

### Issue 1: NULL FILE Pointer Before Operations

```c
// BAD - FILE pointer not validated before use
short FunctionWithFile(void)
{
    FILE *pfFile = fopen("config.txt", "r");
    // Missing NULL check before fread
    fread(buffer, 1, size, pfFile);  // CRASH if fopen failed!
    fclose(pfFile);
    return NBRPE_SUCCESS;
}

// GOOD - FILE pointer validated after fopen
short FunctionWithFile(void)
{
    /* File pointer validation */
    FILE *pfFile = NULL;
    short sRetVal = NBRPE_SUCCESS;

    pfFile = fopen("config.txt", "r");
    if(pfFile == NULL)
    {
        printf("ERROR \t: Invalid file pointer access in function %s\n", __func__);
        return DP_HFRPE_NULL_PTR_ACCESS;
    }

    fread(buffer, 1, size, pfFile);  // Safe to use
    fclose(pfFile);
    pfFile = NULL;  // Prevent use-after-close
    return sRetVal;
}
```

### Issue 2: FILE Pointer Not Checked at Function Entry

```c
// BAD - No validation before file operations
short ProcessFile(FILE *pfInput, FILE *pfOutput)
{
    // Missing NULL check - will crash if pointers are NULL
    fprintf(pfOutput, "Data: %s", buffer);  // CRASH if pfOutput is NULL
    fread(data, 1, size, pfInput);          // CRASH if pfInput is NULL
    return NBRPE_SUCCESS;
}

// GOOD - Single validation at function entry (at least once prior to use)
short ProcessFile(FILE *pfInput, FILE *pfOutput)
{
    /* File pointer validation */
    short sRetVal = NBRPE_SUCCESS;

    if((pfInput == NULL) || (pfOutput == NULL))
    {
        printf("ERROR \t: Invalid file pointer access in function %s\n", __func__);
        return DP_HFRPE_NULL_PTR_ACCESS;
    }

    // Safe to use FILE pointers throughout function
    fprintf(pfOutput, "Data: %s", buffer);
    fread(data, 1, size, pfInput);
    return sRetVal;
}
```

### Issue 3: Use After fclose

```c
// BAD - Using FILE pointer after fclose
short BadFileOperation(const char *filename)
{
    FILE *pfFile = fopen(filename, "r");
    if(pfFile == NULL)
    {
        return DP_HFRPE_NULL_PTR_ACCESS;
    }

    fread(buffer, 1, size, pfFile);
    fclose(pfFile);
    fprintf(pfFile, "More data");  // CRASH! File already closed!
    return NBRPE_SUCCESS;
}

// GOOD - Set pointer to NULL after fclose
short GoodFileOperation(const char *filename)
{
    FILE *pfFile = fopen(filename, "r");
    if(pfFile == NULL)
    {
        return DP_HFRPE_NULL_PTR_ACCESS;
    }

    fread(buffer, 1, size, pfFile);
    fclose(pfFile);
    pfFile = NULL;  // Prevent use-after-close
    return NBRPE_SUCCESS;
}
```

### Issue 4: Missing fclose (Resource Leak)

```c
// BAD - File not closed, resource leak
short LeakFileOperation(const char *filename)
{
    FILE *pfFile = fopen(filename, "r");
    if(pfFile == NULL)
    {
        return DP_HFRPE_NULL_PTR_ACCESS;
    }

    fread(buffer, 1, size, pfFile);
    // Missing fclose - resource leak!
    return NBRPE_SUCCESS;
}

// GOOD - Always close file before return
short NoLeakFileOperation(const char *filename)
{
    FILE *pfFile = NULL;
    short sRetVal = NBRPE_SUCCESS;

    pfFile = fopen(filename, "r");
    if(pfFile == NULL)
    {
        return DP_HFRPE_NULL_PTR_ACCESS;
    }

    fread(buffer, 1, size, pfFile);
    fclose(pfFile);
    pfFile = NULL;
    return sRetVal;
}
```

### Issue 5: Missing fclose in Early Return Paths (break/switch)

```c
// BAD - break in switch case skips fclose at bottom
short SwitchFileOperation(const char *filename)
{
    FILE *pfFile = NULL;
    short sRetVal = NBRPE_SUCCESS;

    pfFile = fopen(filename, "r");
    if(pfFile == NULL)
    {
        return DP_HFRPE_NULL_PTR_ACCESS;
    }

    switch(someCondition)
    {
        case 1:
            fread(buffer, 1, size, pfFile);
            break;  // CRASH: pfFile not closed, resource leak!

        case 2:
            fprintf(pfFile, "data");
            break;  // CRASH: pfFile not closed, resource leak!
    }

    if(pfFile != NULL)
    {
        fclose(pfFile);
    }
    return sRetVal;
}

// GOOD - Close file before break/return on error paths
short SwitchFileOperation(const char *filename)
{
    FILE *pfFile = NULL;
    short sRetVal = NBRPE_SUCCESS;

    pfFile = fopen(filename, "r");
    if(pfFile == NULL)
    {
        printf("ERROR \t: Invalid file pointer access in function %s\n", __func__);
        return DP_HFRPE_NULL_PTR_ACCESS;
    }

    switch(someCondition)
    {
        case 1:
            fread(buffer, 1, size, pfFile);
            if(pfFile != NULL)
            {
                fclose(pfFile);
                pfFile = NULL;
            }
            break;

        case 2:
            fprintf(pfFile, "data");
            if(pfFile != NULL)
            {
                fclose(pfFile);
                pfFile = NULL;
            }
            break;
    }

    if(pfFile != NULL)
    {
        fclose(pfFile);
        pfFile = NULL;
    }
    return sRetVal;
}
```

### Issue 6: Multiple FILE Pointers

```c
// BAD - Multiple FILE pointers without validation
short MultiFileOperation(FILE *pfInput, FILE *pfOutput, FILE *pfLog)
{
    // No validation - will crash if any pointer is NULL
    fread(data, 1, size, pfInput);
    fwrite(data, 1, size, pfOutput);
    fprintf(pfLog, "Operation complete\r\n");
    return NBRPE_SUCCESS;
}

// GOOD - Combined validation at function entry
short MultiFileOperation(FILE *pfInput, FILE *pfOutput, FILE *pfLog)
{
    /* File pointer validation */
    short sRetVal = NBRPE_SUCCESS;

    if((pfInput == NULL) || (pfOutput == NULL) || (pfLog == NULL))
    {
        printf("ERROR \t: Invalid file pointer access in function %s\n", __func__);
        return DP_HFRPE_NULL_PTR_ACCESS;
    }

    // Safe to use all FILE pointers throughout function
    fread(data, 1, size, pfInput);
    fwrite(data, 1, size, pfOutput);
    fprintf(pfLog, "Operation complete\r\n");

    fclose(pfInput);
    fclose(pfOutput);
    fclose(pfLog);

    pfInput = NULL;
    pfOutput = NULL;
    pfLog = NULL;

    return sRetVal;
}
```

### Issue 7: FILE Pointer from Function Parameter

```c
// BAD - Parameter FILE pointer not validated
short WriteToFile(FILE *pfFile, const char *data)
{
    fprintf(pfFile, "%s", data);  // CRASH if pfFile is NULL
    return NBRPE_SUCCESS;
}

// GOOD - Validate parameter FILE pointer at function entry
short WriteToFile(FILE *pfFile, const char *data)
{
    /* File pointer validation */
    short sRetVal = NBRPE_SUCCESS;

    if(pfFile == NULL)
    {
        printf("ERROR \t: Invalid file pointer access in function %s\n", __func__);
        return DP_HFRPE_NULL_PTR_ACCESS;
    }

    fprintf(pfFile, "%s", data);  // Safe to use
    return sRetVal;
}
```

### Issue 8: fseek, ftell, rewind Operations

```c
// BAD - FILE pointer not validated before seek operations
short SeekInFile(FILE *pfFile, long offset)
{
    fseek(pfFile, offset, SEEK_SET);  // CRASH if pfFile is NULL
    long pos = ftell(pfFile);         // CRASH if pfFile is NULL
    rewind(pfFile);                   // CRASH if pfFile is NULL
    return NBRPE_SUCCESS;
}

// GOOD - Validate FILE pointer before seek operations
short SeekInFile(FILE *pfFile, long offset)
{
    /* File pointer validation */
    short sRetVal = NBRPE_SUCCESS;

    if(pfFile == NULL)
    {
        printf("ERROR \t: Invalid file pointer access in function %s\n", __func__);
        return DP_HFRPE_NULL_PTR_ACCESS;
    }

    fseek(pfFile, offset, SEEK_SET);
    long pos = ftell(pfFile);
    rewind(pfFile);
    return sRetVal;
}
```

## Validation Pattern

### Standard Pattern (Single Validation at Function Entry)

```c
short FunctionWithFile(FILE *pfFile, const char *filename)
{
    short sRetVal = NBRPE_SUCCESS;
    char acBuffer[256] = {0};

    /* File pointer validation */
    if(pfFile == NULL)
    {
        printf("ERROR \t: Invalid file pointer access in function %s\n", __func__);
        return DP_HFRPE_NULL_PTR_ACCESS;
    }

    // Safe to use FILE pointer throughout function
    fprintf(pfFile, "Data: %s", acBuffer);
    fread(acBuffer, 1, sizeof(acBuffer), pfFile);
    fseek(pfFile, 0, SEEK_SET);

    fclose(pfFile);
    pfFile = NULL;  // Prevent use-after-close

    return sRetVal;
}
```

### fopen Pattern (Validate Immediately After fopen)

```c
short OpenAndProcessFile(const char *filename)
{
    short sRetVal = NBRPE_SUCCESS;
    FILE *pfFile = NULL;
    char acBuffer[256] = {0};

    pfFile = fopen(filename, "r");
    if(pfFile == NULL)
    {
        printf("ERROR \t: Invalid file pointer access in function %s\n", __func__);
        return DP_HFRPE_NULL_PTR_ACCESS;
    }

    // Safe to use FILE pointer throughout function
    fread(acBuffer, 1, sizeof(acBuffer), pfFile);
    fprintf(pfFile, "Processed\r\n");

    fclose(pfFile);
    pfFile = NULL;

    return sRetVal;
}
```

### Multiple FILE Pointers Pattern

```c
short ProcessMultipleFiles(FILE *pfInput, FILE *pfOutput, FILE *pfLog)
{
    short sRetVal = NBRPE_SUCCESS;
    unsigned char aucData[1024] = {0};

    /* File pointer validation */
    if((pfInput == NULL) || (pfOutput == NULL) || (pfLog == NULL))
    {
        printf("ERROR \t: Invalid file pointer access in function %s\n", __func__);
        return DP_HFRPE_NULL_PTR_ACCESS;
    }

    // Safe to use all FILE pointers throughout function
    fread(aucData, 1, sizeof(aucData), pfInput);
    fwrite(aucData, 1, sizeof(aucData), pfOutput);
    fprintf(pfLog, "Processed %zu bytes\r\n", sizeof(aucData));

    fclose(pfInput);
    fclose(pfOutput);
    fclose(pfLog);

    pfInput = NULL;
    pfOutput = NULL;
    pfLog = NULL;

    return sRetVal;
}
```

### Early Return fclose Pattern (for switch/break paths)

```c
short SwitchFileOperation(const char *filename)
{
    short sRetVal = NBRPE_SUCCESS;
    FILE *pfFile = NULL;
    char acBuffer[256] = {0};

    pfFile = fopen(filename, "r");
    if(pfFile == NULL)
    {
        printf("ERROR \t: Invalid file pointer access in function %s\n", __func__);
        return DP_HFRPE_NULL_PTR_ACCESS;
    }

    switch(someCondition)
    {
        case 1:
            fread(acBuffer, 1, sizeof(acBuffer), pfFile);
            break;

        case 2:
            fprintf(pfFile, "data");
            break;
    }

    // Ensure file is closed on all paths
    if(sRetVal != NBRPE_SUCCESS)
    {
        if(pfFile != NULL)
        {
            fclose(pfFile);
            pfFile = NULL;
        }
        return sRetVal;
    }

    if(pfFile != NULL)
    {
        fclose(pfFile);
        pfFile = NULL;
    }

    return sRetVal;
}
```

## Key Rules

1. **Single Validation Point:** FILE pointer must be validated for NULL **at least once** within the function, typically at function entry (after variable declarations). Once validated, no need to check NULL before each individual file operation.

2. **Placement:** Add FILE pointer validation **after all the variable declaration section** of every function (C89 style - immediately after the last variable declaration line at the top of the function).

3. **Multiple FILE Pointers:** Use logical OR (`||`) to combine multiple FILE pointer validations in a single check:
   ```c
   if((pfInput == NULL) || (pfOutput == NULL) || (pfLog == NULL))
   ```

4. **Braces:** Each FILE pointer comparison must be enclosed in parentheses: `(pfFile == NULL)`.

5. **Error Message:** Use format: `printf("ERROR \t: Invalid file pointer access in function %s\n", __func__);`

6. **Return Value:** Always return `DP_HFRPE_NULL_PTR_ACCESS` on NULL FILE pointer detection.

7. **Scope:** Apply to all FILE pointer arguments including:
   - Input FILE pointer parameters (`pfInput`, `pfInFile`, etc.)
   - Output FILE pointer parameters (`pfOutput`, `pfOutFile`, etc.)
   - FILE pointer parameters from fopen return values
   - Any FILE pointer used in the function
   - Custom wrapper functions (`dp_rpe_fopen`, `dp_rpe_fclose`, `dp_rpe_fread`, `dp_rpe_fwrite`)

8. **fopen Return Value:** Always validate FILE pointer immediately after fopen (or dp_rpe_fopen).

9. **Set to NULL After fclose:** After closing a file, set the pointer to NULL to prevent use-after-close.

10. **Existing Validation:** Replace existing FILE pointer validation with the standardized pattern.

11. **Functions without FILE Pointer Arguments:** Leave unchanged - no validation needed.

12. **Macros/Inline Functions:** Do NOT modify code. Add comment `FIXME:FILE_PTR_MACROS` **above** the function/macro definition.

13. **Callback Functions:** If found, add comment `FIXME:FILE_PTR_CALLBACK` **above** the function definition.

14. **Don't Add Extra Comments:** Do not add compliance/validation comments above FILE pointer operations. The code should remain clean.

15. **Don't Delete Existing Comments:** Do not delete existing comments other than NULL pointer error comments.

16. **C89 Compliance - Variable Declarations:** All variable declarations MUST be at the beginning of the function scope (immediately after the opening brace `{`). Do NOT declare variables in the middle of code blocks.

17. **C89 Compliance - Parentheses for Multiple Conditions:** Use explicit parentheses around each condition in logical AND/OR statements for clarity and C89 compliance:
    ```c
    if((pfInput == NULL) || (pfOutput == NULL))
    ```

18. **Early Return fclose:** In functions where FILE pointer is opened in a switch case and `break;` is used, ensure `fclose` is called on ALL error/early return paths before returning. Track all code paths that bypass the final `fclose` at the bottom of the function.

19. **Custom FILE Wrappers:** Treat `dp_rpe_fopen`/`dp_rpe_fclose`/`dp_rpe_fread`/`dp_rpe_fwrite` identically to `fopen`/`fclose`/`fread`/`fwrite` for validation purposes.

## FIXME Comment Flags

| Flag | When to Use |
|------|-------------|
| `FIXME:FILE_PTR_NULL_CHECK` | Missing FILE pointer validation |
| `FIXME:FILE_PTR_CLOSE_CHECK` | Missing fclose or use-after-close detected |
| `FIXME:FILE_PTR_MACROS` | FILE pointer operations in macros (do not modify code) |
| `FIXME:FILE_PTR_CALLBACK` | FILE pointer operations in callback functions (do not modify code) |
| `FIXME:FILE_PTR_RESOURCE_LEAK` | File opened but not closed (resource leak) |
| `FIXME:FILE_PTR_EARLY_RETURN` | Early return/break path skips fclose |

## Files to Modify

- All `.c` files in `FW_SRC/` and `HAL_SRC/` directories

## Additional Implementation Rules

### Rule 1: Systematic Coverage Requirement
- Never implement changes without first creating a complete inventory
- A task is incomplete until ALL FILE pointers in the inventory are verified

### Rule 2: At Least Once Validation Rule
- FILE pointer must be validated **at least once** within the function prior to use
- A single validation at function entry satisfies this requirement for all file operations in that function
- Do NOT add redundant checks before each individual file operation

### Rule 3: Double-Verification Rule
- First pass: Add validations to all identified FILE pointers
- Second pass: Scan the file again to verify no FILE pointers were missed
- Third pass: Cross-verify against the original inventory

### Rule 4: fopen Validation Priority
- fopen return value validation takes priority - must be checked immediately after fopen
- This is the most common source of FILE pointer NULL dereferences

### Rule 5: Resource Leak Prevention
- Every fopen must have a corresponding fclose
- Track all code paths to ensure files are closed on all returns

### Rule 6: Use-After-Close Prevention
- Always set FILE pointer to NULL after fclose
- This prevents accidental use of closed file handles

### Rule 7: Early Return Path Coverage
- In functions with switch cases and `break;` statements, verify that `fclose` is reached on ALL code paths
- If `break;` exits the switch and falls through to the normal fclose block, it is acceptable
- If there are early returns within switch cases, `fclose` must be called before the return

## Summary of All Checks

| Check | Location | Description |
|-------|----------|-------------|
| NULL Pointer | Function entry | Validate FILE pointer at least once prior to use |
| fopen Return | Immediately after fopen | Validate fopen return value |
| fclose | Before function exit | Close all opened files |
| Set to NULL | After fclose | Prevent use-after-close |
| Multiple Pointers | Function entry | Combine with `||` in single check |
| Early Return fclose | All return/break paths | Ensure files are closed on ALL code paths |

## Common Safe FILE Pointer Operation Patterns

### Pattern 1: Single FILE Pointer from fopen

```c
short ProcessFile(const char *filename)
{
    short sRetVal = NBRPE_SUCCESS;
    FILE *pfFile = NULL;
    char acBuffer[256] = {0};

    pfFile = fopen(filename, "r");
    if(pfFile == NULL)
    {
        printf("ERROR \t: Invalid file pointer access in function %s\n", __func__);
        return DP_HFRPE_NULL_PTR_ACCESS;
    }

    fread(acBuffer, 1, sizeof(acBuffer), pfFile);
    fclose(pfFile);
    pfFile = NULL;

    return sRetVal;
}
```

### Pattern 2: FILE Pointer Parameter

```c
short WriteData(FILE *pfFile, const char *data)
{
    /* File pointer validation */
    short sRetVal = NBRPE_SUCCESS;

    if(pfFile == NULL)
    {
        printf("ERROR \t: Invalid file pointer access in function %s\n", __func__);
        return DP_HFRPE_NULL_PTR_ACCESS;
    }

    fprintf(pfFile, "%s", data);
    return sRetVal;
}
```

### Pattern 3: Multiple FILE Pointers

```c
short CopyFile(FILE *pfSrc, FILE *pfDest)
{
    /* File pointer validation */
    short sRetVal = NBRPE_SUCCESS;
    unsigned char aucBuffer[1024] = {0};

    if((pfSrc == NULL) || (pfDest == NULL))
    {
        printf("ERROR \t: Invalid file pointer access in function %s\n", __func__);
        return DP_HFRPE_NULL_PTR_ACCESS;
    }

    fread(aucBuffer, 1, sizeof(aucBuffer), pfSrc);
    fwrite(aucBuffer, 1, sizeof(aucBuffer), pfDest);

    fclose(pfSrc);
    fclose(pfDest);

    pfSrc = NULL;
    pfDest = NULL;

    return sRetVal;
}
```

---

## Quick Reference: Do's and Don'ts

### DO:
- Validate FILE pointer at least once at function entry (after variable declarations)
- Validate fopen return value immediately after fopen
- Use `||` to combine multiple FILE pointer checks
- Set FILE pointer to NULL after fclose
- Use `DP_HFRPE_NULL_PTR_ACCESS` error code
- Use CamelCase naming convention for variables
- Declare all variables at function start (C89)
- Use parentheses around each condition: `(pfFile == NULL)`
- Ensure fclose on ALL early return/break paths
- Treat `dp_rpe_fopen`/`dp_rpe_fclose`/`dp_rpe_fread`/`dp_rpe_fwrite` as standard C FILE functions

### DON'T:
- Use FILE pointer without NULL validation
- Add redundant NULL checks before each file operation (single check at function entry is sufficient)
- Use FILE pointer after fclose without setting to NULL
- Forget to fclose opened files (resource leak)
- Forget to fclose on early return/break paths
- Use hardcoded error codes other than `DP_HFRPE_NULL_PTR_ACCESS`
- Add compliance comments above FILE pointer operations
- Declare variables in the middle of code blocks (C99 style)

---

## Error Message Format

All error messages MUST follow this format:

```c
printf("ERROR \t: Invalid file pointer access in function %s\n", __func__);
```

Examples:

```c
printf("ERROR \t: Invalid file pointer access in function %s\n", __func__);
```

---

## Error Code Standard

All FILE pointer validation errors MUST return:

```c
return DP_HFRPE_NULL_PTR_ACCESS;
```

---

*This document is part of the DP-ECM firmware security validation framework.*
