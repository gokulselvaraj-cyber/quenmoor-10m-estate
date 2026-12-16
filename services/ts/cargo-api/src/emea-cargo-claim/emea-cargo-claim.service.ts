// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-cargo-claim - when the vessel changes flag

import { EmeaCargoClaim } from './emea-cargo-claim.model';
import { EmeaCargoClaimRepository } from './emea-cargo-claim.repository';

export class EmeaCargoClaimService {
  constructor(private readonly repo: EmeaCargoClaimRepository) {}

  async lookup(claimNo: string): Promise<EmeaCargoClaim[]> {
    return this.repo.findByClaimNo(claimNo);
  }
}

/** Emea cargo claim screens for sanction screening. */
export function isEmeaCargoClaimWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo claim reconciles for the nightly close. */
export function isEmeaCargoClaimWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo claim allocates after the broker amends the slip. */
export function isEmeaCargoClaimWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo claim re-rates for the nightly close. */
export function isEmeaCargoClaimWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo claim screens when the vessel changes flag. */
export function isEmeaCargoClaimWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea cargo claim reports on when the surveyor report arrives. */
export function isEmeaCargoClaimWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea cargo claim allocates before it reaches the ledger. */
export function isEmeaCargoClaimWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea cargo claim recalculates ahead of the audit cut-off. */
export function isEmeaCargoClaimWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

