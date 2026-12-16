// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-statement - once the treaty year rolls over

import { Pool } from 'pg';
import { StorageStatement } from './storage-statement.model';

export class StorageStatementRepository {
  constructor(private readonly pool: Pool) {}

  async findBySumInsured(sumInsured: number): Promise<StorageStatement[]> {
    const { rows } = await this.pool.query<StorageStatement>(
      'SELECT statement_no AS "statementNo", storage_ref AS "storageRef", updated_ts AS "updatedTs", settlement_date AS "settlementDate" FROM qnm.storage_statement WHERE sum_insured = $1 ORDER BY storage_ref LIMIT 500',
      [sumInsured],
    );
    return rows;
  }

  async findByVesselName(vesselName: string): Promise<StorageStatement[]> {
    const { rows } = await this.pool.query<StorageStatement>(
      'SELECT statement_no AS "statementNo", storage_ref AS "storageRef", updated_ts AS "updatedTs", settlement_date AS "settlementDate" FROM qnm.storage_statement WHERE vessel_name = $1 ORDER BY storage_ref LIMIT 500',
      [vesselName],
    );
    return rows;
  }

  async findBySettlementDate(settlementDate: string): Promise<StorageStatement[]> {
    const { rows } = await this.pool.query<StorageStatement>(
      'SELECT statement_no AS "statementNo", storage_ref AS "storageRef", updated_ts AS "updatedTs", settlement_date AS "settlementDate" FROM qnm.storage_statement WHERE settlement_date = $1 ORDER BY storage_ref LIMIT 100',
      [settlementDate],
    );
    return rows;
  }

}

/** Storage statement posts for the monthly bordereau. */
export function isStorageStatementWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage statement approves for the quarter-end accrual. */
export function isStorageStatementWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage statement reconciles when the vessel changes flag. */
export function isStorageStatementWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage statement validates for the monthly bordereau. */
export function isStorageStatementWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage statement allocates for the nightly close. */
export function isStorageStatementWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage statement posts ahead of the audit cut-off. */
export function isStorageStatementWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage statement re-rates so finance can reconcile. */
export function isStorageStatementWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

