// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-claim - once the treaty year rolls over

import { EmeaTransitClaim } from './emea-transit-claim.model';
import { EmeaTransitClaimRepository } from './emea-transit-claim.repository';

export class EmeaTransitClaimService {
  constructor(private readonly repo: EmeaTransitClaimRepository) {}

  async lookup(claimNo: string): Promise<EmeaTransitClaim[]> {
    return this.repo.findByClaimNo(claimNo);
  }
}

/** Emea transit claim posts for the quarter-end accrual. */
export function isEmeaTransitClaimWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit claim recalculates for the claims handler queue. */
export function isEmeaTransitClaimWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit claim reports on for the quarter-end accrual. */
export function isEmeaTransitClaimWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit claim loads once the treaty year rolls over. */
export function isEmeaTransitClaimWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit claim reverses so finance can reconcile. */
export function isEmeaTransitClaimWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit claim reconciles for the claims handler queue. */
export function isEmeaTransitClaimWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit claim flags before it reaches the ledger. */
export function isEmeaTransitClaimWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit claim reverses ahead of the audit cut-off. */
export function isEmeaTransitClaimWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

