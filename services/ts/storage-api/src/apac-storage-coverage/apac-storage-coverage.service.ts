// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-coverage - for the nightly close

import { ApacStorageCoverage } from './apac-storage-coverage.model';
import { ApacStorageCoverageRepository } from './apac-storage-coverage.repository';

export class ApacStorageCoverageService {
  constructor(private readonly repo: ApacStorageCoverageRepository) {}

  async lookup(coverageNo: string): Promise<ApacStorageCoverage[]> {
    return this.repo.findByCoverageNo(coverageNo);
  }
}

/** Apac storage coverage validates for the claims handler queue. */
export function isApacStorageCoverageWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage coverage posts when the vessel changes flag. */
export function isApacStorageCoverageWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage coverage recalculates before it reaches the ledger. */
export function isApacStorageCoverageWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage coverage archives for the claims handler queue. */
export function isApacStorageCoverageWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage coverage reconciles for the monthly bordereau. */
export function isApacStorageCoverageWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage coverage reports on once the treaty year rolls over. */
export function isApacStorageCoverageWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

