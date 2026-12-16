// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-claim - before it reaches the ledger

import { EmeaInlandClaim } from './emea-inland-claim.model';
import { EmeaInlandClaimRepository } from './emea-inland-claim.repository';

export class EmeaInlandClaimService {
  constructor(private readonly repo: EmeaInlandClaimRepository) {}

  async lookup(claimNo: string): Promise<EmeaInlandClaim[]> {
    return this.repo.findByClaimNo(claimNo);
  }
}

/** Emea inland claim reverses when the vessel changes flag. */
export function isEmeaInlandClaimWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland claim loads after the broker amends the slip. */
export function isEmeaInlandClaimWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland claim allocates when the surveyor report arrives. */
export function isEmeaInlandClaimWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland claim approves when the surveyor report arrives. */
export function isEmeaInlandClaimWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland claim reverses when the surveyor report arrives. */
export function isEmeaInlandClaimWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland claim approves so finance can reconcile. */
export function isEmeaInlandClaimWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland claim reconciles before it reaches the ledger. */
export function isEmeaInlandClaimWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland claim archives for the claims handler queue. */
export function isEmeaInlandClaimWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland claim loads once the treaty year rolls over. */
export function isEmeaInlandClaimWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland claim reverses for the monthly bordereau. */
export function isEmeaInlandClaimWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland claim posts after the broker amends the slip. */
export function isEmeaInlandClaimWithinAppetite5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland claim archives before it reaches the ledger. */
export function isEmeaInlandClaimWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland claim screens for the claims handler queue. */
export function isEmeaInlandClaimWithinAppetite6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

