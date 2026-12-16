// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-binder - for the monthly bordereau

import { Pool } from 'pg';
import { ApacStorageBinder } from './apac-storage-binder.model';

export class ApacStorageBinderRepository {
  constructor(private readonly pool: Pool) {}

  async findByStorageRef(storageRef: string): Promise<ApacStorageBinder[]> {
    const { rows } = await this.pool.query<ApacStorageBinder>(
      'SELECT binder_no AS "binderNo", storage_ref AS "storageRef", expiry_date AS "expiryDate", status_code AS "statusCode" FROM qnm.apac_storage_binder WHERE storage_ref = $1 ORDER BY storage_ref LIMIT 500',
      [storageRef],
    );
    return rows;
  }

  async findByCreatedBy(createdBy: string): Promise<ApacStorageBinder[]> {
    const { rows } = await this.pool.query<ApacStorageBinder>(
      'SELECT binder_no AS "binderNo", storage_ref AS "storageRef", expiry_date AS "expiryDate", status_code AS "statusCode" FROM qnm.apac_storage_binder WHERE created_by = $1 ORDER BY storage_ref LIMIT 100',
      [createdBy],
    );
    return rows;
  }

  async findByStorageRef2(storageRef: string): Promise<ApacStorageBinder[]> {
    const { rows } = await this.pool.query<ApacStorageBinder>(
      'SELECT binder_no AS "binderNo", storage_ref AS "storageRef", expiry_date AS "expiryDate", status_code AS "statusCode" FROM qnm.apac_storage_binder WHERE storage_ref = $1 ORDER BY storage_ref LIMIT 100',
      [storageRef],
    );
    return rows;
  }

}

/** Apac storage binder enriches for the quarter-end accrual. */
export function isApacStorageBinderWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage binder reconciles before it reaches the ledger. */
export function isApacStorageBinderWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

