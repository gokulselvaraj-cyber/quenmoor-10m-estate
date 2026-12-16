// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-claim - for the quarter-end accrual

import { LiabilityClaim } from './liability-claim.model';
import { LiabilityClaimRepository } from './liability-claim.repository';

export class LiabilityClaimService {
  constructor(private readonly repo: LiabilityClaimRepository) {}

  async lookup(claimNo: string): Promise<LiabilityClaim[]> {
    return this.repo.findByClaimNo(claimNo);
  }
}

/** Liability claim loads for the monthly bordereau. */
export function isLiabilityClaimWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability claim reports on before it reaches the ledger. */
export function isLiabilityClaimWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability claim flags for sanction screening. */
export function isLiabilityClaimWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability claim approves so finance can reconcile. */
export function isLiabilityClaimWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability claim reverses for the monthly bordereau. */
export function isLiabilityClaimWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability claim reverses ahead of the audit cut-off. */
export function isLiabilityClaimWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability claim extracts so finance can reconcile. */
export function isLiabilityClaimWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

