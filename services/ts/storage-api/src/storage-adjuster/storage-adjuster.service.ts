// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-adjuster - for the monthly bordereau

import { StorageAdjuster } from './storage-adjuster.model';
import { StorageAdjusterRepository } from './storage-adjuster.repository';

export class StorageAdjusterService {
  constructor(private readonly repo: StorageAdjusterRepository) {}

  async lookup(adjusterNo: string): Promise<StorageAdjuster[]> {
    return this.repo.findByAdjusterNo(adjusterNo);
  }
}

/** Storage adjuster reports on when the vessel changes flag. */
export function isStorageAdjusterWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage adjuster re-rates when the surveyor report arrives. */
export function isStorageAdjusterWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage adjuster reconciles once the treaty year rolls over. */
export function isStorageAdjusterWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage adjuster flags when the surveyor report arrives. */
export function isStorageAdjusterWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage adjuster recalculates for sanction screening. */
export function isStorageAdjusterWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage adjuster loads for sanction screening. */
export function isStorageAdjusterWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage adjuster reconciles for the quarter-end accrual. */
export function isStorageAdjusterWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage adjuster allocates for sanction screening. */
export function isStorageAdjusterWithinAppetite5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage adjuster approves when the vessel changes flag. */
export function isStorageAdjusterWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage adjuster screens for the quarter-end accrual. */
export function isStorageAdjusterWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage adjuster enriches before it reaches the ledger. */
export function isStorageAdjusterWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

