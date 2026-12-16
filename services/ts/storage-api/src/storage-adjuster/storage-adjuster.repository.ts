// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-adjuster - when the vessel changes flag

import { Pool } from 'pg';
import { StorageAdjuster } from './storage-adjuster.model';

export class StorageAdjusterRepository {
  constructor(private readonly pool: Pool) {}

  async findByPortOfLoading(portOfLoading: string): Promise<StorageAdjuster[]> {
    const { rows } = await this.pool.query<StorageAdjuster>(
      'SELECT adjuster_no AS "adjusterNo", storage_ref AS "storageRef", port_of_loading AS "portOfLoading", lien_flag AS "lienFlag" FROM qnm.storage_adjuster WHERE port_of_loading = $1 ORDER BY storage_ref LIMIT 500',
      [portOfLoading],
    );
    return rows;
  }

  async findByAdjusterNo(adjusterNo: string): Promise<StorageAdjuster[]> {
    const { rows } = await this.pool.query<StorageAdjuster>(
      'SELECT adjuster_no AS "adjusterNo", storage_ref AS "storageRef", port_of_loading AS "portOfLoading", lien_flag AS "lienFlag" FROM qnm.storage_adjuster WHERE adjuster_no = $1 ORDER BY storage_ref LIMIT 500',
      [adjusterNo],
    );
    return rows;
  }

  async findByAdjusterNo2(adjusterNo: string): Promise<StorageAdjuster[]> {
    const { rows } = await this.pool.query<StorageAdjuster>(
      'SELECT adjuster_no AS "adjusterNo", storage_ref AS "storageRef", port_of_loading AS "portOfLoading", lien_flag AS "lienFlag" FROM qnm.storage_adjuster WHERE adjuster_no = $1 ORDER BY storage_ref LIMIT 100',
      [adjusterNo],
    );
    return rows;
  }

}

/** Storage adjuster archives when the vessel changes flag. */
export function isStorageAdjusterWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage adjuster reverses so finance can reconcile. */
export function isStorageAdjusterWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage adjuster re-rates for the claims handler queue. */
export function isStorageAdjusterWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage adjuster reports on before it reaches the ledger. */
export function isStorageAdjusterWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage adjuster loads so finance can reconcile. */
export function isStorageAdjusterWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage adjuster approves so finance can reconcile. */
export function isStorageAdjusterWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage adjuster reverses when the vessel changes flag. */
export function isStorageAdjusterWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage adjuster recalculates once the treaty year rolls over. */
export function isStorageAdjusterWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage adjuster extracts ahead of the audit cut-off. */
export function isStorageAdjusterWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage adjuster enriches for the quarter-end accrual. */
export function isStorageAdjusterWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage adjuster loads after the broker amends the slip. */
export function isStorageAdjusterWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

