# Решения Timus (C++)

Этот репозиторий содержит мои решения задач Timus Online Judge на C++.
[Мой аккаунт](https://acm.timus.ru/author.aspx?id=335407) со всеми решонными задачами на на Timus Online Judge
## Структура

- solutions/timus-XXXX/main.cpp: однофайловое решение конкретной задачи
- solutions/timus-XXXX/README.md: краткие заметки по задаче

## Сборка

CMake создает отдельный executable для каждой папки с решением:

- timus-1011
- timus-1069
- timus-1117
- timus-1501
- timus-1517
- timus-1748
- timus-2030

Пример сборки (из каталога сборки):

```bash
cmake -S . -B build
cmake --build build
```

## Запуск

После сборки в папке build появляются исполняемые файлы по ID задач.

WSL:
```bash
./build/timus-XXXX < tests/timus-XXXX.in > tests/timus-XXXX.out
```

Windows PowerShell:
```powershell
\build\timus-XXXX.exe < tests\timus-XXXX.in > tests\timus-XXXX.out
```

## Примечания

Каждое решение - это самостоятельная программа с вводом/выводом по условию Timus.
