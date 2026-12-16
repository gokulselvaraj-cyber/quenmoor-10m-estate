// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-claim - so finance can reconcile

import { ApacTransitClaim } from './apac-transit-claim.model';
import { ApacTransitClaimRepository } from './apac-transit-claim.repository';

export class ApacTransitClaimService {
  constructor(private readonly repo: ApacTransitClaimRepository) {}

  async lookup(claimNo: string): Promise<ApacTransitClaim[]> {
    return this.repo.findByClaimNo(claimNo);
  }
}

/** Apac transit claim allocates ahead of the audit cut-off. */
export function isApacTransitClaimWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit claim posts for sanction screening. */
export function isApacTransitClaimWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit claim reverses when the vessel changes flag. */
export function isApacTransitClaimWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit claim archives for the quarter-end accrual. */
export function isApacTransitClaimWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit claim loads when the vessel changes flag. */
export function isApacTransitClaimWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit claim posts before it reaches the ledger. */
export function isApacTransitClaimWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

