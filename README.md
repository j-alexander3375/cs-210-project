# Airgead Banking — Investment Growth Calculator

A C++ console app that answers a simple but powerful question: *how much does consistency actually matter?* You put in an initial investment, a monthly deposit amount, an annual interest rate, and a number of years — and it shows you two tables side by side. One assumes you never add another dollar. The other assumes you contribute every month. The gap between those two projections is the whole point.

---

## What it does

- Collects four inputs: initial investment, monthly deposit, annual interest rate, and number of years
- Validates each input and rejects negatives or zero-year terms before any math runs
- Computes monthly compound interest for both scenarios across every year
- Prints formatted year-end balance and interest tables for each scenario
- Lets you run it again with different numbers without restarting

---

## Building and running

```bash
make
./app
```

To clean up compiled objects and the binary:

```bash
make clean
```

Requires g++ with C++17 support.

---

## Project reflection

### What problem this solves

Most people understand that investing early is good. Fewer people have an intuitive feel for *how much* a regular monthly deposit changes the outcome over time. This calculator makes that concrete — you can plug in real numbers and watch the "with deposits" column pull away from the "without" column year after year.

### What went well

The thing I'm most satisfied with is the formatting. Getting currency strings to right-align correctly — including the `$` prefix — is one of those problems that looks trivial until you try it. `setw` pads by total field width, but if you pass a raw `double`, the `$` sign ends up outside the padded region. The fix is to build the full `"$1234.56"` string in an `ostringstream` first, then apply `setw` to the whole string. It's a small thing, but it's the kind of detail that separates output that looks professional from output that looks like a homework assignment.

Beyond that, keeping `main.cpp` at 22 lines by pushing all logic and state into `Account` felt like the right call. The class owns its data, the display functions know how to present it, and `main` just orchestrates the flow.

### Where it could be better

The biggest gap is input robustness. Right now, if you type a letter where a number is expected, `cin` enters a fail state and the program silently uses 0 — which produces wrong output without any error message. The fix is to check `cin.fail()`, clear the stream, and loop until valid input is received.

A few other things worth revisiting:

- The getters return `double&` — mutable references to private members. That means any caller can modify internal state without going through a setter, which defeats the purpose of having setters. They should return `const double&` or just `double`.
- Several helper methods (`rateToPercent`, `calcMonthlyInt`, etc.) are `public` but are only ever called internally. Making them `private` would shrink the public interface and make the class easier to reason about.
- There are member fields for `m_monthlyInterest` and `m_yearlyInterest` that get set in the helper methods, but the display functions recalculate those values locally anyway. Two sources of truth for the same number is a quiet bug waiting to happen.

### What was hardest

The currency alignment issue described above was the most frustrating to debug. The numbers looked right in isolation but the columns wouldn't line up. The breakthrough was realizing `setw` operates on whatever object you hand it — if you hand it a pre-built string that includes the `$`, the padding accounts for the full string width. Once that clicked, the rest of the formatting fell into place.

For future projects, the resources I'll keep leaning on: cppreference.com for standard library behavior (especially `<iomanip>` and `<sstream>`), and a habit of writing pseudocode first and checking the implementation against it line by line before considering anything done.

### Skills that carry forward

The OOP pattern here — header with `#ifndef` guards, `.cpp` with implementations, clean separation of concerns — is the same structure you'll use in every non-trivial C++ project. The Makefile with pattern rules (`%.o: %.cpp`) is directly portable; just swap out `SRCS`. And the pseudocode-to-implementation workflow is language-agnostic: write what the program should do in plain English, then translate it, then verify the translation. That process works in Python, Java, or anything else.

### Readability and maintainability choices

- `m_` prefix on member variables and `t_` prefix on parameters make it immediately obvious in any setter what's coming in and what's being stored
- Column widths for the report tables are defined once per function — adjusting the layout means changing one `setw` value, not hunting through several formatted lines
- `psuedo.txt` documents the intended algorithm separately from the code, so you can always check whether the implementation matches the original intent
- `make` means anyone can build this without knowing the compiler flags
