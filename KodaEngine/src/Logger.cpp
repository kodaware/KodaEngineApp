#include "Logger/Logger.h"
#include <iostream>
#include <chrono>

std::vector<LogEntry> Logger::_messages;

std::string CurrentDateTimeToString() {
	std::time_t now = std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());
	struct tm timeinfo;
	localtime_s(&timeinfo, &now);
	std::string output(30, '\0');
	std::strftime(&output[0], output.size(), "%Y-%m-%d %H:%M:%S", &timeinfo);
	return output;
}

void Logger::Log(const std::string& message) {
	LogEntry logEntry;
	logEntry.type = LOG_INFO;
	logEntry.message = "LOG: [" + CurrentDateTimeToString() + "]: " + message;
	// LOG: 2024-11-02 12:00:00: Message
	std::cout << "\x1B[32m" << logEntry.message << "\033[0m" << std::endl;
	_messages.push_back(logEntry);
}

void Logger::Err(const std::string& message) {
	LogEntry logEntry;
	logEntry.type = LOG_ERROR;
	logEntry.message = "ERR: [" + CurrentDateTimeToString() + "]: " + message;
	// ERR: 2024-11-02 12:00:00: Message
	std::cout << "\x1B[91m" << logEntry.message << "\033[0m" << std::endl;
	_messages.push_back(logEntry);
}