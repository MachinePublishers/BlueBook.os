#include "prompt/assemble.hpp"
#include "util/utf8.hpp"

Assembled assemble(const Uni& uni, const std::string& addendum,
                   const std::vector<WireMessage>& history, int token_budget) {
  Assembled a;
  // system message: raw uni (not re-serialized) + addendum, same system role.
  std::string system = uni.raw;
  if (!addendum.empty()) {
    system.push_back('\n');
    system.push_back('\n');
    system += addendum;
  }
  a.messages.push_back({"system", system});

  // Append history, newest-first fitting within budget, then reverse to keep order.
  // Reserve max_tokens + 512 is handled by caller passing token_budget.
  std::vector<WireMessage> kept;
  int used = estimate_tokens(system);
  for (auto it = history.rbegin(); it != history.rend(); ++it) {
    int t = estimate_tokens(it->content);
    if (used + t > token_budget && !kept.empty()) break;
    kept.push_back(*it);
    used += t;
  }
  for (auto it = kept.rbegin(); it != kept.rend(); ++it)
    a.messages.push_back(*it);
  a.approx_tokens = used;
  return a;
}
