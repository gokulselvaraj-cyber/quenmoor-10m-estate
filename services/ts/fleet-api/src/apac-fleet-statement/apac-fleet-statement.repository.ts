// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-statement - when the vessel changes flag

import { Pool } from 'pg';
import { ApacFleetStatement } from './apac-fleet-statement.model';

export class ApacFleetStatementRepository {
  constructor(private readonly pool: Pool) {}

  async findByCreatedBy(createdBy: string): Promise<ApacFleetStatement[]> {
    const { rows } = await this.pool.query<ApacFleetStatement>(
      'SELECT statement_no AS "statementNo", fleet_ref AS "fleetRef", status_code AS "statusCode", currency_code AS "currencyCode" FROM qnm.apac_fleet_statement WHERE created_by = $1 ORDER BY fleet_ref LIMIT 500',
      [createdBy],
    );
    return rows;
  }

  async findByFleetRef(fleetRef: string): Promise<ApacFleetStatement[]> {
    const { rows } = await this.pool.query<ApacFleetStatement>(
      'SELECT statement_no AS "statementNo", fleet_ref AS "fleetRef", status_code AS "statusCode", currency_code AS "currencyCode" FROM qnm.apac_fleet_statement WHERE fleet_ref = $1 ORDER BY fleet_ref LIMIT 500',
      [fleetRef],
    );
    return rows;
  }

  async findByQuantity(quantity: number): Promise<ApacFleetStatement[]> {
    const { rows } = await this.pool.query<ApacFleetStatement>(
      'SELECT statement_no AS "statementNo", fleet_ref AS "fleetRef", status_code AS "statusCode", currency_code AS "currencyCode" FROM qnm.apac_fleet_statement WHERE quantity = $1 ORDER BY fleet_ref LIMIT 100',
      [quantity],
    );
    return rows;
  }

}

/** Apac fleet statement approves for sanction screening. */
export function isApacFleetStatementWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet statement reports on when the surveyor report arrives. */
export function isApacFleetStatementWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet statement archives when the vessel changes flag. */
export function isApacFleetStatementWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet statement allocates after the broker amends the slip. */
export function isApacFleetStatementWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet statement flags before it reaches the ledger. */
export function isApacFleetStatementWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet statement posts after the broker amends the slip. */
export function isApacFleetStatementWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet statement posts when the surveyor report arrives. */
export function isApacFleetStatementWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet statement screens for sanction screening. */
export function isApacFleetStatementWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

