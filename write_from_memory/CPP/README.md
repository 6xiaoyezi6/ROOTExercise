
<algorithm>	数组操作，如查找、排序、最大值、最小值
std::max(a,b)	返回两个数中的最大值
std::min(a,b)	返回两个数中的最小值
std::max_element()	查找最大元素的迭代器
std::min_element()	查找最小元素的迭代器
std::minmax_element()	同时查找最大和最小元素
std::find()	查找指定元素
std::find_if()	查找满足条件的元素
std::count()	统计指定元素出现的次数
std::count_if()	统计满足条件的元素数量
std::vector<Double_t> Energy{5,2,9,1,4,3};
std::sort(Energy.begin(), Energy.end());     // 1,2,3,4,5,9
std::reverse(Energy.begin(), Energy.end());  // 9,5,4,3,2,1

