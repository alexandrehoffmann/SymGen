#ifndef SYMGEN_MATRIX_SPAN_HPP
#define SYMGEN_MATRIX_SPAN_HPP

#include <concepts>
#include <cstddef>
#include <iterator>
#include <ranges>
#include <span>
#include <type_traits>

namespace symgen
{
// NOLINTBEGIN(cppcoreguidelines-explicit-constructor) : This class should be implicitly constructible from range or raw data.
/**
 * @brief A non-owning view over a contiguous matrix in row-major order.
 *
 * @tparam ElementT Type of the matrix elements.
 * @tparam nRows Number of rows in the matrix (can be std::dynamic_extent for dynamic size).
 * @tparam nCols Number of columns in the matrix (can be std::dynamic_extent for dynamic size).
 */
template <typename ElementT, size_t nRows = std::dynamic_extent, size_t nCols = std::dynamic_extent>
class MatrixSpan
{
public:
  using Element = ElementT;
  using Scalar = std::remove_cv_t<Element>;
  using Index = size_t;
  using RowCount = std::conditional_t<nRows == std::dynamic_extent, size_t, std::integral_constant<size_t, nRows>>;
  using ColCount = std::conditional_t<nCols == std::dynamic_extent, size_t, std::integral_constant<size_t, nCols>>;
  using RowView = std::span<Element, nCols>;
  using ColView = std::ranges::stride_view<std::span<Element, std::dynamic_extent>>;

  static constexpr size_t N_ROWS_AT_COMPILE_TIME = nRows;
  static constexpr size_t N_COLS_AT_COMPILE_TIME = nCols;

  // cppcheck-suppress unusedStructMember ; false positive
  static constexpr bool HAS_DYNAMIC_ROWS = N_ROWS_AT_COMPILE_TIME == std::dynamic_extent;
  // cppcheck-suppress unusedStructMember ; false positive
  static constexpr bool HAS_DYNAMIC_COLS = N_COLS_AT_COMPILE_TIME == std::dynamic_extent;

  /**
   * @brief Constructs a MatrixSpan from a contiguous iterator pointing to the first element.
   * @tparam It Type of the contiguous iterator.
   * @param p_first Iterator to the first element of the matrix data.
   * @param p_nCols Number of columns in the matrix (only required if the number of columns is dynamic).
   * @param p_nRows Number of rows in the matrix (only required if the number of rows is dynamic).
   * @note This constructor is only available when both the number of rows and columns are fixed at compile time.
   */
  template <std::contiguous_iterator It>
    requires(std::same_as<std::iter_value_t<It>, Scalar> and not HAS_DYNAMIC_ROWS and not HAS_DYNAMIC_COLS)
  // cppcheck-suppress noExplicitConstructor ; implicit conversion is intentional
  constexpr MatrixSpan(It p_first) noexcept
      : m_data(std::to_address(p_first))
  {
  }

  /**
   * @brief Constructs a MatrixSpan from a contiguous iterator pointing to the first element and the number of columns (for dynamic
   * columns).
   * @tparam It Type of the contiguous iterator.
   * @param p_first Iterator to the first element of the matrix data.
   * @param p_nCols Number of columns in the matrix (only required if the number of columns is dynamic).
   * @note This constructor is only available when the number of rows is fixed at compile time.
   */
  template <std::contiguous_iterator It>
    requires(std::same_as<std::iter_value_t<It>, Scalar> and not HAS_DYNAMIC_ROWS)
  constexpr MatrixSpan(It p_first, ColCount p_nCols) noexcept
      : m_data(std::to_address(p_first))
      , m_colCount(p_nCols)
  {
  }

  /**
   * @brief Constructs a MatrixSpan from a contiguous iterator pointing to the first element and the number of rows (for dynamic rows).
   * @tparam It Type of the contiguous iterator.
   * @param p_first Iterator to the first element of the matrix data.
   * @param p_nRows Number of rows in the matrix (only required if the number of rows is dynamic).
   * @note This constructor is only available when the number of columns is fixed at compile time.
   */
  template <std::contiguous_iterator It>
    requires(std::same_as<std::iter_value_t<It>, Scalar> and not HAS_DYNAMIC_COLS)
  constexpr MatrixSpan(It p_first, RowCount p_nRows) noexcept
      : m_data(std::to_address(p_first))
      , m_rowCount(p_nRows)
  {
  }

  /**
   * @brief Constructs a MatrixSpan from a contiguous iterator pointing to the first element and the number of rows and columns (for dynamic
   * rows and columns).
   * @tparam It Type of the contiguous iterator.
   * @param p_first Iterator to the first element of the matrix data.
   * @param p_nRows Number of rows in the matrix (only required if the number of rows is dynamic).
   * @param p_nCols Number of columns in the matrix (only required if the number of columns is dynamic).
   */
  template <std::contiguous_iterator It>
    requires(std::same_as<std::iter_value_t<It>, Scalar>)
  constexpr MatrixSpan(It p_first, RowCount p_nRows, ColCount p_nCols) noexcept
      : m_data(std::to_address(p_first))
      , m_rowCount(p_nRows)
      , m_colCount(p_nCols)
  {
  }

  /**
   * @brief Constructs a MatrixSpan from a contiguous range.
   * @tparam Range Type of the contiguous range.
   * @param p_range Contiguous range containing the matrix data.
   * @note This constructor is only available when both the number of rows and columns are fixed at compile time.
   */
  template <std::ranges::contiguous_range Range>
    requires(std::same_as<std::ranges::range_value_t<Range>, Scalar> and not HAS_DYNAMIC_ROWS and not HAS_DYNAMIC_COLS)
  // cppcheck-suppress noExplicitConstructor ; implicit conversion is intentional
  constexpr MatrixSpan(Range& p_range) noexcept
      : MatrixSpan(std::ranges::begin(p_range))
  {
  }

  /**
   * @brief Constructs a MatrixSpan from a contiguous range and the number of columns (for dynamic columns).
   * @tparam Range Type of the contiguous range.
   * @param p_range Contiguous range containing the matrix data.
   * @param p_nCols Number of columns in the matrix (only required if the number of columns is dynamic).
   * @note This constructor is only available when the number of rows is fixed at compile time.
   */
  template <std::ranges::contiguous_range Range>
    requires(std::same_as<std::ranges::range_value_t<Range>, Scalar> and not HAS_DYNAMIC_ROWS)
  constexpr MatrixSpan(Range& p_range, ColCount p_nCols) noexcept
      : MatrixSpan(std::ranges::begin(p_range), p_nCols)
  {
  }

  /**
   * @brief Constructs a MatrixSpan from a contiguous range and the number of rows (for dynamic rows).
   * @tparam Range Type of the contiguous range.
   * @param p_range Contiguous range containing the matrix data.
   * @param p_nRows Number of rows in the matrix (only required if the number of rows is dynamic).
   * @note This constructor is only available when the number of columns is fixed at compile time.
   */
  template <std::ranges::contiguous_range Range>
    requires(std::same_as<std::ranges::range_value_t<Range>, Scalar> and not HAS_DYNAMIC_COLS)
  constexpr MatrixSpan(Range& p_range, RowCount p_nRows) noexcept
      : MatrixSpan(std::ranges::begin(p_range), p_nRows)
  {
  }

  /**
   * @brief Constructs a MatrixSpan from a contiguous range and the number of rows and columns (for dynamic rows and columns).
   * @tparam Range Type of the contiguous range.
   * @param p_range Contiguous range containing the matrix data.
   * @param p_nRows Number of rows in the matrix (only required if the number of rows is dynamic).
   * @param p_nCols Number of columns in the matrix (only required if the number of columns is dynamic).
   */
  template <std::ranges::contiguous_range Range>
    requires(std::same_as<std::ranges::range_value_t<Range>, Scalar>)
  constexpr MatrixSpan(Range& p_range, RowCount p_nRows, ColCount p_nCols) noexcept
      : MatrixSpan(std::ranges::begin(p_range), p_nRows, p_nCols)
  {
  }

  /**
   * @brief Constructs a MatrixSpan from another MatrixSpan with potentially different element type and dimensions.
   * @tparam OtherElement Element type of the other MatrixSpan.
   * @tparam OtherNRows Number of rows in the other MatrixSpan.
   * @tparam OtherNCols Number of columns in the other MatrixSpan.
   * @param other The other MatrixSpan to construct from.
   * @note This constructor is only available if the element types are compatible and the dimensions match or are dynamic.
   */
  template <typename OtherElement, size_t OtherNRows, size_t OtherNCols>
    requires(std::same_as<std::remove_cv_t<OtherElement>, Scalar> and (OtherNRows == N_ROWS_AT_COMPILE_TIME or HAS_DYNAMIC_ROWS)
             and (OtherNCols == N_COLS_AT_COMPILE_TIME or HAS_DYNAMIC_COLS))
  // cppcheck-suppress noExplicitConstructor ; implicit conversion is intentional
  constexpr MatrixSpan(const MatrixSpan<OtherElement, OtherNRows, OtherNCols>& p_other) noexcept
      : MatrixSpan(p_other.data(), p_other.rowCount(), p_other.colCount())
  {
  }

  /**
   * @brief Accesses the element at the specified row and column.
   * @param p_row Row index of the element.
   * @param p_col Column index of the element.
   * @return Reference to the element at the specified row and column.
   */
  // NOLINTNEXTLINE(cppcoreguidelines-pro-bounds-pointer-arithmetic) : Needed for this class.
  constexpr Element& operator[](Index p_row, Index p_col) const noexcept { return m_data[getFlatIndex(p_row, p_col)]; }

  /**
   * @brief Returns a span representing the specified row of the matrix.
   * @param p_row Row index.
   * @return Span of elements in the specified row.
   */
  constexpr RowView getRow(const Index p_row) const noexcept { return { m_data + p_row * m_colCount, m_colCount }; }

  /**
   * @brief Returns a span representing the specified column of the matrix.
   * @param p_col Column index.
   * @return Span of elements in the specified column.
   */
  constexpr ColView getCol(const Index p_col) const noexcept { return { { m_data + p_col, m_data + size() }, m_colCount }; }

  /**
   * @brief Returns the number of rows in the matrix.
   * @return Number of rows.
   */
  constexpr RowCount rowCount() const noexcept { return m_rowCount; }

  /**
   * @brief Returns the number of columns in the matrix.
   * @return Number of columns.
   */
  constexpr ColCount colCount() const noexcept { return m_colCount; }

  /**
   * @brief Returns a pointer to the underlying matrix data.
   * @return Pointer to the matrix data.
   */
  constexpr Element* data() const noexcept { return m_data; }

  /**
   * @brief Returns the total number of elements in the matrix.
   * @return Total number of elements.
   */
  constexpr Index size() const noexcept { return m_rowCount * m_colCount; }

private:
  constexpr Index getFlatIndex(Index p_row, Index p_col) const noexcept { return p_row * m_colCount + p_col; }

  Element* m_data = nullptr;
  [[no_unique_address]] RowCount m_rowCount = {};
  [[no_unique_address]] ColCount m_colCount = {};
};
// NOLINTEND(cppcoreguidelines-explicit-constructor)

} // namespace symgen

#endif // SYMGEN_MATRIX_SPAN_HPP
