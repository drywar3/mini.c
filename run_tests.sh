
RUN_VALGRIND="no"
SPEC_TEST="${1:-no-test}"

if [[ $SPEC_TEST != "no-test" ]]; then
    file="./tests/test_$SPEC_TEST.$2"
    printf "INFO: Testing %s\n" $file
    if clang -std=c23 -fdefer-ts $file -Iinclude -o $file.test ./bin/libmini.cc.a ./bin/libmini.c.a -ggdb -lasan; then
        if [[ $RUN_VALGRIND == "yes" ]]; then
            valgrind $file.test
        else
            $file.test ${@:2}
        fi
        rm $file.test
    else
        echo "test $file failed"
    fi

    exit
fi

for file in `/usr/bin/find ./tests/ -type f -name '*.c'`; do
    echo "====================================================="
    echo "|| $file"
    echo "====================================================="
    if clang -std=c23 -fdefer-ts $file -Iinclude -o $file.test $3 ./bin/libmini.cc.a ./bin/libmini.c.a; then
        if [[ $RUN_VALGRIND == "yes" ]]; then
            valgrind $file.test
        else
            $file.test
        fi
        rm $file.test
    else
        echo "test $file failed"
    fi
    echo
done
