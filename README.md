# DemoStruct fundamental 
## Feature 
SensorDataAligned, SensorDataPacked declaration, noticably, SensorControlBit demostrate the exquisite bitfield distribution 
contrainting the redudant padding or blank area, optimal memory 
### Function 

Respectively 

void PrintStrutInfo 

- illustrating Name, size, address 
- Name is toke from literal string 
- size is the exact value of address variable 
- address can be considerable temp memory address based on software instead of solid RAM memory 

void PrintRawBytes

- covert bina into hex 
- take up diff bit and integrate them into the meaning hexa value 

void DumpbitField

- point into the struct declaration
- call back the PrintRawbytes 

Main
- define PRINT_FIELD defination 
- value struct defination 



