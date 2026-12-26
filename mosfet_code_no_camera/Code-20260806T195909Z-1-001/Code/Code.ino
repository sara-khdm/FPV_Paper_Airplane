// ============================================================
// FPV RC Paper Airplane Web Interface
// Camera: XIAO ESP32S3
// ============================================================

#include "esp_camera.h"
#include <WiFi.h>

// ============================================================
// Camera Model
// ============================================================

#define CAMERA_MODEL_XIAO_ESP32S3

// ============================================================
// WiFi Access Point Settings
// ============================================================

const char* ssid = "FPV Paper Plane";
const char* password = "maximagination";

// ============================================================
// Camera Pin Definitions
// ============================================================

#if defined(CAMERA_MODEL_XIAO_ESP32S3)

#define PWDN_GPIO_NUM    -1
#define RESET_GPIO_NUM   -1

#define XCLK_GPIO_NUM    10
#define SIOD_GPIO_NUM    40
#define SIOC_GPIO_NUM    39

#define Y9_GPIO_NUM      48
#define Y8_GPIO_NUM      11
#define Y7_GPIO_NUM      12
#define Y6_GPIO_NUM      14
#define Y5_GPIO_NUM      16
#define Y4_GPIO_NUM      18
#define Y3_GPIO_NUM      17
#define Y2_GPIO_NUM      15

#define VSYNC_GPIO_NUM   38
#define HREF_GPIO_NUM    47
#define PCLK_GPIO_NUM    13

#define LED_GPIO_NUM     21

#else

#error "Camera model not selected"

#endif

// ============================================================
// Motor Pins
// ============================================================

extern int gpLm = D2;   // Motor 1 - Left
extern int gpRm = D3;   // Motor 2 - Right

// ============================================================
// WiFi Address
// ============================================================

extern String WiFiAddr = "";

// ============================================================
// Camera Web Server
// ============================================================

void startCameraServer();

// ============================================================
// Setup
// ============================================================

void setup()
{
    // --------------------------------------------------------
    // Serial
    // --------------------------------------------------------

    Serial.begin(115200);
    //Serial.setDebugOutput(true);
    //Serial.println();

    // --------------------------------------------------------
    // Motor GPIO
    // --------------------------------------------------------

    pinMode(gpLm, OUTPUT);
    pinMode(gpRm, OUTPUT);

    // --------------------------------------------------------
    // Camera Configuration
    // --------------------------------------------------------
    /*
    camera_config_t config;

    // Camera LEDC
    config.ledc_channel = LEDC_CHANNEL_0;
    config.ledc_timer   = LEDC_TIMER_0;

    // Camera data pins
    config.pin_d0 = Y2_GPIO_NUM;
    config.pin_d1 = Y3_GPIO_NUM;
    config.pin_d2 = Y4_GPIO_NUM;
    config.pin_d3 = Y5_GPIO_NUM;
    config.pin_d4 = Y6_GPIO_NUM;
    config.pin_d5 = Y7_GPIO_NUM;
    config.pin_d6 = Y8_GPIO_NUM;
    config.pin_d7 = Y9_GPIO_NUM;

    // Camera clock
    config.pin_xclk  = XCLK_GPIO_NUM;
    config.pin_pclk  = PCLK_GPIO_NUM;
    config.pin_vsync = VSYNC_GPIO_NUM;
    config.pin_href  = HREF_GPIO_NUM;

    // Camera control
    config.pin_sscb_sda = SIOD_GPIO_NUM;
    config.pin_sscb_scl = SIOC_GPIO_NUM;

    config.pin_pwdn  = PWDN_GPIO_NUM;
    config.pin_reset = RESET_GPIO_NUM;
    */
    // --------------------------------------------------------
    // Camera Parameters
    // --------------------------------------------------------
    /*
    config.xclk_freq_hz = 20000000;

    config.pixel_format = PIXFORMAT_JPEG;

    config.frame_size = FRAMESIZE_UXGA;
    config.jpeg_quality = 12;

    config.fb_count = 1;

    config.grab_mode = CAMERA_GRAB_WHEN_EMPTY;
    config.fb_location = CAMERA_FB_IN_PSRAM;
    */
    // --------------------------------------------------------
    // PSRAM
    // --------------------------------------------------------
    /*
    if (psramFound())
    {
        config.jpeg_quality = 10;
        config.fb_count = 2;
        config.grab_mode = CAMERA_GRAB_LATEST;
    }
    else
    {
        config.frame_size = FRAMESIZE_SVGA;
        config.fb_location = CAMERA_FB_IN_DRAM;
    }
    */
    // --------------------------------------------------------
    // Initialize Camera
    // --------------------------------------------------------
    /*
    esp_err_t err = esp_camera_init(&config);

    if (err != ESP_OK)
    {
        Serial.printf(
            "Camera init failed with error 0x%x\n",
            err
        );

        return;
    }
    */
    // --------------------------------------------------------
    // Set Initial Frame Size
    // --------------------------------------------------------
    /*
    sensor_t* sensor = esp_camera_sensor_get();

    sensor->set_framesize(
        sensor,
        FRAMESIZE_QVGA
    );
    */
    // --------------------------------------------------------
    // Start WiFi Access Point
    // --------------------------------------------------------

    WiFi.softAP(
        ssid,
        password
    );

    IPAddress IP = WiFi.softAPIP();

    Serial.print("AP IP address: http://");
    Serial.println(IP);

    // --------------------------------------------------------
    // Start Camera Web Server
    // --------------------------------------------------------

    startCameraServer();

    // --------------------------------------------------------
    // Save WiFi IP Address
    // --------------------------------------------------------

    WiFiAddr = IP.toString();
}

// ============================================================
// Main Loop
// ============================================================

void loop()
{
    // Nothing required here.
}