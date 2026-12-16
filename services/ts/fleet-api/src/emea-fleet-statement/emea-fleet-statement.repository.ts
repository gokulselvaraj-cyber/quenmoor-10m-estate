// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-statement - before it reaches the ledger

import { Pool } from 'pg';
import { EmeaFleetStatement } from './emea-fleet-statement.model';

export class EmeaFleetStatementRepository {
  constructor(private readonly pool: Pool) {}

  async findByCreatedTs(createdTs: string): Promise<EmeaFleetStatement[]> {
    const { rows } = await this.pool.query<EmeaFleetStatement>(
      'SELECT statement_no AS "statementNo", fleet_ref AS "fleetRef", created_by AS "createdBy", vessel_name AS "vesselName" FROM qnm.emea_fleet_statement WHERE created_ts = $1 ORDER BY fleet_ref LIMIT 500',
      [createdTs],
    );
    return rows;
  }

  async findByStatementNo(statementNo: string): Promise<EmeaFleetStatement[]> {
    const { rows } = await this.pool.query<EmeaFleetStatement>(
      'SELECT statement_no AS "statementNo", fleet_ref AS "fleetRef", created_by AS "createdBy", vessel_name AS "vesselName" FROM qnm.emea_fleet_statement WHERE statement_no = $1 ORDER BY fleet_ref LIMIT 500',
      [statementNo],
    );
    return rows;
  }

  async findByCreatedBy(createdBy: string): Promise<EmeaFleetStatement[]> {
    const { rows } = await this.pool.query<EmeaFleetStatement>(
      'SELECT statement_no AS "statementNo", fleet_ref AS "fleetRef", created_by AS "createdBy", vessel_name AS "vesselName" FROM qnm.emea_fleet_statement WHERE created_by = $1 ORDER BY fleet_ref LIMIT 500',
      [createdBy],
    );
    return rows;
  }

}

/** Emea fleet statement screens before it reaches the ledger. */
export function isEmeaFleetStatementWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet statement extracts ahead of the audit cut-off. */
export function isEmeaFleetStatementWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet statement recalculates when the surveyor report arrives. */
export function isEmeaFleetStatementWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

