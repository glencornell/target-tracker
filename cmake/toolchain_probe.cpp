// A build-contract probe, not a library feature or numerical validation.
#include <expected>
#include <utility>

#if __cplusplus <= 202002L
#error "A C++23 language mode is required"
#endif

#if !defined(__cpp_lib_expected) || __cpp_lib_expected < 202202L
#error "A C++23 standard library with std::expected is required"
#endif

namespace {

enum class ProbeError { unavailable = 1 };

[[nodiscard]] constexpr auto probe(bool available) -> std::expected<int, ProbeError>
{
    if (!available) {
        return std::unexpected{ProbeError::unavailable};
    }

    return 23;
}

static_assert(std::to_underlying(ProbeError::unavailable) == 1);
static_assert(probe(true).value() == 23);
static_assert(probe(false).error() == ProbeError::unavailable);

} // namespace

auto main(int argc, char*[]) -> int
{
    const auto available = probe(argc > 0);
    const auto unavailable = probe(false);

    return available.has_value() && *available == 23 &&
                   !unavailable.has_value() && unavailable.error() == ProbeError::unavailable
               ? 0
               : 1;
}
