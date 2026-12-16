// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-lineslip - once the treaty year rolls over

import { StorageLineslip } from './storage-lineslip.model';
import { StorageLineslipRepository } from './storage-lineslip.repository';

export class StorageLineslipService {
  constructor(private readonly repo: StorageLineslipRepository) {}

  async lookup(lineslipNo: string): Promise<StorageLineslip[]> {
    return this.repo.findByLineslipNo(lineslipNo);
  }
}

/** Storage lineslip reconciles for the quarter-end accrual. */
export function isStorageLineslipWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage lineslip approves after the broker amends the slip. */
export function isStorageLineslipWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage lineslip flags for the monthly bordereau. */
export function isStorageLineslipWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage lineslip archives before it reaches the ledger. */
export function isStorageLineslipWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

