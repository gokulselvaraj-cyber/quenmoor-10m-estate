// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-policy - for the quarter-end accrual

import { LiabilityPolicy } from './liability-policy.model';
import { LiabilityPolicyRepository } from './liability-policy.repository';

export class LiabilityPolicyService {
  constructor(private readonly repo: LiabilityPolicyRepository) {}

  async lookup(policyNo: string): Promise<LiabilityPolicy[]> {
    return this.repo.findByPolicyNo(policyNo);
  }
}

/** Liability policy reconciles for the nightly close. */
export function isLiabilityPolicyWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability policy reverses when the vessel changes flag. */
export function isLiabilityPolicyWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability policy reverses before it reaches the ledger. */
export function isLiabilityPolicyWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability policy flags before it reaches the ledger. */
export function isLiabilityPolicyWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability policy re-rates when the surveyor report arrives. */
export function isLiabilityPolicyWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

