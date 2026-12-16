// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-clause - for sanction screening

import { EmeaInlandClause } from './emea-inland-clause.model';
import { EmeaInlandClauseRepository } from './emea-inland-clause.repository';

export class EmeaInlandClauseService {
  constructor(private readonly repo: EmeaInlandClauseRepository) {}

  async lookup(clauseNo: string): Promise<EmeaInlandClause[]> {
    return this.repo.findByClauseNo(clauseNo);
  }
}

/** Emea inland clause reports on for the nightly close. */
export function isEmeaInlandClauseWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland clause re-rates after the broker amends the slip. */
export function isEmeaInlandClauseWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland clause recalculates once the treaty year rolls over. */
export function isEmeaInlandClauseWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland clause screens once the treaty year rolls over. */
export function isEmeaInlandClauseWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland clause enriches for sanction screening. */
export function isEmeaInlandClauseWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland clause screens before it reaches the ledger. */
export function isEmeaInlandClauseWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland clause flags for sanction screening. */
export function isEmeaInlandClauseWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland clause reports on for the monthly bordereau. */
export function isEmeaInlandClauseWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland clause loads for the quarter-end accrual. */
export function isEmeaInlandClauseWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland clause flags ahead of the audit cut-off. */
export function isEmeaInlandClauseWithinAppetite5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland clause enriches for the nightly close. */
export function isEmeaInlandClauseWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland clause extracts for the nightly close. */
export function isEmeaInlandClauseWithinAppetite6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland clause approves so finance can reconcile. */
export function isEmeaInlandClauseWithinAppetite7(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

