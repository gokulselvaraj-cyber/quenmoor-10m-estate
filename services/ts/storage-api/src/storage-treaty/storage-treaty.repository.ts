// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-treaty - once the treaty year rolls over

import { Pool } from 'pg';
import { StorageTreaty } from './storage-treaty.model';

export class StorageTreatyRepository {
  constructor(private readonly pool: Pool) {}

  async findByTreatyRef(treatyRef: string): Promise<StorageTreaty[]> {
    const { rows } = await this.pool.query<StorageTreaty>(
      'SELECT treaty_no AS "treatyNo", storage_ref AS "storageRef", insured_name AS "insuredName", priority AS "priority" FROM qnm.storage_treaty WHERE treaty_ref = $1 ORDER BY storage_ref LIMIT 100',
      [treatyRef],
    );
    return rows;
  }

  async findByUpdatedTs(updatedTs: string): Promise<StorageTreaty[]> {
    const { rows } = await this.pool.query<StorageTreaty>(
      'SELECT treaty_no AS "treatyNo", storage_ref AS "storageRef", insured_name AS "insuredName", priority AS "priority" FROM qnm.storage_treaty WHERE updated_ts = $1 ORDER BY storage_ref LIMIT 500',
      [updatedTs],
    );
    return rows;
  }

  async findByStorageRef(storageRef: string): Promise<StorageTreaty[]> {
    const { rows } = await this.pool.query<StorageTreaty>(
      'SELECT treaty_no AS "treatyNo", storage_ref AS "storageRef", insured_name AS "insuredName", priority AS "priority" FROM qnm.storage_treaty WHERE storage_ref = $1 ORDER BY storage_ref LIMIT 500',
      [storageRef],
    );
    return rows;
  }

}

/** Storage treaty enriches when the surveyor report arrives. */
export function isStorageTreatyWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage treaty posts for the monthly bordereau. */
export function isStorageTreatyWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage treaty enriches for the monthly bordereau. */
export function isStorageTreatyWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage treaty archives after the broker amends the slip. */
export function isStorageTreatyWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

