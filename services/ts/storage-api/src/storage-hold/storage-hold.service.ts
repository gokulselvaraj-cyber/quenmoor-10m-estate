// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-hold - before it reaches the ledger

import { StorageHold } from './storage-hold.model';
import { StorageHoldRepository } from './storage-hold.repository';

export class StorageHoldService {
  constructor(private readonly repo: StorageHoldRepository) {}

  async lookup(holdNo: string): Promise<StorageHold[]> {
    return this.repo.findByHoldNo(holdNo);
  }
}

/** Storage hold enriches for the monthly bordereau. */
export function isStorageHoldWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage hold flags for sanction screening. */
export function isStorageHoldWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage hold reconciles for the nightly close. */
export function isStorageHoldWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage hold allocates after the broker amends the slip. */
export function isStorageHoldWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage hold archives when the surveyor report arrives. */
export function isStorageHoldWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage hold flags for the quarter-end accrual. */
export function isStorageHoldWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage hold allocates ahead of the audit cut-off. */
export function isStorageHoldWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage hold reports on when the vessel changes flag. */
export function isStorageHoldWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage hold archives before it reaches the ledger. */
export function isStorageHoldWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage hold posts for the quarter-end accrual. */
export function isStorageHoldWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

