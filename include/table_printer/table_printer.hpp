/**
 * @file table_printer.hpp
 * @brief Lightweight pretty table printer for console applications.
 *
 * @author Gaspard Kirira
 *
 * @copyright
 * Copyright (c) 2026 Gaspard Kirira
 * Distributed under the MIT License. See LICENSE file for details.
 *
 * @details
 * `table_printer` is a minimal header-only library for rendering
 * aligned ASCII tables to standard output streams.
 *
 * Features:
 *  - Automatic column width detection
 *  - Optional header row
 *  - Deterministic formatting
 *  - Zero external dependencies
 *
 * Designed for CLI tools, logging output, benchmarks and registry display.
 */

#pragma once

#include <string>
#include <vector>
#include <ostream>
#include <iomanip>
#include <algorithm>

namespace table_printer
{

  /**
   * @class Table
   * @brief Represents an ASCII table that can be printed to an output stream.
   *
   * The Table class allows setting a header row and adding multiple data rows.
   * Column widths are automatically computed to ensure proper alignment.
   *
   * Example:
   * @code
   * table_printer::Table table;
   * table.set_header({"Name", "Language"});
   * table.add_row({"Vix", "C++"});
   * table.print(std::cout);
   * @endcode
   */
  class Table
  {
  public:
    /**
     * @brief Represents a row inside the table.
     */
    using Row = std::vector<std::string>;

    /**
     * @brief Sets the header row of the table.
     *
     * If set, the header will be printed before the data rows
     * and separated by a horizontal border.
     *
     * @param header Vector of strings representing column names.
     */
    void set_header(const Row &header)
    {
      header_ = header;
    }

    /**
     * @brief Adds a data row to the table.
     *
     * The row may contain fewer columns than the header.
     * Missing columns will be printed as empty cells.
     *
     * @param row Vector of strings representing the row values.
     */
    void add_row(const Row &row)
    {
      rows_.push_back(row);
    }

    /**
     * @brief Prints the table to the specified output stream.
     *
     * Automatically computes column widths and renders
     * borders and aligned content.
     *
     * @param os Output stream (e.g., std::cout).
     */
    void print(std::ostream &os) const
    {
      const auto widths = compute_widths();

      print_separator(os, widths);

      if (!header_.empty())
      {
        print_row(os, header_, widths);
        print_separator(os, widths);
      }

      for (const auto &row : rows_)
      {
        print_row(os, row, widths);
      }

      print_separator(os, widths);
    }

  private:
    Row header_;
    std::vector<Row> rows_;

    /**
     * @brief Computes maximum width for each column.
     *
     * @return Vector containing width for each column.
     */
    std::vector<std::size_t> compute_widths() const
    {
      std::size_t cols = header_.size();
      for (const auto &r : rows_)
        cols = std::max(cols, r.size());

      std::vector<std::size_t> widths(cols, 0);

      auto update = [&](const Row &r)
      {
        for (std::size_t i = 0; i < r.size(); ++i)
        {
          widths[i] = std::max(widths[i], r[i].size());
        }
      };

      update(header_);
      for (const auto &r : rows_)
        update(r);

      return widths;
    }

    /**
     * @brief Prints a horizontal separator line.
     */
    static void print_separator(std::ostream &os,
                                const std::vector<std::size_t> &widths)
    {
      os << "+";
      for (auto w : widths)
      {
        os << std::string(w + 2, '-') << "+";
      }
      os << "\n";
    }

    /**
     * @brief Prints a single row aligned to computed widths.
     */
    static void print_row(std::ostream &os,
                          const Row &row,
                          const std::vector<std::size_t> &widths)
    {
      os << "|";
      for (std::size_t i = 0; i < widths.size(); ++i)
      {
        std::string cell = (i < row.size()) ? row[i] : "";
        os << " "
           << std::left
           << std::setw(static_cast<int>(widths[i]))
           << cell
           << " |";
      }
      os << "\n";
    }
  };

} // namespace table_printer
