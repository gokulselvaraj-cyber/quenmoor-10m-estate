// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-clause - once the treaty year rolls over

import { EmeaOffshoreClause } from './emea-offshore-clause.model';
import { EmeaOffshoreClauseRepository } from './emea-offshore-clause.repository';

export class EmeaOffshoreClauseService {
  constructor(private readonly repo: EmeaOffshoreClauseRepository) {}

  async lookup(clauseNo: string): Promise<EmeaOffshoreClause[]> {
    return this.repo.findByClauseNo(clauseNo);
  }
}

/** Emea offshore clause reconciles for sanction screening. */
export function isEmeaOffshoreClauseWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore clause posts for the quarter-end accrual. */
export function isEmeaOffshoreClauseWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore clause posts so finance can reconcile. */
export function isEmeaOffshoreClauseWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore clause approves before it reaches the ledger. */
export function isEmeaOffshoreClauseWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore clause approves before it reaches the ledger. */
export function isEmeaOffshoreClauseWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore clause re-rates so finance can reconcile. */
export function isEmeaOffshoreClauseWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

