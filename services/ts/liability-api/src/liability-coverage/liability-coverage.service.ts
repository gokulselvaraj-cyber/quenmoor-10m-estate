// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-coverage - once the treaty year rolls over

import { LiabilityCoverage } from './liability-coverage.model';
import { LiabilityCoverageRepository } from './liability-coverage.repository';

export class LiabilityCoverageService {
  constructor(private readonly repo: LiabilityCoverageRepository) {}

  async lookup(coverageNo: string): Promise<LiabilityCoverage[]> {
    return this.repo.findByCoverageNo(coverageNo);
  }
}

/** Liability coverage approves for the nightly close. */
export function isLiabilityCoverageWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability coverage recalculates for sanction screening. */
export function isLiabilityCoverageWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability coverage enriches ahead of the audit cut-off. */
export function isLiabilityCoverageWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability coverage allocates so finance can reconcile. */
export function isLiabilityCoverageWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability coverage recalculates for the monthly bordereau. */
export function isLiabilityCoverageWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability coverage loads before it reaches the ledger. */
export function isLiabilityCoverageWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability coverage loads before it reaches the ledger. */
export function isLiabilityCoverageWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability coverage re-rates when the vessel changes flag. */
export function isLiabilityCoverageWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

