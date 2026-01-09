# Nyan-Logger ПЛАН ДЕЙСТВИЙ

каждый запуск программы - новый файл с логами (log_дата_время-запуска-программы.txt -> log_19.11.2025_20:21:26.txt)
нужен метод для генерации времени (само время + дата)
generateTime() для времени
generateDate() для даты
это пока не точно, посмотрим по реализации, если всё будет гига просто то сделаю 1 метод который сразу имя файла придумывает

главное не забывать: 1 действие 1 функция, не клеить всё в 1

## ==== ОСНОВНАЯ ИДЕЯ =====

2 варианта

1. Сам создаешь объект, настраиваешь и работаешь с ним
2. Есть глобальный объект который настроен по дефолту, но ты можешь его поменять и работать с ним



пока под вопросом, можно будет просто создать файл а потом с помощью функции генерации message передавать само сообщение не в cout а в файл
CreateMessage()  хз
CreateFile()     хз

Сначала реализовать Вывод через обычный log а потом через Define начеркать для глобального (да в целом разницы вообще нет)



T - Time
F - File Name
L - log level 
M - Message
t - Thread id
f - function name
# - Line number

[18:33:32.231] [main/DEBUG] Hello world yooooooooooooooooo
[T] [F / L] M
"%T [%F/%L] %M"

[135] [main/DEBUG] Hello world yooooooooooooooooo
[#] [F / L] M
"%# [%F/%L] %M"

[135] [main/DEBUG] [foo] Hello world yooooooooooooooooo [18:33:32.231]
[#] [F / L] [f] M [T]
"%# [%F/%L] [%f] %M [%T]"


реализовать эту лабуду мне помогут макросы препроцессора

__FILE__ - файл        (1.cpp)
__LINE__ - строка      (5)
__DATE__ - дата        (Jan  9 2026)
__TIME__ - время       (02:37:35)
__func__ - имя функции (foo)                         (это не макрос)

для номера потока я нагло повзаимствую или немного спизжу решение из уже готового проекта
std::to_string(std::hash<std::thread::id>{}(std::this_thread::get_id()));

вообще я много что от туда посмотрел, но есть моменты которые мне не понравились в решении этого человека, 
например нечитабельный код или наличие/отсутствие некоторых вещей

посмотрим как сделаю я


## ===== Class Logger =====

message - Просто текст
format - формат вывода

Все последующие вычисления будут записывать результат в переменную result и уже она будет подаваться на вывод

Функция вывода сообщения
log(level, message, file, line)

level - уровень логирования (DEBUG, INFO, WARNING, ERROR, FATAL)
output - куда выводить, в файл или в консоль

## ===== Для локального логера =====

Loger log(формат строки)

setOutputType(type) FILE / LINE
setOutputPath(new_output_path)
setFormat(new_format) в виде строки "%T [%F/%L] %M"  ну типо так (пример из примера)

Сами сообщения
logDebug(message)
logInfo(message)
logWarning(message)
logError(message)
logFatal(message)

## ===== Для глобального логера =====

Заранее созданный объект класса Logger который будет распространяться на хоть куда
globalLogerObject(дефолтный формат строки)


GLsetOutputType(type) FILE / LINE 
GLsetOutputPath(new_output_path)
GLsetFormat(new_format) в виде строки "%T [%F/%L] %M"  ну типо так (пример из примера)

Сами сообщения
GLlogDebug(message)
GLlogInfo(message)
GLlogWarning(message)
GLlogError(message)
GLlogFatal(message)





хочу Nyan-пасхалку добавить