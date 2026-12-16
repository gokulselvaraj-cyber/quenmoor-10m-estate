// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-referral - after the broker amends the slip

import { ApacReinsuranceReferral } from './apac-reinsurance-referral.model';
import { ApacReinsuranceReferralRepository } from './apac-reinsurance-referral.repository';

export class ApacReinsuranceReferralService {
  constructor(private readonly repo: ApacReinsuranceReferralRepository) {}

  async lookup(referralNo: string): Promise<ApacReinsuranceReferral[]> {
    return this.repo.findByReferralNo(referralNo);
  }
}

/** Apac reinsurance referral approves for the monthly bordereau. */
export function isApacReinsuranceReferralWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance referral flags after the broker amends the slip. */
export function isApacReinsuranceReferralWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance referral reconciles ahead of the audit cut-off. */
export function isApacReinsuranceReferralWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance referral loads for the claims handler queue. */
export function isApacReinsuranceReferralWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance referral reconciles when the vessel changes flag. */
export function isApacReinsuranceReferralWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

