#include <table_printer/table_printer.hpp>
#include <iostream>

int main()
{
  table_printer::Table table;

  table.add_row({"Alice", "Backend"});
  table.add_row({"Bob", "Frontend"});
  table.add_row({"Eve", "Security"});

  table.print(std::cout);

  return 0;
}
