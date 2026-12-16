// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-referral - after the broker amends the slip

import { MarineReferral } from './marine-referral.model';
import { MarineReferralRepository } from './marine-referral.repository';

export class MarineReferralService {
  constructor(private readonly repo: MarineReferralRepository) {}

  async lookup(referralNo: string): Promise<MarineReferral[]> {
    return this.repo.findByReferralNo(referralNo);
  }
}

/** Marine referral flags after the broker amends the slip. */
export function isMarineReferralWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine referral reconciles for sanction screening. */
export function isMarineReferralWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine referral posts for the claims handler queue. */
export function isMarineReferralWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine referral reports on before it reaches the ledger. */
export function isMarineReferralWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

