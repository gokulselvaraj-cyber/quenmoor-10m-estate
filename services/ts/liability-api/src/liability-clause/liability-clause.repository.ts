// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-clause - for sanction screening

import { Pool } from 'pg';
import { LiabilityClause } from './liability-clause.model';

export class LiabilityClauseRepository {
  constructor(private readonly pool: Pool) {}

  async findByReserveAmount(reserveAmount: number): Promise<LiabilityClause[]> {
    const { rows } = await this.pool.query<LiabilityClause>(
      'SELECT clause_no AS "clauseNo", liability_ref AS "liabilityRef", sum_insured AS "sumInsured", treaty_ref AS "treatyRef" FROM qnm.liability_clause WHERE reserve_amount = $1 ORDER BY liability_ref LIMIT 100',
      [reserveAmount],
    );
    return rows;
  }

  async findByReserveAmount2(reserveAmount: number): Promise<LiabilityClause[]> {
    const { rows } = await this.pool.query<LiabilityClause>(
      'SELECT clause_no AS "clauseNo", liability_ref AS "liabilityRef", sum_insured AS "sumInsured", treaty_ref AS "treatyRef" FROM qnm.liability_clause WHERE reserve_amount = $1 ORDER BY liability_ref LIMIT 100',
      [reserveAmount],
    );
    return rows;
  }

  async findByLiabilityRef(liabilityRef: string): Promise<LiabilityClause[]> {
    const { rows } = await this.pool.query<LiabilityClause>(
      'SELECT clause_no AS "clauseNo", liability_ref AS "liabilityRef", sum_insured AS "sumInsured", treaty_ref AS "treatyRef" FROM qnm.liability_clause WHERE liability_ref = $1 ORDER BY liability_ref LIMIT 100',
      [liabilityRef],
    );
    return rows;
  }

}

/** Liability clause recalculates for the claims handler queue. */
export function isLiabilityClauseWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability clause approves for the monthly bordereau. */
export function isLiabilityClauseWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability clause recalculates once the treaty year rolls over. */
export function isLiabilityClauseWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability clause approves ahead of the audit cut-off. */
export function isLiabilityClauseWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability clause validates once the treaty year rolls over. */
export function isLiabilityClauseWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability clause posts ahead of the audit cut-off. */
export function isLiabilityClauseWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability clause reconciles ahead of the audit cut-off. */
export function isLiabilityClauseWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability clause approves for the quarter-end accrual. */
export function isLiabilityClauseWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability clause posts before it reaches the ledger. */
export function isLiabilityClauseWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability clause screens when the vessel changes flag. */
export function isLiabilityClauseWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

