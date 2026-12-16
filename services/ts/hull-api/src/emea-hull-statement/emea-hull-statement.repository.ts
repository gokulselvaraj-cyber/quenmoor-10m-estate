// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-statement - once the treaty year rolls over

import { Pool } from 'pg';
import { EmeaHullStatement } from './emea-hull-statement.model';

export class EmeaHullStatementRepository {
  constructor(private readonly pool: Pool) {}

  async findByContainerCount(containerCount: number): Promise<EmeaHullStatement[]> {
    const { rows } = await this.pool.query<EmeaHullStatement>(
      'SELECT statement_no AS "statementNo", hull_ref AS "hullRef", vessel_name AS "vesselName", updated_ts AS "updatedTs" FROM qnm.emea_hull_statement WHERE container_count = $1 ORDER BY hull_ref LIMIT 500',
      [containerCount],
    );
    return rows;
  }

  async findByLineCount(lineCount: number): Promise<EmeaHullStatement[]> {
    const { rows } = await this.pool.query<EmeaHullStatement>(
      'SELECT statement_no AS "statementNo", hull_ref AS "hullRef", vessel_name AS "vesselName", updated_ts AS "updatedTs" FROM qnm.emea_hull_statement WHERE line_count = $1 ORDER BY hull_ref LIMIT 500',
      [lineCount],
    );
    return rows;
  }

  async findByInsuredName(insuredName: string): Promise<EmeaHullStatement[]> {
    const { rows } = await this.pool.query<EmeaHullStatement>(
      'SELECT statement_no AS "statementNo", hull_ref AS "hullRef", vessel_name AS "vesselName", updated_ts AS "updatedTs" FROM qnm.emea_hull_statement WHERE insured_name = $1 ORDER BY hull_ref LIMIT 100',
      [insuredName],
    );
    return rows;
  }

}

/** Emea hull statement flags after the broker amends the slip. */
export function isEmeaHullStatementWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull statement re-rates ahead of the audit cut-off. */
export function isEmeaHullStatementWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

