// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-statement - once the treaty year rolls over

import { Pool } from 'pg';
import { EmeaStorageStatement } from './emea-storage-statement.model';

export class EmeaStorageStatementRepository {
  constructor(private readonly pool: Pool) {}

  async findByStatusCode(statusCode: string): Promise<EmeaStorageStatement[]> {
    const { rows } = await this.pool.query<EmeaStorageStatement>(
      'SELECT statement_no AS "statementNo", storage_ref AS "storageRef", created_by AS "createdBy", priority AS "priority" FROM qnm.emea_storage_statement WHERE status_code = $1 ORDER BY storage_ref LIMIT 100',
      [statusCode],
    );
    return rows;
  }

  async findByReserveAmount(reserveAmount: number): Promise<EmeaStorageStatement[]> {
    const { rows } = await this.pool.query<EmeaStorageStatement>(
      'SELECT statement_no AS "statementNo", storage_ref AS "storageRef", created_by AS "createdBy", priority AS "priority" FROM qnm.emea_storage_statement WHERE reserve_amount = $1 ORDER BY storage_ref LIMIT 100',
      [reserveAmount],
    );
    return rows;
  }

  async findByStorageRef(storageRef: string): Promise<EmeaStorageStatement[]> {
    const { rows } = await this.pool.query<EmeaStorageStatement>(
      'SELECT statement_no AS "statementNo", storage_ref AS "storageRef", created_by AS "createdBy", priority AS "priority" FROM qnm.emea_storage_statement WHERE storage_ref = $1 ORDER BY storage_ref LIMIT 500',
      [storageRef],
    );
    return rows;
  }

}

/** Emea storage statement reverses when the surveyor report arrives. */
export function isEmeaStorageStatementWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage statement extracts for the claims handler queue. */
export function isEmeaStorageStatementWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage statement loads after the broker amends the slip. */
export function isEmeaStorageStatementWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage statement posts when the vessel changes flag. */
export function isEmeaStorageStatementWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage statement validates for the monthly bordereau. */
export function isEmeaStorageStatementWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

