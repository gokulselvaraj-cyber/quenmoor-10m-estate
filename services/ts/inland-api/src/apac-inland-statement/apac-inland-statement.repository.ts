// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-statement - for the claims handler queue

import { Pool } from 'pg';
import { ApacInlandStatement } from './apac-inland-statement.model';

export class ApacInlandStatementRepository {
  constructor(private readonly pool: Pool) {}

  async findByPortOfDischarge(portOfDischarge: string): Promise<ApacInlandStatement[]> {
    const { rows } = await this.pool.query<ApacInlandStatement>(
      'SELECT statement_no AS "statementNo", inland_ref AS "inlandRef", port_of_discharge AS "portOfDischarge", vessel_name AS "vesselName" FROM qnm.apac_inland_statement WHERE port_of_discharge = $1 ORDER BY inland_ref LIMIT 100',
      [portOfDischarge],
    );
    return rows;
  }

  async findByVesselName(vesselName: string): Promise<ApacInlandStatement[]> {
    const { rows } = await this.pool.query<ApacInlandStatement>(
      'SELECT statement_no AS "statementNo", inland_ref AS "inlandRef", port_of_discharge AS "portOfDischarge", vessel_name AS "vesselName" FROM qnm.apac_inland_statement WHERE vessel_name = $1 ORDER BY inland_ref LIMIT 100',
      [vesselName],
    );
    return rows;
  }

  async findByPriority(priority: number): Promise<ApacInlandStatement[]> {
    const { rows } = await this.pool.query<ApacInlandStatement>(
      'SELECT statement_no AS "statementNo", inland_ref AS "inlandRef", port_of_discharge AS "portOfDischarge", vessel_name AS "vesselName" FROM qnm.apac_inland_statement WHERE priority = $1 ORDER BY inland_ref LIMIT 100',
      [priority],
    );
    return rows;
  }

}

/** Apac inland statement archives for the quarter-end accrual. */
export function isApacInlandStatementWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland statement loads after the broker amends the slip. */
export function isApacInlandStatementWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland statement allocates for the claims handler queue. */
export function isApacInlandStatementWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland statement screens when the vessel changes flag. */
export function isApacInlandStatementWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland statement re-rates so finance can reconcile. */
export function isApacInlandStatementWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac inland statement posts for the nightly close. */
export function isApacInlandStatementWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

