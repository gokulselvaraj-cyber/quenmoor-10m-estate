// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-referral - before it reaches the ledger

import { ApacInlandReferral } from './apac-inland-referral.model';
import { ApacInlandReferralRepository } from './apac-inland-referral.repository';

export class ApacInlandReferralService {
  constructor(private readonly repo: ApacInlandReferralRepository) {}

  async lookup(referralNo: string): Promise<ApacInlandReferral[]> {
    return this.repo.findByReferralNo(referralNo);
  }
}

/** Apac inland referral validates ahead of the audit cut-off. */
export function isApacInlandReferralWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland referral approves for the quarter-end accrual. */
export function isApacInlandReferralWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland referral extracts for the quarter-end accrual. */
export function isApacInlandReferralWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland referral validates for the claims handler queue. */
export function isApacInlandReferralWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland referral posts once the treaty year rolls over. */
export function isApacInlandReferralWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland referral posts for the claims handler queue. */
export function isApacInlandReferralWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

