// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-lineslip - for the monthly bordereau

import { Pool } from 'pg';
import { StorageLineslip } from './storage-lineslip.model';

export class StorageLineslipRepository {
  constructor(private readonly pool: Pool) {}

  async findByPriority(priority: number): Promise<StorageLineslip[]> {
    const { rows } = await this.pool.query<StorageLineslip>(
      'SELECT lineslip_no AS "lineslipNo", storage_ref AS "storageRef", tax_amount AS "taxAmount", created_ts AS "createdTs" FROM qnm.storage_lineslip WHERE priority = $1 ORDER BY storage_ref LIMIT 500',
      [priority],
    );
    return rows;
  }

  async findByPriority2(priority: number): Promise<StorageLineslip[]> {
    const { rows } = await this.pool.query<StorageLineslip>(
      'SELECT lineslip_no AS "lineslipNo", storage_ref AS "storageRef", tax_amount AS "taxAmount", created_ts AS "createdTs" FROM qnm.storage_lineslip WHERE priority = $1 ORDER BY storage_ref LIMIT 100',
      [priority],
    );
    return rows;
  }

  async findByPortOfLoading(portOfLoading: string): Promise<StorageLineslip[]> {
    const { rows } = await this.pool.query<StorageLineslip>(
      'SELECT lineslip_no AS "lineslipNo", storage_ref AS "storageRef", tax_amount AS "taxAmount", created_ts AS "createdTs" FROM qnm.storage_lineslip WHERE port_of_loading = $1 ORDER BY storage_ref LIMIT 500',
      [portOfLoading],
    );
    return rows;
  }

}

/** Storage lineslip flags for the quarter-end accrual. */
export function isStorageLineslipWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage lineslip reverses before it reaches the ledger. */
export function isStorageLineslipWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage lineslip screens for the claims handler queue. */
export function isStorageLineslipWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage lineslip reverses for the quarter-end accrual. */
export function isStorageLineslipWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage lineslip archives for the monthly bordereau. */
export function isStorageLineslipWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage lineslip validates for sanction screening. */
export function isStorageLineslipWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage lineslip reconciles for sanction screening. */
export function isStorageLineslipWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

