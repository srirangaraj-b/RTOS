/*
 * MFRC522 RFID reader demo (Zephyr, SPI)
 *
 * Detects a MIFARE Classic card (4-byte UID), authenticates block 4 with the
 * default Key A, writes a 16-byte string and reads it back.
 */

#include <zephyr/kernel.h>
#include <zephyr/drivers/spi.h>
#include <string.h>

#define RFID_NODE       DT_NODELABEL(mysensor)

/* MFRC522 registers */
#define REG_COMMAND     0x01
#define REG_COM_IRQ     0x04
#define REG_ERROR       0x06
#define REG_STATUS2     0x08
#define REG_FIFO_DATA       0x09
#define REG_FIFO_LEVEL      0x0A
#define REG_BIT_FRAMING     0x0D
#define REG_TX_CONTROL      0x14
#define REG_TX_ASK      0x15
#define REG_MODE        0x11
#define REG_T_MODE      0x2A
#define REG_T_PRESCALER     0x2B
#define REG_T_RELOAD_H      0x2C
#define REG_T_RELOAD_L      0x2D

/* MFRC522 commands */
#define CMD_IDLE        0x00
#define CMD_TRANSCEIVE      0x0C
#define CMD_AUTHENTICATE    0x0E
#define CMD_SOFT_RESET      0x0F

/* Card (PICC) commands */
#define PICC_REQA       0x26
#define PICC_SELECT     0x93
#define PICC_AUTH_KEY_A     0x60
#define PICC_READ       0x30
#define PICC_WRITE      0xA0
#define PICC_ACK        0x0A

/* Register bit masks */
#define IRQ_CLEAR_ALL       0x7F
#define IRQ_RX_OR_IDLE      0x30
#define FIFO_FLUSH      0x80
#define START_SEND      0x80
#define ERROR_FATAL     0x1B
#define STATUS2_CRYPTO_ON   0x08

#define DATA_BLOCK      4
#define BLOCK_SIZE      16

static const struct spi_dt_spec spi = SPI_DT_SPEC_GET(RFID_NODE, SPI_OP_MODE_MASTER | SPI_WORD_SET(8) | SPI_TRANSFER_MSB); //Mode 0 

/* ---------- Register access ---------- */

static void reg_write(uint8_t reg, uint8_t val)
{
    uint8_t tx[2] = { (reg << 1) & 0x7E, val };
    struct spi_buf buf = { .buf = tx, .len = sizeof(tx) };
    struct spi_buf_set set = { .buffers = &buf, .count = 1 };

    spi_write_dt(&spi, &set);
}

static uint8_t reg_read(uint8_t reg)
{
    uint8_t tx[2] = { ((reg << 1) & 0x7E) | 0x80, 0 };
    uint8_t rx[2] = { 0 };
    struct spi_buf tx_buf = { .buf = tx, .len = sizeof(tx) };
    struct spi_buf rx_buf = { .buf = rx, .len = sizeof(rx) };
    struct spi_buf_set tx_set = { .buffers = &tx_buf, .count = 1 };
    struct spi_buf_set rx_set = { .buffers = &rx_buf, .count = 1 };

    spi_transceive_dt(&spi, &tx_set, &rx_set);

    return rx[1];
}

static void fifo_load(const uint8_t *data, size_t len)
{
    reg_write(REG_COMMAND, CMD_IDLE);
    reg_write(REG_COM_IRQ, IRQ_CLEAR_ALL);
    reg_write(REG_FIFO_LEVEL, FIFO_FLUSH);

    for (size_t i = 0; i < len; i++) {
        reg_write(REG_FIFO_DATA, data[i]);
    }
}

/* ---------- Card communication ---------- */

/* Compute CRC_A over data[0..len-1] and append it at data[len], data[len+1] */
static void append_crc(uint8_t *data, size_t len)
{
    uint16_t crc = 0x6363;

    for (size_t i = 0; i < len; i++) {
        uint8_t ch = data[i] ^ (crc & 0xFF);

        ch ^= ch << 4;
        crc = (crc >> 8) ^ (ch << 8) ^ (ch << 3) ^ (ch >> 4);
    }

    data[len] = crc & 0xFF;
    data[len + 1] = crc >> 8;
}

/* Send data to the card and collect the reply. Returns reply length or -1 */
static int transceive(const uint8_t *tx, size_t tx_len,
              uint8_t *rx, size_t rx_max, uint8_t last_bits)
{
    uint8_t irq = 0;
    size_t len;

    fifo_load(tx, tx_len);

    reg_write(REG_BIT_FRAMING, last_bits);
    reg_write(REG_COMMAND, CMD_TRANSCEIVE);
    reg_write(REG_BIT_FRAMING, last_bits | START_SEND);

    for (int i = 0; i < 50 && !(irq & IRQ_RX_OR_IDLE); i++) {
        k_msleep(1);
        irq = reg_read(REG_COM_IRQ);
    }

    if (!(irq & IRQ_RX_OR_IDLE) || (reg_read(REG_ERROR) & ERROR_FATAL)) {
        return -1;
    }

    len = reg_read(REG_FIFO_LEVEL);
    if (len > rx_max) {
        return -1;
    }

    for (size_t i = 0; i < len; i++) {
        rx[i] = reg_read(REG_FIFO_DATA);
    }

    return len;
}

/* Add CRC to a command frame, send it and check for the ACK nibble */
static int send_with_ack(uint8_t *frame, size_t len)
{
    uint8_t rx[1];

    append_crc(frame, len);

    if (transceive(frame, len + 2, rx, sizeof(rx), 0) != 1) {
        return -1;
    }

    return ((rx[0] & 0x0F) == PICC_ACK) ? 0 : -1;
}

/* ---------- Reader and card operations ---------- */

static void rfid_init(void)
{
    reg_write(REG_COMMAND, CMD_SOFT_RESET);
    k_msleep(50);

    /* Timer: auto-start, ~25 ms timeout */
    reg_write(REG_T_MODE, 0x80);
    reg_write(REG_T_PRESCALER, 0xA9);
    reg_write(REG_T_RELOAD_H, 0x03);
    reg_write(REG_T_RELOAD_L, 0xE8);

    reg_write(REG_TX_ASK, 0x40);
    reg_write(REG_MODE, 0x3D);

    /* Antenna on */
    reg_write(REG_TX_CONTROL, reg_read(REG_TX_CONTROL) | 0x03);
}

/* Detect a card, read its 4-byte UID and select it */
static int card_select(uint8_t uid[4])
{
    uint8_t rx[5];
    uint8_t reqa = PICC_REQA;
    uint8_t anticoll[2] = { PICC_SELECT, 0x20 };
    uint8_t select[9] = { PICC_SELECT, 0x70 };

    if (transceive(&reqa, 1, rx, sizeof(rx), 7) < 0) {
        return -1;
    }

    if (transceive(anticoll, sizeof(anticoll), rx, sizeof(rx), 0) != 5) {
        return -1;
    }

    /* Reject bad checksum and 7-byte UIDs (cascade tag 0x88) */
    if ((rx[0] ^ rx[1] ^ rx[2] ^ rx[3]) != rx[4] || rx[0] == 0x88) {
        return -1;
    }

    memcpy(uid, rx, 4);
    memcpy(&select[2], rx, 5);
    append_crc(select, 7);

    return (transceive(select, sizeof(select), rx, sizeof(rx), 0) == 3) ? 0 : -1;
}

/* Log in to DATA_BLOCK using the default Key A (FF FF FF FF FF FF) */
static int card_authenticate(const uint8_t uid[4])
{
    uint8_t frame[12] = { PICC_AUTH_KEY_A, DATA_BLOCK,
                  0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF };

    memcpy(&frame[8], uid, 4);
    fifo_load(frame, sizeof(frame));

    reg_write(REG_COMMAND, CMD_AUTHENTICATE);
    k_msleep(10);

    return (reg_read(REG_STATUS2) & STATUS2_CRYPTO_ON) ? 0 : -1;
}

static void card_stop_crypto(void)
{
    reg_write(REG_STATUS2, reg_read(REG_STATUS2) & ~STATUS2_CRYPTO_ON);
}

static int card_write_block(const uint8_t data[BLOCK_SIZE])
{
    uint8_t cmd[4] = { PICC_WRITE, DATA_BLOCK };
    uint8_t packet[BLOCK_SIZE + 2];

    memcpy(packet, data, BLOCK_SIZE);

    if (send_with_ack(cmd, 2) != 0) {
        return -1;
    }

    return send_with_ack(packet, BLOCK_SIZE);
}

static int card_read_block(uint8_t data[BLOCK_SIZE])
{
    uint8_t cmd[4] = { PICC_READ, DATA_BLOCK };
    uint8_t rx[BLOCK_SIZE + 2];

    append_crc(cmd, 2);

    if (transceive(cmd, sizeof(cmd), rx, sizeof(rx), 0) != sizeof(rx)) {
        return -1;
    }

    memcpy(data, rx, BLOCK_SIZE);

    return 0;
}

/* ---------- Application ---------- */

int main(void)
{
    uint8_t uid[4];
    uint8_t message[BLOCK_SIZE] = "Hello Zephyr";
    uint8_t readback[BLOCK_SIZE + 1] = { 0 };

    if (!spi_is_ready_dt(&spi)) {
        printk("SPI not ready!\n");
        return 0;
    }

    rfid_init();
    printk("MFRC522 ready. Scan your card.\n");

    while (1) {
        if (card_select(uid) == 0) {
            printk("Card detected\n");

            if (card_authenticate(uid) != 0) {
                printk("Authentication failed\n");
            } else {
                printk("Write %s\n",
                       card_write_block(message) ? "failed" : "ok");

                if (card_read_block(readback) == 0) {
                    printk("Read: %s\n", readback);
                }

                card_stop_crypto();
            }

            k_msleep(1500);
        }

        k_msleep(100);
    }
}