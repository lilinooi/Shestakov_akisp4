ЛР4 — ассемблер и GNU make (вариант 26)
Шестаков Максим, БИБ244

Часть 1 (вариант 10): обратный порядок битов двойного слова.
Часть 2 (вариант 1): поворот квадратной матрицы по часовой стрелке, сборка через make.

Ассемблер: GNU as, вызывается через gcc. Синтаксисы Intel и AT&T.
Система: Fedora Linux x86_64, gcc, GNU make.

УСТАНОВКА
sudo dnf install gcc make

ЧАСТЬ 1
cd part1
make
./lab1_intel
./lab1_att

Без make:
gcc -g -nostdlib -static lab1_intel.s -o lab1_intel
./lab1_intel

Ожидаемый вывод:
Input : 0xFFFF0000  11111111111111110000000000000000
Result: 0x0000FFFF  00000000000000001111111111111111

Входное число задаётся в строке "input: .long 0xFFFF0000".

ЧАСТЬ 2
cd part2
make
make run ARGS="4 -50 50"	матрица 4x4, случайные числа от -50 до 50

Параметры make:
INPUT=random|console|file    способ ввода матрицы (по умолчанию random)
SYNTAX=intel|att             ассемблерный модуль (по умолчанию intel)
DEBUG=0|1                    отладочные сообщения
ARGS="..."                   аргументы программы для make run

Примеры:
make run INPUT=file                     матрица из data/matrix.txt
make run INPUT=console ARGS="3"         ввод 9 чисел с клавиатуры
make run SYNTAX=att DEBUG=1 ARGS="4 -9 9"

Цели: all, run, info, clean, distclean.
