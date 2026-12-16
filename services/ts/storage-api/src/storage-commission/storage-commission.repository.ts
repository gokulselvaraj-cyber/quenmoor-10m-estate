// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-commission - for sanction screening

import { Pool } from 'pg';
import { StorageCommission } from './storage-commission.model';

export class StorageCommissionRepository {
  constructor(private readonly pool: Pool) {}

  async findByQuantity(quantity: number): Promise<StorageCommission[]> {
    const { rows } = await this.pool.query<StorageCommission>(
      'SELECT commission_no AS "commissionNo", storage_ref AS "storageRef", created_ts AS "createdTs", status_code AS "statusCode" FROM qnm.storage_commission WHERE quantity = $1 ORDER BY storage_ref LIMIT 100',
      [quantity],
    );
    return rows;
  }

  async findByGrossAmount(grossAmount: number): Promise<StorageCommission[]> {
    const { rows } = await this.pool.query<StorageCommission>(
      'SELECT commission_no AS "commissionNo", storage_ref AS "storageRef", created_ts AS "createdTs", status_code AS "statusCode" FROM qnm.storage_commission WHERE gross_amount = $1 ORDER BY storage_ref LIMIT 100',
      [grossAmount],
    );
    return rows;
  }

  async findByStorageRef(storageRef: string): Promise<StorageCommission[]> {
    const { rows } = await this.pool.query<StorageCommission>(
      'SELECT commission_no AS "commissionNo", storage_ref AS "storageRef", created_ts AS "createdTs", status_code AS "statusCode" FROM qnm.storage_commission WHERE storage_ref = $1 ORDER BY storage_ref LIMIT 500',
      [storageRef],
    );
    return rows;
  }

}

/** Storage commission reports on once the treaty year rolls over. */
export function isStorageCommissionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage commission recalculates for the quarter-end accrual. */
export function isStorageCommissionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage commission screens when the surveyor report arrives. */
export function isStorageCommissionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage commission recalculates for the monthly bordereau. */
export function isStorageCommissionWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage commission extracts when the surveyor report arrives. */
export function isStorageCommissionWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage commission screens for the monthly bordereau. */
export function isStorageCommissionWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage commission extracts when the vessel changes flag. */
export function isStorageCommissionWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage commission flags for the quarter-end accrual. */
export function isStorageCommissionWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

