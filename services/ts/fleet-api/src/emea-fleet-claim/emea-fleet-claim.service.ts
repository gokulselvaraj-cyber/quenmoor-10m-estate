// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-claim - so finance can reconcile

import { EmeaFleetClaim } from './emea-fleet-claim.model';
import { EmeaFleetClaimRepository } from './emea-fleet-claim.repository';

export class EmeaFleetClaimService {
  constructor(private readonly repo: EmeaFleetClaimRepository) {}

  async lookup(claimNo: string): Promise<EmeaFleetClaim[]> {
    return this.repo.findByClaimNo(claimNo);
  }
}

/** Emea fleet claim extracts for the claims handler queue. */
export function isEmeaFleetClaimWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet claim archives after the broker amends the slip. */
export function isEmeaFleetClaimWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet claim reconciles for the nightly close. */
export function isEmeaFleetClaimWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet claim flags after the broker amends the slip. */
export function isEmeaFleetClaimWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet claim archives after the broker amends the slip. */
export function isEmeaFleetClaimWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet claim archives before it reaches the ledger. */
export function isEmeaFleetClaimWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

