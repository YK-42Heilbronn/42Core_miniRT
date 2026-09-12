# 42Core_miniRT


ft_atod
// accepts: 42 -1.5 +0.4 .5 .8
// rejects: "", ".", "1.2.3", "12ab", "--4", "abc"
// returns 0 on success, 1 on failure. The value only ever goes out through *output, so a valid 0.0 is not confused with parsing error

split_advanced
// necessary to be able to handle coma triplets
// ft_split cannot be used for that, it collapses runs of the delimiter, so "1,2,3," and ",1,2,3" would both yield 3 fields and be accepted. This splitter demands exactly two separators and three non-empty fields

