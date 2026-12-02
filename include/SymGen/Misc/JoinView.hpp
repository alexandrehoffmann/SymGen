#ifndef SYMGEN_JOINVIEW_HPP
#define SYMGEN_JOINVIEW_HPP

#include <algorithm>
#include <format>
#include <ranges>
#include <string_view>
#include <type_traits>

namespace symgen
{

/**
 * @brief A view that joins elements of a range with a separator.
 * @tparam ViewT The type of the input range view.
 */
template <std::ranges::view ViewT>
struct JoinView
{
  ViewT view;
  std::string_view sep;
};

/**
 * @brief Creates a JoinView from a range and a separator.
 * @tparam RangeT The type of the input range.
 * @param p_range The input range to join.
 * @param p_sep The separator to use between elements.
 * @return A JoinView that joins the elements of the range with the separator.
 */
template <std::ranges::viewable_range RangeT>
JoinView<std::views::all_t<RangeT>> join(RangeT&& p_range, std::string_view p_sep)
{
  return { std::views::all(std::forward<RangeT>(p_range)), p_sep };
}

} // namespace symgen

/**
 * @brief Formatter specialization for JoinView.
 * @tparam ViewT The type of the input range view.
 * @tparam CharT The character type for formatting.
 */
template <typename ViewT, typename CharT>
class std::formatter<symgen::JoinView<ViewT>, CharT>
{
public:
  /**
   * @brief Parses the format specification for the element type.
   * @tparam ParseContext The type of the parse context.
   * @param p_ctx The parse context.
   * @return An iterator to the end of the parsed format specification.
   */
  template <class ParseContext>
  constexpr ParseContext::iterator parse(ParseContext& p_ctx)
  {
    return m_elem.parse(p_ctx);
  }

  /**
   * @brief Formats the JoinView by joining its elements with the separator.
   * @tparam FormatContext The type of the format context.
   * @param p_joinedView The JoinView to format.
   * @param p_ctx The format context.
   * @return An iterator to the end of the formatted output.
   */
  template <typename FormatContext>
  FormatContext::iterator format(const symgen::JoinView<ViewT>& p_joinedView, FormatContext& p_ctx) const
  {
    if (p_joinedView.view.empty())
    {
      return p_ctx.out();
    }

    auto out = m_elem.format(p_joinedView.view.front(), p_ctx);

    for (auto&& elem : p_joinedView.view | std::views::drop(1))
    {
      out = std::ranges::copy(p_joinedView.sep, out).out;
      p_ctx.advance_to(out);
      out = m_elem.format(elem, p_ctx);
    }
    return out;
  }

private:
  using Elem = std::remove_cvref_t<std::ranges::range_reference_t<const ViewT>>;
  std::formatter<Elem, CharT> m_elem;
};

#endif // SYMGEN_JOINVIEW_HPP
