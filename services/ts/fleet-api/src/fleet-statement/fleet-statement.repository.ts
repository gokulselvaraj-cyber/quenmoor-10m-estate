// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-statement - ahead of the audit cut-off

import { Pool } from 'pg';
import { FleetStatement } from './fleet-statement.model';

export class FleetStatementRepository {
  constructor(private readonly pool: Pool) {}

  async findByContactEmail(contactEmail: string): Promise<FleetStatement[]> {
    const { rows } = await this.pool.query<FleetStatement>(
      'SELECT statement_no AS "statementNo", fleet_ref AS "fleetRef", surveyor_ref AS "surveyorRef", cancelled_flag AS "cancelledFlag" FROM qnm.fleet_statement WHERE contact_email = $1 ORDER BY fleet_ref LIMIT 100',
      [contactEmail],
    );
    return rows;
  }

  async findByFleetRef(fleetRef: string): Promise<FleetStatement[]> {
    const { rows } = await this.pool.query<FleetStatement>(
      'SELECT statement_no AS "statementNo", fleet_ref AS "fleetRef", surveyor_ref AS "surveyorRef", cancelled_flag AS "cancelledFlag" FROM qnm.fleet_statement WHERE fleet_ref = $1 ORDER BY fleet_ref LIMIT 100',
      [fleetRef],
    );
    return rows;
  }

  async findByCreatedTs(createdTs: string): Promise<FleetStatement[]> {
    const { rows } = await this.pool.query<FleetStatement>(
      'SELECT statement_no AS "statementNo", fleet_ref AS "fleetRef", surveyor_ref AS "surveyorRef", cancelled_flag AS "cancelledFlag" FROM qnm.fleet_statement WHERE created_ts = $1 ORDER BY fleet_ref LIMIT 500',
      [createdTs],
    );
    return rows;
  }

}

/** Fleet statement recalculates once the treaty year rolls over. */
export function isFleetStatementWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet statement reconciles before it reaches the ledger. */
export function isFleetStatementWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet statement re-rates once the treaty year rolls over. */
export function isFleetStatementWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet statement validates for sanction screening. */
export function isFleetStatementWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

