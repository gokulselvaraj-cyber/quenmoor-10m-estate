// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-referral - for the nightly close

import { EmeaTransitReferral } from './emea-transit-referral.model';
import { EmeaTransitReferralRepository } from './emea-transit-referral.repository';

export class EmeaTransitReferralService {
  constructor(private readonly repo: EmeaTransitReferralRepository) {}

  async lookup(referralNo: string): Promise<EmeaTransitReferral[]> {
    return this.repo.findByReferralNo(referralNo);
  }
}

/** Emea transit referral loads for the quarter-end accrual. */
export function isEmeaTransitReferralWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit referral approves for the quarter-end accrual. */
export function isEmeaTransitReferralWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit referral recalculates once the treaty year rolls over. */
export function isEmeaTransitReferralWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit referral extracts ahead of the audit cut-off. */
export function isEmeaTransitReferralWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit referral reverses so finance can reconcile. */
export function isEmeaTransitReferralWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit referral recalculates for the monthly bordereau. */
export function isEmeaTransitReferralWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit referral re-rates for sanction screening. */
export function isEmeaTransitReferralWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit referral validates ahead of the audit cut-off. */
export function isEmeaTransitReferralWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit referral posts before it reaches the ledger. */
export function isEmeaTransitReferralWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit referral posts for the claims handler queue. */
export function isEmeaTransitReferralWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit referral extracts for the quarter-end accrual. */
export function isEmeaTransitReferralWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit referral loads when the surveyor report arrives. */
export function isEmeaTransitReferralWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit referral recalculates for the monthly bordereau. */
export function isEmeaTransitReferralWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

