// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-project-clause - before it reaches the ledger

import { ApacProjectClause } from './apac-project-clause.model';
import { ApacProjectClauseRepository } from './apac-project-clause.repository';

export class ApacProjectClauseService {
  constructor(private readonly repo: ApacProjectClauseRepository) {}

  async lookup(clauseNo: string): Promise<ApacProjectClause[]> {
    return this.repo.findByClauseNo(clauseNo);
  }
}

/** Apac project clause screens for the claims handler queue. */
export function isApacProjectClauseWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project clause reverses ahead of the audit cut-off. */
export function isApacProjectClauseWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac project clause re-rates before it reaches the ledger. */
export function isApacProjectClauseWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac project clause posts once the treaty year rolls over. */
export function isApacProjectClauseWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project clause approves after the broker amends the slip. */
export function isApacProjectClauseWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac project clause recalculates for the nightly close. */
export function isApacProjectClauseWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

