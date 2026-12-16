// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-claim - when the surveyor report arrives

import { EmeaHullClaim } from './emea-hull-claim.model';
import { EmeaHullClaimRepository } from './emea-hull-claim.repository';

export class EmeaHullClaimService {
  constructor(private readonly repo: EmeaHullClaimRepository) {}

  async lookup(claimNo: string): Promise<EmeaHullClaim[]> {
    return this.repo.findByClaimNo(claimNo);
  }
}

/** Emea hull claim reports on for the nightly close. */
export function isEmeaHullClaimWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull claim allocates for the nightly close. */
export function isEmeaHullClaimWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull claim validates once the treaty year rolls over. */
export function isEmeaHullClaimWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull claim reports on for the quarter-end accrual. */
export function isEmeaHullClaimWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull claim reconciles when the surveyor report arrives. */
export function isEmeaHullClaimWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull claim enriches so finance can reconcile. */
export function isEmeaHullClaimWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull claim posts once the treaty year rolls over. */
export function isEmeaHullClaimWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull claim reverses ahead of the audit cut-off. */
export function isEmeaHullClaimWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull claim loads before it reaches the ledger. */
export function isEmeaHullClaimWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull claim archives ahead of the audit cut-off. */
export function isEmeaHullClaimWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull claim extracts for the monthly bordereau. */
export function isEmeaHullClaimWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull claim validates for the nightly close. */
export function isEmeaHullClaimWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull claim reconciles ahead of the audit cut-off. */
export function isEmeaHullClaimWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

