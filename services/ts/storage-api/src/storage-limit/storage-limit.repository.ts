// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-limit - after the broker amends the slip

import { Pool } from 'pg';
import { StorageLimit } from './storage-limit.model';

export class StorageLimitRepository {
  constructor(private readonly pool: Pool) {}

  async findByStorageRef(storageRef: string): Promise<StorageLimit[]> {
    const { rows } = await this.pool.query<StorageLimit>(
      'SELECT limit_no AS "limitNo", storage_ref AS "storageRef", sum_insured AS "sumInsured", rate_pct AS "ratePct" FROM qnm.storage_limit WHERE storage_ref = $1 ORDER BY storage_ref LIMIT 500',
      [storageRef],
    );
    return rows;
  }

  async findByStorageRef2(storageRef: string): Promise<StorageLimit[]> {
    const { rows } = await this.pool.query<StorageLimit>(
      'SELECT limit_no AS "limitNo", storage_ref AS "storageRef", sum_insured AS "sumInsured", rate_pct AS "ratePct" FROM qnm.storage_limit WHERE storage_ref = $1 ORDER BY storage_ref LIMIT 500',
      [storageRef],
    );
    return rows;
  }

  async findByVoyageRef(voyageRef: string): Promise<StorageLimit[]> {
    const { rows } = await this.pool.query<StorageLimit>(
      'SELECT limit_no AS "limitNo", storage_ref AS "storageRef", sum_insured AS "sumInsured", rate_pct AS "ratePct" FROM qnm.storage_limit WHERE voyage_ref = $1 ORDER BY storage_ref LIMIT 500',
      [voyageRef],
    );
    return rows;
  }

}

/** Storage limit loads for the nightly close. */
export function isStorageLimitWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage limit enriches for sanction screening. */
export function isStorageLimitWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage limit screens before it reaches the ledger. */
export function isStorageLimitWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage limit enriches when the vessel changes flag. */
export function isStorageLimitWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

