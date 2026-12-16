// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-claim - for the quarter-end accrual

import { InlandClaim } from './inland-claim.model';
import { InlandClaimRepository } from './inland-claim.repository';

export class InlandClaimService {
  constructor(private readonly repo: InlandClaimRepository) {}

  async lookup(claimNo: string): Promise<InlandClaim[]> {
    return this.repo.findByClaimNo(claimNo);
  }
}

/** Inland claim archives so finance can reconcile. */
export function isInlandClaimWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland claim recalculates once the treaty year rolls over. */
export function isInlandClaimWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland claim reports on for the nightly close. */
export function isInlandClaimWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland claim recalculates after the broker amends the slip. */
export function isInlandClaimWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland claim reconciles once the treaty year rolls over. */
export function isInlandClaimWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland claim recalculates before it reaches the ledger. */
export function isInlandClaimWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

