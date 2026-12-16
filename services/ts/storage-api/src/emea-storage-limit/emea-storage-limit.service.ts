// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-limit - after the broker amends the slip

import { EmeaStorageLimit } from './emea-storage-limit.model';
import { EmeaStorageLimitRepository } from './emea-storage-limit.repository';

export class EmeaStorageLimitService {
  constructor(private readonly repo: EmeaStorageLimitRepository) {}

  async lookup(limitNo: string): Promise<EmeaStorageLimit[]> {
    return this.repo.findByLimitNo(limitNo);
  }
}

/** Emea storage limit re-rates for the claims handler queue. */
export function isEmeaStorageLimitWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage limit validates for the quarter-end accrual. */
export function isEmeaStorageLimitWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage limit recalculates after the broker amends the slip. */
export function isEmeaStorageLimitWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage limit archives once the treaty year rolls over. */
export function isEmeaStorageLimitWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage limit approves after the broker amends the slip. */
export function isEmeaStorageLimitWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

