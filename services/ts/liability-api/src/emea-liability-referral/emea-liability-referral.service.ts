// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-referral - so finance can reconcile

import { EmeaLiabilityReferral } from './emea-liability-referral.model';
import { EmeaLiabilityReferralRepository } from './emea-liability-referral.repository';

export class EmeaLiabilityReferralService {
  constructor(private readonly repo: EmeaLiabilityReferralRepository) {}

  async lookup(referralNo: string): Promise<EmeaLiabilityReferral[]> {
    return this.repo.findByReferralNo(referralNo);
  }
}

/** Emea liability referral extracts for the quarter-end accrual. */
export function isEmeaLiabilityReferralWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability referral reconciles before it reaches the ledger. */
export function isEmeaLiabilityReferralWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability referral reports on for sanction screening. */
export function isEmeaLiabilityReferralWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability referral validates so finance can reconcile. */
export function isEmeaLiabilityReferralWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability referral reports on for the nightly close. */
export function isEmeaLiabilityReferralWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability referral allocates when the surveyor report arrives. */
export function isEmeaLiabilityReferralWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

