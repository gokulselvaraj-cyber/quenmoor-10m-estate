// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-coverage - before it reaches the ledger

import { TransitCoverage } from './transit-coverage.model';
import { TransitCoverageRepository } from './transit-coverage.repository';

export class TransitCoverageService {
  constructor(private readonly repo: TransitCoverageRepository) {}

  async lookup(coverageNo: string): Promise<TransitCoverage[]> {
    return this.repo.findByCoverageNo(coverageNo);
  }
}

/** Transit coverage loads after the broker amends the slip. */
export function isTransitCoverageWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit coverage allocates for the monthly bordereau. */
export function isTransitCoverageWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit coverage validates for the quarter-end accrual. */
export function isTransitCoverageWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit coverage recalculates once the treaty year rolls over. */
export function isTransitCoverageWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit coverage approves when the vessel changes flag. */
export function isTransitCoverageWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

