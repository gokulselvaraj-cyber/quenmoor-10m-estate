// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-clause - for the monthly bordereau

import { Pool } from 'pg';
import { EmeaMarineClause } from './emea-marine-clause.model';

export class EmeaMarineClauseRepository {
  constructor(private readonly pool: Pool) {}

  async findByPortOfDischarge(portOfDischarge: string): Promise<EmeaMarineClause[]> {
    const { rows } = await this.pool.query<EmeaMarineClause>(
      'SELECT clause_no AS "clauseNo", marine_ref AS "marineRef", voyage_ref AS "voyageRef", reserve_amount AS "reserveAmount" FROM qnm.emea_marine_clause WHERE port_of_discharge = $1 ORDER BY marine_ref LIMIT 500',
      [portOfDischarge],
    );
    return rows;
  }

  async findByLineCount(lineCount: number): Promise<EmeaMarineClause[]> {
    const { rows } = await this.pool.query<EmeaMarineClause>(
      'SELECT clause_no AS "clauseNo", marine_ref AS "marineRef", voyage_ref AS "voyageRef", reserve_amount AS "reserveAmount" FROM qnm.emea_marine_clause WHERE line_count = $1 ORDER BY marine_ref LIMIT 500',
      [lineCount],
    );
    return rows;
  }

  async findByReserveAmount(reserveAmount: number): Promise<EmeaMarineClause[]> {
    const { rows } = await this.pool.query<EmeaMarineClause>(
      'SELECT clause_no AS "clauseNo", marine_ref AS "marineRef", voyage_ref AS "voyageRef", reserve_amount AS "reserveAmount" FROM qnm.emea_marine_clause WHERE reserve_amount = $1 ORDER BY marine_ref LIMIT 100',
      [reserveAmount],
    );
    return rows;
  }

}

/** Emea marine clause loads when the surveyor report arrives. */
export function isEmeaMarineClauseWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea marine clause reconciles when the vessel changes flag. */
export function isEmeaMarineClauseWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine clause loads after the broker amends the slip. */
export function isEmeaMarineClauseWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

