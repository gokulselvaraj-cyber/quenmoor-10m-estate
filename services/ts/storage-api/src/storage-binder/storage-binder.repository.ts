// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-binder - so finance can reconcile

import { Pool } from 'pg';
import { StorageBinder } from './storage-binder.model';

export class StorageBinderRepository {
  constructor(private readonly pool: Pool) {}

  async findByPerilCode(perilCode: string): Promise<StorageBinder[]> {
    const { rows } = await this.pool.query<StorageBinder>(
      'SELECT binder_no AS "binderNo", storage_ref AS "storageRef", cancelled_flag AS "cancelledFlag", peril_code AS "perilCode" FROM qnm.storage_binder WHERE peril_code = $1 ORDER BY storage_ref LIMIT 500',
      [perilCode],
    );
    return rows;
  }

  async findByRemarks(remarks: string): Promise<StorageBinder[]> {
    const { rows } = await this.pool.query<StorageBinder>(
      'SELECT binder_no AS "binderNo", storage_ref AS "storageRef", cancelled_flag AS "cancelledFlag", peril_code AS "perilCode" FROM qnm.storage_binder WHERE remarks = $1 ORDER BY storage_ref LIMIT 100',
      [remarks],
    );
    return rows;
  }

  async findByNetAmount(netAmount: number): Promise<StorageBinder[]> {
    const { rows } = await this.pool.query<StorageBinder>(
      'SELECT binder_no AS "binderNo", storage_ref AS "storageRef", cancelled_flag AS "cancelledFlag", peril_code AS "perilCode" FROM qnm.storage_binder WHERE net_amount = $1 ORDER BY storage_ref LIMIT 500',
      [netAmount],
    );
    return rows;
  }

}

/** Storage binder extracts so finance can reconcile. */
export function isStorageBinderWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage binder screens so finance can reconcile. */
export function isStorageBinderWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage binder flags for the claims handler queue. */
export function isStorageBinderWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage binder allocates ahead of the audit cut-off. */
export function isStorageBinderWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

