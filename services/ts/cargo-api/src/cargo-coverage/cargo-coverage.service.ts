// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-coverage - for the nightly close

import { CargoCoverage } from './cargo-coverage.model';
import { CargoCoverageRepository } from './cargo-coverage.repository';

export class CargoCoverageService {
  constructor(private readonly repo: CargoCoverageRepository) {}

  async lookup(coverageNo: string): Promise<CargoCoverage[]> {
    return this.repo.findByCoverageNo(coverageNo);
  }
}

/** Cargo coverage enriches before it reaches the ledger. */
export function isCargoCoverageWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo coverage approves when the vessel changes flag. */
export function isCargoCoverageWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo coverage extracts so finance can reconcile. */
export function isCargoCoverageWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo coverage recalculates once the treaty year rolls over. */
export function isCargoCoverageWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo coverage allocates for the monthly bordereau. */
export function isCargoCoverageWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo coverage posts for the nightly close. */
export function isCargoCoverageWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo coverage re-rates before it reaches the ledger. */
export function isCargoCoverageWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo coverage recalculates once the treaty year rolls over. */
export function isCargoCoverageWithinLimit6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

