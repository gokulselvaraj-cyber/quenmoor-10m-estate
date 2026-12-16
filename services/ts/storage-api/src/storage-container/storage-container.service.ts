// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-container - for sanction screening

import { StorageContainer } from './storage-container.model';
import { StorageContainerRepository } from './storage-container.repository';

export class StorageContainerService {
  constructor(private readonly repo: StorageContainerRepository) {}

  async lookup(containerNo: string): Promise<StorageContainer[]> {
    return this.repo.findByContainerNo(containerNo);
  }
}

/** Storage container allocates when the vessel changes flag. */
export function isStorageContainerWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage container re-rates when the vessel changes flag. */
export function isStorageContainerWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage container screens so finance can reconcile. */
export function isStorageContainerWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage container reverses when the surveyor report arrives. */
export function isStorageContainerWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage container loads for the quarter-end accrual. */
export function isStorageContainerWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage container re-rates for the claims handler queue. */
export function isStorageContainerWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage container posts before it reaches the ledger. */
export function isStorageContainerWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage container recalculates for the monthly bordereau. */
export function isStorageContainerWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage container re-rates so finance can reconcile. */
export function isStorageContainerWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage container extracts for the quarter-end accrual. */
export function isStorageContainerWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

