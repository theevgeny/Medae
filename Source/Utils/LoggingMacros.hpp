#pragma once

#include <spdlog/spdlog.h>

#ifdef DEBUG

#include "Macros.hpp"

#define SPD_INFO(log) spdlog::info(std::string(FILEPOINT) " " + log);
#define SPD_INFOM(log, logs...) spdlog::info(std::string(FILEPOINT) " " + log, logs);

#define SPD_DEBUG(log) spdlog::debug(std::string(FILEPOINT) " " + log);
#define SPD_DEBUGM(log, logs...) spdlog::debug(std::string(FILEPOINT) " " + log, logs);

#define SPD_WARN(log) spdlog::warn(std::string(FILEPOINT) " " + log);
#define SPD_WARNM(log, logs...) spdlog::warn(std::string(FILEPOINT) " " + log, logs);

#define SPD_ERROR(log) spdlog::error(std::string(FILEPOINT) " " + log);
#define SPD_ERRORM(log, logs...) spdlog::error(std::string(FILEPOINT) " " + log, logs);

#define SPD_CRITICAL(log)                                                                                              \
	spdlog::critical(std::string(FILEPOINT) " " + log);                                                                \
	std::abort();
#define SPD_CRITICALM(log, logs...)                                                                                    \
	spdlog::critical(std::string(FILEPOINT) " " + log, logs);                                                          \
	std::abort();

#else

#define SPD_INFO(log) spdlog::info(log);
#define SPD_INFOM(log, logs...) spdlog::info(log, logs);

#define SPD_DEBUG(log) spdlog::debug(log);
#define SPD_DEBUGM(log, logs...) spdlog::debug(log, logs);

#define SPD_WARN(log) spdlog::warn(log);
#define SPD_WARNM(log, logs...) spdlog::warn(log, logs);

#define SPD_ERROR(log) spdlog::error(log);
#define SPD_ERRORM(log, logs...) spdlog::error(log, logs);

#define SPD_CRITICAL(log)                                                                                              \
	spdlog::critical(log);                                                                                             \
	std::abort();
#define SPD_CRITICALM(log, logs...)                                                                                    \
	spdlog::critical(log, logs);                                                                                       \
	std::abort();

#endif