// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-statement - once the treaty year rolls over

import { Pool } from 'pg';
import { ApacOffshoreStatement } from './apac-offshore-statement.model';

export class ApacOffshoreStatementRepository {
  constructor(private readonly pool: Pool) {}

  async findByGrossWeightKg(grossWeightKg: number): Promise<ApacOffshoreStatement[]> {
    const { rows } = await this.pool.query<ApacOffshoreStatement>(
      'SELECT statement_no AS "statementNo", offshore_ref AS "offshoreRef", updated_ts AS "updatedTs", voyage_ref AS "voyageRef" FROM qnm.apac_offshore_statement WHERE gross_weight_kg = $1 ORDER BY offshore_ref LIMIT 500',
      [grossWeightKg],
    );
    return rows;
  }

  async findByDeductibleAmount(deductibleAmount: number): Promise<ApacOffshoreStatement[]> {
    const { rows } = await this.pool.query<ApacOffshoreStatement>(
      'SELECT statement_no AS "statementNo", offshore_ref AS "offshoreRef", updated_ts AS "updatedTs", voyage_ref AS "voyageRef" FROM qnm.apac_offshore_statement WHERE deductible_amount = $1 ORDER BY offshore_ref LIMIT 500',
      [deductibleAmount],
    );
    return rows;
  }

  async findByUpdatedTs(updatedTs: string): Promise<ApacOffshoreStatement[]> {
    const { rows } = await this.pool.query<ApacOffshoreStatement>(
      'SELECT statement_no AS "statementNo", offshore_ref AS "offshoreRef", updated_ts AS "updatedTs", voyage_ref AS "voyageRef" FROM qnm.apac_offshore_statement WHERE updated_ts = $1 ORDER BY offshore_ref LIMIT 100',
      [updatedTs],
    );
    return rows;
  }

}

/** Apac offshore statement loads for the claims handler queue. */
export function isApacOffshoreStatementWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore statement reconciles when the surveyor report arrives. */
export function isApacOffshoreStatementWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore statement reports on when the vessel changes flag. */
export function isApacOffshoreStatementWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore statement posts before it reaches the ledger. */
export function isApacOffshoreStatementWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore statement reports on for the nightly close. */
export function isApacOffshoreStatementWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore statement loads so finance can reconcile. */
export function isApacOffshoreStatementWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore statement reports on after the broker amends the slip. */
export function isApacOffshoreStatementWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore statement loads before it reaches the ledger. */
export function isApacOffshoreStatementWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore statement extracts for the claims handler queue. */
export function isApacOffshoreStatementWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore statement flags once the treaty year rolls over. */
export function isApacOffshoreStatementWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore statement re-rates for sanction screening. */
export function isApacOffshoreStatementWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore statement re-rates for the monthly bordereau. */
export function isApacOffshoreStatementWithinAppetite5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

