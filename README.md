# Nyan-Logger ПЛАН ДЕЙСТВИЙ

каждый запуск программы - новый файл с логами (log_дата_время запуска программы.txt -> log_19.11.2025_20:21:26.txt)
нужен метод для генерации времени (само время + дата)
generateTime() для времени
generateDate() для даты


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
L - tipe level 
M - Message
t - Thread id
# - Line number



[18:33:32.231] [main/DEBUG] Hello world yooooooooooooooooo
[T] [F / L] M

[135] [main/DEBUG] Hello world yooooooooooooooooo
[#] [F / L] M

## ===== Class Logger =====

message - Просто текст
format - формат вывода

Все последующие вычисления будут записывать результат в переменную result и уже она будет подаваться на вывод

Функция вывода сообщения
log(level, message, output)

level - уровень логирования (DEBUG, INFO, WARNING, ERROR, FATAL)
output - куда выводить, в файл или в консоль

## ===== Для локального логера =====

Loger log(формат строки)

setOutputType(__TYPE__) FILE / LINE
setOutputFile(__PATH__)
setFormat(__FORMAT__) в виде строки "%T [%F/%L] %M"  ну типо так (пример из примера)

Сами сообщения
logDebug(__MESSAGE__)
logInfo(__MESSAGE__)
logWarning(__MESSAGE__)
logError(__MESSAGE__)
logFatal(__MESSAGE__)

## ===== Для глобального логера =====

Заранее созданный объект класса Logger который будет распространяться на хоть куда
globalLogerObject(дефолтный формат строки)


GLsetOutputType(__TYPE__) FILE / LINE
GLsetOutputFile(__PATH__)
GLsetFormat(__FORMAT__) в виде строки "%T [%F/%L] %M"  ну типо так (пример из примера)

Сами сообщения
GLlogDebug(__MESSAGE__)
GLlogInfo(__MESSAGE__)
GLlogWarning(__MESSAGE__)
GLlogError(__MESSAGE__)
GLlogFatal(__MESSAGE__)





хочу Nyan-пасхалку добавить