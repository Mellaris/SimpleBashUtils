#!/bin/bash

COUNTER_SUCCESS=0
COUNTER_FAIL=0
DIFF_RES=""
TEST_FILE="test_grep.txt"
LOG_FILE="grep_test.log"

echo "Начало тестирования s21_grep"
echo "" > $LOG_FILE

echo "Создаю тестовый файл"
cat > $TEST_FILE << EOF
first line
second test line
third line
TEST uppercase
another test
last line
empty line

multiple test test test
EOF

echo "Тестовый файл создан: $TEST_FILE"

run_test() {
    local test_name="$1"
    local s21_cmd="$2"
    local grep_cmd="$3"
    
    echo -n "  $test_name: "
    
    ./s21_grep $s21_cmd 2>/dev/null > s21_output.txt
    grep $grep_cmd 2>/dev/null > grep_output.txt
    
    if diff -q s21_output.txt grep_output.txt >/dev/null 2>&1; then
        echo "Успех"
        echo "$test_name: s21_grep $s21_cmd" >> $LOG_FILE
        (( COUNTER_SUCCESS++ ))
    else
        echo "Ошибка"
        echo "$test_name: s21_grep $s21_cmd" >> $LOG_FILE
        echo "  Ожидалось: grep $grep_cmd" >> $LOG_FILE
        echo "  Различия:" >> $LOG_FILE
        diff s21_output.txt grep_output.txt >> $LOG_FILE 2>/dev/null
        (( COUNTER_FAIL++ ))
    fi
    
    rm -f s21_output.txt grep_output.txt
}

echo ""
echo "1. Базовые тесты:"
run_test "Без флагов" "test $TEST_FILE" "test $TEST_FILE"

echo ""
echo "2. Отдельные флаги:"
run_test "Флаг -i" "-i test $TEST_FILE" "-i test $TEST_FILE"
run_test "Флаг -v" "-v test $TEST_FILE" "-v test $TEST_FILE"
run_test "Флаг -c" "-c test $TEST_FILE" "-c test $TEST_FILE"
run_test "Флаг -l" "-l test $TEST_FILE" "-l test $TEST_FILE"
run_test "Флаг -n" "-n test $TEST_FILE" "-n test $TEST_FILE"
run_test "Флаг -h" "-h test $TEST_FILE $TEST_FILE" "-h test $TEST_FILE $TEST_FILE"
run_test "Флаг -o" "-o test $TEST_FILE" "-o test $TEST_FILE"
run_test "Флаг -e" "-e test $TEST_FILE" "-e test $TEST_FILE"

echo ""
echo "3. Проверка приоритетов:"
run_test "-c -l (c должен игнорироваться)" "-c -l test $TEST_FILE" "-l test $TEST_FILE"
run_test "-n -l (n игнорируется при -l)" "-n -l test $TEST_FILE" "-l test $TEST_FILE"
run_test "-o с конфликтующими флагами" "-v -o test $TEST_FILE" "-v test $TEST_FILE"
run_test "-c -o (o должен игнорироваться)" "-c -o test $TEST_FILE" "-c test $TEST_FILE"
run_test "-l -o (o должен игнорироваться)" "-l -o test $TEST_FILE" "-l test $TEST_FILE"

echo ""
echo "4. Рабочие комбинации:"
run_test "-i -n" "-i -n test $TEST_FILE" "-i -n test $TEST_FILE"
run_test "-i -v" "-i -v test $TEST_FILE" "-i -v test $TEST_FILE"
run_test "-n -h" "-n -h test $TEST_FILE $TEST_FILE" "-n -h test $TEST_FILE $TEST_FILE"
run_test "-i -c" "-i -c test $TEST_FILE" "-i -c test $TEST_FILE"
run_test "-v -c" "-v -c test $TEST_FILE" "-v -c test $TEST_FILE"
run_test "-v -l" "-v -l test $TEST_FILE" "-v -l test $TEST_FILE"

echo ""
echo "5. Несколько файлов:"
run_test "Два файла без флагов" "test $TEST_FILE $TEST_FILE" "test $TEST_FILE $TEST_FILE"
run_test "Два файла с -n" "-n test $TEST_FILE $TEST_FILE" "-n test $TEST_FILE $TEST_FILE"
run_test "Два файла с -h" "-h test $TEST_FILE $TEST_FILE" "-h test $TEST_FILE $TEST_FILE"
run_test "Два файла с -l" "-l test $TEST_FILE $TEST_FILE" "-l test $TEST_FILE $TEST_FILE"

echo ""
echo "6. Специальные случаи:"
run_test "Пустой паттерн" "'' $TEST_FILE" "'' $TEST_FILE"
run_test "Флаг -s с несуществующим файлом" "-s test no_such_file.txt" "-s test no_such_file.txt"

echo ""
echo "7. Регулярные выражения:"
run_test "Простое regex" "-e 'tes.' $TEST_FILE" "-e 'tes.' $TEST_FILE"
run_test "Regex с -i" "-i -e 'TEST' $TEST_FILE" "-i -e 'TEST' $TEST_FILE"
run_test "Regex с -o" "-o 't.st' $TEST_FILE" "-o 't.st' $TEST_FILE"

rm -f $TEST_FILE

echo ""
echo "Итоги тестирования:"
echo "Успешно: $COUNTER_SUCCESS"
echo "Ошибок:  $COUNTER_FAIL"
echo ""

if [ $COUNTER_FAIL -eq 0 ]; then
    echo "Все тесты пройдены успешно!"
    exit 0
else
    echo "Найдены ошибки."
    exit 1
fi