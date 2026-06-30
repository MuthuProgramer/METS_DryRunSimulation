# Code Review Prompt: Unused Code Cleanup

## Critical: Pre-Implementation Checklist (MANDATORY)

Before implementing any changes described in this document, you MUST complete the following steps:

1. **Complete Cross-Reference Scan** — For every `.c` file in `FW_SRC/` and every `.h` file in `INCLUDE/`, build a complete index of all declared symbols (functions, static variables, macros, enums, typedefs, global variables)
2. **Create Complete Usage Inventory** — For each declared symbol, search the entire codebase to determine if it is referenced by any other file or used within its own file
3. **Verify with Grep** — Use exact symbol-name regex searches across all `.c` and `.h` files to cross-reference the inventory
4. **Implementation Verification** — After removing unused code, re-grep each removed symbol to confirm no remaining references exist, and verify the build would still compile

**Failure to complete this checklist may result in removal of code that is still in use, breaking compilation or runtime behavior.**

---

## Overview

This document defines the standard for identifying and removing unused code artifacts — local variables, static variables, macros, functions, typedefs, enums, and includes — from the DP-ECM firmware codebase. Dead code increases binary size, obscures logic, and creates maintenance burden. Removing it improves code readability and reduces the attack surface.

**Key Principle: Only remove code that has zero references anywhere in the project. When in doubt, keep it.**

---

## Scope

- Scan all `.c` files in `FW_SRC/` directory
- Scan all `.h` files in `INCLUDE/` directory
- Check for unused: local variables, functions, static variables, macros, enum values, typedefs, global variables, include directives
- Do NOT remove symbols that are exported via header files and intended for external linkage (e.g., called from other modules, FPGA, or external tools)
- Do NOT remove symbols referenced only by string-based lookup (e.g., command strings, dynamic dispatch tables) without explicit user confirmation

---

## What to Look For

### 1. Unused Functions

```c
// UNUSED — Defined but never called anywhere in the codebase
static short StaticHelperFunction(unsigned int in_uiParam)
{
    // ...
}

// UNUSED — Declared in header, defined in .c, never called
short UnusedPublicFunction(char *in_pcData);
```

**How to check:**
- For `static` functions: search the function name across all `.c` and `.h` files — if only the definition exists and no calls, it is unused
- For non-static functions declared in `.h`: search all `.c` files for calls — if no calls found beyond the definition, flag for removal
- For functions in `.h` with no corresponding `.c` definition: flag as declared-but-not-defined

### 2. Unused Static Variables

```c
// UNUSED — Declared but never read or written
static unsigned int uiUnusedCounter;
static char acUnusedBuffer[256];
```

**How to check:**
- Search the variable name across all files in the same compilation unit
- If the variable is only declared/initialized and never referenced after that, it is unused

### 3. Unused Local Variables

```c
// UNUSED — Declared inside a function but never referenced
short SomeFunction(unsigned int in_uiParam)
{
    short sRetVal = NBRPE_SUCCESS;
    unsigned int uiUnusedLocal = 0;   // Never read or written
    char acUnusedBuf[128] = {0};      // Never used
    int iTemporary = 0;               // Assigned but value never read

    // Function logic that doesn't use uiUnusedLocal, acUnusedBuf, or iTemporary
    return sRetVal;
}
```

**How to check:**
- Within each function body, identify every local variable declaration
- Track all subsequent uses of that variable name in the same function scope
- If a variable is declared but never appears in any expression, assignment RHS, function call argument, or return statement after its declaration, it is unused
- For variables that are assigned but never read (only written to), they are effectively unused — remove both the declaration and all assignments

**Patterns to remove:**

```c
/* BAD — Variables declared but never used */
short FunctionExample(void)
{
    short sRetVal = NBRPE_SUCCESS;
    unsigned int uiTemp = 0;        // Unused, remove
    char acBuffer[256] = {0};       // Unused, remove
    int iOldCounter = 0;            // Assigned but never read, remove

    DoSomething();
    return sRetVal;
}

/* GOOD — Only variables that are used */
short FunctionExample(void)
{
    short sRetVal = NBRPE_SUCCESS;

    DoSomething();
    return sRetVal;
}
```

**Patterns to preserve (NOT unused):**

```c
/* KEEP — Variable used as function argument */
short KeepExample1(void)
{
    short sRetVal = NBRPE_SUCCESS;
    unsigned int uiValue = 0;

    uiValue = ReadSensor();
    ProcessData(uiValue);  // Used as argument — keep
    return sRetVal;
}

/* KEEP — Variable used in condition */
short KeepExample2(void)
{
    short sRetVal = NBRPE_SUCCESS;
    int iFlag = 0;

    iFlag = CheckCondition();
    if(iFlag)              // Used in condition — keep
    {
        HandleFlag();
    }
    return sRetVal;
}

/* KEEP — Variable used as output (address taken) */
short KeepExample3(unsigned int *out_uiResult)
{
    short sRetVal = NBRPE_SUCCESS;
    unsigned int uiResult = 0;

    uiResult = Calculate();
    *out_uiResult = uiResult;  // Used — keep
    return sRetVal;
}
```

### 4. Unused Macros

```c
// UNUSED — Defined but never used
#define UNUSED_CONSTANT         0x1234
#define UNUSED_HELPER_MACRO(x)  ((x) + 1)
```

**How to check:**
- Search the macro name across all `.c` and `.h` files
- If the only match is the `#define` line itself, the macro is unused
- Be cautious: some macros may be used in preprocessor conditions (`#if UNUSED_MACRO`)

### 5. Unused Enum Values

```c
// UNUSED — Enum defined but specific values never referenced
typedef enum
{
    VALID_STATE_A,      // Used
    VALID_STATE_B,      // Used
    UNUSED_STATE_C,     // Never referenced
    VALID_STATE_D       // Used
} E_MODULE_STATES;
```

**How to check:**
- Search each enum value name across all files
- Individual unused values can be removed; if the entire enum is unused, remove the whole typedef

### 6. Unused Typedefs/Structs

```c
// UNUSED — Struct type defined but no variable of this type exists
typedef struct
{
    unsigned int uiField1;
    char         acField2[32];
} S_UNUSED_STRUCT_TYPE;
```

**How to check:**
- Search the typedef name across all `.c` and `.h` files
- If no variable declaration or function parameter uses this type, it is unused

### 7. Unused Include Directives

```c
// UNUSED — Included but no symbols from this header are used in the file
#include <unused_header.h>
```

**How to check:**
- For each `#include`, identify the key symbols declared in that header
- Search the `.c` file for usage of those symbols
- If no symbols from the header are used, the include is unused
- Be cautious: transitive includes (header A included by header B) — removing may break compilation if another header depends on it

### 8. Unused Global Variables

```c
// UNUSED — File-scope global declared but never referenced outside its declaration file
unsigned long g_ulUnusedGlobal;
```

**How to check:**
- Search the global variable name across ALL `.c` files (not just the defining file)
- If references exist only in the defining file and the variable is never read (only written), flag for removal

---

## Rules

### Rule 1: Never Remove Code With External References
Some symbols may be called by external systems (FPGA bitstream, external test tools, other firmware modules not in this repository). If a function has a public declaration in a `.h` file and a definition in a `.c` file, **do not remove it** — only flag it with a FIXME comment.

```c
/* FIXME:UNUSED_PUBLIC — Declared in header, no internal callers found. Verify externally referenced before removal. */
short PossiblyExternalFunction(unsigned int in_uiParam);
```

### Rule 2: Preserve Callback Function Signatures
Functions that match callback signatures (e.g., thread entry points, interrupt handlers, signal handlers) must not be removed even if not directly called in the visible code.

```c
/* DO NOT REMOVE — This is a thread entry point, called by pthread_create */
void *ThreadFunction(void *arg)
{
    // ...
}

/* DO NOT REMOVE — This is a signal handler */
void SignalHandler(int signum)
{
    // ...
}
```

### Rule 3: Preserve Conditionally Compiled Code
Code inside `#ifdef`/`#ifndef` blocks that depends on platform-specific or build-configuration macros should not be removed. It may be unused in the current build but required for other configurations.

```c
/* DO NOT REMOVE — Conditionally compiled for different platform */
#ifdef WIN32
static void Win32SpecificHelper(void)
{
    // ...
}
#endif
```

### Rule 4: Preserve Error Display Functions
The function `WBSPU_DisplayErrors` and any functions it internally calls are used for runtime error reporting. Do not remove even if they appear unused in a static analysis.

### Rule 5: Handle String-Based References Carefully
Some symbols may be referenced indirectly via string names (e.g., command dispatch tables, plugin registries). If a function name appears as a string literal in a dispatch table, the function is in use.

### Rule 6: Remove In Pairs
When removing an unused function, also remove its declaration from the corresponding header file. When removing an unused macro, remove it from the header where it is defined.

### Rule 7: Local Variable-Specific Rules

When removing unused local variables:
- Remove the variable declaration line entirely, including any initialization
- Also remove any standalone assignment statements to that variable (e.g., `uiTemp = Calculate();`)
- For comma-separated declarations where only some variables are unused, split the declaration:
  ```c
  /* BEFORE */
  unsigned int uiUsed = 0, uiUnused = 0;

  /* AFTER */
  unsigned int uiUsed = 0;
  ```
- Do NOT remove loop counters that are used in loop conditions (e.g., `for(i = 0; i < count; i++)`)
- Do NOT remove `sRetVal` return value variables — these are used for function returns
- Do NOT remove variables that are passed by address to functions (output parameters)

### Rule 8: FIXME Comment Flags for Uncertain Cases

| Flag | When to Use |
|------|-------------|
| `FIXME:UNUSED_LOCAL_VAR` | Local variable declared but never referenced in function body |
| `FIXME:UNUSED_STATIC_FUNC` | Static function with no callers found — safe to remove after manual review |
| `FIXME:UNUSED_PUBLIC_FUNC` | Public function with no internal callers — verify external reference before removal |
| `FIXME:UNUSED_STATIC_VAR` | Static variable never referenced after declaration |
| `FIXME:UNUSED_MACRO` | Macro defined but never used across codebase |
| `FIXME:UNUSED_ENUM_VALUE` | Individual enum value never referenced |
| `FIXME:UNUSED_TYPEDEF` | Typedef/struct type with no variables of this type |
| `FIXME:UNUSED_INCLUDE` | Include directive with no symbols used from it |
| `FIXME:UNUSED_GLOBAL` | Global variable with no external references |

---

## Two-Pass Review Workflow (MANDATORY)

### Pass 1: Identification Phase
1. Read each `.c` file completely — catalog all function definitions, local variables within each function, static variables, and includes
2. Read each `.h` file completely — catalog all macro definitions, typedefs, enum values, and function declarations
3. For each symbol, perform a codebase-wide grep to find all references
4. Classify each symbol as: **USED**, **UNUSED**, or **UNCERTAIN**
5. Do NOT make any edits during this pass — only build the inventory

### Pass 2: Removal Phase
After completing the full inventory:
1. For symbols classified as **UNUSED**:
   - Remove the code (entire function, local variable declaration, static variable, macro, enum value, typedef, include)
   - Update corresponding header files (remove declarations of removed functions)
2. For symbols classified as **UNCERTAIN**:
   - Add the appropriate FIXME comment flag
   - Do NOT remove the code
3. After all removals, re-grep each removed symbol name to confirm zero references remain
4. Verify no compilation errors would result (check that remaining code doesn't depend on removed symbols)
5. Re-scan once more to look for any newly-exposed unused code (e.g., removing a function may expose its helper functions as also unused)

### Final Summary Report
At the end of both passes, provide a summary listing:
- Total number of files reviewed
- Total number of unused local variables removed
- Total number of unused functions removed
- Total number of unused static variables removed
- Total number of unused macros removed
- Total number of unused enum values removed
- Total number of unused typedefs removed
- Total number of unused includes removed
- Total number of FIXME flags added (with reason)
- Total number of symbols already in use (no action needed)
- Any files where changes could not be completed

---

## Verification After Changes

After removing unused code, verify:
1. No remaining references to any removed symbol (grep each removed name)
2. No broken include chains (removed headers should not be transitively required)
3. No orphaned declarations (header file declarations without corresponding definitions)
4. No removal of symbols referenced by pointer, macro expansion, or string dispatch
5. The code compiles without errors or new warnings
6. Only unused code was removed — no logic changes to used code

---

*This document is part of the DP-ECM firmware code quality framework.*
