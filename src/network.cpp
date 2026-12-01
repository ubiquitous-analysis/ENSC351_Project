#include <Arduino.h>
#include <WiFi.h>
#include <WiFiUdp.h>
#include "network.h"
#include "secrets.h"
#include "fob.h"

// Networking settings
static const char* ssid = SECRET_SSID;
static const char* password = SECRET_PASS;
static const char* targetIP = SECRET_TARGET_IP; // currently to Vivobook S14
static const int udpPort = 12345;
static WiFiUDP udp;

// Creating Mutex handle
static SemaphoreHandle_t udpMutex = NULL;

static void wifi_rebind_udp(void) {
	if (xSemaphoreTake(udpMutex, pdMS_TO_TICKS(100)) == pdTRUE) { // lock Mutex
		Serial.println("UDP disconnected. Attempting to reconnect...");
		udp.stop();
		udp.begin(udpPort);
		xSemaphoreGive(udpMutex); // unlock mutex
		Serial.println("UDP reconencted");
	}
}

void network_init(void) {
    // Initializing serial monitor
	Serial.begin(115200);

	// Initializing Mutex
	udpMutex = xSemaphoreCreateMutex();
	if (udpMutex == NULL) {
		Serial.println("UDP Mutex creation failed");
	}

	// Wifi setup
	WiFi.mode(WIFI_STA); // Station mode (can declare as Access Point (AP) if needed)
	WiFi.setSleep(false);
	WiFi.begin(ssid, password);
	while (WiFi.status() != WL_CONNECTED) {
    	delay(1000);
    	Serial.println("Connecting to WiFi...");
	}
	Serial.print("WiFi connected. IP Address: ");
	Serial.println(WiFi.localIP());

	// UDP setup
	udp.begin(udpPort);
}

void keepWiFirunning(void) {
	// Credit to Simply Explained for background WiFi connection guide
	// https://www.youtube.com/watch?v=YSGPcm-qxDA
		if (WiFi.status() == WL_CONNECTED) {
			return;
		}

		// If WiFi disconnected, attempt to reconnect
		Serial.println("WiFi disconnected. Attempting to reconnect...");
		WiFi.mode(WIFI_STA); // Station mode (can declare as Access Point (AP) if needed)
		WiFi.disconnect(false, false); // clear previous wifi state
		WiFi.begin(ssid, password);

		// Must set timer to retry wifi connection
		unsigned long timestampMs = millis();
		while (WiFi.status() != WL_CONNECTED && (millis() - timestampMs) < 20000) { // counts for 20 seconds to reestablish wifi ocnnection
			vTaskDelay(pdMS_TO_TICKS(1000));
			Serial.println("Connecting to WiFi...");
		}
		
		if (WiFi.status() == WL_CONNECTED) {
			Serial.print("WiFi connected. IP Address: ");
			Serial.println(WiFi.localIP());
			wifi_rebind_udp();
		} else {
			Serial.println("WiFi reconnected timed out. Retrying...");
		}
}

bool network_send_rfid(unsigned long tag) {
    if (WiFi.status() != WL_CONNECTED) {
        Serial.println("WiFi not connected. Cannot send UDP.");
        return false;
    }

	if (xSemaphoreTake(udpMutex, pdMS_TO_TICKS(100)) == pdTRUE) {
		// UDP integration to send packets on local network
		udp.beginPacket(targetIP, udpPort);
		udp.printf("RFID_TAG:%lu | P_TWO\n", tag);

		bool success = (udp.endPacket() == 1);
		Serial.println(success ? "RFID: UDP packet sent successfully" : "RFID: UDP transmission failed");

		xSemaphoreGive(udpMutex); // Always released
		return success;
	}
	return false;
}

bool network_send_breakbeam(bool broken) {
	if (WiFi.status() != WL_CONNECTED) {
        Serial.println("WiFi not connected. Cannot send UDP.");
        return false;
    }

	if (xSemaphoreTake(udpMutex, pdMS_TO_TICKS(100)) == pdTRUE) {
		// UDP integration to send packets on local network
		udp.beginPacket(targetIP, udpPort);
		udp.printf("BREAKBEAM STATUS:%s | P_TWO\n", broken ? "BROKEN" : "UNBROKEN");

		bool success = (udp.endPacket() == 1);
		Serial.println(success ? "BB: UDP packet sent successfully" : "BB: UDP transmission failed");
		
		xSemaphoreGive(udpMutex); // Always released
		return success;
	}
	return false;
}

bool network_send_hitDetector(bool hit) {
	if (WiFi.status() != WL_CONNECTED) {
        Serial.println("WiFi not connected. Cannot send UDP.");
        return false;
    }

	if (xSemaphoreTake(udpMutex, pdMS_TO_TICKS(100)) == pdTRUE) {
		// UDP integration to send packets on local network
		udp.beginPacket(targetIP, udpPort);
		udp.printf("HIT DETECTED:%s | P_TWO\n", hit ? "YES" : "NO");

		bool success = (udp.endPacket() == 1);
		Serial.println(success ? "Accel: UDP packet sent successfully" : "Accel: UDP transmission failed");
		
		xSemaphoreGive(udpMutex); // Always released
		return success;
	}
	return false;
}

bool network_send_ultrasonic(const int distances[2]) {
	if (WiFi.status() != WL_CONNECTED) {
        Serial.println("WiFi not connected. Cannot send UDP.");
        return false;
    }

	if (xSemaphoreTake(udpMutex, pdMS_TO_TICKS(100)) == pdTRUE) {
		// UDP integration to send packets on local network
		udp.beginPacket(targetIP, udpPort);
		udp.printf("ULTRASONIC SENSOR DISTANCES:%d, %d | P_TWO\n", distances[0], distances[1]);

		bool success = (udp.endPacket() == 1);
		Serial.println(success ? "US: UDP packet sent successfully" : "US: UDP transmission failed");
		
		xSemaphoreGive(udpMutex); // Always released
		return success;
	}
	return false;
}

bool network_send_fob(enum fobSignal signal) {
	if (WiFi.status() != WL_CONNECTED) {
        Serial.println("WiFi not connected. Cannot send UDP.");
        return false;
    }

	if (xSemaphoreTake(udpMutex, pdMS_TO_TICKS(100)) == pdTRUE) {
		// UDP integration to send packets on local network
		udp.beginPacket(targetIP, udpPort);
		udp.printf("FOB KEY PRESSED: %d | P_TWO\n", signal);

		bool success = (udp.endPacket() == 1);
		Serial.println(success ? "FOB: UDP packet sent successfully" : "FOB: UDP transmission failed");
		
		xSemaphoreGive(udpMutex); // Always released
		return success;
	}
	return false;
}