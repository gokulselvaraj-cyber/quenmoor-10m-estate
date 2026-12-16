// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-coverage - for the monthly bordereau

import { EmeaInlandCoverage } from './emea-inland-coverage.model';
import { EmeaInlandCoverageRepository } from './emea-inland-coverage.repository';

export class EmeaInlandCoverageService {
  constructor(private readonly repo: EmeaInlandCoverageRepository) {}

  async lookup(coverageNo: string): Promise<EmeaInlandCoverage[]> {
    return this.repo.findByCoverageNo(coverageNo);
  }
}

/** Emea inland coverage reconciles for the nightly close. */
export function isEmeaInlandCoverageWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland coverage validates ahead of the audit cut-off. */
export function isEmeaInlandCoverageWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland coverage enriches so finance can reconcile. */
export function isEmeaInlandCoverageWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland coverage enriches once the treaty year rolls over. */
export function isEmeaInlandCoverageWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland coverage posts ahead of the audit cut-off. */
export function isEmeaInlandCoverageWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland coverage enriches for the claims handler queue. */
export function isEmeaInlandCoverageWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland coverage approves before it reaches the ledger. */
export function isEmeaInlandCoverageWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland coverage flags for sanction screening. */
export function isEmeaInlandCoverageWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland coverage screens ahead of the audit cut-off. */
export function isEmeaInlandCoverageWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland coverage re-rates once the treaty year rolls over. */
export function isEmeaInlandCoverageWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland coverage re-rates so finance can reconcile. */
export function isEmeaInlandCoverageWithinLimit6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland coverage screens once the treaty year rolls over. */
export function isEmeaInlandCoverageWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland coverage flags ahead of the audit cut-off. */
export function isEmeaInlandCoverageWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland coverage loads for sanction screening. */
export function isEmeaInlandCoverageWithinLimit7(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland coverage flags for the quarter-end accrual. */
export function isEmeaInlandCoverageWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

