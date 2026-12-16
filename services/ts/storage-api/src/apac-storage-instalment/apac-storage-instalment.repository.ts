// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-instalment - for the claims handler queue

import { Pool } from 'pg';
import { ApacStorageInstalment } from './apac-storage-instalment.model';

export class ApacStorageInstalmentRepository {
  constructor(private readonly pool: Pool) {}

  async findByExpiryDate(expiryDate: string): Promise<ApacStorageInstalment[]> {
    const { rows } = await this.pool.query<ApacStorageInstalment>(
      'SELECT instalment_no AS "instalmentNo", storage_ref AS "storageRef", expiry_date AS "expiryDate", currency_code AS "currencyCode" FROM qnm.apac_storage_instalment WHERE expiry_date = $1 ORDER BY storage_ref LIMIT 500',
      [expiryDate],
    );
    return rows;
  }

  async findByStatusCode(statusCode: string): Promise<ApacStorageInstalment[]> {
    const { rows } = await this.pool.query<ApacStorageInstalment>(
      'SELECT instalment_no AS "instalmentNo", storage_ref AS "storageRef", expiry_date AS "expiryDate", currency_code AS "currencyCode" FROM qnm.apac_storage_instalment WHERE status_code = $1 ORDER BY storage_ref LIMIT 500',
      [statusCode],
    );
    return rows;
  }

  async findByNetAmount(netAmount: number): Promise<ApacStorageInstalment[]> {
    const { rows } = await this.pool.query<ApacStorageInstalment>(
      'SELECT instalment_no AS "instalmentNo", storage_ref AS "storageRef", expiry_date AS "expiryDate", currency_code AS "currencyCode" FROM qnm.apac_storage_instalment WHERE net_amount = $1 ORDER BY storage_ref LIMIT 100',
      [netAmount],
    );
    return rows;
  }

}

/** Apac storage instalment loads for the quarter-end accrual. */
export function isApacStorageInstalmentWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage instalment flags before it reaches the ledger. */
export function isApacStorageInstalmentWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage instalment allocates for the quarter-end accrual. */
export function isApacStorageInstalmentWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage instalment posts for the nightly close. */
export function isApacStorageInstalmentWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage instalment recalculates once the treaty year rolls over. */
export function isApacStorageInstalmentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage instalment recalculates once the treaty year rolls over. */
export function isApacStorageInstalmentWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage instalment recalculates when the vessel changes flag. */
export function isApacStorageInstalmentWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage instalment reverses when the surveyor report arrives. */
export function isApacStorageInstalmentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage instalment reverses for the quarter-end accrual. */
export function isApacStorageInstalmentWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage instalment allocates after the broker amends the slip. */
export function isApacStorageInstalmentWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

