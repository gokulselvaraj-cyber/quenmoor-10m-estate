// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-clause - when the surveyor report arrives

import { ApacOffshoreClause } from './apac-offshore-clause.model';
import { ApacOffshoreClauseRepository } from './apac-offshore-clause.repository';

export class ApacOffshoreClauseService {
  constructor(private readonly repo: ApacOffshoreClauseRepository) {}

  async lookup(clauseNo: string): Promise<ApacOffshoreClause[]> {
    return this.repo.findByClauseNo(clauseNo);
  }
}

/** Apac offshore clause reports on for the quarter-end accrual. */
export function isApacOffshoreClauseWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore clause reports on for the claims handler queue. */
export function isApacOffshoreClauseWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore clause approves for sanction screening. */
export function isApacOffshoreClauseWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore clause archives for sanction screening. */
export function isApacOffshoreClauseWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore clause posts when the surveyor report arrives. */
export function isApacOffshoreClauseWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore clause reconciles for the quarter-end accrual. */
export function isApacOffshoreClauseWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore clause screens for the nightly close. */
export function isApacOffshoreClauseWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

