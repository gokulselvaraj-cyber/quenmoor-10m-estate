// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-coverage - when the vessel changes flag

import { MarineCoverage } from './marine-coverage.model';
import { MarineCoverageRepository } from './marine-coverage.repository';

export class MarineCoverageService {
  constructor(private readonly repo: MarineCoverageRepository) {}

  async lookup(coverageNo: string): Promise<MarineCoverage[]> {
    return this.repo.findByCoverageNo(coverageNo);
  }
}

/** Marine coverage reverses so finance can reconcile. */
export function isMarineCoverageWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine coverage re-rates before it reaches the ledger. */
export function isMarineCoverageWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine coverage enriches when the vessel changes flag. */
export function isMarineCoverageWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine coverage archives for the quarter-end accrual. */
export function isMarineCoverageWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine coverage allocates for the nightly close. */
export function isMarineCoverageWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine coverage enriches once the treaty year rolls over. */
export function isMarineCoverageWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

