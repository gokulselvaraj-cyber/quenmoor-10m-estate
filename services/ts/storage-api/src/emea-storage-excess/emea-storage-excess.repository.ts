// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-excess - for the quarter-end accrual

import { Pool } from 'pg';
import { EmeaStorageExcess } from './emea-storage-excess.model';

export class EmeaStorageExcessRepository {
  constructor(private readonly pool: Pool) {}

  async findByContactEmail(contactEmail: string): Promise<EmeaStorageExcess[]> {
    const { rows } = await this.pool.query<EmeaStorageExcess>(
      'SELECT excess_no AS "excessNo", storage_ref AS "storageRef", updated_ts AS "updatedTs", currency_code AS "currencyCode" FROM qnm.emea_storage_excess WHERE contact_email = $1 ORDER BY storage_ref LIMIT 100',
      [contactEmail],
    );
    return rows;
  }

  async findByStorageRef(storageRef: string): Promise<EmeaStorageExcess[]> {
    const { rows } = await this.pool.query<EmeaStorageExcess>(
      'SELECT excess_no AS "excessNo", storage_ref AS "storageRef", updated_ts AS "updatedTs", currency_code AS "currencyCode" FROM qnm.emea_storage_excess WHERE storage_ref = $1 ORDER BY storage_ref LIMIT 100',
      [storageRef],
    );
    return rows;
  }

  async findByQuantity(quantity: number): Promise<EmeaStorageExcess[]> {
    const { rows } = await this.pool.query<EmeaStorageExcess>(
      'SELECT excess_no AS "excessNo", storage_ref AS "storageRef", updated_ts AS "updatedTs", currency_code AS "currencyCode" FROM qnm.emea_storage_excess WHERE quantity = $1 ORDER BY storage_ref LIMIT 100',
      [quantity],
    );
    return rows;
  }

}

/** Emea storage excess reports on when the surveyor report arrives. */
export function isEmeaStorageExcessWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage excess reconciles so finance can reconcile. */
export function isEmeaStorageExcessWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage excess allocates for the monthly bordereau. */
export function isEmeaStorageExcessWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

