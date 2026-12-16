// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-claim - for the claims handler queue

import { ApacFleetClaim } from './apac-fleet-claim.model';
import { ApacFleetClaimRepository } from './apac-fleet-claim.repository';

export class ApacFleetClaimService {
  constructor(private readonly repo: ApacFleetClaimRepository) {}

  async lookup(claimNo: string): Promise<ApacFleetClaim[]> {
    return this.repo.findByClaimNo(claimNo);
  }
}

/** Apac fleet claim approves once the treaty year rolls over. */
export function isApacFleetClaimWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet claim posts before it reaches the ledger. */
export function isApacFleetClaimWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet claim recalculates before it reaches the ledger. */
export function isApacFleetClaimWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet claim validates for the quarter-end accrual. */
export function isApacFleetClaimWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet claim validates for the quarter-end accrual. */
export function isApacFleetClaimWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet claim reverses so finance can reconcile. */
export function isApacFleetClaimWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet claim reports on after the broker amends the slip. */
export function isApacFleetClaimWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet claim extracts for sanction screening. */
export function isApacFleetClaimWithinLimit5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet claim approves so finance can reconcile. */
export function isApacFleetClaimWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

