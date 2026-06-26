; add.ll

define i32 @add(i32 %self, i32 %other) {
entry:
  %result = add i32 %self, %other
  ret i32 %result
}
