#include <table_printer/table_printer.hpp>
#include <iostream>

int main()
{
  table_printer::Table table;

  table.set_header({"Name", "Language", "Stars"});

  table.add_row({"Vix", "C++", "⭐⭐⭐⭐⭐"});
  table.add_row({"TinyLib", "C++", "⭐⭐⭐"});
  table.add_row({"ToolX", "Rust", "⭐⭐⭐⭐"});

  table.print(std::cout);

  return 0;
}
