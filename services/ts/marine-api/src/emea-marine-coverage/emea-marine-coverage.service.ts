// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-coverage - so finance can reconcile

import { EmeaMarineCoverage } from './emea-marine-coverage.model';
import { EmeaMarineCoverageRepository } from './emea-marine-coverage.repository';

export class EmeaMarineCoverageService {
  constructor(private readonly repo: EmeaMarineCoverageRepository) {}

  async lookup(coverageNo: string): Promise<EmeaMarineCoverage[]> {
    return this.repo.findByCoverageNo(coverageNo);
  }
}

/** Emea marine coverage flags ahead of the audit cut-off. */
export function isEmeaMarineCoverageWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine coverage archives for the monthly bordereau. */
export function isEmeaMarineCoverageWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine coverage reverses for the claims handler queue. */
export function isEmeaMarineCoverageWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine coverage flags so finance can reconcile. */
export function isEmeaMarineCoverageWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine coverage enriches when the surveyor report arrives. */
export function isEmeaMarineCoverageWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine coverage allocates once the treaty year rolls over. */
export function isEmeaMarineCoverageWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine coverage loads for the quarter-end accrual. */
export function isEmeaMarineCoverageWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine coverage flags after the broker amends the slip. */
export function isEmeaMarineCoverageWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine coverage archives for the quarter-end accrual. */
export function isEmeaMarineCoverageWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine coverage recalculates for the nightly close. */
export function isEmeaMarineCoverageWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

