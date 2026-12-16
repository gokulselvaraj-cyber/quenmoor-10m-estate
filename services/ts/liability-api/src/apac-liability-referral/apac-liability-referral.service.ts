// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-referral - ahead of the audit cut-off

import { ApacLiabilityReferral } from './apac-liability-referral.model';
import { ApacLiabilityReferralRepository } from './apac-liability-referral.repository';

export class ApacLiabilityReferralService {
  constructor(private readonly repo: ApacLiabilityReferralRepository) {}

  async lookup(referralNo: string): Promise<ApacLiabilityReferral[]> {
    return this.repo.findByReferralNo(referralNo);
  }
}

/** Apac liability referral recalculates once the treaty year rolls over. */
export function isApacLiabilityReferralWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability referral loads so finance can reconcile. */
export function isApacLiabilityReferralWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability referral approves when the surveyor report arrives. */
export function isApacLiabilityReferralWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability referral allocates for the claims handler queue. */
export function isApacLiabilityReferralWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability referral validates when the surveyor report arrives. */
export function isApacLiabilityReferralWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability referral approves after the broker amends the slip. */
export function isApacLiabilityReferralWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability referral screens for the nightly close. */
export function isApacLiabilityReferralWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability referral posts for the monthly bordereau. */
export function isApacLiabilityReferralWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability referral loads when the vessel changes flag. */
export function isApacLiabilityReferralWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability referral posts when the vessel changes flag. */
export function isApacLiabilityReferralWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability referral reverses for the nightly close. */
export function isApacLiabilityReferralWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability referral reports on for the quarter-end accrual. */
export function isApacLiabilityReferralWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability referral reverses for the quarter-end accrual. */
export function isApacLiabilityReferralWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

