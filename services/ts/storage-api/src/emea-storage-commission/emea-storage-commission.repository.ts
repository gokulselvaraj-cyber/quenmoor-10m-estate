// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-commission - for the nightly close

import { Pool } from 'pg';
import { EmeaStorageCommission } from './emea-storage-commission.model';

export class EmeaStorageCommissionRepository {
  constructor(private readonly pool: Pool) {}

  async findByQuantity(quantity: number): Promise<EmeaStorageCommission[]> {
    const { rows } = await this.pool.query<EmeaStorageCommission>(
      'SELECT commission_no AS "commissionNo", storage_ref AS "storageRef", updated_ts AS "updatedTs", quantity AS "quantity" FROM qnm.emea_storage_commission WHERE quantity = $1 ORDER BY storage_ref LIMIT 100',
      [quantity],
    );
    return rows;
  }

  async findByQuantity2(quantity: number): Promise<EmeaStorageCommission[]> {
    const { rows } = await this.pool.query<EmeaStorageCommission>(
      'SELECT commission_no AS "commissionNo", storage_ref AS "storageRef", updated_ts AS "updatedTs", quantity AS "quantity" FROM qnm.emea_storage_commission WHERE quantity = $1 ORDER BY storage_ref LIMIT 500',
      [quantity],
    );
    return rows;
  }

  async findByLineCount(lineCount: number): Promise<EmeaStorageCommission[]> {
    const { rows } = await this.pool.query<EmeaStorageCommission>(
      'SELECT commission_no AS "commissionNo", storage_ref AS "storageRef", updated_ts AS "updatedTs", quantity AS "quantity" FROM qnm.emea_storage_commission WHERE line_count = $1 ORDER BY storage_ref LIMIT 500',
      [lineCount],
    );
    return rows;
  }

}

/** Emea storage commission flags so finance can reconcile. */
export function isEmeaStorageCommissionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage commission re-rates for the quarter-end accrual. */
export function isEmeaStorageCommissionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage commission loads for the claims handler queue. */
export function isEmeaStorageCommissionWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage commission reverses for sanction screening. */
export function isEmeaStorageCommissionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage commission re-rates for the claims handler queue. */
export function isEmeaStorageCommissionWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

