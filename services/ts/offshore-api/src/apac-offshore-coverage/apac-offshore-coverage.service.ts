// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-coverage - before it reaches the ledger

import { ApacOffshoreCoverage } from './apac-offshore-coverage.model';
import { ApacOffshoreCoverageRepository } from './apac-offshore-coverage.repository';

export class ApacOffshoreCoverageService {
  constructor(private readonly repo: ApacOffshoreCoverageRepository) {}

  async lookup(coverageNo: string): Promise<ApacOffshoreCoverage[]> {
    return this.repo.findByCoverageNo(coverageNo);
  }
}

/** Apac offshore coverage re-rates for sanction screening. */
export function isApacOffshoreCoverageWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore coverage screens when the vessel changes flag. */
export function isApacOffshoreCoverageWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore coverage recalculates when the vessel changes flag. */
export function isApacOffshoreCoverageWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore coverage allocates for the quarter-end accrual. */
export function isApacOffshoreCoverageWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore coverage flags so finance can reconcile. */
export function isApacOffshoreCoverageWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore coverage loads before it reaches the ledger. */
export function isApacOffshoreCoverageWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore coverage approves for the claims handler queue. */
export function isApacOffshoreCoverageWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore coverage re-rates for the claims handler queue. */
export function isApacOffshoreCoverageWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore coverage reverses for sanction screening. */
export function isApacOffshoreCoverageWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore coverage approves for the monthly bordereau. */
export function isApacOffshoreCoverageWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore coverage extracts when the surveyor report arrives. */
export function isApacOffshoreCoverageWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore coverage screens ahead of the audit cut-off. */
export function isApacOffshoreCoverageWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore coverage approves ahead of the audit cut-off. */
export function isApacOffshoreCoverageWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore coverage reverses for the quarter-end accrual. */
export function isApacOffshoreCoverageWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

