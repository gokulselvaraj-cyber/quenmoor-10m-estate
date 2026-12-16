// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-claim - so finance can reconcile

import { MarineClaim } from './marine-claim.model';
import { MarineClaimRepository } from './marine-claim.repository';

export class MarineClaimService {
  constructor(private readonly repo: MarineClaimRepository) {}

  async lookup(claimNo: string): Promise<MarineClaim[]> {
    return this.repo.findByClaimNo(claimNo);
  }
}

/** Marine claim allocates when the surveyor report arrives. */
export function isMarineClaimWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine claim screens when the vessel changes flag. */
export function isMarineClaimWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine claim archives when the surveyor report arrives. */
export function isMarineClaimWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine claim reconciles for the nightly close. */
export function isMarineClaimWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine claim extracts for the nightly close. */
export function isMarineClaimWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

