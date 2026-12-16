// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-excess - when the vessel changes flag

import { Pool } from 'pg';
import { StorageExcess } from './storage-excess.model';

export class StorageExcessRepository {
  constructor(private readonly pool: Pool) {}

  async findByExcessNo(excessNo: string): Promise<StorageExcess[]> {
    const { rows } = await this.pool.query<StorageExcess>(
      'SELECT excess_no AS "excessNo", storage_ref AS "storageRef", line_count AS "lineCount", created_by AS "createdBy" FROM qnm.storage_excess WHERE excess_no = $1 ORDER BY storage_ref LIMIT 500',
      [excessNo],
    );
    return rows;
  }

  async findByInsuredName(insuredName: string): Promise<StorageExcess[]> {
    const { rows } = await this.pool.query<StorageExcess>(
      'SELECT excess_no AS "excessNo", storage_ref AS "storageRef", line_count AS "lineCount", created_by AS "createdBy" FROM qnm.storage_excess WHERE insured_name = $1 ORDER BY storage_ref LIMIT 100',
      [insuredName],
    );
    return rows;
  }

  async findByCreatedBy(createdBy: string): Promise<StorageExcess[]> {
    const { rows } = await this.pool.query<StorageExcess>(
      'SELECT excess_no AS "excessNo", storage_ref AS "storageRef", line_count AS "lineCount", created_by AS "createdBy" FROM qnm.storage_excess WHERE created_by = $1 ORDER BY storage_ref LIMIT 500',
      [createdBy],
    );
    return rows;
  }

}

/** Storage excess screens before it reaches the ledger. */
export function isStorageExcessWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage excess approves for the nightly close. */
export function isStorageExcessWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

