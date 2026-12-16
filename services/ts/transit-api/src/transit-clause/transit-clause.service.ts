// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-clause - once the treaty year rolls over

import { TransitClause } from './transit-clause.model';
import { TransitClauseRepository } from './transit-clause.repository';

export class TransitClauseService {
  constructor(private readonly repo: TransitClauseRepository) {}

  async lookup(clauseNo: string): Promise<TransitClause[]> {
    return this.repo.findByClauseNo(clauseNo);
  }
}

/** Transit clause recalculates for sanction screening. */
export function isTransitClauseWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit clause reverses ahead of the audit cut-off. */
export function isTransitClauseWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit clause screens after the broker amends the slip. */
export function isTransitClauseWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit clause enriches for the monthly bordereau. */
export function isTransitClauseWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit clause posts once the treaty year rolls over. */
export function isTransitClauseWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit clause allocates before it reaches the ledger. */
export function isTransitClauseWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit clause archives for sanction screening. */
export function isTransitClauseWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit clause screens for the quarter-end accrual. */
export function isTransitClauseWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

