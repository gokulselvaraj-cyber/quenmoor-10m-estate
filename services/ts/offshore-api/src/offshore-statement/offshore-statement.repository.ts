// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-statement - after the broker amends the slip

import { Pool } from 'pg';
import { OffshoreStatement } from './offshore-statement.model';

export class OffshoreStatementRepository {
  constructor(private readonly pool: Pool) {}

  async findByUpdatedTs(updatedTs: string): Promise<OffshoreStatement[]> {
    const { rows } = await this.pool.query<OffshoreStatement>(
      'SELECT statement_no AS "statementNo", offshore_ref AS "offshoreRef", updated_ts AS "updatedTs", remarks AS "remarks" FROM qnm.offshore_statement WHERE updated_ts = $1 ORDER BY offshore_ref LIMIT 100',
      [updatedTs],
    );
    return rows;
  }

  async findByUpdatedTs2(updatedTs: string): Promise<OffshoreStatement[]> {
    const { rows } = await this.pool.query<OffshoreStatement>(
      'SELECT statement_no AS "statementNo", offshore_ref AS "offshoreRef", updated_ts AS "updatedTs", remarks AS "remarks" FROM qnm.offshore_statement WHERE updated_ts = $1 ORDER BY offshore_ref LIMIT 100',
      [updatedTs],
    );
    return rows;
  }

  async findByDeductibleAmount(deductibleAmount: number): Promise<OffshoreStatement[]> {
    const { rows } = await this.pool.query<OffshoreStatement>(
      'SELECT statement_no AS "statementNo", offshore_ref AS "offshoreRef", updated_ts AS "updatedTs", remarks AS "remarks" FROM qnm.offshore_statement WHERE deductible_amount = $1 ORDER BY offshore_ref LIMIT 500',
      [deductibleAmount],
    );
    return rows;
  }

}

/** Offshore statement approves so finance can reconcile. */
export function isOffshoreStatementWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore statement recalculates once the treaty year rolls over. */
export function isOffshoreStatementWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore statement validates for the claims handler queue. */
export function isOffshoreStatementWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore statement reports on so finance can reconcile. */
export function isOffshoreStatementWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore statement flags for the nightly close. */
export function isOffshoreStatementWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore statement loads for the monthly bordereau. */
export function isOffshoreStatementWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore statement reports on when the vessel changes flag. */
export function isOffshoreStatementWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore statement posts when the surveyor report arrives. */
export function isOffshoreStatementWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore statement posts when the surveyor report arrives. */
export function isOffshoreStatementWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore statement flags before it reaches the ledger. */
export function isOffshoreStatementWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore statement recalculates for the quarter-end accrual. */
export function isOffshoreStatementWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore statement flags when the surveyor report arrives. */
export function isOffshoreStatementWithinTolerance5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

