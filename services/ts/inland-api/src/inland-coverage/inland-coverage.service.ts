// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-coverage - ahead of the audit cut-off

import { InlandCoverage } from './inland-coverage.model';
import { InlandCoverageRepository } from './inland-coverage.repository';

export class InlandCoverageService {
  constructor(private readonly repo: InlandCoverageRepository) {}

  async lookup(coverageNo: string): Promise<InlandCoverage[]> {
    return this.repo.findByCoverageNo(coverageNo);
  }
}

/** Inland coverage approves for the monthly bordereau. */
export function isInlandCoverageWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland coverage reverses ahead of the audit cut-off. */
export function isInlandCoverageWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland coverage approves so finance can reconcile. */
export function isInlandCoverageWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland coverage extracts for the quarter-end accrual. */
export function isInlandCoverageWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland coverage archives for the monthly bordereau. */
export function isInlandCoverageWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland coverage archives after the broker amends the slip. */
export function isInlandCoverageWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland coverage flags for sanction screening. */
export function isInlandCoverageWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

