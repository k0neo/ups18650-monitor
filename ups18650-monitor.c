/*
 * ups18650-monitor
 * Version 0.1.0
 *
 * Read-only MAX17040 battery telemetry.
 * UPS-18650 Lite / Raspberry Pi
 */

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include "battery.h"
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <linux/i2c.h>
#include <linux/i2c-dev.h>
#include <time.h>

#define VERSION       "0.1.0"
#define I2C_DEVICE    "/dev/i2c-1"
#define GAUGE_ADDRESS 0x36

#define REG_VCELL     0x02
#define REG_SOC       0x04

static int read_register(int fd, uint8_t reg,
                         uint16_t *value)
{
    uint8_t data[2];

    struct i2c_msg messages[2] = {
        {
            .addr  = GAUGE_ADDRESS,
            .flags = 0,
            .len   = 1,
            .buf   = &reg
        },
        {
            .addr  = GAUGE_ADDRESS,
            .flags = I2C_M_RD,
            .len   = 2,
            .buf   = data
        }
    };

    struct i2c_rdwr_ioctl_data transfer = {
        .msgs  = messages,
        .nmsgs = 2
    };

    if (ioctl(fd, I2C_RDWR, &transfer) != 2) {
        return -1;
    }

    *value = ((uint16_t)data[0] << 8) | data[1];

    return 0;
}

int main(int argc, char **argv)
{
    int fd;
    int json = 0;
    uint16_t raw_voltage;
    uint16_t raw_soc;
    double voltage;
    double soc;
    time_t now;
    struct tm *utc;
    char timestamp[32];

    if (argc == 2) {
        if (strcmp(argv[1], "--json") == 0) {
            json = 1;
        } else if (strcmp(argv[1], "--version") == 0) {
            printf("ups18650-monitor %s\n", VERSION);
            return EXIT_SUCCESS;
        } else if (strcmp(argv[1], "--help") == 0) {
            printf("Usage: %s [--json|--version|--help]\n",
                   argv[0]);
            return EXIT_SUCCESS;
        } else {
            fprintf(stderr, "Unknown option: %s\n", argv[1]);
            return EXIT_FAILURE;
        }
    } else if (argc > 2) {
        fprintf(stderr, "Too many arguments\n");
        return EXIT_FAILURE;
    }

    fd = open(I2C_DEVICE, O_RDWR);

    if (fd < 0) {
        perror(I2C_DEVICE);
        return EXIT_FAILURE;
    }

    if (read_register(fd, REG_VCELL, &raw_voltage) < 0) {
        perror("Battery voltage read");
        close(fd);
        return EXIT_FAILURE;
    }

    if (read_register(fd, REG_SOC, &raw_soc) < 0) {
        perror("State of charge read");
        close(fd);
        return EXIT_FAILURE;
    }

    close(fd);

    voltage = battery_voltage(raw_voltage);
    soc = battery_soc(raw_soc);

    now = time(NULL);
    utc = gmtime(&now);

    if (utc == NULL ||
        strftime(timestamp, sizeof(timestamp),
                 "%Y-%m-%dT%H:%M:%SZ", utc) == 0) {
        fprintf(stderr, "Timestamp generation failed\n");
        return EXIT_FAILURE;
    }

    if (json) {
        printf("{\"timestamp\":\"%s\","
               "\"voltage\":%.4f,"
               "\"soc\":%.2f}\n",
               timestamp, voltage, soc);
    } else {
        printf("UPS-18650 Lite Battery Monitor\n");
        printf("Timestamp:        %s\n", timestamp);
        printf("Battery voltage:  %.4f V\n", voltage);
        printf("State of charge:  %.2f%%\n", soc);
    }

    return EXIT_SUCCESS;
}
