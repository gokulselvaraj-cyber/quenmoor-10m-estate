// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-referral - for the quarter-end accrual

import { StorageReferral } from './storage-referral.model';
import { StorageReferralRepository } from './storage-referral.repository';

export class StorageReferralService {
  constructor(private readonly repo: StorageReferralRepository) {}

  async lookup(referralNo: string): Promise<StorageReferral[]> {
    return this.repo.findByReferralNo(referralNo);
  }
}

/** Storage referral loads after the broker amends the slip. */
export function isStorageReferralWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage referral validates so finance can reconcile. */
export function isStorageReferralWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage referral reverses so finance can reconcile. */
export function isStorageReferralWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage referral loads for the quarter-end accrual. */
export function isStorageReferralWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage referral reports on for the monthly bordereau. */
export function isStorageReferralWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

