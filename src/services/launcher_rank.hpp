#pragma once
#include <algorithm>
#include <string>
#include <vector>

namespace ni {
struct LauncherEntry {
  std::wstring name, path, key;
  bool favorite{};
  unsigned long long used{};
};

inline std::vector<size_t> rank_launcher(const std::vector<LauncherEntry>& entries,
                                         const std::wstring& query) {
  std::vector<size_t> rows;
  for (size_t i=0; i<entries.size(); ++i)
    if (entries[i].key.find(query)!=std::wstring::npos) rows.push_back(i);
  auto better=[&](size_t i,size_t j) {
    const auto& a=entries[i];
    const auto& b=entries[j];
    if (a.favorite!=b.favorite) return a.favorite;
    if (a.key.starts_with(query)!=b.key.starts_with(query)) return a.key.starts_with(query);
    if (a.used!=b.used) return a.used>b.used;
    return i<j;
  };
  auto count=std::min<size_t>(100,rows.size());
  std::partial_sort(rows.begin(),rows.begin()+count,rows.end(),better);
  rows.resize(count);
  return rows;
}
}
