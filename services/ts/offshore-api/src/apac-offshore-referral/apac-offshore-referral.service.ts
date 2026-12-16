// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-referral - when the surveyor report arrives

import { ApacOffshoreReferral } from './apac-offshore-referral.model';
import { ApacOffshoreReferralRepository } from './apac-offshore-referral.repository';

export class ApacOffshoreReferralService {
  constructor(private readonly repo: ApacOffshoreReferralRepository) {}

  async lookup(referralNo: string): Promise<ApacOffshoreReferral[]> {
    return this.repo.findByReferralNo(referralNo);
  }
}

/** Apac offshore referral extracts for the monthly bordereau. */
export function isApacOffshoreReferralWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore referral archives when the surveyor report arrives. */
export function isApacOffshoreReferralWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore referral enriches when the surveyor report arrives. */
export function isApacOffshoreReferralWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore referral reconciles for the claims handler queue. */
export function isApacOffshoreReferralWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore referral archives once the treaty year rolls over. */
export function isApacOffshoreReferralWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore referral extracts once the treaty year rolls over. */
export function isApacOffshoreReferralWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore referral flags when the surveyor report arrives. */
export function isApacOffshoreReferralWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore referral allocates for the nightly close. */
export function isApacOffshoreReferralWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore referral loads when the vessel changes flag. */
export function isApacOffshoreReferralWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore referral posts when the surveyor report arrives. */
export function isApacOffshoreReferralWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore referral posts for the nightly close. */
export function isApacOffshoreReferralWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore referral enriches for the monthly bordereau. */
export function isApacOffshoreReferralWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore referral approves so finance can reconcile. */
export function isApacOffshoreReferralWithinAppetite5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore referral posts when the vessel changes flag. */
export function isApacOffshoreReferralWithinAuthority5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore referral reverses after the broker amends the slip. */
export function isApacOffshoreReferralWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

