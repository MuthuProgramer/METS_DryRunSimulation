# Code Review Prompt: Variable Initialization Validation

## Task Description
Review C source files for local variables (scalars, pointers, arrays, structs, static) that lack initialization at declaration. Fix all cases where variables are declared without an initial value, which leads to undefined behavior, security vulnerabilities, and hard-to-reproduce bugs.

**Goal: 100% coverage — every local variable declared in any function must be initialized at the point of declaration.**

## Scope
- Scan all `.c` files in `FW_SRC/` and `HAL_SRC/` directories
- Only validate **local variables** declared inside function bodies (including static local variables)
- Do NOT modify file-scope (global) static variables unless explicitly flagged
- Do NOT modify variables inside macros or callback function signatures

---

## Pre-Implementation Checklist (MANDATORY)

Before implementing any changes, you MUST complete these steps:

1. **Complete Variable Scan** — Read each file from beginning to end and identify ALL uninitialized variables
2. **Create Inventory** — Document every uninitialized variable with file, line, function, type, and required init value
3. **Verify with Regex** — Use pattern searches to cross-check the inventory
4. **Double-Verify** — After edits, re-scan the entire file to confirm completeness

---

## Tool Constraints

**IMPORTANT: The Edit tool strips trailing whitespace (tabs/spaces) from every line in `old_string`.** If a line in your target text has trailing whitespace, the Edit tool will NOT match it.

**When the Edit tool repeatedly fails for a file:**
1. Verify actual line endings with `sed -n '<line>p' <file> | cat -A`
2. If trailing whitespace prevents matching, switch to `sed` or `awk` with line-number targeting
3. Apply all edits for a single file in one batch using `sed`/`awk` to avoid line number shifts

**Before attempting any Edit, always read the exact target lines to verify precise whitespace.**

---

## What to Look For

### 1. Quick Scan Strategy
- Read the **entire file** upfront with `Read` — get all functions, line numbers, and variable declarations in one pass
- For each function, identify variables declared at the top of the function body without `= value`
- Focus on the variable declaration section (after `{`, before first executable statement)

### 2. Patterns That Need Fixing

```c
// BAD — Uninitialized scalar
int iCount;
short sRetVal;
unsigned int uiLoop;
float fRatio;

// BAD — Uninitialized pointer
char *pBuffer;
FILE *pfFile;
void *pData;

// BAD — Uninitialized array
char acBuffer[64];
unsigned short arrfData[10];

// BAD — Uninitialized struct
S_CONFIG_DATA sConfig;

// BAD — Uninitialized static local
static int iInitCount;
static char *pStaticBuf;

// BAD — Comma-separated uninitialized
int iA, iB, iC;
char *pX, *pY;
```

### 3. Already-Correct (Skip These)

```c
// GOOD — Already initialized, leave unchanged
int iCount = 0;
char *pBuffer = NULL;
char acBuffer[64] = {0};
S_CONFIG_DATA sConfig = {0};
static int iCount = 0;
int iA = 0, iB = 0, iC = 0;
```

---

## Required Initialization Values

| Variable Type | Init Value | Example |
|---------------|-----------|---------|
| `int`, `short`, `unsigned int`, `unsigned short`, `long`, `unsigned long` | `= 0` | `int iCount = 0;` |
| `float` | `= 0.0f` | `float fValue = 0.0f;` |
| `double` | `= 0.0` | `double dFreq = 0.0;` |
| `char` (single) | `= '\0'` or `= 0` | `char cChar = '\0';` |
| Any pointer (`*`) | `= NULL` | `char *pBuf = NULL;` |
| `FILE *` | `= NULL` | `FILE *pfFile = NULL;` |
| `char[]` array | `= {0}` | `char acBuf[64] = {0};` |
| Numeric array | `= {0}` | `int arr[10] = {0};` |
| Struct | `= {0}` | `S_TYPE sVar = {0};` |
| Static scalar | `= 0` | `static int i = 0;` |
| Static pointer | `= NULL` | `static char *p = NULL;` |
| Static array/struct | `= {0}` | `static char ac[64] = {0};` |

### Return Value Variable Standard
For functions returning `short`, initialize `sRetVal`:
```c
short sRetVal = NBRPE_SUCCESS;
```
- Use `NBRPE_SUCCESS` for `FW_SRC/` functions (most common)
- Use `WBSPU_SUCCESS` for `HAL_SRC/` functions

---

## FIXME Comment Flags

Add these comments where you CANNOT or SHOULD NOT modify code:

| Flag | When to Use |
|------|-------------|
| `FIXME:VAR_INIT_MACROS` | Variable initialization in macros (do not modify) |
| `FIXME:VAR_INIT_CALLBACK` | Variable in callback functions (do not modify) |

---

## Rules

### Rule 1: Preserve Assignment After Declaration
When a variable is initialized at declaration AND followed by an assignment statement, DO NOT remove the assignment:
```c
/* GOOD — Keep both lines */
unsigned short usChannelNumber = 0;
usChannelNumber = in_usChannelNum;  // DO NOT REMOVE

/* GOOD — Or initialize directly with parameter */
unsigned short usChannelNumber = in_usChannelNum;  // Also fine
```

### Rule 2: Preserve Array Initializations with Specific Values
Do NOT replace array initializations that contain meaningful values (e.g., register addresses, macro constants):
```c
/* GOOD — Leave as-is */
unsigned long arr_ulMagnitudeReg[2] = {REG1, REG2};

/* BAD — Don't convert to {0} */
unsigned long arr_ulMagnitudeReg[2] = {0};  // Wrong!
```

### Rule 3: Pointer Dereference Preservation
When a variable is initialized from a pointer dereference, DO NOT replace the dereference with a constant:
```c
/* GOOD — Preserve pointer deref pattern */
int *const exp_ptr = ((int*)&numlog);
int x = *exp_ptr;  /* Keep the dereference */

/* BAD — Replacing with 0 breaks semantics */
int x = 0;  // Wrong! Changes meaning in IEEE 754 bit manipulation
```

### Rule 4: Comma-Separated Declarations
Convert uninitialized comma-separated declarations to initialized:
```c
/* BAD */
int iA, iB, iC;
char *pX, *pY;

/* GOOD */
int iA = 0, iB = 0, iC = 0;
char *pX = NULL, *pY = NULL;
```

### Rule 5: C89 Compliance
- All variable declarations MUST be at the beginning of the function (after `{`)
- Loop counters MUST be declared at function start, NOT in for-loop:
  ```c
  /* BAD — C99 style */
  for(int i = 0; i < 10; i++)

  /* GOOD — C89 compliant */
  int i = 0;
  for(i = 0; i < 10; i++)
  ```

### Rule 6: No Exceptions for "Output-Only" Variables
All variables must be initialized, including:
- Loop counters
- Temporary variables
- Output-only buffers
- Any variable that will be assigned later

---

## Common Variable Declaration Patterns

### Pattern 1: Standard Function
```c
short FunctionName(int in_param1, char *in_buffer)
{
    short sRetVal = NBRPE_SUCCESS;
    int iCount = 0;
    unsigned int uiIndex = 0;
    char *pTemp = NULL;
    char acBuffer[256] = {0};

    // Function logic...
    return sRetVal;
}
```

### Pattern 2: Comma-Separated
```c
short FunctionName(void)
{
    short sRetVal = NBRPE_SUCCESS;
    int iCount = 0, iValue = 0, iResult = 0;
    unsigned int uiIndex = 0, uiLoop = 0;
    char *pBuffer = NULL, *pTemp = NULL, *pFinal = NULL;

    // Function logic...
    return sRetVal;
}
```

### Pattern 3: Static Variables
```c
short FunctionName(void)
{
    static int iInitCount = 0;
    static char *pStaticBuffer = NULL;
    static char acStaticBuf[128] = {0};
    static S_TYPE sStaticVar = {0};

    // Function logic...
}
```

### Pattern 4: C89 Loop Counters
```c
short FunctionName(void)
{
    short sRetVal = NBRPE_SUCCESS;
    int i = 0;
    int j = 0;
    unsigned int uiIndex = 0;

    for(i = 0; i < 10; i++)
    {
        // ...
    }

    for(j = 0; j < 100; j++)
    {
        // ...
    }

    return sRetVal;
}
```

---

## Verification After Changes

After adding initializations, verify:
1. Variable declarations are still at function start (C89 compliant)
2. No existing variable declarations were removed
3. No initialization values were changed for already-initialized variables
4. No assignment statements were removed
5. No comma-separated format was broken
6. The code still compiles (no syntax errors)
7. Only uninitialized variables were modified

---

## Two-Pass Review Workflow (MANDATORY)

### Pass 1: Initial Review and Fix
1. Read the **entire file** upfront with `Read`
2. From the file content, identify all uninitialized variables and note their exact line numbers
3. Before applying edits, verify the exact target lines using `sed -n '<start>,<end>p' <file> | cat -A`
4. **Apply all edits for a single file in one batch** using `sed` or `awk` with line-number targeting, NOT individual Edit tool calls
5. If individual Edit tool calls are necessary, verify exact target lines first; if Edit fails 3+ times, **immediately switch** to `sed`/`awk` batch approach

### Pass 2: Recheck (MANDATORY)
After completing Pass 1 on a file, **immediately re-read the same file from disk** and repeat the full check:

1. Re-read the file from disk — do not rely on the previous read
2. Re-scan every function using the same criteria
3. Verify ALL uninitialized variables have been fixed
4. Compare the current file with the original to ensure:
   - No existing logic was accidentally modified or removed
   - Only initializations were added (no logic changes)
   - No already-initialized variables were touched
5. If anything was missed during Pass 1, fix it now
6. Re-scan once more to confirm no more issues

### Final Summary Report
At the end of both passes, provide a summary listing:
- Total number of files reviewed
- Total number of uninitialized variables fixed
- Total number of files already clean (no issues found)
- Any files or functions where changes could not be completed
