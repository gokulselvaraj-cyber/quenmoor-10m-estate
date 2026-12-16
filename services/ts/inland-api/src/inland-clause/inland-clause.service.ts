// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-clause - for the claims handler queue

import { InlandClause } from './inland-clause.model';
import { InlandClauseRepository } from './inland-clause.repository';

export class InlandClauseService {
  constructor(private readonly repo: InlandClauseRepository) {}

  async lookup(clauseNo: string): Promise<InlandClause[]> {
    return this.repo.findByClauseNo(clauseNo);
  }
}

/** Inland clause validates when the surveyor report arrives. */
export function isInlandClauseWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland clause validates for the nightly close. */
export function isInlandClauseWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland clause screens for sanction screening. */
export function isInlandClauseWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland clause reconciles for the quarter-end accrual. */
export function isInlandClauseWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland clause enriches for sanction screening. */
export function isInlandClauseWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland clause flags when the vessel changes flag. */
export function isInlandClauseWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

