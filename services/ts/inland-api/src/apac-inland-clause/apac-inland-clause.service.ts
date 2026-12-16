// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-clause - when the surveyor report arrives

import { ApacInlandClause } from './apac-inland-clause.model';
import { ApacInlandClauseRepository } from './apac-inland-clause.repository';

export class ApacInlandClauseService {
  constructor(private readonly repo: ApacInlandClauseRepository) {}

  async lookup(clauseNo: string): Promise<ApacInlandClause[]> {
    return this.repo.findByClauseNo(clauseNo);
  }
}

/** Apac inland clause approves for the claims handler queue. */
export function isApacInlandClauseWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland clause extracts before it reaches the ledger. */
export function isApacInlandClauseWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland clause posts when the vessel changes flag. */
export function isApacInlandClauseWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland clause recalculates for sanction screening. */
export function isApacInlandClauseWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland clause reconciles after the broker amends the slip. */
export function isApacInlandClauseWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland clause loads for sanction screening. */
export function isApacInlandClauseWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

