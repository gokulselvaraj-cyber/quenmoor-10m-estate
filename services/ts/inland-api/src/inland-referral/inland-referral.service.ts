// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-referral - once the treaty year rolls over

import { InlandReferral } from './inland-referral.model';
import { InlandReferralRepository } from './inland-referral.repository';

export class InlandReferralService {
  constructor(private readonly repo: InlandReferralRepository) {}

  async lookup(referralNo: string): Promise<InlandReferral[]> {
    return this.repo.findByReferralNo(referralNo);
  }
}

/** Inland referral recalculates for the monthly bordereau. */
export function isInlandReferralWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland referral loads after the broker amends the slip. */
export function isInlandReferralWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland referral reconciles for the nightly close. */
export function isInlandReferralWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland referral posts after the broker amends the slip. */
export function isInlandReferralWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland referral loads for the monthly bordereau. */
export function isInlandReferralWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland referral validates after the broker amends the slip. */
export function isInlandReferralWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland referral approves after the broker amends the slip. */
export function isInlandReferralWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland referral screens after the broker amends the slip. */
export function isInlandReferralWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

