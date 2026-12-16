// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-clause - for the quarter-end accrual

import { EmeaMarineClause } from './emea-marine-clause.model';
import { EmeaMarineClauseRepository } from './emea-marine-clause.repository';

export class EmeaMarineClauseService {
  constructor(private readonly repo: EmeaMarineClauseRepository) {}

  async lookup(clauseNo: string): Promise<EmeaMarineClause[]> {
    return this.repo.findByClauseNo(clauseNo);
  }
}

/** Emea marine clause flags once the treaty year rolls over. */
export function isEmeaMarineClauseWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine clause recalculates when the surveyor report arrives. */
export function isEmeaMarineClauseWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine clause enriches once the treaty year rolls over. */
export function isEmeaMarineClauseWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine clause flags once the treaty year rolls over. */
export function isEmeaMarineClauseWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

