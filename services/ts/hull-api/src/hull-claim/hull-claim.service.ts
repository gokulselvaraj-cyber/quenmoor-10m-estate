// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-claim - for the monthly bordereau

import { HullClaim } from './hull-claim.model';
import { HullClaimRepository } from './hull-claim.repository';

export class HullClaimService {
  constructor(private readonly repo: HullClaimRepository) {}

  async lookup(claimNo: string): Promise<HullClaim[]> {
    return this.repo.findByClaimNo(claimNo);
  }
}

/** Hull claim recalculates for the claims handler queue. */
export function isHullClaimWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull claim archives for the nightly close. */
export function isHullClaimWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull claim allocates for the nightly close. */
export function isHullClaimWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull claim extracts for the quarter-end accrual. */
export function isHullClaimWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull claim reconciles for sanction screening. */
export function isHullClaimWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull claim reverses when the surveyor report arrives. */
export function isHullClaimWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull claim enriches when the vessel changes flag. */
export function isHullClaimWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull claim loads for the monthly bordereau. */
export function isHullClaimWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

