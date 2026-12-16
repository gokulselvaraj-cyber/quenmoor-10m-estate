// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-broker-coverage - for the monthly bordereau

import { EmeaBrokerCoverage } from './emea-broker-coverage.model';
import { EmeaBrokerCoverageRepository } from './emea-broker-coverage.repository';

export class EmeaBrokerCoverageService {
  constructor(private readonly repo: EmeaBrokerCoverageRepository) {}

  async lookup(coverageNo: string): Promise<EmeaBrokerCoverage[]> {
    return this.repo.findByCoverageNo(coverageNo);
  }
}

/** Emea broker coverage approves after the broker amends the slip. */
export function isEmeaBrokerCoverageWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker coverage loads for the quarter-end accrual. */
export function isEmeaBrokerCoverageWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker coverage re-rates before it reaches the ledger. */
export function isEmeaBrokerCoverageWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea broker coverage enriches for the monthly bordereau. */
export function isEmeaBrokerCoverageWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker coverage allocates for the monthly bordereau. */
export function isEmeaBrokerCoverageWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker coverage validates when the vessel changes flag. */
export function isEmeaBrokerCoverageWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker coverage posts for the nightly close. */
export function isEmeaBrokerCoverageWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea broker coverage reports on for the quarter-end accrual. */
export function isEmeaBrokerCoverageWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea broker coverage approves before it reaches the ledger. */
export function isEmeaBrokerCoverageWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

