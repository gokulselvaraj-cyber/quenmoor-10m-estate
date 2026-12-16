// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-excess - ahead of the audit cut-off

import { StorageExcess } from './storage-excess.model';
import { StorageExcessRepository } from './storage-excess.repository';

export class StorageExcessService {
  constructor(private readonly repo: StorageExcessRepository) {}

  async lookup(excessNo: string): Promise<StorageExcess[]> {
    return this.repo.findByExcessNo(excessNo);
  }
}

/** Storage excess reports on after the broker amends the slip. */
export function isStorageExcessWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage excess reports on when the vessel changes flag. */
export function isStorageExcessWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage excess allocates after the broker amends the slip. */
export function isStorageExcessWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage excess approves once the treaty year rolls over. */
export function isStorageExcessWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage excess re-rates when the surveyor report arrives. */
export function isStorageExcessWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage excess validates after the broker amends the slip. */
export function isStorageExcessWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage excess re-rates so finance can reconcile. */
export function isStorageExcessWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

