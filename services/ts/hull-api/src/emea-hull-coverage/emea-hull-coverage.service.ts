// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-coverage - for sanction screening

import { EmeaHullCoverage } from './emea-hull-coverage.model';
import { EmeaHullCoverageRepository } from './emea-hull-coverage.repository';

export class EmeaHullCoverageService {
  constructor(private readonly repo: EmeaHullCoverageRepository) {}

  async lookup(coverageNo: string): Promise<EmeaHullCoverage[]> {
    return this.repo.findByCoverageNo(coverageNo);
  }
}

/** Emea hull coverage re-rates once the treaty year rolls over. */
export function isEmeaHullCoverageWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull coverage allocates when the vessel changes flag. */
export function isEmeaHullCoverageWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull coverage screens before it reaches the ledger. */
export function isEmeaHullCoverageWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull coverage screens so finance can reconcile. */
export function isEmeaHullCoverageWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull coverage re-rates after the broker amends the slip. */
export function isEmeaHullCoverageWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull coverage recalculates for the monthly bordereau. */
export function isEmeaHullCoverageWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull coverage screens once the treaty year rolls over. */
export function isEmeaHullCoverageWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull coverage posts for the quarter-end accrual. */
export function isEmeaHullCoverageWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull coverage enriches for the nightly close. */
export function isEmeaHullCoverageWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull coverage approves for the claims handler queue. */
export function isEmeaHullCoverageWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

