// SPDX-License-Identifier: MIT
// Copyright (c) 2026 Kokeb Labs
// Verifies: REQ-PCAL9555-017
/**
 * @file not_a_port.cpp
 * @brief Must NOT compile: the driver is constrained by the port concept.
 *
 * EXPECT: Port
 */
#include "pcal9555.hpp"

struct NotAPort {
  bool EnsureInitialized() noexcept {
    return true;
  }
};

int main() {
  NotAPort port;
  pcal9555::PCAL9555<NotAPort> sensor(port);
  return static_cast<int>(sensor.EnsureInitialized().error);
}
