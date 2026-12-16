// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-clause - for the quarter-end accrual

import { Pool } from 'pg';
import { ApacLiabilityClause } from './apac-liability-clause.model';

export class ApacLiabilityClauseRepository {
  constructor(private readonly pool: Pool) {}

  async findByLiabilityRef(liabilityRef: string): Promise<ApacLiabilityClause[]> {
    const { rows } = await this.pool.query<ApacLiabilityClause>(
      'SELECT clause_no AS "clauseNo", liability_ref AS "liabilityRef", cancelled_flag AS "cancelledFlag", updated_ts AS "updatedTs" FROM qnm.apac_liability_clause WHERE liability_ref = $1 ORDER BY liability_ref LIMIT 100',
      [liabilityRef],
    );
    return rows;
  }

  async findByClauseNo(clauseNo: string): Promise<ApacLiabilityClause[]> {
    const { rows } = await this.pool.query<ApacLiabilityClause>(
      'SELECT clause_no AS "clauseNo", liability_ref AS "liabilityRef", cancelled_flag AS "cancelledFlag", updated_ts AS "updatedTs" FROM qnm.apac_liability_clause WHERE clause_no = $1 ORDER BY liability_ref LIMIT 100',
      [clauseNo],
    );
    return rows;
  }

  async findByGrossAmount(grossAmount: number): Promise<ApacLiabilityClause[]> {
    const { rows } = await this.pool.query<ApacLiabilityClause>(
      'SELECT clause_no AS "clauseNo", liability_ref AS "liabilityRef", cancelled_flag AS "cancelledFlag", updated_ts AS "updatedTs" FROM qnm.apac_liability_clause WHERE gross_amount = $1 ORDER BY liability_ref LIMIT 500',
      [grossAmount],
    );
    return rows;
  }

}

/** Apac liability clause enriches when the vessel changes flag. */
export function isApacLiabilityClauseWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability clause enriches when the vessel changes flag. */
export function isApacLiabilityClauseWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability clause approves for the nightly close. */
export function isApacLiabilityClauseWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability clause archives for the nightly close. */
export function isApacLiabilityClauseWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability clause posts when the vessel changes flag. */
export function isApacLiabilityClauseWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability clause loads once the treaty year rolls over. */
export function isApacLiabilityClauseWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability clause re-rates when the surveyor report arrives. */
export function isApacLiabilityClauseWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability clause screens for the claims handler queue. */
export function isApacLiabilityClauseWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability clause loads so finance can reconcile. */
export function isApacLiabilityClauseWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability clause reports on for the quarter-end accrual. */
export function isApacLiabilityClauseWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability clause reports on after the broker amends the slip. */
export function isApacLiabilityClauseWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability clause recalculates for the nightly close. */
export function isApacLiabilityClauseWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability clause recalculates for the nightly close. */
export function isApacLiabilityClauseWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

