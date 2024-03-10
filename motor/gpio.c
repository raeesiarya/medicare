#include <inttypes.h>
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define medCount 6
#define I2C_FILE_NAME "/sys/class/gpio/export"

struct Med
{
    uint8_t pin;
    uint8_t year;
    uint8_t month;
};

int gpioRead(char *pin)
{
    FILE *sysfs_handle = NULL;
    sysfs_handle = fopen("/sys/class/gpio/export", "w");
    if (sysfs_handle != NULL)
    {
        fwrite(pin, sizeof(char), 2, sysfs_handle);
        printf("\nGPIO opened for EXPORT\n");
        fclose(sysfs_handle);
    }
    else
    {
        printf("\nCan't open gpio/export.  Something went wrong. Are you root?\n");
    }

    sysfs_handle = fopen("/sys/class/gpio/gpio4/direction", "w");
    if (sysfs_handle != NULL)
    {

        fwrite("in", sizeof(char), 4, sysfs_handle);
        printf("\nGPIO 6 assigned to be an input.\n");
        fclose(sysfs_handle);
    }
    else
    {
        printf("\nCan't open gpio/direction.  Something went wrong. Are  you root?\n");
    }

    sysfs_handle = fopen("/sys/class/gpio/gpio4/value", "w");
    if (sysfs_handle != NULL)
    {
        fwrite("in", sizeof(char), 4, sysfs_handle);
        printf("\nGPIO 4 assigned to be an output.\n");
        fclose(sysfs_handle);
    }
    else
    {
        printf("\nCan't open gpio/direction.  Something went wrong. Are  you root?\n");
    }

    sysfs_handle = fopen("/sys/class/gpio/gpio4/value", "w");
    int out;
    fread(&out, 1, 1, sysfs_handle);
    fclose(sysfs_handle);
    return out;
}

void gpioWrite(char *pin, char *value)
{
    FILE *sysfs_handle = NULL;
    sysfs_handle = fopen("/sys/class/gpio/export", "w");
    if (sysfs_handle != NULL)
    {
        fwrite(pin, sizeof(char), 2, sysfs_handle);
        printf("\nGPIO 4 opened for EXPORT\n");
        fclose(sysfs_handle);
    }
    else
    {
        printf("\nCan't open gpio/export.  Something went wrong. Are you root?\n");
    }

    sysfs_handle = fopen("/sys/class/gpio/gpio4/direction", "w");
    if (sysfs_handle != NULL)
    {

        fwrite("out", sizeof(char), 4, sysfs_handle);
        printf("\nGPIO  assigned to be an output.\n");
        fclose(sysfs_handle);
    }
    else
    {
        printf("\nCan't open gpio/direction.  Something went wrong. Are  you root?\n");
    }

    sysfs_handle = fopen("/sys/class/gpio/gpio4/value", "w");
    if (sysfs_handle != NULL)
    {
        fwrite("out", sizeof(char), 4, sysfs_handle);
        printf("\nGPIO  assigned to be an output.\n");
        fclose(sysfs_handle);
    }
    else
    {
        printf("\nCan't open gpio/direction.  Something went wrong. Are  you root?\n");
    }

    sysfs_handle = fopen("/sys/class/gpio/gpio4/value", "w");

    if (sysfs_handle != NULL)
    {
        fwrite(value, sizeof(char), 2, sysfs_handle);
        printf("\nGPIO 4 given an ON command.\n");
        fclose(sysfs_handle);
    }
    else
    {
        printf("\nCan't open gpio/value. Something went wrong. Are you root?\n");
    }
}

int main()
{
    struct Med *medicine = malloc(sizeof(struct Med) * medCount);
    for (int i = 0; i < medCount; ++i)
    {
        medicine[i].year = 0xFFFF;
        medicine[i].pin = i;
    }

    // GPIO setup start
    FILE *sysfs_handle = NULL;
    sysfs_handle = fopen("/sys/class/gpio/export", "w");
    if (sysfs_handle != NULL)
    {
        fwrite("6", sizeof(char), 2, sysfs_handle);
        printf("\nGPIO 4 opened for EXPORT\n");
        fclose(sysfs_handle);
    }
    else
    {
        printf("\nCan't open gpio/export.  Something went wrong. Are you root?\n");
    }

    sysfs_handle = fopen("/sys/class/gpio/gpio4/direction", "w");
    if (sysfs_handle != NULL)
    {

        fwrite("out", sizeof(char), 4, sysfs_handle);
        printf("\nGPIO 6 assigned to be an output.\n");
        fclose(sysfs_handle);
    }
    else
    {
        printf("\nCan't open gpio/direction.  Something went wrong. Are  you root?\n");
    }

    sysfs_handle = fopen("/sys/class/gpio/gpio4/value", "w");
    if (sysfs_handle != NULL)
    {
        fwrite("out", sizeof(char), 4, sysfs_handle);
        printf("\nGPIO 6 assigned to be an output.\n");
        fclose(sysfs_handle);
    }
    else
    {
        printf("\nCan't open gpio/direction.  Something went wrong. Are  you root?\n");
    }

    // GPIO setup end

    for (int i = 0; i < 1000; ++i)
    {

        int medIndex;
        int year;
        int month;
        for (int i = 0; i < medCount; ++i)
        {
            if (medicine[i].year < year)
            {
                year = medicine[i].year;
                month = medicine[i].month;
                medIndex = i;
            }
            else if (medicine[i].year == year && medicine[i].month < month)
            {
                year = medicine[i].year;
                month = medicine[i].month;
                medIndex = i;
            }
        }

        sysfs_handle = fopen("/sys/class/gpio/gpio4/value", "w");
        fwrite("1", sizeof(char), 2, sysfs_handle);
        clock_t start_time = clock();
        while (clock() < start_time + medIndex * 100)
            ;
        fwrite("0", sizeof(char), 2, sysfs_handle);
        fclose(sysfs_handle);
    }

    return 0;
}