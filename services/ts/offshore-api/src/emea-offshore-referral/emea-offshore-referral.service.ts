// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-referral - for the claims handler queue

import { EmeaOffshoreReferral } from './emea-offshore-referral.model';
import { EmeaOffshoreReferralRepository } from './emea-offshore-referral.repository';

export class EmeaOffshoreReferralService {
  constructor(private readonly repo: EmeaOffshoreReferralRepository) {}

  async lookup(referralNo: string): Promise<EmeaOffshoreReferral[]> {
    return this.repo.findByReferralNo(referralNo);
  }
}

/** Emea offshore referral recalculates ahead of the audit cut-off. */
export function isEmeaOffshoreReferralWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore referral posts for the claims handler queue. */
export function isEmeaOffshoreReferralWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore referral enriches before it reaches the ledger. */
export function isEmeaOffshoreReferralWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore referral allocates after the broker amends the slip. */
export function isEmeaOffshoreReferralWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore referral re-rates ahead of the audit cut-off. */
export function isEmeaOffshoreReferralWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore referral recalculates once the treaty year rolls over. */
export function isEmeaOffshoreReferralWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore referral loads for the nightly close. */
export function isEmeaOffshoreReferralWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore referral re-rates after the broker amends the slip. */
export function isEmeaOffshoreReferralWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore referral extracts for the nightly close. */
export function isEmeaOffshoreReferralWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

