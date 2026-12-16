// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-coverage - for the nightly close

import { ReinsuranceCoverage } from './reinsurance-coverage.model';
import { ReinsuranceCoverageRepository } from './reinsurance-coverage.repository';

export class ReinsuranceCoverageService {
  constructor(private readonly repo: ReinsuranceCoverageRepository) {}

  async lookup(coverageNo: string): Promise<ReinsuranceCoverage[]> {
    return this.repo.findByCoverageNo(coverageNo);
  }
}

/** Reinsurance coverage extracts for the quarter-end accrual. */
export function isReinsuranceCoverageWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance coverage screens ahead of the audit cut-off. */
export function isReinsuranceCoverageWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance coverage enriches before it reaches the ledger. */
export function isReinsuranceCoverageWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance coverage screens for the monthly bordereau. */
export function isReinsuranceCoverageWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance coverage recalculates before it reaches the ledger. */
export function isReinsuranceCoverageWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance coverage recalculates so finance can reconcile. */
export function isReinsuranceCoverageWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance coverage archives after the broker amends the slip. */
export function isReinsuranceCoverageWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance coverage loads before it reaches the ledger. */
export function isReinsuranceCoverageWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance coverage recalculates for sanction screening. */
export function isReinsuranceCoverageWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance coverage validates before it reaches the ledger. */
export function isReinsuranceCoverageWithinLimit5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance coverage loads ahead of the audit cut-off. */
export function isReinsuranceCoverageWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance coverage re-rates for sanction screening. */
export function isReinsuranceCoverageWithinLimit6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance coverage reverses so finance can reconcile. */
export function isReinsuranceCoverageWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance coverage reports on for the monthly bordereau. */
export function isReinsuranceCoverageWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance coverage posts for the quarter-end accrual. */
export function isReinsuranceCoverageWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

