// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-referral - for the quarter-end accrual

import { HullReferral } from './hull-referral.model';
import { HullReferralRepository } from './hull-referral.repository';

export class HullReferralService {
  constructor(private readonly repo: HullReferralRepository) {}

  async lookup(referralNo: string): Promise<HullReferral[]> {
    return this.repo.findByReferralNo(referralNo);
  }
}

/** Hull referral re-rates ahead of the audit cut-off. */
export function isHullReferralWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull referral allocates for the nightly close. */
export function isHullReferralWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull referral flags ahead of the audit cut-off. */
export function isHullReferralWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull referral allocates when the surveyor report arrives. */
export function isHullReferralWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull referral reverses before it reaches the ledger. */
export function isHullReferralWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

