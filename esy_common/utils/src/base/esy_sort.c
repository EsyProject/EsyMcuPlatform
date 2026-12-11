/*
 * SPDX-FileCopyrightText: 2026 EsyProject contributors
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#include "esy_common/utils/base/esy_sort.h"

void esy_sort_u16(uint16_t *arr, size_t count) {
  if ((arr == NULL) || (count < 2u) ||
      count > SIZE_MAX / sizeof(*arr) ||
      (uintptr_t)arr % _Alignof(uint16_t) != 0u ||
      count * sizeof(*arr) > UINTPTR_MAX - (uintptr_t)arr) {
    return;
  }

  for (size_t i = 1u; i < count; ++i) {
    uint16_t value = arr[i];
    size_t j = i;

    while ((j > 0u) && (arr[j - 1u] > value)) {
      arr[j] = arr[j - 1u];
      --j;
    }

    arr[j] = value;
  }
}
