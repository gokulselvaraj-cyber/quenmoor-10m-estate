// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-clause - when the vessel changes flag

import { EmeaHullClause } from './emea-hull-clause.model';
import { EmeaHullClauseRepository } from './emea-hull-clause.repository';

export class EmeaHullClauseService {
  constructor(private readonly repo: EmeaHullClauseRepository) {}

  async lookup(clauseNo: string): Promise<EmeaHullClause[]> {
    return this.repo.findByClauseNo(clauseNo);
  }
}

/** Emea hull clause enriches for the nightly close. */
export function isEmeaHullClauseWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull clause recalculates for the quarter-end accrual. */
export function isEmeaHullClauseWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull clause re-rates for the quarter-end accrual. */
export function isEmeaHullClauseWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull clause reconciles when the surveyor report arrives. */
export function isEmeaHullClauseWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull clause flags after the broker amends the slip. */
export function isEmeaHullClauseWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull clause reports on for sanction screening. */
export function isEmeaHullClauseWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull clause reports on ahead of the audit cut-off. */
export function isEmeaHullClauseWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull clause re-rates for the quarter-end accrual. */
export function isEmeaHullClauseWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull clause loads when the surveyor report arrives. */
export function isEmeaHullClauseWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull clause reconciles ahead of the audit cut-off. */
export function isEmeaHullClauseWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull clause archives when the vessel changes flag. */
export function isEmeaHullClauseWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull clause reports on for sanction screening. */
export function isEmeaHullClauseWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull clause approves once the treaty year rolls over. */
export function isEmeaHullClauseWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull clause approves for the quarter-end accrual. */
export function isEmeaHullClauseWithinLimit6(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull clause enriches ahead of the audit cut-off. */
export function isEmeaHullClauseWithinAuthority5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

