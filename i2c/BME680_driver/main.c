#include "bme680.h"
#include <stdio.h>
#include <linux/i2c.h>
#include <linux/i2c-dev.h>
#include <fcntl.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <string.h>
#include <inttypes.h>
#include <time.h>

#define I2C_FILE_NAME "/dev/i2c-1"

int8_t i2c_read(uint8_t dev_id, uint8_t reg_addr, uint8_t *data)
{
    int i2c_file;
    if ((i2c_file = open(I2C_FILE_NAME, O_RDWR)) < 0)
    {
        perror("Unable to open i2c control file");
        exit(1);
    }

    uint8_t inbuf, outbuf;
    struct i2c_rdwr_ioctl_data packets;
    struct i2c_msg messages[2];

    /*
     * In order to read a register, we first do a "dummy write" by writing
     * 0 bytes to the register we want to read from.  This is similar to
     * the packet in set_i2c_register, except it's 1 byte rather than 2.
     */
    outbuf = reg_addr;
    messages[0].addr = dev_id;
    messages[0].flags = 0;
    messages[0].len = sizeof(outbuf);
    messages[0].buf = &outbuf;

    /* The data will get returned in this structure */
    messages[1].addr = dev_id;
    messages[1].flags = I2C_M_RD /* | I2C_M_NOSTART*/;
    messages[1].len = sizeof(inbuf);
    messages[1].buf = &inbuf;

    /* Send the request to the kernel and get the result back */
    packets.msgs = messages;
    packets.nmsgs = 2;
    if (ioctl(i2c_file, I2C_RDWR, &packets) < 0)
    {
        perror("Unable to send data");
        return -1;
    }
    *data = inbuf;

    close(i2c_file);

    return 0;
}

int8_t i2c_write(uint8_t dev_id, uint8_t reg_addr, uint8_t data)
{
    int i2c_file;
    if ((i2c_file = open(I2C_FILE_NAME, O_RDWR)) < 0)
    {
        perror("Unable to open i2c control file");
        exit(1);
    }
    unsigned char outbuf[2];
    struct i2c_rdwr_ioctl_data packets;
    struct i2c_msg messages[1];

    messages[0].addr = dev_id;
    messages[0].flags = 0;
    messages[0].len = sizeof(outbuf);
    messages[0].buf = outbuf;

    /* The first byte indicates which register we'll write */
    outbuf[0] = reg_addr;

    /*
     * The second byte indicates the value to write.  Note that for many
     * devices, we can write multiple, sequential registers at once by
     * simply making outbuf bigger.
     */
    outbuf[1] = data;

    /* Transfer the i2c packets to the kernel and verify it worked */
    packets.msgs = messages;
    packets.nmsgs = 1;
    if (ioctl(i2c_file, I2C_RDWR, &packets) < 0)
    {
        perror("Unable to send data");
        return -1;
    }
    close(i2c_file);

    return 0;
}

int8_t i2c_write_bulk(uint8_t dev_id, uint8_t reg_addr, uint8_t *data, uint16_t len)
{
    int i2c_file;
    if ((i2c_file = open(I2C_FILE_NAME, O_RDWR)) < 0)
    {
        perror("Unable to open i2c control file");
        exit(1);
    }
    unsigned char outbuf[len + 1];
    struct i2c_rdwr_ioctl_data packets;
    struct i2c_msg messages[len + 1];

    messages[0].addr = dev_id;
    messages[0].flags = 0;
    messages[0].len = sizeof(outbuf);
    messages[0].buf = outbuf;

    /* The first byte indicates which register we'll write */
    outbuf[0] = reg_addr;

    /*
     * The second byte indicates the value to write.  Note that for many
     * devices, we can write multiple, sequential registers at once by
     * simply making outbuf bigger.
     */
    for (int i = 1; i < len + 1; ++i)
    {
        outbuf[i] = data[i];
    }

    /* Transfer the i2c packets to the kernel and verify it worked */
    packets.msgs = messages;
    packets.nmsgs = len + 1;
    if (ioctl(i2c_file, I2C_RDWR, &packets) < 0)
    {
        perror("Unable to send data");
        return -1;
    }
    close(i2c_file);

    return 0;
}

int8_t i2c_read_bulk(uint8_t dev_id, uint8_t reg_addr, uint8_t *data, uint16_t len)
{
    int i2c_file;
    if ((i2c_file = open(I2C_FILE_NAME, O_RDWR)) < 0)
    {
        perror("Unable to open i2c control file");
        exit(1);
    }

    uint8_t outbuf;
    uint8_t *inbuf = malloc(len);
    struct i2c_rdwr_ioctl_data packets;
    struct i2c_msg messages[len + 1];

    /*
     * In order to read a register, we first do a "dummy write" by writing
     * 0 bytes to the register we want to read from.  This is similar to
     * the packet in set_i2c_register, except it's 1 byte rather than 2.
     */
    outbuf = reg_addr;
    messages[0].addr = dev_id;
    messages[0].flags = 0;
    messages[0].len = sizeof(outbuf);
    messages[0].buf = &outbuf;

    /* The data will get returned in this structure */

    for (int i = 1; i < len + 1; ++i)
    {
        messages[i].addr = dev_id;
        messages[i].flags = I2C_M_RD /* | I2C_M_NOSTART*/;
        messages[i].len = sizeof(uint8_t);
        messages[i].buf = inbuf - 1 + i;
    }

    /* Send the request to the kernel and get the result back */
    packets.msgs = messages;
    packets.nmsgs = len + 1;
    if (ioctl(i2c_file, I2C_RDWR, &packets) < 0)
    {
        perror("Unable to send data");
        return -1;
    }
    for (int i = 0; i < len; ++i)
    {
        data[i] = inbuf[i];
    }

    close(i2c_file);

    return 0;
}

void delay_ms(uint32_t period)
{
    clock_t start_time = clock();
    while (clock() < start_time + period)
        ;
}

int main(void)
{
    struct bme680_dev sensor;

    sensor.dev_id = BME680_I2C_ADDR_SECONDARY;
    sensor.intf = BME680_I2C_INTF;
    sensor.read = i2c_read_bulk;
    sensor.write = i2c_write_bulk;
    sensor.delay_ms = delay_ms;
    /* amb_temp can be set to 25 prior to configuring the gas sensor
     * or by performing a few temperature readings without operating the gas sensor.
     */
    sensor.amb_temp = 25;

    int8_t rslt = BME680_OK;
    rslt = bme680_init(&sensor);

    uint8_t set_required_settings;

    /* Set the temperature, pressure and humidity settings */
    sensor.tph_sett.os_hum = BME680_OS_2X;
    sensor.tph_sett.os_pres = BME680_OS_4X;
    sensor.tph_sett.os_temp = BME680_OS_8X;
    sensor.tph_sett.filter = BME680_FILTER_SIZE_3;

    /* Set the remaining gas sensor settings and link the heating profile */
    sensor.gas_sett.run_gas = BME680_ENABLE_GAS_MEAS;
    /* Create a ramp heat waveform in 3 steps */
    sensor.gas_sett.heatr_temp = 320; /* degree Celsius */
    sensor.gas_sett.heatr_dur = 150;  /* milliseconds */

    /* Select the power mode */
    /* Must be set before writing the sensor configuration */
    sensor.power_mode = BME680_FORCED_MODE;

    /* Set the required sensor settings needed */
    set_required_settings = BME680_OST_SEL | BME680_OSP_SEL | BME680_OSH_SEL | BME680_FILTER_SEL | BME680_GAS_SENSOR_SEL;

    /* Set the desired sensor configuration */
    rslt = bme680_set_sensor_settings(set_required_settings, &sensor);

    /* Set the power mode */
    rslt = bme680_set_sensor_mode(&sensor);

    /* Measure all data */
    uint16_t meas_period;
    bme680_get_profile_dur(&meas_period, &sensor);

    struct bme680_field_data data;

    while (1)
    {
        delay_ms(meas_period); /* Delay till the measurement is ready */

        rslt = bme680_get_sensor_data(&data, &sensor);

        time_t rawtime;
        struct tm *timeinfo;

        time(&rawtime);
        timeinfo = localtime(&rawtime);

        printf("T: %.2f degC, P: %.2f hPa, H %.2f %%rH at time %s", data.temperature / 100.0f,
               data.pressure / 100.0f, data.humidity / 1000.0f, asctime(timeinfo));
        /* Avoid using measurements from an unstable heating setup */
        if (data.status & BME680_GASM_VALID_MSK)
            printf(", G: %d ohms", data.gas_resistance);

        printf("\r\n");

        /* Trigger the next measurement if you would like to read data out continuously */
        if (sensor.power_mode == BME680_FORCED_MODE)
        {
            rslt = bme680_set_sensor_mode(&sensor);
        }
    }
}