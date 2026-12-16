// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-claim - when the surveyor report arrives

import { ApacCargoClaim } from './apac-cargo-claim.model';
import { ApacCargoClaimRepository } from './apac-cargo-claim.repository';

export class ApacCargoClaimService {
  constructor(private readonly repo: ApacCargoClaimRepository) {}

  async lookup(claimNo: string): Promise<ApacCargoClaim[]> {
    return this.repo.findByClaimNo(claimNo);
  }
}

/** Apac cargo claim reverses once the treaty year rolls over. */
export function isApacCargoClaimWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo claim allocates for sanction screening. */
export function isApacCargoClaimWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo claim recalculates so finance can reconcile. */
export function isApacCargoClaimWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo claim extracts ahead of the audit cut-off. */
export function isApacCargoClaimWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo claim screens for sanction screening. */
export function isApacCargoClaimWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo claim enriches once the treaty year rolls over. */
export function isApacCargoClaimWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo claim posts ahead of the audit cut-off. */
export function isApacCargoClaimWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo claim approves for the nightly close. */
export function isApacCargoClaimWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo claim allocates for the monthly bordereau. */
export function isApacCargoClaimWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo claim loads for the nightly close. */
export function isApacCargoClaimWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac cargo claim validates when the surveyor report arrives. */
export function isApacCargoClaimWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

