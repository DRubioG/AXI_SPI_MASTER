/**
 * @file SPI.cpp
 * @version 0.1
 * @date 2026-07-04
 *
 * @copyright Copyright (c) 2026
 *
 */
#include "SPI.h"

// Configuración de la frecuencia del SPI.
void SPI::configureFreq(uint32_t div_freq)
{
    // Lectura del valor del registro.
    uint32_t reg = Xil_In32(_address + CNTRL_REG);

    // Limpiar el registro que se ve a escribir.
    uint32_t reg_blank = reg & ~0x3FC0;

    // Creación del valor a escribir en memoria.
    uint32_t write_reg = reg_blank | (div_freq << DIV_FREQ_BIT);
    // Escritura del valor del registro de configuración.
    Xil_Out32(_address + CNTRL_REG, write_reg);
}

// Configuración del orden de lectura/escritura.
void SPI::configureBitOrder(BitOrder order)
{
    // Lectura del valor del registro.
    uint32_t reg = Xil_In32(_address + CNTRL_REG);

    // Limpiar el registro que se ve a escribir.
    uint32_t reg_blank = reg & ~0x20;

    // Creación del valor a escribir en memoria.
    uint32_t write_reg = reg_blank | (order << MLSB_BIT);
    // Escritura del valor del registro de configuración.
    Xil_Out32(_address + CNTRL_REG, write_reg);
}

// Configuración del modo del SPI.
void SPI::configureMode(SPIMode mode)
{
    // Lectura del valor del registro.
    uint32_t reg = Xil_In32(_address + CNTRL_REG);

    // Limpiar el registro que se ve a escribir.
    uint32_t reg_blank = reg & ~0x18;

    // Creación del valor a escribir en memoria.
    uint32_t write_reg = reg_blank | (mode << MODE_BIT);
    // Escritura del valor del registro de configuración.
    Xil_Out32(_address + CNTRL_REG, write_reg);
}

// Constructor de la clase.
SPI::SPI(uint32_t address)
{
    // Asignación de la dirección.
    _address = address;

    // Configuración de la frecuencia.
    configureFreq(_frequency_base / BASE_FREQ);
}

// Constructor de la clase.
SPI::SPI(uint32_t address, uint32_t frequency_base)
{
    // Asignación de la dirección.
    _address = address;

    // Asignación de la frecuencia.
    _frequency_base = frequency_base;

    // Configuración de la frecuencia.
    configureFreq(_frequency_base / BASE_FREQ);
}

// Desctructor de la clase.
SPI::~SPI()
{
}

// Este método comienza la comunicación SPI.
void SPI::begin()
{
    // Lectura del valor del registro.
    uint32_t reg = Xil_In32(_address + CNTRL_REG);
    // Habilitación del bloque IP.
    Xil_Out32(_address + CNTRL_REG, reg | (1 << ENABLE_BIT));
}

// Este método inicializa el SPI con los parámetros de entrada.
void SPI::beginTransaction(const SPISettings &settings)
{
    // Configuración de la frecuencia.
    configureFreq(_frequency_base / settings.clock);
    // Configuración del orden de lectura/escritura.
    configureBitOrder(settings.bitOrder);
    // Configuración del modo del SPI.
    configureMode(settings.mode);

    // Habilitación del módulo.
    begin();
}

// Este método transmite el dato por SPI.
int SPI::transfer(int value)
{
    // Formatear el registro de escritura.
    Xil_Out32(_address + WRITE_REG, 0);
    // Asignación del valor a transmitir.
    Xil_Out32(_address + WRITE_REG, value);
    // Lectura del valor del registro.
    uint32_t reg = Xil_In32(_address + CNTRL_REG);
    // Ejecutar la escritura.
    Xil_Out32(_address + CNTRL_REG, reg | (1 << WRITE8_BIT));
    // Bajar el valor de la escritura.
    Xil_Out32(_address + CNTRL_REG, reg);
    // Esperar a que SPI termine.
    while (((Xil_In32(_address + READ_REG) >> RDY_BIT) & 0x1) == 0)
        ;
    // Dato leído.
    int read_data = Xil_In32(_address + READ_REG) & 0xFF;
    // Retornar el dato de 16 bits.
    return read_data;
}

// Este método transmite un array de datos.
int *SPI::transfer(int *buffer, int size)
{
    // Definición del registro de salida.
    int *buffer_salida;
    // Ejecución en bucle de la transmisión y recepción.
    for (int i = 0; i < size; i++)
    {
        // Formatear el registro de escritura.
        Xil_Out32(_address + WRITE_REG, 0);
        // Escribir el valor a transmitir.
        Xil_Out32(_address + WRITE_REG, buffer[i]);
        // Lectura del valor del registro.
        uint32_t reg = Xil_In32(_address + CNTRL_REG);
        // Ejecutar la escritura.
        Xil_Out32(_address + CNTRL_REG, reg | (1 << WRITE8_BIT));
        // Bajar el valor de la escritura.
        Xil_Out32(_address + CNTRL_REG, reg);
        // Esperar a que SPI termine.
        while (((Xil_In32(_address + READ_REG) >> RDY_BIT) & 0x1) == 0)
            ;
        // Dato leído.
        int read_data = Xil_In32(_address + READ_REG) & 0xFF;
        // Poner en el registro el valor.
        buffer_salida[i] = read_data;
    }
    // Retornar el registro de salida.
    return buffer_salida;
}

// Este método transmite un dato de 16 bits.
uint16_t SPI::transfer16(uint16_t value)
{
    // Formatear el registro de escritura.
    Xil_Out32(_address + WRITE_REG, 0);
    // Asignación del valor a transmitir.
    Xil_Out32(_address + WRITE_REG, value);
    // Lectura del valor del registro.
    uint32_t reg = Xil_In32(_address + CNTRL_REG);
    // Ejecutar la escritura.
    Xil_Out32(_address + CNTRL_REG, reg | (1 << WRITE16_BIT));
    // Bajar el valor de la escritura.
    Xil_Out32(_address + CNTRL_REG, reg);
    // Esperar a que SPI termine.
    while (((Xil_In32(_address + READ_REG) >> RDY_BIT) & 0x1) == 0)
        ;
    // Dato leído.
    uint16_t read_data = Xil_In32(_address + READ_REG) & 0xFFFF;
    // Poner en el registro el valor.
    return read_data;
}
