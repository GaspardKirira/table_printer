# table_printer

Lightweight ASCII table printer for modern C++ console applications.

`table_printer` provides a minimal API to render aligned and formatted
tables in terminal output. It is designed for CLI tools, logging
systems, benchmarks, and structured console displays.

Header-only. Zero external dependencies.

## Download

https://vixcpp.com/registry/pkg/gaspardkirira/table_printer

## Why table_printer?

Unlike heavy formatting frameworks, this library:

-   Automatically computes column widths
-   Supports optional header rows
-   Produces deterministic ASCII output
-   Is fully header-only
-   Has no external dependencies
-   Works with any `std::ostream`

Perfect for:

-   CLI applications
-   Benchmark result display
-   Logging structured output
-   Registry and tool output formatting
-   Dev tools and diagnostics

## Installation

### Using Vix Registry

``` bash
vix add gaspardkirira/table_printer
vix deps
```

### Manual

Clone the repository:

``` bash
git clone https://github.com/GaspardKirira/table_printer.git
```

Add the `include/` directory to your project.

## Quick Example

``` cpp
#include <table_printer/table_printer.hpp>
#include <iostream>

int main()
{
  table_printer::Table table;

  table.set_header({"Name", "Language", "Stars"});

  table.add_row({"Vix", "C++", "5"});
  table.add_row({"tiny_template", "C++", "4"});
  table.add_row({"micro_router", "C++", "4"});

  table.print(std::cout);
}
```

### Output

    +--------------+----------+-------+
    | Name         | Language | Stars |
    +--------------+----------+-------+
    | Vix          | C++      | 5     |
    | tiny_template| C++      | 4     |
    | micro_router | C++      | 4     |
    +--------------+----------+-------+

## Without Header

``` cpp
#include <table_printer/table_printer.hpp>
#include <iostream>

int main()
{
  table_printer::Table table;

  table.add_row({"Alice", "Backend"});
  table.add_row({"Bob", "Frontend"});
  table.add_row({"Eve", "Security"});

  table.print(std::cout);
}
```

## Features

-   Header-only
-   C++17 compatible
-   Automatic column width detection
-   Deterministic formatting
-   Supports variable column counts
-   Stream-based printing (`std::ostream`)
-   No global state
-   Zero dependencies

## API Overview

``` cpp
table_printer::Table table;

table.set_header({"Col1", "Col2"});
table.add_row({"Value1", "Value2"});

table.print(std::cout);
```

## Design Philosophy

`table_printer` focuses on:

-   Simplicity over complexity
-   Predictable formatting
-   Small surface API
-   CLI-oriented usage
-   No hidden allocations beyond row storage

It is intentionally minimal and does not aim to replace full formatting
frameworks.

## Tests

Run:

``` bash
vix build
vix tests
```

## License

MIT License
Copyright (c) Gaspard Kirira

