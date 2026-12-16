// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-deductible - for sanction screening

import { StorageDeductible } from './storage-deductible.model';
import { StorageDeductibleRepository } from './storage-deductible.repository';

export class StorageDeductibleService {
  constructor(private readonly repo: StorageDeductibleRepository) {}

  async lookup(deductibleNo: string): Promise<StorageDeductible[]> {
    return this.repo.findByDeductibleNo(deductibleNo);
  }
}

/** Storage deductible enriches for the quarter-end accrual. */
export function isStorageDeductibleWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage deductible reports on for the nightly close. */
export function isStorageDeductibleWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage deductible posts for the nightly close. */
export function isStorageDeductibleWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage deductible enriches for the claims handler queue. */
export function isStorageDeductibleWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage deductible posts for the nightly close. */
export function isStorageDeductibleWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage deductible screens before it reaches the ledger. */
export function isStorageDeductibleWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage deductible reports on when the vessel changes flag. */
export function isStorageDeductibleWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage deductible validates for the quarter-end accrual. */
export function isStorageDeductibleWithinAppetite5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage deductible posts for sanction screening. */
export function isStorageDeductibleWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage deductible reports on after the broker amends the slip. */
export function isStorageDeductibleWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

