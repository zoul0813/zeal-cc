cd h:/

h:/tests/break.zs
h:/tests/array.zs
h:/tests/assign.zs
h:/tests/char.zs
h:/tests/comp.zs
h:/tests/compares.zs
h:/tests/do_while.zs
h:/tests/expr.zs
h:/tests/for.zs
h:/tests/goto.zs
h:/tests/global.zs
h:/tests/if.zs
h:/tests/bitwise.zs
h:/tests/math.zs
h:/tests/params.zs
h:/tests/pointer.zs
h:/tests/simple_return.zs
h:/tests/struct.zs
h:/tests/signs.zs
h:/tests/ternary.zs
h:/tests/unary.zs
h:/tests/while.zs
h:/tests/return16.zs
h:/tests/zealos.zs
h:/tests/semantic.zs

h:/tests/literals.zs
h:/tests/bad_literal.zs

cd h:/tests
echo TEST: h:/tests/initfold.c
cc initfold.c
? return h:/tests/initfold.bin
echo TEST: h:/tests/initptr.c
cc initptr.c
? return h:/tests/initptr.bin
echo TEST: h:/tests/initcall.c
cc initcall.c
: echo Rejected initcall.c
echo TEST: h:/tests/initdiv.c
cc initdiv.c
: echo Rejected initdiv.c
echo TEST: h:/tests/initread.c
cc initread.c
: echo Rejected initread.c
echo TEST: h:/tests/initlong.c
cc initlong.c
: echo Rejected initlong.c
echo TEST: h:/tests/initshift.c
cc initshift.c
: echo Rejected initshift.c
echo TEST: h:/tests/initnull.c
cc initnull.c
: echo Rejected initnull.c
echo TEST: h:/tests/initptrty.c
cc initptrty.c
: echo Rejected initptrty.c
echo TEST: h:/tests/initglong.c
cc initglong.c
: echo Rejected initglong.c
echo TEST: h:/tests/initarr.c
cc initarr.c
: echo Rejected initarr.c
echo TEST: h:/tests/initfn.c
cc initfn.c
: echo Rejected initfn.c

echo !!! Complete !!!

; reset
