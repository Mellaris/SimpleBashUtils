#!/bin/bash

COUNTER_SUCCESS=0
COUNTER_FAIL=0
DIFF_RES=""
TEST_FILE="bytes.txt"

echo "Начало тестирования s21_cat"

if [ ! -f "$TEST_FILE" ]; then
    echo "Создаю тестовый файл"
    echo "Line 1: Hello World" > $TEST_FILE
    echo "" >> $TEST_FILE
    echo "" >> $TEST_FILE 
    echo "" >> $TEST_FILE 
    echo "Line 2: Test      data     " >> $TEST_FILE
    echo "" >> $TEST_FILE
    echo "" >> $TEST_FILE 
    
    printf "Line 3: Tab\ttab\ttab\n" >> $TEST_FILE
    printf "Line 4: Control\x01\x02\x03chars\n" >> $TEST_FILE
    printf "Line 5: Bell\x07Backspace\x08\n" >> $TEST_FILE
    printf "Line 6: Vertical\x0Btab\n" >> $TEST_FILE 
    printf "Line 7: Form\x0Cfeed\n" >> $TEST_FILE
    printf "Line 8: Escape\x1Bchar\n" >> $TEST_FILE
    
    echo "" >> $TEST_FILE
    echo "Line 9: Normal text again" >> $TEST_FILE
    echo "Line 10: End with tab	" >> $TEST_FILE
    echo "" >> $TEST_FILE 
fi

echo "Тест 1: Без флагов"
./s21_cat $TEST_FILE > s21_cat.txt
cat $TEST_FILE > cat.txt
DIFF_RES="$(diff -s s21_cat.txt cat.txt)"
if [ "$DIFF_RES" == "Files s21_cat.txt and cat.txt are identical" ]
then
    echo "  Успех"
    (( COUNTER_SUCCESS++ ))
else
    echo "  Ошибка"
    (( COUNTER_FAIL++ ))
fi
rm -f s21_cat.txt cat.txt

echo ""
echo "Тест 2: Одиночные флаги"
FLAGS="-b -e -n -s -t"

for flag in $FLAGS
do
    echo -n "  Тестируем $flag: "
    ./s21_cat $flag $TEST_FILE > s21_cat.txt
    cat $flag $TEST_FILE > cat.txt
    DIFF_RES="$(diff -s s21_cat.txt cat.txt)"
    if [ "$DIFF_RES" == "Files s21_cat.txt and cat.txt are identical" ]
    then
        echo "Успех"
        (( COUNTER_SUCCESS++ ))
    else
        echo "Ошибка"
        (( COUNTER_FAIL++ ))
    fi
    rm -f s21_cat.txt cat.txt
done

echo ""
echo "Тест 3: Парные комбинации флагов"
for flag1 in $FLAGS
do
    for flag2 in $FLAGS
    do
        if [ "$flag1" != "$flag2" ]
        then
            echo -n "  Тестируем $flag1 $flag2: "
            ./s21_cat $flag1 $flag2 $TEST_FILE > s21_cat.txt
            cat $flag1 $flag2 $TEST_FILE > cat.txt
            DIFF_RES="$(diff -s s21_cat.txt cat.txt)"
            if [ "$DIFF_RES" == "Files s21_cat.txt and cat.txt are identical" ]
            then
                echo "Успех"
                (( COUNTER_SUCCESS++ ))
            else
                echo "Ошибка"
                (( COUNTER_FAIL++ ))
            fi
            rm -f s21_cat.txt cat.txt
        fi
    done
done

echo ""
echo "Тест 4: Особые комбинации"
echo -n "  Тестируем -e -t (оба флага): "
./s21_cat -e -t $TEST_FILE > s21_cat.txt
cat -e -t $TEST_FILE > cat.txt
DIFF_RES="$(diff -s s21_cat.txt cat.txt)"
if [ "$DIFF_RES" == "Files s21_cat.txt and cat.txt are identical" ]
then
    echo "Успех"
    (( COUNTER_SUCCESS++ ))
else
    echo "Ошибка"
    (( COUNTER_FAIL++ ))
fi
rm -f s21_cat.txt cat.txt

echo ""
echo "Тестирование завершено"
echo "Успешно: $COUNTER_SUCCESS"
echo "Ошибок:  $COUNTER_FAIL"

if [ $COUNTER_FAIL -eq 0 ]
then
    echo "Все тесты пройдены!"
else
    echo "Есть ошибки в работе программы"
fi