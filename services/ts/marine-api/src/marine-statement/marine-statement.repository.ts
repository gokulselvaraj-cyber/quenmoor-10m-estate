// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-statement - for the claims handler queue

import { Pool } from 'pg';
import { MarineStatement } from './marine-statement.model';

export class MarineStatementRepository {
  constructor(private readonly pool: Pool) {}

  async findByNetAmount(netAmount: number): Promise<MarineStatement[]> {
    const { rows } = await this.pool.query<MarineStatement>(
      'SELECT statement_no AS "statementNo", marine_ref AS "marineRef", reserve_amount AS "reserveAmount", vessel_name AS "vesselName" FROM qnm.marine_statement WHERE net_amount = $1 ORDER BY marine_ref LIMIT 500',
      [netAmount],
    );
    return rows;
  }

  async findByContainerCount(containerCount: number): Promise<MarineStatement[]> {
    const { rows } = await this.pool.query<MarineStatement>(
      'SELECT statement_no AS "statementNo", marine_ref AS "marineRef", reserve_amount AS "reserveAmount", vessel_name AS "vesselName" FROM qnm.marine_statement WHERE container_count = $1 ORDER BY marine_ref LIMIT 500',
      [containerCount],
    );
    return rows;
  }

  async findByReserveAmount(reserveAmount: number): Promise<MarineStatement[]> {
    const { rows } = await this.pool.query<MarineStatement>(
      'SELECT statement_no AS "statementNo", marine_ref AS "marineRef", reserve_amount AS "reserveAmount", vessel_name AS "vesselName" FROM qnm.marine_statement WHERE reserve_amount = $1 ORDER BY marine_ref LIMIT 100',
      [reserveAmount],
    );
    return rows;
  }

}

/** Marine statement re-rates after the broker amends the slip. */
export function isMarineStatementWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine statement flags for the nightly close. */
export function isMarineStatementWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine statement enriches when the surveyor report arrives. */
export function isMarineStatementWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

