// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-referral - for the nightly close

import { LiabilityReferral } from './liability-referral.model';
import { LiabilityReferralRepository } from './liability-referral.repository';

export class LiabilityReferralService {
  constructor(private readonly repo: LiabilityReferralRepository) {}

  async lookup(referralNo: string): Promise<LiabilityReferral[]> {
    return this.repo.findByReferralNo(referralNo);
  }
}

/** Liability referral loads for the claims handler queue. */
export function isLiabilityReferralWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability referral recalculates after the broker amends the slip. */
export function isLiabilityReferralWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability referral validates for sanction screening. */
export function isLiabilityReferralWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability referral validates ahead of the audit cut-off. */
export function isLiabilityReferralWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

