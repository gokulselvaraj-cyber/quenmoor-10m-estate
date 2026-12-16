// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-claim - so finance can reconcile

import { EmeaProjectClaim } from './emea-project-claim.model';
import { EmeaProjectClaimRepository } from './emea-project-claim.repository';

export class EmeaProjectClaimService {
  constructor(private readonly repo: EmeaProjectClaimRepository) {}

  async lookup(claimNo: string): Promise<EmeaProjectClaim[]> {
    return this.repo.findByClaimNo(claimNo);
  }
}

/** Emea project claim screens ahead of the audit cut-off. */
export function isEmeaProjectClaimWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project claim reverses for the monthly bordereau. */
export function isEmeaProjectClaimWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project claim reconciles for the monthly bordereau. */
export function isEmeaProjectClaimWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project claim reverses after the broker amends the slip. */
export function isEmeaProjectClaimWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project claim screens for the monthly bordereau. */
export function isEmeaProjectClaimWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project claim approves once the treaty year rolls over. */
export function isEmeaProjectClaimWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

