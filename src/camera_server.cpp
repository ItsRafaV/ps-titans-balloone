#include "camera_server.h"
#include "esp_camera.h"
#include "esp_http_server.h"

#include <Arduino.h>
#include <WiFi.h>

static constexpr int PWDN_GPIO_NUM = -1;
static constexpr int RESET_GPIO_NUM = -1;
static constexpr int XCLK_GPIO_NUM = 21;
static constexpr int SIOD_GPIO_NUM = 26;
static constexpr int SIOC_GPIO_NUM = 27;
static constexpr int Y9_GPIO_NUM = 35;
static constexpr int Y8_GPIO_NUM = 34;
static constexpr int Y7_GPIO_NUM = 39;
static constexpr int Y6_GPIO_NUM = 36;
static constexpr int Y5_GPIO_NUM = 19;
static constexpr int Y4_GPIO_NUM = 18;
static constexpr int Y3_GPIO_NUM = 5;
static constexpr int Y2_GPIO_NUM = 4;
static constexpr int VSYNC_GPIO_NUM = 25;
static constexpr int HREF_GPIO_NUM = 23;
static constexpr int PCLK_GPIO_NUM = 22;

static constexpr char STREAM_CONTENT_TYPE[] = "multipart/x-mixed-replace;boundary=123456789000000000000987654321";
static constexpr char STREAM_BOUNDARY[] = "\r\n--123456789000000000000987654321\r\n";
static constexpr char STREAM_PART[] = "Content-Type: image/jpeg\r\nContent-Length: %u\r\n\r\n";

static constexpr int STREAM_PORT = 81;

static httpd_handle_t streamServer = nullptr;

static esp_err_t streamHandler(httpd_req_t* request) {
    esp_err_t result = httpd_resp_set_type(request, STREAM_CONTENT_TYPE);
    if (result != ESP_OK) {
        return result;
    }

    httpd_resp_set_hdr(request, "Cache-Control", "no-store");

    char partHeader[64];

    while (true) {
        camera_fb_t* frame = esp_camera_fb_get();

        if (frame == nullptr) {
            Serial.println("Falha ao capturar frame da câmera.");
            return ESP_FAIL;
        }

        result = httpd_resp_send_chunk(
            request, STREAM_BOUNDARY, sizeof(STREAM_BOUNDARY) - 1
        );

        if (result == ESP_OK) {
            const int headerLength = snprintf(
                partHeader, sizeof(partHeader), STREAM_PART, frame -> len
            );
            result = httpd_resp_send_chunk(request, partHeader, headerLength);
        }

        if (result == ESP_OK) {
            result = httpd_resp_send_chunk(
                request, reinterpret_cast < const char* > (frame -> buf), frame -> len
            );
        }

        esp_camera_fb_return(frame);

        if (result != ESP_OK) {
            break;
        }
    }

    return result;
}

bool cameraServerBegin() {
    camera_config_t cameraConfig = {};
    cameraConfig.ledc_channel = LEDC_CHANNEL_0;
    cameraConfig.ledc_timer = LEDC_TIMER_0;
    cameraConfig.pin_d0 = Y2_GPIO_NUM;
    cameraConfig.pin_d1 = Y3_GPIO_NUM;
    cameraConfig.pin_d2 = Y4_GPIO_NUM;
    cameraConfig.pin_d3 = Y5_GPIO_NUM;
    cameraConfig.pin_d4 = Y6_GPIO_NUM;
    cameraConfig.pin_d5 = Y7_GPIO_NUM;
    cameraConfig.pin_d6 = Y8_GPIO_NUM;
    cameraConfig.pin_d7 = Y9_GPIO_NUM;
    cameraConfig.pin_xclk = XCLK_GPIO_NUM;
    cameraConfig.pin_pclk = PCLK_GPIO_NUM;
    cameraConfig.pin_vsync = VSYNC_GPIO_NUM;
    cameraConfig.pin_href = HREF_GPIO_NUM;
    cameraConfig.pin_sccb_sda = SIOD_GPIO_NUM;
    cameraConfig.pin_sccb_scl = SIOC_GPIO_NUM;
    cameraConfig.pin_pwdn = PWDN_GPIO_NUM;
    cameraConfig.pin_reset = RESET_GPIO_NUM;
    cameraConfig.xclk_freq_hz = 20000000;
    cameraConfig.pixel_format = PIXFORMAT_JPEG;
    cameraConfig.frame_size = FRAMESIZE_QVGA;
    cameraConfig.jpeg_quality = 32;
    cameraConfig.fb_count = 2;
    cameraConfig.grab_mode = CAMERA_GRAB_LATEST;
    cameraConfig.fb_location = CAMERA_FB_IN_PSRAM;

    const esp_err_t cameraResult = esp_camera_init(&cameraConfig);

    if (cameraResult != ESP_OK) {
        Serial.printf("Falha ao iniciar a câmera: 0x%x\n", cameraResult);
        return false;
    }

    httpd_config_t serverConfig = HTTPD_DEFAULT_CONFIG();
    serverConfig.server_port = STREAM_PORT;
    serverConfig.lru_purge_enable = true;

    const esp_err_t serverResult = httpd_start(&streamServer, &serverConfig);

    if (serverResult != ESP_OK) {
        Serial.printf("Falha ao iniciar o servidor de vídeo: 0x%x\n", serverResult);
        esp_camera_deinit();
        return false;
    }

    const httpd_uri_t streamUri = {
        .uri = "/stream",
        .method = HTTP_GET,
        .handler = streamHandler,
        .user_ctx = nullptr,
    };

    const esp_err_t handlerResult = httpd_register_uri_handler(streamServer, &streamUri);

    if (handlerResult != ESP_OK) {
        Serial.printf("Falha ao registrar /stream: 0x%x\n", handlerResult);
        httpd_stop(streamServer);
        streamServer = nullptr;
        esp_camera_deinit();
        return false;
    }

    Serial.printf(
        "Stream mjpeg disponível em http://%s:%d/stream\n",
        WiFi.softAPIP().toString().c_str(), STREAM_PORT
    );

    return true;
}
