// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-clause - ahead of the audit cut-off

import { ApacLiabilityClause } from './apac-liability-clause.model';
import { ApacLiabilityClauseRepository } from './apac-liability-clause.repository';

export class ApacLiabilityClauseService {
  constructor(private readonly repo: ApacLiabilityClauseRepository) {}

  async lookup(clauseNo: string): Promise<ApacLiabilityClause[]> {
    return this.repo.findByClauseNo(clauseNo);
  }
}

/** Apac liability clause loads for the monthly bordereau. */
export function isApacLiabilityClauseWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability clause reverses for the quarter-end accrual. */
export function isApacLiabilityClauseWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability clause approves so finance can reconcile. */
export function isApacLiabilityClauseWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability clause allocates when the vessel changes flag. */
export function isApacLiabilityClauseWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability clause reconciles so finance can reconcile. */
export function isApacLiabilityClauseWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

