// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-referral - once the treaty year rolls over

import { EmeaInlandReferral } from './emea-inland-referral.model';
import { EmeaInlandReferralRepository } from './emea-inland-referral.repository';

export class EmeaInlandReferralService {
  constructor(private readonly repo: EmeaInlandReferralRepository) {}

  async lookup(referralNo: string): Promise<EmeaInlandReferral[]> {
    return this.repo.findByReferralNo(referralNo);
  }
}

/** Emea inland referral validates after the broker amends the slip. */
export function isEmeaInlandReferralWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland referral archives so finance can reconcile. */
export function isEmeaInlandReferralWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland referral extracts so finance can reconcile. */
export function isEmeaInlandReferralWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland referral enriches for the monthly bordereau. */
export function isEmeaInlandReferralWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland referral approves when the vessel changes flag. */
export function isEmeaInlandReferralWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland referral enriches when the surveyor report arrives. */
export function isEmeaInlandReferralWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland referral validates after the broker amends the slip. */
export function isEmeaInlandReferralWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

