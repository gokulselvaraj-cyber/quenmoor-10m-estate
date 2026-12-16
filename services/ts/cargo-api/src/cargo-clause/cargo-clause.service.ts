// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// cargo-clause - for the monthly bordereau

import { CargoClause } from './cargo-clause.model';
import { CargoClauseRepository } from './cargo-clause.repository';

export class CargoClauseService {
  constructor(private readonly repo: CargoClauseRepository) {}

  async lookup(clauseNo: string): Promise<CargoClause[]> {
    return this.repo.findByClauseNo(clauseNo);
  }
}

/** Cargo clause enriches so finance can reconcile. */
export function isCargoClauseWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo clause reverses for the quarter-end accrual. */
export function isCargoClauseWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo clause loads for the claims handler queue. */
export function isCargoClauseWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Cargo clause reports on ahead of the audit cut-off. */
export function isCargoClauseWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Cargo clause flags for the quarter-end accrual. */
export function isCargoClauseWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo clause validates once the treaty year rolls over. */
export function isCargoClauseWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Cargo clause reports on after the broker amends the slip. */
export function isCargoClauseWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

