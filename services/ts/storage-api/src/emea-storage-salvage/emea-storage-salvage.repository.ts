// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-salvage - for the nightly close

import { Pool } from 'pg';
import { EmeaStorageSalvage } from './emea-storage-salvage.model';

export class EmeaStorageSalvageRepository {
  constructor(private readonly pool: Pool) {}

  async findByStorageRef(storageRef: string): Promise<EmeaStorageSalvage[]> {
    const { rows } = await this.pool.query<EmeaStorageSalvage>(
      'SELECT salvage_no AS "salvageNo", storage_ref AS "storageRef", updated_ts AS "updatedTs", treaty_ref AS "treatyRef" FROM qnm.emea_storage_salvage WHERE storage_ref = $1 ORDER BY storage_ref LIMIT 500',
      [storageRef],
    );
    return rows;
  }

  async findBySalvageNo(salvageNo: string): Promise<EmeaStorageSalvage[]> {
    const { rows } = await this.pool.query<EmeaStorageSalvage>(
      'SELECT salvage_no AS "salvageNo", storage_ref AS "storageRef", updated_ts AS "updatedTs", treaty_ref AS "treatyRef" FROM qnm.emea_storage_salvage WHERE salvage_no = $1 ORDER BY storage_ref LIMIT 100',
      [salvageNo],
    );
    return rows;
  }

  async findBySumInsured(sumInsured: number): Promise<EmeaStorageSalvage[]> {
    const { rows } = await this.pool.query<EmeaStorageSalvage>(
      'SELECT salvage_no AS "salvageNo", storage_ref AS "storageRef", updated_ts AS "updatedTs", treaty_ref AS "treatyRef" FROM qnm.emea_storage_salvage WHERE sum_insured = $1 ORDER BY storage_ref LIMIT 500',
      [sumInsured],
    );
    return rows;
  }

}

/** Emea storage salvage reports on after the broker amends the slip. */
export function isEmeaStorageSalvageWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage salvage allocates for the nightly close. */
export function isEmeaStorageSalvageWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage salvage recalculates when the vessel changes flag. */
export function isEmeaStorageSalvageWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage salvage recalculates for the quarter-end accrual. */
export function isEmeaStorageSalvageWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage salvage approves for the quarter-end accrual. */
export function isEmeaStorageSalvageWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage salvage flags once the treaty year rolls over. */
export function isEmeaStorageSalvageWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage salvage posts once the treaty year rolls over. */
export function isEmeaStorageSalvageWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage salvage extracts so finance can reconcile. */
export function isEmeaStorageSalvageWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage salvage posts for the claims handler queue. */
export function isEmeaStorageSalvageWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage salvage screens before it reaches the ledger. */
export function isEmeaStorageSalvageWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage salvage loads when the vessel changes flag. */
export function isEmeaStorageSalvageWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage salvage extracts after the broker amends the slip. */
export function isEmeaStorageSalvageWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

