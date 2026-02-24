#include <table_printer/table_printer.hpp>
#include <iostream>
#include <vector>

int main()
{
  table_printer::Table table;

  table.set_header({"Module", "Status", "Time(ms)"});

  std::vector<std::vector<std::string>> data = {
      {"core", "ok", "12"},
      {"registry", "ok", "4"},
      {"network", "failed", "87"}};

  for (const auto &row : data)
  {
    table.add_row(row);
  }

  table.print(std::cout);

  return 0;
}
