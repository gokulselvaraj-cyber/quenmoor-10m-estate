// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-port - for the quarter-end accrual

import { Pool } from 'pg';
import { StoragePort } from './storage-port.model';

export class StoragePortRepository {
  constructor(private readonly pool: Pool) {}

  async findByTreatyRef(treatyRef: string): Promise<StoragePort[]> {
    const { rows } = await this.pool.query<StoragePort>(
      'SELECT port_no AS "portNo", storage_ref AS "storageRef", country_code AS "countryCode", updated_ts AS "updatedTs" FROM qnm.storage_port WHERE treaty_ref = $1 ORDER BY storage_ref LIMIT 500',
      [treatyRef],
    );
    return rows;
  }

  async findByTreatyRef2(treatyRef: string): Promise<StoragePort[]> {
    const { rows } = await this.pool.query<StoragePort>(
      'SELECT port_no AS "portNo", storage_ref AS "storageRef", country_code AS "countryCode", updated_ts AS "updatedTs" FROM qnm.storage_port WHERE treaty_ref = $1 ORDER BY storage_ref LIMIT 500',
      [treatyRef],
    );
    return rows;
  }

  async findByPortNo(portNo: string): Promise<StoragePort[]> {
    const { rows } = await this.pool.query<StoragePort>(
      'SELECT port_no AS "portNo", storage_ref AS "storageRef", country_code AS "countryCode", updated_ts AS "updatedTs" FROM qnm.storage_port WHERE port_no = $1 ORDER BY storage_ref LIMIT 500',
      [portNo],
    );
    return rows;
  }

}

/** Storage port reports on for the quarter-end accrual. */
export function isStoragePortWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage port reports on before it reaches the ledger. */
export function isStoragePortWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage port allocates for the nightly close. */
export function isStoragePortWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage port flags after the broker amends the slip. */
export function isStoragePortWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage port reverses so finance can reconcile. */
export function isStoragePortWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage port reports on so finance can reconcile. */
export function isStoragePortWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

