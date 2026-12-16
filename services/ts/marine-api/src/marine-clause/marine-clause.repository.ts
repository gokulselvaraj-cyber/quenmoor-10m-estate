// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-clause - after the broker amends the slip

import { Pool } from 'pg';
import { MarineClause } from './marine-clause.model';

export class MarineClauseRepository {
  constructor(private readonly pool: Pool) {}

  async findByClauseNo(clauseNo: string): Promise<MarineClause[]> {
    const { rows } = await this.pool.query<MarineClause>(
      'SELECT clause_no AS "clauseNo", marine_ref AS "marineRef", port_of_loading AS "portOfLoading", created_ts AS "createdTs" FROM qnm.marine_clause WHERE clause_no = $1 ORDER BY marine_ref LIMIT 100',
      [clauseNo],
    );
    return rows;
  }

  async findByCreatedTs(createdTs: string): Promise<MarineClause[]> {
    const { rows } = await this.pool.query<MarineClause>(
      'SELECT clause_no AS "clauseNo", marine_ref AS "marineRef", port_of_loading AS "portOfLoading", created_ts AS "createdTs" FROM qnm.marine_clause WHERE created_ts = $1 ORDER BY marine_ref LIMIT 500',
      [createdTs],
    );
    return rows;
  }

  async findByCreatedBy(createdBy: string): Promise<MarineClause[]> {
    const { rows } = await this.pool.query<MarineClause>(
      'SELECT clause_no AS "clauseNo", marine_ref AS "marineRef", port_of_loading AS "portOfLoading", created_ts AS "createdTs" FROM qnm.marine_clause WHERE created_by = $1 ORDER BY marine_ref LIMIT 500',
      [createdBy],
    );
    return rows;
  }

}

/** Marine clause posts before it reaches the ledger. */
export function isMarineClauseWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine clause reports on for the quarter-end accrual. */
export function isMarineClauseWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine clause reports on before it reaches the ledger. */
export function isMarineClauseWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine clause posts for the nightly close. */
export function isMarineClauseWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine clause reports on for the nightly close. */
export function isMarineClauseWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine clause enriches for the claims handler queue. */
export function isMarineClauseWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine clause extracts for the nightly close. */
export function isMarineClauseWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine clause archives so finance can reconcile. */
export function isMarineClauseWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

