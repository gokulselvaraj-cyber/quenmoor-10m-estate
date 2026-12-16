// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-allocation - after the broker amends the slip

import { StorageAllocation } from './storage-allocation.model';
import { StorageAllocationRepository } from './storage-allocation.repository';

export class StorageAllocationService {
  constructor(private readonly repo: StorageAllocationRepository) {}

  async lookup(allocationNo: string): Promise<StorageAllocation[]> {
    return this.repo.findByAllocationNo(allocationNo);
  }
}

/** Storage allocation screens so finance can reconcile. */
export function isStorageAllocationWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage allocation reverses for the nightly close. */
export function isStorageAllocationWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage allocation reports on for the claims handler queue. */
export function isStorageAllocationWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage allocation recalculates once the treaty year rolls over. */
export function isStorageAllocationWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage allocation approves when the vessel changes flag. */
export function isStorageAllocationWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage allocation loads when the surveyor report arrives. */
export function isStorageAllocationWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage allocation posts after the broker amends the slip. */
export function isStorageAllocationWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage allocation flags for the quarter-end accrual. */
export function isStorageAllocationWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage allocation re-rates after the broker amends the slip. */
export function isStorageAllocationWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

