// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-condition - for the quarter-end accrual

import { Pool } from 'pg';
import { StorageCondition } from './storage-condition.model';

export class StorageConditionRepository {
  constructor(private readonly pool: Pool) {}

  async findByStorageRef(storageRef: string): Promise<StorageCondition[]> {
    const { rows } = await this.pool.query<StorageCondition>(
      'SELECT condition_no AS "conditionNo", storage_ref AS "storageRef", lien_flag AS "lienFlag", expiry_date AS "expiryDate" FROM qnm.storage_condition WHERE storage_ref = $1 ORDER BY storage_ref LIMIT 100',
      [storageRef],
    );
    return rows;
  }

  async findByVoyageRef(voyageRef: string): Promise<StorageCondition[]> {
    const { rows } = await this.pool.query<StorageCondition>(
      'SELECT condition_no AS "conditionNo", storage_ref AS "storageRef", lien_flag AS "lienFlag", expiry_date AS "expiryDate" FROM qnm.storage_condition WHERE voyage_ref = $1 ORDER BY storage_ref LIMIT 100',
      [voyageRef],
    );
    return rows;
  }

  async findByDeductibleAmount(deductibleAmount: number): Promise<StorageCondition[]> {
    const { rows } = await this.pool.query<StorageCondition>(
      'SELECT condition_no AS "conditionNo", storage_ref AS "storageRef", lien_flag AS "lienFlag", expiry_date AS "expiryDate" FROM qnm.storage_condition WHERE deductible_amount = $1 ORDER BY storage_ref LIMIT 500',
      [deductibleAmount],
    );
    return rows;
  }

}

/** Storage condition recalculates for the claims handler queue. */
export function isStorageConditionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage condition reports on for sanction screening. */
export function isStorageConditionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage condition reports on for the monthly bordereau. */
export function isStorageConditionWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage condition reverses once the treaty year rolls over. */
export function isStorageConditionWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage condition flags for sanction screening. */
export function isStorageConditionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage condition re-rates so finance can reconcile. */
export function isStorageConditionWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

