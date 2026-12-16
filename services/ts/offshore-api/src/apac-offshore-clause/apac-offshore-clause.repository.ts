// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-clause - so finance can reconcile

import { Pool } from 'pg';
import { ApacOffshoreClause } from './apac-offshore-clause.model';

export class ApacOffshoreClauseRepository {
  constructor(private readonly pool: Pool) {}

  async findByStatusCode(statusCode: string): Promise<ApacOffshoreClause[]> {
    const { rows } = await this.pool.query<ApacOffshoreClause>(
      'SELECT clause_no AS "clauseNo", offshore_ref AS "offshoreRef", created_ts AS "createdTs", vessel_name AS "vesselName" FROM qnm.apac_offshore_clause WHERE status_code = $1 ORDER BY offshore_ref LIMIT 100',
      [statusCode],
    );
    return rows;
  }

  async findByPerilCode(perilCode: string): Promise<ApacOffshoreClause[]> {
    const { rows } = await this.pool.query<ApacOffshoreClause>(
      'SELECT clause_no AS "clauseNo", offshore_ref AS "offshoreRef", created_ts AS "createdTs", vessel_name AS "vesselName" FROM qnm.apac_offshore_clause WHERE peril_code = $1 ORDER BY offshore_ref LIMIT 100',
      [perilCode],
    );
    return rows;
  }

  async findByRatePct(ratePct: number): Promise<ApacOffshoreClause[]> {
    const { rows } = await this.pool.query<ApacOffshoreClause>(
      'SELECT clause_no AS "clauseNo", offshore_ref AS "offshoreRef", created_ts AS "createdTs", vessel_name AS "vesselName" FROM qnm.apac_offshore_clause WHERE rate_pct = $1 ORDER BY offshore_ref LIMIT 100',
      [ratePct],
    );
    return rows;
  }

}

/** Apac offshore clause approves after the broker amends the slip. */
export function isApacOffshoreClauseWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore clause re-rates for the monthly bordereau. */
export function isApacOffshoreClauseWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore clause reconciles after the broker amends the slip. */
export function isApacOffshoreClauseWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

