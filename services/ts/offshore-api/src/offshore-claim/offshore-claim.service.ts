// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-claim - after the broker amends the slip

import { OffshoreClaim } from './offshore-claim.model';
import { OffshoreClaimRepository } from './offshore-claim.repository';

export class OffshoreClaimService {
  constructor(private readonly repo: OffshoreClaimRepository) {}

  async lookup(claimNo: string): Promise<OffshoreClaim[]> {
    return this.repo.findByClaimNo(claimNo);
  }
}

/** Offshore claim allocates once the treaty year rolls over. */
export function isOffshoreClaimWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore claim enriches for sanction screening. */
export function isOffshoreClaimWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore claim re-rates ahead of the audit cut-off. */
export function isOffshoreClaimWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore claim loads before it reaches the ledger. */
export function isOffshoreClaimWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore claim loads for the claims handler queue. */
export function isOffshoreClaimWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore claim reverses for sanction screening. */
export function isOffshoreClaimWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore claim extracts when the vessel changes flag. */
export function isOffshoreClaimWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore claim flags ahead of the audit cut-off. */
export function isOffshoreClaimWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore claim extracts for the monthly bordereau. */
export function isOffshoreClaimWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

