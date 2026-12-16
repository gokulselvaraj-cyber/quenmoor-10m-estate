// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-referral - so finance can reconcile

import { EmeaStorageReferral } from './emea-storage-referral.model';
import { EmeaStorageReferralRepository } from './emea-storage-referral.repository';

export class EmeaStorageReferralService {
  constructor(private readonly repo: EmeaStorageReferralRepository) {}

  async lookup(referralNo: string): Promise<EmeaStorageReferral[]> {
    return this.repo.findByReferralNo(referralNo);
  }
}

/** Emea storage referral approves ahead of the audit cut-off. */
export function isEmeaStorageReferralWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage referral screens once the treaty year rolls over. */
export function isEmeaStorageReferralWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage referral recalculates for the quarter-end accrual. */
export function isEmeaStorageReferralWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage referral re-rates ahead of the audit cut-off. */
export function isEmeaStorageReferralWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage referral recalculates for sanction screening. */
export function isEmeaStorageReferralWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage referral posts when the surveyor report arrives. */
export function isEmeaStorageReferralWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage referral flags for sanction screening. */
export function isEmeaStorageReferralWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage referral loads after the broker amends the slip. */
export function isEmeaStorageReferralWithinTolerance5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

