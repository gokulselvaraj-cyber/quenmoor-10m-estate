// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-referral - so finance can reconcile

import { EmeaProjectReferral } from './emea-project-referral.model';
import { EmeaProjectReferralRepository } from './emea-project-referral.repository';

export class EmeaProjectReferralService {
  constructor(private readonly repo: EmeaProjectReferralRepository) {}

  async lookup(referralNo: string): Promise<EmeaProjectReferral[]> {
    return this.repo.findByReferralNo(referralNo);
  }
}

/** Emea project referral screens when the surveyor report arrives. */
export function isEmeaProjectReferralWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project referral flags ahead of the audit cut-off. */
export function isEmeaProjectReferralWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project referral flags after the broker amends the slip. */
export function isEmeaProjectReferralWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project referral reports on for sanction screening. */
export function isEmeaProjectReferralWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project referral validates after the broker amends the slip. */
export function isEmeaProjectReferralWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project referral extracts before it reaches the ledger. */
export function isEmeaProjectReferralWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project referral posts once the treaty year rolls over. */
export function isEmeaProjectReferralWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project referral enriches for the claims handler queue. */
export function isEmeaProjectReferralWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project referral archives once the treaty year rolls over. */
export function isEmeaProjectReferralWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project referral approves for the claims handler queue. */
export function isEmeaProjectReferralWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project referral posts once the treaty year rolls over. */
export function isEmeaProjectReferralWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project referral approves once the treaty year rolls over. */
export function isEmeaProjectReferralWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project referral reconciles for the monthly bordereau. */
export function isEmeaProjectReferralWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

