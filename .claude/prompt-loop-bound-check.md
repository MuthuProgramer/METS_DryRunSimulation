# Code Review Prompt: Loop Bound Check

## Critical: Pre-Implementation Checklist (MANDATORY)

Before implementing any changes described in this document, you MUST complete the following steps:

1. **Complete Loop Scan** — Scan the ENTIRE source file from beginning to end, identifying ALL loop constructs
2. **Create Complete Loop Inventory** — Document every loop with file name, line number, function name, loop type, exit condition, and status
3. **Verify with Regex** — Use regex searches (`for\s*\(`, `while\s*\(`, `do\s*{`) to cross-reference with manual scan
4. **Implementation Verification** — After adding validations, cross-verify each function against the inventory and perform a final scan

**Failure to complete this checklist may result in missed operations that need updates.**

---

## Overview

This document defines the standard for verifying loop bound checks in the DP-ECM firmware codebase. The purpose is to ensure all loops have proper exit conditions to prevent infinite loops and unbounded iteration.

**Key Principle:** Do NOT add artificial iteration limits. Verify that existing loop exit conditions are valid and guaranteed to terminate.

---

## Common Loop Bound Issues

### Issue 1: Unbounded While Loop Without Exit Condition

```c
// BAD - While loop without guaranteed exit condition
short ProcessData(unsigned char *in_pData, unsigned int in_ulLength)
{
    unsigned int ulIndex = 0;

    while(in_pData[ulIndex] != 0)  // What if there's no null terminator?
    {
        ProcessValue(in_pData[ulIndex]);
        ulIndex++;
    }

    return NBRPE_SUCCESS;
}

// GOOD - While loop with length-based exit condition
short ProcessData(unsigned char *in_pData, unsigned int in_ulLength)
{
    unsigned int ulIndex = 0;

    /* Length-based exit condition ensures loop terminates */
    while((ulIndex < in_ulLength) && (in_pData[ulIndex] != 0))
    {
        ProcessValue(in_pData[ulIndex]);
        ulIndex++;
    }

    return NBRPE_SUCCESS;
}
```

### Issue 2: User-Controlled Loop Bound Without Validation

```c
// BAD - User-controlled iteration count not validated
short ProcessUserRequest(unsigned int in_ulIterations)
{
    unsigned int ulLoop = 0;

    for(ulLoop = 0; ulLoop < in_ulIterations; ulLoop++)
    {
        ProcessIteration(ulLoop);  // CRASH or timeout if in_ulIterations is huge!
    }

    return NBRPE_SUCCESS;
}

// GOOD - Verify loop bound is from trusted source
short ProcessUserRequest(unsigned int in_ulIterations)
{
    unsigned int ulLoop = 0;
    unsigned int ulMaxIterations = 10000;  // Domain-specific maximum

    /* Verify iteration count is within expected bounds */
    if(in_ulIterations > ulMaxIterations)
    {
        printf("ERROR \t: Invalid iteration count in function %s \r\n", __func__);
        return DP_HFRPE_VALIDATION_ERROR;
    }

    for(ulLoop = 0; ulLoop < in_ulIterations; ulLoop++)
    {
        ProcessIteration(ulLoop);  // Safe - bound validated
    }

    return NBRPE_SUCCESS;
}
```

### Issue 3: Division-Based Loop Bound Without Zero-Check

```c
// BAD - Division in loop bound without zero check
short ProcessWithDivision(unsigned int in_ulTotal, unsigned int in_ulBatchSize)
{
    unsigned int ulLoop = 0;
    unsigned int ulBatches = in_ulTotal / in_ulBatchSize;  // DIVIDE BY ZERO!

    for(ulLoop = 0; ulLoop < ulBatches; ulLoop++)
    {
        ProcessBatch(ulLoop);
    }

    return NBRPE_SUCCESS;
}

// GOOD - Division validated for zero divisor
short ProcessWithDivision(unsigned int in_ulTotal, unsigned int in_ulBatchSize)
{
    short sRetVal = NBRPE_SUCCESS;
    unsigned int ulLoop = 0;
    unsigned int ulBatches = 0;

    /* Validate divisor before division */
    if(in_ulBatchSize == 0)
    {
        printf("ERROR \t: Division by zero in function %s \r\n", __func__);
        return DP_HFRPE_VALIDATION_ERROR;
    }

    ulBatches = in_ulTotal / in_ulBatchSize;

    for(ulLoop = 0; ulLoop < ulBatches; ulLoop++)
    {
        ProcessBatch(ulLoop);  // Safe - divisor validated
    }

    return sRetVal;
}
```

### Issue 4: Nested Loops Without Complexity Awareness

```c
// BAD - Nested loops without bounds awareness
short ProcessMatrix(int in_arrMatrix[][100], unsigned int in_ulRows, unsigned int in_ulCols)
{
    unsigned int ulRow = 0;
    unsigned int ulCol = 0;

    for(ulRow = 0; ulRow < in_ulRows; ulRow++)
    {
        for(ulCol = 0; ulCol < in_ulCols; ulCol++)
        {
            ProcessElement(in_arrMatrix[ulRow][ulCol]);  // O(n²) complexity!
        }
    }

    return NBRPE_SUCCESS;
}

// GOOD - Nested loop bounds are known and bounded
short ProcessMatrix(int in_arrMatrix[][100], unsigned int in_ulRows, unsigned int in_ulCols)
{
    short sRetVal = NBRPE_SUCCESS;
    unsigned int ulRow = 0;
    unsigned int ulCol = 0;
    unsigned int ulMaxRows = 100;  // Domain-specific maximum
    unsigned int ulMaxCols = 100;  // Domain-specific maximum

    /* Verify dimensions are within expected bounds */
    if((in_ulRows > ulMaxRows) || (in_ulCols > ulMaxCols))
    {
        printf("ERROR \t: Invalid matrix dimensions in function %s \r\n", __func__);
        return DP_HFRPE_VALIDATION_ERROR;
    }

    for(ulRow = 0; ulRow < in_ulRows; ulRow++)
    {
        for(ulCol = 0; ulCol < in_ulCols; ulCol++)
        {
            ProcessElement(in_arrMatrix[ulRow][ulCol]);  // Safe - bounds known
        }
    }

    return sRetVal;
}
```

### Issue 5: Loop Counter Modified Within Loop Body

```c
// BAD - Loop counter modified without ensuring termination
short ProcessWithCounterModify(unsigned int in_ulCount)
{
    unsigned int ulLoop = 0;

    for(ulLoop = 0; ulLoop < in_ulCount; ulLoop++)
    {
        ProcessValue(ulLoop);
        ulLoop = ulLoop * 2;  // Counter modified - unpredictable behavior!
    }

    return NBRPE_SUCCESS;
}

// GOOD - Counter modification is intentional and bounded
short ProcessWithCounterModify(unsigned int in_ulCount)
{
    short sRetVal = NBRPE_SUCCESS;
    unsigned int ulLoop = 0;
    unsigned int ulMaxIterations = 10000;  // Safety limit
    unsigned int ulSafetyCounter = 0;

    for(ulLoop = 0; ulLoop < in_ulCount; ulLoop++)
    {
        ulSafetyCounter++;

        if(ulSafetyCounter >= ulMaxIterations)
        {
            printf("ERROR \t: Loop bound violation in function %s \r\n", __func__);
            return DP_HFRPE_VALIDATION_ERROR;
        }

        ProcessValue(ulLoop);
        // Counter modification is intentional
        // Loop still terminates because ulLoop increases
        ulLoop = ulLoop * 2;
    }

    return sRetVal;
}
```

### Issue 6: Do-While Loop Without Clear Exit Condition

```c
// BAD - Do-while loop without clear exit mechanism
short WaitForData(unsigned char *in_pStatus)
{
    unsigned int ulLoop = 0;

    do
    {
        ulLoop++;
        // No timeout - could hang forever!
    } while((*in_pStatus & DATA_READY_MASK) == 0);

    return NBRPE_SUCCESS;
}

// GOOD - Do-while loop with timeout mechanism
short WaitForData(unsigned char *in_pStatus)
{
    short sRetVal = NBRPE_SUCCESS;
    unsigned int ulLoop = 0;
    unsigned int ulMaxLoops = 1000000;  // Timeout limit

    do
    {
        ulLoop++;
        if(ulLoop > ulMaxLoops)
        {
            printf("ERROR \t: Timeout in function %s \r\n", __func__);
            return DP_HFRPE_VALIDATION_ERROR;
        }
    } while((*in_pStatus & DATA_READY_MASK) == 0);

    return sRetVal;
}
```

### Issue 7: Thread While(1) Loop Without Exit Condition

```c
// BAD - Thread while(1) without any exit mechanism
void ThreadMain(void)
{
    while(1)
    {
        ProcessRequest();  // What if we need to exit?
    }
}

// GOOD - Thread while(1) with documented exit condition
void ThreadMain(void)
{
    while(1)
    {
        ProcessRequest();

        /* Documented exit condition */
        if(g_bThreadExitFlag == 1)
        {
            CleanupResources();
            break;
        }
    }
}
```

### Issue 8: For Loop with Non-Monotonic Counter

```c
// BAD - For loop where counter can reset to 0 (potential infinite loop)
short ProcessWithDecreasingCounter(int in_arrData[], unsigned int in_ulCount)
{
    unsigned int ulLoop = 0;

    for(ulLoop = 0; ulLoop < in_ulCount; ulLoop++)
    {
        if(in_arrData[ulLoop] < 0)
        {
            ulLoop = 0;  // Counter reset - potential infinite loop!
        }
        ProcessValue(in_arrData[ulLoop]);
    }

    return NBRPE_SUCCESS;
}

// GOOD - For loop with intentional counter reset and safety counter
short ProcessWithDecreasingCounter(int in_arrData[], unsigned int in_ulCount)
{
    short sRetVal = NBRPE_SUCCESS;
    unsigned int ulLoop = 0;
    unsigned int ulSafetyCounter = 0;
    unsigned int ulMaxIterations = 10000;  // Safety limit

    for(ulLoop = 0; ulLoop < in_ulCount; ulLoop++)
    {
        ulSafetyCounter++;

        if(ulSafetyCounter >= ulMaxIterations)
        {
            printf("ERROR \t: Loop bound violation in function %s \r\n", __func__);
            return DP_HFRPE_VALIDATION_ERROR;
        }

        if(in_arrData[ulLoop] < 0)
        {
            ulLoop = 0;  // Counter reset - tracked by safety counter
        }
        ProcessValue(in_arrData[ulLoop]);
    }

    return sRetVal;
}
```

### Issue 9: For Loop with Wrong Comparison Operator

```c
// BAD - For loop with wrong comparison operator (> instead of <)
short ProcessData(unsigned char *in_pData, unsigned int in_ulLength)
{
    unsigned int ulDataCnt = 0;
    unsigned long ulChecksum = 0;

    for(ulDataCnt = 0; ulDataCnt > in_ulLength; ulDataCnt++)  // BUG: Should be <
    {
        ulChecksum ^= in_pData[ulDataCnt];  // Loop NEVER executes!
    }

    return NBRPE_SUCCESS;
}

// GOOD - For loop with correct comparison operator
short ProcessData(unsigned char *in_pData, unsigned int in_ulLength)
{
    unsigned int ulDataCnt = 0;
    unsigned long ulChecksum = 0;

    for(ulDataCnt = 0; ulDataCnt < in_ulLength; ulDataCnt++)  // CORRECT: < operator
    {
        ulChecksum ^= in_pData[ulDataCnt];  // Loop executes correctly
    }

    return NBRPE_SUCCESS;
}
```

### Issue 10: For Loop with Non-Zero Initialization Value

```c
// BAD - For loop with non-zero initialization value skips iterations
short ProcessChannels(unsigned char ucMaxChannel)
{
    unsigned char ucLoop = 0;

    for(ucLoop = 100; ucLoop < ucMaxChannel; ucLoop++)  // BUG: Starts at 100, skips channels 0-99!
    {
        ProcessChannel(ucLoop);  // Channels 0-99 are never processed!
    }

    return NBRPE_SUCCESS;
}

// GOOD - For loop with zero initialization value
short ProcessChannels(unsigned char ucMaxChannel)
{
    unsigned char ucLoop = 0;

    for(ucLoop = 0; ucLoop < ucMaxChannel; ucLoop++)  // CORRECT: Starts at 0
    {
        ProcessChannel(ucLoop);  // All channels from 0 to ucMaxChannel-1 are processed
    }

    return NBRPE_SUCCESS;
}
```

### Issue 11: For Loop with Infinite Iterations (Wrong Increment)

```c
// BAD - For loop with decrement operator but less-than condition (INFINITE LOOP)
short ProcessData(unsigned int in_ulCount)
{
    unsigned int ulLoop = 0;

    for(ulLoop = 0; ulLoop < in_ulCount; ulLoop--)  // BUG: ulLoop decreases, never reaches bound!
    {
        ProcessData(ulLoop);  // INFINITE LOOP - ulLoop goes 0, 255, 254, 253...
    }

    return NBRPE_SUCCESS;
}

// GOOD - For loop with matching increment operator
short ProcessData(unsigned int in_ulCount)
{
    unsigned int ulLoop = 0;

    for(ulLoop = 0; ulLoop < in_ulCount; ulLoop++)  // CORRECT: ulLoop increases toward bound
    {
        ProcessData(ulLoop);  // Loop terminates when ulLoop >= in_ulCount
    }

    return NBRPE_SUCCESS;
}

// GOOD - For loop with decrement operator and greater-than condition (valid pattern)
short ProcessDataReverse(unsigned int in_arrData[], unsigned int in_ulCount)
{
    int iLoop = 0;

    for(iLoop = (int)in_ulCount - 1; iLoop >= 0; iLoop--)  // CORRECT: Decrement with >= 0
    {
        ProcessData(in_arrData[iLoop]);  // Loop terminates when iLoop < 0
    }

    return NBRPE_SUCCESS;
}
```

### Issue 12: Operator Confusion in Loop Condition (`!=` vs `=`)

```c
// BAD - Wrong operator in loop condition (assignment instead of comparison)
short ReadDataFromFile(unsigned char *in_pBuffer, unsigned int in_ulMaxBytes)
{
    unsigned int ulReadCount = 0;

    // BUG: Using assignment (=) instead of comparison (!=)
    // This assigns in_ulMaxBytes to ulReadCount and evaluates the result
    while((ulReadCount = in_ulMaxBytes) != 0)  // Should be: while(ulReadCount != in_ulMaxBytes)
    {
        if(ulReadCount >= in_ulMaxBytes) break;  // Safety check
        ProcessData(in_pBuffer[ulReadCount]);
        ulReadCount++;
    }

    return NBRPE_SUCCESS;
}

// GOOD - Correct comparison operator in loop condition
short ReadDataFromFile(unsigned char *in_pBuffer, unsigned int in_ulMaxBytes)
{
    unsigned int ulReadCount = 0;

    /* CORRECT: Using comparison (!=) operator */
    while(ulReadCount != in_ulMaxBytes)
    {
        ProcessData(in_pBuffer[ulReadCount]);
        ulReadCount++;
    }

    return NBRPE_SUCCESS;
}
```

**Why the bug was missed earlier:**

1. **Visual similarity between `!=` and `=` operators** — The `!=` and `=` operators look similar, especially in smaller fonts or during quick code reviews. The `!` character can be easily overlooked when scanning code.

2. **Code inside `#ifdef WIN32` block** — Platform-specific code blocks (like `#ifdef WIN32`) are often less scrutinized when the target platform is Linux.

3. **Variable pre-initialization** — When a variable is pre-initialized earlier in the function, reviewers may assume the initialization is correct and not notice that the loop condition actually reassigns the variable instead of comparing it.

---

## Validation Patterns

### Standard For Loop Pattern

```c
short FunctionWithForLoop(unsigned int in_ulCount)
{
    unsigned int ulLoop = 0;

    /* For loop with known bound */
    for(ulLoop = 0; ulLoop < in_ulCount; ulLoop++)
    {
        ProcessElement(in_arrData[ulLoop]);
    }

    return NBRPE_SUCCESS;
}
```

### Standard While Loop Pattern

```c
short FunctionWithWhileLoop(unsigned char *in_pData, unsigned int in_ulLength)
{
    unsigned int ulIndex = 0;

    /* Length-based exit condition ensures termination */
    while((ulIndex < in_ulLength) && (in_pData[ulIndex] != 0))
    {
        ProcessValue(in_pData[ulIndex]);
        ulIndex++;
    }

    return NBRPE_SUCCESS;
}
```

### Thread While(1) Pattern (ALLOWED with Exit Condition)

```c
void ThreadMainFunction(void)
{
    while(1)
    {
        /* Thread main work */
        ProcessThreadWork();

        /* Documented exit condition - REQUIRED for while(1) */
        if(g_bThreadExitFlag == 1)
        {
            CleanupThreadResources();
            break;
        }

        /* Optional: watchdog or timeout check */
        if(g_ulThreadWatchdog > WATCHDOG_MAX)
        {
            printf("ERROR \t: Thread watchdog timeout in function %s \r\n", __func__);
            ResetThreadState();
            g_ulThreadWatchdog = 0;
        }
    }
}
```

### Do-While Loop Pattern with Timeout

```c
short FunctionWithDoWhile(unsigned char *in_pStatus)
{
    short sRetVal = NBRPE_SUCCESS;
    unsigned int ulCounter = 0;
    unsigned int ulMaxIterations = 100000;  /* Timeout limit */

    /* Safety counter in do-while loop for timeout */
    do
    {
        ulCounter++;

        if(ulCounter > ulMaxIterations)
        {
            printf("ERROR \t: Timeout in function %s \r\n", __func__);
            return DP_HFRPE_VALIDATION_ERROR;
        }
    } while((*in_pStatus & STATUS_MASK) == 0);

    return sRetVal;
}
```

### Nested Loop Pattern

```c
short FunctionWithNestedLoops(unsigned int in_ulRows, unsigned int in_ulCols)
{
    short sRetVal = NBRPE_SUCCESS;
    unsigned int ulRow = 0;
    unsigned int ulCol = 0;
    unsigned int ulMaxRows = 100;  /* Domain-specific maximum */
    unsigned int ulMaxCols = 100;  /* Domain-specific maximum */

    /* Verify dimensions are within expected bounds */
    if((in_ulRows > ulMaxRows) || (in_ulCols > ulMaxCols))
    {
        printf("ERROR \t: Invalid dimensions in function %s \r\n", __func__);
        return DP_HFRPE_VALIDATION_ERROR;
    }

    for(ulRow = 0; ulRow < in_ulRows; ulRow++)
    {
        for(ulCol = 0; ulCol < in_ulCols; ulCol++)
        {
            ProcessElement(in_arrMatrix[ulRow][ulCol]);  /* Safe - bounds known */
        }
    }

    return sRetVal;
}
```

---

## Key Rules

### Rule 1: DO NOT Add Artificial Iteration Limits
Do NOT add artificial `ulMaxIterations` or similar iteration limit variables to loops. The existing loop exit conditions are sufficient.

### Rule 2: Verify Existing Exit Criteria
Only verify that proper exit criteria already exist in the code:
- For loops: `for(i = 0; i < count; i++)` — exit condition is `i < count`
- While loops: `while(condition)` — must have guaranteed exit condition
- Do-while loops: `do { ... } while(condition)` — must have guaranteed exit condition

### Rule 3: Thread Functions Exempt
Thread functions with `while(1)` or `while(INFINITE)` are EXEMPT if they have documented exit conditions (`break`/`return` statements).

### Rule 4: For Loop Validation
Verify iteration count is bounded by existing logic in the code (e.g., array sizes, structure members, or domain-specific constants already defined in the codebase). Do NOT introduce new validation checks.

### Rule 5: For Loop Increment/Decrement Operator Verification
ALL three parts of a for loop MUST be examined during code review:
- **Initialization:** Verify counter starts at correct value (typically 0)
- **Exit Condition:** Verify the termination condition is properly bounded
- **Increment/Decrement Operator:** Verify the operator matches the exit condition logic:
  - If exit condition is `counter < bound`, increment operator MUST be `counter++` or `counter += n`
  - If exit condition is `counter > bound`, decrement operator MUST be `counter--` or `counter -= n`
  - **CRITICAL:** A loop with `counter < bound` exit condition AND `counter--` decrement will cause an INFINITE LOOP

### Rule 6: While Loop Exit Condition
While loops MUST have guaranteed exit conditions:
- Length-based: `while(ulIndex < in_ulLength)`
- Combined: `while((ulIndex < in_ulLength) && (in_pData[ulIndex] != 0))`

### Rule 7: Thread While(1) Exception
`while(1)` loops are ALLOWED for:
- Thread main loops
- Task execution loops
- Event processing loops
- **BUT** must have documented exit conditions (`break`/`return` statements)

### Rule 8: Do-While Timeout
Do-while loops that wait for external conditions SHOULD include a timeout mechanism.

### Rule 9: Nested Loop Complexity
Verify total iterations (rows * cols) are within expected bounds.

### Rule 10: Counter Modification Tracking
When loop counter is modified within loop body, ensure termination is still guaranteed.

### Rule 11: Division-Based Bounds
Validate divisor is non-zero before loop bound calculation.

### Rule 12: User-Controlled Bounds
All user-controlled or external input loop bounds MUST be validated against domain-specific maximums.

### Rule 13: Preserve Existing Code
Do NOT modify loop conditions by adding artificial bounds. The existing code is correct.

### Rule 14: C89 Compliance — Variable Declarations
All variable declarations MUST be at the beginning of the function scope (immediately after the opening brace `{`).

### Rule 15: C89 Compliance — Parentheses for Multiple Conditions
Use explicit parentheses around each condition in logical AND/OR statements:
```c
if((ulIndex < in_ulLength) && (in_pData[ulIndex] != 0))
```

### Rule 16: Preserve Existing Logic
Do not remove existing loop exit conditions; add safety checks as needed.

### Rule 17: Don't Add Extra Comments
Do not add compliance/validation comments above loops. The code should remain clean.

### Rule 18: Don't Delete Existing Comments
Do not delete existing comments other than loop bound error comments.

### Rule 19: Macros/Inline Functions
Do NOT modify code. Add comment `FIXME:LOOP_BOUND_MACROS` **above** the function/macro definition.

### Rule 20: Callback Functions
If found, add comment `FIXME:LOOP_BOUND_CALLBACK` **above** the function definition.

### Rule 21: Watchdog for Thread Loops
Thread `while(1)` loops should include watchdog or timeout mechanisms for robustness.

### Rule 22: For Loop Initialization Value
For loops iterating over arrays, channels, or sequential data MUST start with initialization value of 0 (unless there is a documented reason for a different starting value). Non-zero initialization values cause skipped iterations and must be reviewed for correctness.

### Rule 23: For Loop No-Pass Iteration Check
Verify that the initialization value is less than (or equal to, for `<=` conditions) the loop bound. If initialization value exceeds the bound, the loop will **never execute** (no pass iterations).

### Rule 24: For Loop Increment Operator Check
Verify that for loop initialization uses assignment operator (`=`) NOT comparison operator (`==`):
- `for(i = 0; i < count; i++)` — CORRECT: Uses assignment operator
- `for(i == 0; i < count; i++)` — INCORRECT: Uses comparison operator, variable never initialized

### Rule 25: For Loop Infinite Iteration Check
Verify that the increment/decrement operator matches the exit condition:
- `for(i = 0; i < count; i++)` — CORRECT: Increment with less-than
- `for(i = 0; i < count; i--)` — INCORRECT: Decrement with less-than causes infinite loop
- `for(i = count-1; i >= 0; i--)` — CORRECT: Decrement with greater-than-or-equal (for reverse iteration)

### Rule 26: Operator Confusion Check (`!=` vs `=`)
Verify that comparison operators (`!=`, `==`) are NOT confused with assignment operators (`=`) in loop conditions:
- **Visual Similarity Risk:** The `!=` and `=` operators look similar; the `!` character can be easily overlooked
- **Platform-Specific Code Risk:** Code inside `#ifdef WIN32` blocks is often less scrutinized for Linux-targeted code
- **Pre-initialization Risk:** When a variable is pre-initialized earlier in the function, reviewers may miss that the loop condition reassigns instead of compares
- **Example Bug Pattern:** `while((ulReadCount = in_ulLength) != 0)` should be `while(ulReadCount != in_ulLength)`

---

## FIXME Comment Flags

| Flag | When to Use |
|------|-------------|
| `FIXME:LOOP_BOUND_UNBOUNDED` | Loop without guaranteed exit condition |
| `FIXME:LOOP_BOUND_MACROS` | Loop in macros (do not modify code) |
| `FIXME:LOOP_BOUND_CALLBACK` | Loop in callback functions (do not modify code) |
| `FIXME:LOOP_BOUND_DYNAMIC` | Loop bound depends on dynamic/runtime data that cannot be validated at compile time |

---

## Error Code Standard

All loop bound validation errors MUST return:
```c
return DP_HFRPE_VALIDATION_ERROR;
```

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

Examples:
```c
printf("ERROR \t: Invalid iteration count in function %s \r\n", __func__);
printf("ERROR \t: Division by zero in function %s \r\n", __func__);
printf("ERROR \t: Timeout in function %s \r\n", __func__);
printf("ERROR \t: Loop bound violation in function %s \r\n", __func__);
printf("ERROR \t: Invalid matrix dimensions in function %s \r\n", __func__);
```

---

## Key Rules (Summary)

### Rule 1: NULL Pointer Validation
All pointer parameters used in loops MUST be NULL-checked before loop entry (see [prompt-null-pointer-check.md](prompt-null-pointer-check.md)).

### Rule 2: Loop Bound Validation
All loops MUST have guaranteed exit conditions to prevent infinite loops.

### Rule 3: Division Safety
When a loop bound involves division, validate the divisor is non-zero before the division.

### Rule 4: Error Code
- For loop bound validation failures: return `DP_HFRPE_VALIDATION_ERROR`
- For NULL pointer violations on loop parameters: return `DP_HFRPE_NULL_PTR_ACCESS`

### Rule 5: C89 Compliance — Variable Declarations
All variable declarations MUST be at the beginning of the function scope (immediately after `{`).

### Rule 6: C89 Compliance — Parentheses for Multiple Conditions
Use explicit parentheses around each condition in logical AND/OR statements.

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
| For Loop | Loop header | Iteration count is bounded by known value |
| While Loop | Loop header | Exit condition is guaranteed to terminate |
| Do-While Loop | Loop body | Timeout mechanism for polling loops |
| While(1) Thread | Loop body | Documented exit condition (ALLOWED) |
| Nested Loops | Loop headers | Total complexity is within expected bounds |
| Counter Modify | Loop body | Termination is still guaranteed |
| Division Bound | Before loop | Divisor is non-zero |
| Increment Match | Loop header | Operator matches exit condition |
| Initialization Value | Loop header | Starts at correct value (typically 0) |
| Operator Check | Loop condition | Comparison not confused with assignment |

---

## Two-Pass Review Workflow (MANDATORY)

### Pass 1: Initial Review and Fix
1. Read the **entire file** upfront with `Read`
2. From the file content, identify all loop constructs and note their exact line numbers
3. Before applying edits, verify the exact target lines using `sed -n '<start>,<end>p' <file> | cat -A`
4. **Apply all edits for a single file in one batch** using `sed` or `awk` with line-number targeting, NOT individual Edit tool calls
5. For each loop, check ALL applicable conditions:
   - Guaranteed exit condition present?
   - Division divisor validated (if applicable)?
   - Increment/decrement operator matches exit condition?
   - Thread while(1) has documented exit condition?
6. Fix any that fail any condition — add missing validations, add FIXME flags where needed

### Pass 2: Recheck (MANDATORY)
After completing Pass 1 on a file, **immediately re-read the same file from disk** and repeat the full check:

1. Re-read the file from disk — do not rely on the previous read
2. Re-scan every loop using the same criteria
3. Verify ALL conditions are met for every loop
4. Compare the current file with the original to ensure:
   - No existing logic was accidentally modified or removed
   - Only validations were added (no logic changes)
   - Correct error codes used
5. If anything was missed during Pass 1, fix it now
6. Re-scan once more to confirm no more issues

### Final Summary Report
At the end of both passes, provide a summary listing:
- Total number of files reviewed
- Total number of loops validated/fixed
- Total number of calls with FIXME flags added (and why)
- Total number of loops already clean (no issues found)
- Any files or functions where changes could not be completed

---

*This document is part of the DP-ECM firmware security validation framework.*
