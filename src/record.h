#pragma once

#include <cstdint>
#include <string>

using namespace std;

//Методы LSB-встраивания
const uint8_t METHOD_LSBR_SEQ = 1;  
const uint8_t METHOD_LSBR_PRNG = 2; 
const uint8_t METHOD_LSBM_PM1 = 3;  

//Уровни риска обнаружения
const uint8_t RISK_LOW = 0;
const uint8_t RISK_MEDIUM = 1;
const uint8_t RISK_HIGH = 2;

//Структура записи в памяти
struct StegoRecord {
    uint32_t id;               
    char containerName[64];     
    char sourceImage[128];      
    char stegoImage[128];      
    uint8_t method;            
    uint8_t bitsPerChannel;     
    uint32_t payloadBytes;      
    uint32_t capacityBytes;    
    double fillRatio;           
    double mse;                
    double psnr;                
    double ssim;                
    double chiSquarePValue;     
    double rsEstimate;         
    uint8_t riskLevel;         
    char timestamp[20];         
};

//Создание пустой записи с начальными значениями
StegoRecord CreateEmptyRecord();

//Безопасное копирование строки в фиксированный буфер
void CopyText(char* dest, int maxSize, const string& text);

//Проверка корректности всех полей записи
void ValidateRecord(const StegoRecord& rec);

//Проверка безопасного пути к файлу
void CheckSafeDataPath(const string& path);
void CheckImagePath(const string& path);

//Условие отбора во второй файл
bool IsReliableContainer(const StegoRecord& rec);


string MethodToString(uint8_t method);
string RiskToString(uint8_t risk);
string CurrentDateTime();
string Trim(const string& s);