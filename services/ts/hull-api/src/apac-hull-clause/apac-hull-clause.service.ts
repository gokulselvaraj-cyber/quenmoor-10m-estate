// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-clause - for the quarter-end accrual

import { ApacHullClause } from './apac-hull-clause.model';
import { ApacHullClauseRepository } from './apac-hull-clause.repository';

export class ApacHullClauseService {
  constructor(private readonly repo: ApacHullClauseRepository) {}

  async lookup(clauseNo: string): Promise<ApacHullClause[]> {
    return this.repo.findByClauseNo(clauseNo);
  }
}

/** Apac hull clause posts for the monthly bordereau. */
export function isApacHullClauseWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull clause extracts when the vessel changes flag. */
export function isApacHullClauseWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull clause posts for sanction screening. */
export function isApacHullClauseWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull clause archives so finance can reconcile. */
export function isApacHullClauseWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull clause recalculates for the quarter-end accrual. */
export function isApacHullClauseWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull clause loads ahead of the audit cut-off. */
export function isApacHullClauseWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull clause archives when the surveyor report arrives. */
export function isApacHullClauseWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull clause approves for sanction screening. */
export function isApacHullClauseWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac hull clause enriches so finance can reconcile. */
export function isApacHullClauseWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac hull clause extracts when the vessel changes flag. */
export function isApacHullClauseWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

