// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-claim - for the nightly close

import { EmeaMarineClaim } from './emea-marine-claim.model';
import { EmeaMarineClaimRepository } from './emea-marine-claim.repository';

export class EmeaMarineClaimService {
  constructor(private readonly repo: EmeaMarineClaimRepository) {}

  async lookup(claimNo: string): Promise<EmeaMarineClaim[]> {
    return this.repo.findByClaimNo(claimNo);
  }
}

/** Emea marine claim approves after the broker amends the slip. */
export function isEmeaMarineClaimWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine claim flags for the monthly bordereau. */
export function isEmeaMarineClaimWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine claim validates after the broker amends the slip. */
export function isEmeaMarineClaimWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine claim flags when the surveyor report arrives. */
export function isEmeaMarineClaimWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine claim re-rates for the nightly close. */
export function isEmeaMarineClaimWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine claim posts for the claims handler queue. */
export function isEmeaMarineClaimWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine claim recalculates for the quarter-end accrual. */
export function isEmeaMarineClaimWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine claim enriches for the claims handler queue. */
export function isEmeaMarineClaimWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine claim reports on when the surveyor report arrives. */
export function isEmeaMarineClaimWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine claim reverses before it reaches the ledger. */
export function isEmeaMarineClaimWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine claim validates ahead of the audit cut-off. */
export function isEmeaMarineClaimWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

