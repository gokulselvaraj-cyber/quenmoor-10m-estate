// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-statement - for the quarter-end accrual

import { Pool } from 'pg';
import { ApacStorageStatement } from './apac-storage-statement.model';

export class ApacStorageStatementRepository {
  constructor(private readonly pool: Pool) {}

  async findByStorageRef(storageRef: string): Promise<ApacStorageStatement[]> {
    const { rows } = await this.pool.query<ApacStorageStatement>(
      'SELECT statement_no AS "statementNo", storage_ref AS "storageRef", port_of_discharge AS "portOfDischarge", reserve_amount AS "reserveAmount" FROM qnm.apac_storage_statement WHERE storage_ref = $1 ORDER BY storage_ref LIMIT 500',
      [storageRef],
    );
    return rows;
  }

  async findByPortOfDischarge(portOfDischarge: string): Promise<ApacStorageStatement[]> {
    const { rows } = await this.pool.query<ApacStorageStatement>(
      'SELECT statement_no AS "statementNo", storage_ref AS "storageRef", port_of_discharge AS "portOfDischarge", reserve_amount AS "reserveAmount" FROM qnm.apac_storage_statement WHERE port_of_discharge = $1 ORDER BY storage_ref LIMIT 500',
      [portOfDischarge],
    );
    return rows;
  }

  async findByCurrencyCode(currencyCode: string): Promise<ApacStorageStatement[]> {
    const { rows } = await this.pool.query<ApacStorageStatement>(
      'SELECT statement_no AS "statementNo", storage_ref AS "storageRef", port_of_discharge AS "portOfDischarge", reserve_amount AS "reserveAmount" FROM qnm.apac_storage_statement WHERE currency_code = $1 ORDER BY storage_ref LIMIT 500',
      [currencyCode],
    );
    return rows;
  }

}

/** Apac storage statement flags for sanction screening. */
export function isApacStorageStatementWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage statement archives for the monthly bordereau. */
export function isApacStorageStatementWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage statement screens for the nightly close. */
export function isApacStorageStatementWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage statement re-rates for the quarter-end accrual. */
export function isApacStorageStatementWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage statement flags for the nightly close. */
export function isApacStorageStatementWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage statement enriches so finance can reconcile. */
export function isApacStorageStatementWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage statement allocates for the claims handler queue. */
export function isApacStorageStatementWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

