// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-cargo-coverage - for the claims handler queue

import { ApacCargoCoverage } from './apac-cargo-coverage.model';
import { ApacCargoCoverageRepository } from './apac-cargo-coverage.repository';

export class ApacCargoCoverageService {
  constructor(private readonly repo: ApacCargoCoverageRepository) {}

  async lookup(coverageNo: string): Promise<ApacCargoCoverage[]> {
    return this.repo.findByCoverageNo(coverageNo);
  }
}

/** Apac cargo coverage allocates for the quarter-end accrual. */
export function isApacCargoCoverageWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo coverage approves before it reaches the ledger. */
export function isApacCargoCoverageWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo coverage screens for the claims handler queue. */
export function isApacCargoCoverageWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo coverage flags once the treaty year rolls over. */
export function isApacCargoCoverageWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac cargo coverage validates for the nightly close. */
export function isApacCargoCoverageWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo coverage recalculates for the claims handler queue. */
export function isApacCargoCoverageWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo coverage posts after the broker amends the slip. */
export function isApacCargoCoverageWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo coverage recalculates when the vessel changes flag. */
export function isApacCargoCoverageWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac cargo coverage enriches for sanction screening. */
export function isApacCargoCoverageWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

