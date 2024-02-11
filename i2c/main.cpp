
#include <stdio.h>
#include <fcntl.h>
#include <linux/i2c-dev.h>
#include <linux/types.h>
#include <linux/i2c.h>
#include <cerrno>
#include <cstdint>

int init(const char *path, uint8_t devAddr)
{
    path = strdup(path);
    devAddr = devAddr;
    int fdiic = open(path, O_RDWR);
    if (fdiic < 0)
    {
        err(errno, "Tried to open '%s'", path);
        return IOEX_FAILURE;
    }
    return IOEX_SUCCESS;
}

int iicread(uint8_t regAddr, union i2c_smbus_data *value)
{
    if (ioctl(fdiic, I2C_SLAVE, devAddr) < 0)
    {
        IOEX_Debug("write Erro");
        return IOEX_FAILURE;
    }

    struct i2c_smbus_ioctl_data args;
    args.read_write = I2C_SMBUS_READ;
    args.command = regAddr;
    args.size = I2C_SMBUS_BYTE_DATA;
    args.data = value;

    return ioctl(fdiic, I2C_SMBUS, &args);
}

int iicwrite(uint8_t regAddr, union i2c_smbus_data *value)
{
    if (ioctl(fdiic, I2C_SLAVE, devAddr) < 0)
    {
        IOEX_Debug("write Erro");
        return IOEX_FAILURE;
    }

    struct i2c_smbus_ioctl_data args;
    args.read_write = I2C_SMBUS_WRITE;
    args.command = regAddr;
    args.size = I2C_SMBUS_BYTE_DATA;
    args.data = value;
    return ioctl(fdiic, I2C_SMBUS, &args);
}
