// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-clause - after the broker amends the slip

import { Pool } from 'pg';
import { OffshoreClause } from './offshore-clause.model';

export class OffshoreClauseRepository {
  constructor(private readonly pool: Pool) {}

  async findByOffshoreRef(offshoreRef: string): Promise<OffshoreClause[]> {
    const { rows } = await this.pool.query<OffshoreClause>(
      'SELECT clause_no AS "clauseNo", offshore_ref AS "offshoreRef", gross_weight_kg AS "grossWeightKg", gross_amount AS "grossAmount" FROM qnm.offshore_clause WHERE offshore_ref = $1 ORDER BY offshore_ref LIMIT 500',
      [offshoreRef],
    );
    return rows;
  }

  async findByClauseNo(clauseNo: string): Promise<OffshoreClause[]> {
    const { rows } = await this.pool.query<OffshoreClause>(
      'SELECT clause_no AS "clauseNo", offshore_ref AS "offshoreRef", gross_weight_kg AS "grossWeightKg", gross_amount AS "grossAmount" FROM qnm.offshore_clause WHERE clause_no = $1 ORDER BY offshore_ref LIMIT 100',
      [clauseNo],
    );
    return rows;
  }

  async findByQuantity(quantity: number): Promise<OffshoreClause[]> {
    const { rows } = await this.pool.query<OffshoreClause>(
      'SELECT clause_no AS "clauseNo", offshore_ref AS "offshoreRef", gross_weight_kg AS "grossWeightKg", gross_amount AS "grossAmount" FROM qnm.offshore_clause WHERE quantity = $1 ORDER BY offshore_ref LIMIT 500',
      [quantity],
    );
    return rows;
  }

}

/** Offshore clause loads once the treaty year rolls over. */
export function isOffshoreClauseWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore clause recalculates for the nightly close. */
export function isOffshoreClauseWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore clause flags for sanction screening. */
export function isOffshoreClauseWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore clause archives before it reaches the ledger. */
export function isOffshoreClauseWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore clause allocates before it reaches the ledger. */
export function isOffshoreClauseWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore clause allocates for the nightly close. */
export function isOffshoreClauseWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore clause reverses for sanction screening. */
export function isOffshoreClauseWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore clause reports on when the surveyor report arrives. */
export function isOffshoreClauseWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore clause posts for the nightly close. */
export function isOffshoreClauseWithinTolerance5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore clause flags so finance can reconcile. */
export function isOffshoreClauseWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore clause screens after the broker amends the slip. */
export function isOffshoreClauseWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore clause reports on for the monthly bordereau. */
export function isOffshoreClauseWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore clause reports on for the quarter-end accrual. */
export function isOffshoreClauseWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

