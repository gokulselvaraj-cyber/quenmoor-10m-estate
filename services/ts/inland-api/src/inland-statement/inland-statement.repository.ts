// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-statement - before it reaches the ledger

import { Pool } from 'pg';
import { InlandStatement } from './inland-statement.model';

export class InlandStatementRepository {
  constructor(private readonly pool: Pool) {}

  async findByCreatedTs(createdTs: string): Promise<InlandStatement[]> {
    const { rows } = await this.pool.query<InlandStatement>(
      'SELECT statement_no AS "statementNo", inland_ref AS "inlandRef", updated_ts AS "updatedTs", created_ts AS "createdTs" FROM qnm.inland_statement WHERE created_ts = $1 ORDER BY inland_ref LIMIT 100',
      [createdTs],
    );
    return rows;
  }

  async findByCountryCode(countryCode: string): Promise<InlandStatement[]> {
    const { rows } = await this.pool.query<InlandStatement>(
      'SELECT statement_no AS "statementNo", inland_ref AS "inlandRef", updated_ts AS "updatedTs", created_ts AS "createdTs" FROM qnm.inland_statement WHERE country_code = $1 ORDER BY inland_ref LIMIT 100',
      [countryCode],
    );
    return rows;
  }

  async findByPortOfLoading(portOfLoading: string): Promise<InlandStatement[]> {
    const { rows } = await this.pool.query<InlandStatement>(
      'SELECT statement_no AS "statementNo", inland_ref AS "inlandRef", updated_ts AS "updatedTs", created_ts AS "createdTs" FROM qnm.inland_statement WHERE port_of_loading = $1 ORDER BY inland_ref LIMIT 500',
      [portOfLoading],
    );
    return rows;
  }

}

/** Inland statement posts for the monthly bordereau. */
export function isInlandStatementWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland statement reports on when the vessel changes flag. */
export function isInlandStatementWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland statement loads for the claims handler queue. */
export function isInlandStatementWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland statement archives so finance can reconcile. */
export function isInlandStatementWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland statement archives so finance can reconcile. */
export function isInlandStatementWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland statement archives for the monthly bordereau. */
export function isInlandStatementWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland statement posts after the broker amends the slip. */
export function isInlandStatementWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland statement screens for the nightly close. */
export function isInlandStatementWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland statement loads for the claims handler queue. */
export function isInlandStatementWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland statement extracts for the nightly close. */
export function isInlandStatementWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

