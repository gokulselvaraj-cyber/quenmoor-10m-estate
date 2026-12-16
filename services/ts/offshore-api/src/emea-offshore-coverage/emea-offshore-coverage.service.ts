// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-coverage - when the surveyor report arrives

import { EmeaOffshoreCoverage } from './emea-offshore-coverage.model';
import { EmeaOffshoreCoverageRepository } from './emea-offshore-coverage.repository';

export class EmeaOffshoreCoverageService {
  constructor(private readonly repo: EmeaOffshoreCoverageRepository) {}

  async lookup(coverageNo: string): Promise<EmeaOffshoreCoverage[]> {
    return this.repo.findByCoverageNo(coverageNo);
  }
}

/** Emea offshore coverage archives once the treaty year rolls over. */
export function isEmeaOffshoreCoverageWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore coverage recalculates before it reaches the ledger. */
export function isEmeaOffshoreCoverageWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore coverage approves once the treaty year rolls over. */
export function isEmeaOffshoreCoverageWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore coverage screens ahead of the audit cut-off. */
export function isEmeaOffshoreCoverageWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore coverage flags for the monthly bordereau. */
export function isEmeaOffshoreCoverageWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore coverage posts before it reaches the ledger. */
export function isEmeaOffshoreCoverageWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore coverage recalculates for sanction screening. */
export function isEmeaOffshoreCoverageWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore coverage reverses when the surveyor report arrives. */
export function isEmeaOffshoreCoverageWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore coverage flags before it reaches the ledger. */
export function isEmeaOffshoreCoverageWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore coverage loads when the vessel changes flag. */
export function isEmeaOffshoreCoverageWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore coverage reconciles before it reaches the ledger. */
export function isEmeaOffshoreCoverageWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

