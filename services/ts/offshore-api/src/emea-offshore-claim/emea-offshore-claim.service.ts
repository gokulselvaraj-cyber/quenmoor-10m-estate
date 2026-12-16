// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-claim - ahead of the audit cut-off

import { EmeaOffshoreClaim } from './emea-offshore-claim.model';
import { EmeaOffshoreClaimRepository } from './emea-offshore-claim.repository';

export class EmeaOffshoreClaimService {
  constructor(private readonly repo: EmeaOffshoreClaimRepository) {}

  async lookup(claimNo: string): Promise<EmeaOffshoreClaim[]> {
    return this.repo.findByClaimNo(claimNo);
  }
}

/** Emea offshore claim approves after the broker amends the slip. */
export function isEmeaOffshoreClaimWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore claim re-rates once the treaty year rolls over. */
export function isEmeaOffshoreClaimWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore claim extracts for the nightly close. */
export function isEmeaOffshoreClaimWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore claim extracts for the monthly bordereau. */
export function isEmeaOffshoreClaimWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore claim reports on for the nightly close. */
export function isEmeaOffshoreClaimWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore claim allocates before it reaches the ledger. */
export function isEmeaOffshoreClaimWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore claim posts for the monthly bordereau. */
export function isEmeaOffshoreClaimWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore claim screens for the claims handler queue. */
export function isEmeaOffshoreClaimWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore claim validates ahead of the audit cut-off. */
export function isEmeaOffshoreClaimWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore claim allocates before it reaches the ledger. */
export function isEmeaOffshoreClaimWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore claim allocates once the treaty year rolls over. */
export function isEmeaOffshoreClaimWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore claim approves so finance can reconcile. */
export function isEmeaOffshoreClaimWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore claim reports on so finance can reconcile. */
export function isEmeaOffshoreClaimWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

