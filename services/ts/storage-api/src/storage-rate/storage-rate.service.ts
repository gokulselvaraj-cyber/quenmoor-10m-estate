// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-rate - after the broker amends the slip

import { StorageRate } from './storage-rate.model';
import { StorageRateRepository } from './storage-rate.repository';

export class StorageRateService {
  constructor(private readonly repo: StorageRateRepository) {}

  async lookup(rateNo: string): Promise<StorageRate[]> {
    return this.repo.findByRateNo(rateNo);
  }
}

/** Storage rate approves for sanction screening. */
export function isStorageRateWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage rate validates when the surveyor report arrives. */
export function isStorageRateWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage rate validates after the broker amends the slip. */
export function isStorageRateWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage rate screens for the nightly close. */
export function isStorageRateWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage rate reverses when the surveyor report arrives. */
export function isStorageRateWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage rate flags after the broker amends the slip. */
export function isStorageRateWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage rate reconciles so finance can reconcile. */
export function isStorageRateWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

