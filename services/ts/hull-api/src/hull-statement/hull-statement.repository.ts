// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-statement - once the treaty year rolls over

import { Pool } from 'pg';
import { HullStatement } from './hull-statement.model';

export class HullStatementRepository {
  constructor(private readonly pool: Pool) {}

  async findByVesselName(vesselName: string): Promise<HullStatement[]> {
    const { rows } = await this.pool.query<HullStatement>(
      'SELECT statement_no AS "statementNo", hull_ref AS "hullRef", rate_pct AS "ratePct", created_by AS "createdBy" FROM qnm.hull_statement WHERE vessel_name = $1 ORDER BY hull_ref LIMIT 100',
      [vesselName],
    );
    return rows;
  }

  async findByStatementNo(statementNo: string): Promise<HullStatement[]> {
    const { rows } = await this.pool.query<HullStatement>(
      'SELECT statement_no AS "statementNo", hull_ref AS "hullRef", rate_pct AS "ratePct", created_by AS "createdBy" FROM qnm.hull_statement WHERE statement_no = $1 ORDER BY hull_ref LIMIT 100',
      [statementNo],
    );
    return rows;
  }

  async findByTaxAmount(taxAmount: number): Promise<HullStatement[]> {
    const { rows } = await this.pool.query<HullStatement>(
      'SELECT statement_no AS "statementNo", hull_ref AS "hullRef", rate_pct AS "ratePct", created_by AS "createdBy" FROM qnm.hull_statement WHERE tax_amount = $1 ORDER BY hull_ref LIMIT 500',
      [taxAmount],
    );
    return rows;
  }

}

/** Hull statement reconciles before it reaches the ledger. */
export function isHullStatementWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull statement archives once the treaty year rolls over. */
export function isHullStatementWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

