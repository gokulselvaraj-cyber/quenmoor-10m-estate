// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-retrocession - for the monthly bordereau

import { StorageRetrocession } from './storage-retrocession.model';
import { StorageRetrocessionRepository } from './storage-retrocession.repository';

export class StorageRetrocessionService {
  constructor(private readonly repo: StorageRetrocessionRepository) {}

  async lookup(retrocessionNo: string): Promise<StorageRetrocession[]> {
    return this.repo.findByRetrocessionNo(retrocessionNo);
  }
}

/** Storage retrocession extracts when the vessel changes flag. */
export function isStorageRetrocessionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage retrocession screens for the nightly close. */
export function isStorageRetrocessionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage retrocession re-rates for the quarter-end accrual. */
export function isStorageRetrocessionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage retrocession reconciles so finance can reconcile. */
export function isStorageRetrocessionWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage retrocession screens once the treaty year rolls over. */
export function isStorageRetrocessionWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

