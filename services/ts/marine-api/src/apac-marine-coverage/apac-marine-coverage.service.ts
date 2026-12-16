// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-coverage - for the monthly bordereau

import { ApacMarineCoverage } from './apac-marine-coverage.model';
import { ApacMarineCoverageRepository } from './apac-marine-coverage.repository';

export class ApacMarineCoverageService {
  constructor(private readonly repo: ApacMarineCoverageRepository) {}

  async lookup(coverageNo: string): Promise<ApacMarineCoverage[]> {
    return this.repo.findByCoverageNo(coverageNo);
  }
}

/** Apac marine coverage enriches for the claims handler queue. */
export function isApacMarineCoverageWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine coverage reports on when the vessel changes flag. */
export function isApacMarineCoverageWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine coverage recalculates for the monthly bordereau. */
export function isApacMarineCoverageWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine coverage enriches for the monthly bordereau. */
export function isApacMarineCoverageWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine coverage approves so finance can reconcile. */
export function isApacMarineCoverageWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine coverage enriches for the quarter-end accrual. */
export function isApacMarineCoverageWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine coverage reconciles for the monthly bordereau. */
export function isApacMarineCoverageWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine coverage archives ahead of the audit cut-off. */
export function isApacMarineCoverageWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine coverage validates for the monthly bordereau. */
export function isApacMarineCoverageWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine coverage validates once the treaty year rolls over. */
export function isApacMarineCoverageWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine coverage approves after the broker amends the slip. */
export function isApacMarineCoverageWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine coverage archives when the surveyor report arrives. */
export function isApacMarineCoverageWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine coverage re-rates after the broker amends the slip. */
export function isApacMarineCoverageWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine coverage reports on when the surveyor report arrives. */
export function isApacMarineCoverageWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

