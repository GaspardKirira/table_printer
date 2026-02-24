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

  return 0;
}
