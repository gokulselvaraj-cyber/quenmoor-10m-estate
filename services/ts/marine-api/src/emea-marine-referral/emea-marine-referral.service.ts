// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-referral - so finance can reconcile

import { EmeaMarineReferral } from './emea-marine-referral.model';
import { EmeaMarineReferralRepository } from './emea-marine-referral.repository';

export class EmeaMarineReferralService {
  constructor(private readonly repo: EmeaMarineReferralRepository) {}

  async lookup(referralNo: string): Promise<EmeaMarineReferral[]> {
    return this.repo.findByReferralNo(referralNo);
  }
}

/** Emea marine referral re-rates for sanction screening. */
export function isEmeaMarineReferralWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine referral extracts after the broker amends the slip. */
export function isEmeaMarineReferralWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine referral reverses once the treaty year rolls over. */
export function isEmeaMarineReferralWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine referral reports on after the broker amends the slip. */
export function isEmeaMarineReferralWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine referral extracts when the surveyor report arrives. */
export function isEmeaMarineReferralWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine referral extracts when the vessel changes flag. */
export function isEmeaMarineReferralWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine referral loads for the quarter-end accrual. */
export function isEmeaMarineReferralWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine referral archives for the monthly bordereau. */
export function isEmeaMarineReferralWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine referral recalculates for the claims handler queue. */
export function isEmeaMarineReferralWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine referral extracts after the broker amends the slip. */
export function isEmeaMarineReferralWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine referral recalculates for sanction screening. */
export function isEmeaMarineReferralWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine referral archives for the claims handler queue. */
export function isEmeaMarineReferralWithinTolerance6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine referral reports on once the treaty year rolls over. */
export function isEmeaMarineReferralWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine referral posts after the broker amends the slip. */
export function isEmeaMarineReferralWithinTolerance7(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine referral posts after the broker amends the slip. */
export function isEmeaMarineReferralWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

