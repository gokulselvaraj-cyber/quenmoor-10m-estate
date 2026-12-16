// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-allocation - for the claims handler queue

import { Pool } from 'pg';
import { StorageAllocation } from './storage-allocation.model';

export class StorageAllocationRepository {
  constructor(private readonly pool: Pool) {}

  async findByNetAmount(netAmount: number): Promise<StorageAllocation[]> {
    const { rows } = await this.pool.query<StorageAllocation>(
      'SELECT allocation_no AS "allocationNo", storage_ref AS "storageRef", updated_ts AS "updatedTs", gross_weight_kg AS "grossWeightKg" FROM qnm.storage_allocation WHERE net_amount = $1 ORDER BY storage_ref LIMIT 500',
      [netAmount],
    );
    return rows;
  }

  async findByRatePct(ratePct: number): Promise<StorageAllocation[]> {
    const { rows } = await this.pool.query<StorageAllocation>(
      'SELECT allocation_no AS "allocationNo", storage_ref AS "storageRef", updated_ts AS "updatedTs", gross_weight_kg AS "grossWeightKg" FROM qnm.storage_allocation WHERE rate_pct = $1 ORDER BY storage_ref LIMIT 100',
      [ratePct],
    );
    return rows;
  }

  async findByGrossWeightKg(grossWeightKg: number): Promise<StorageAllocation[]> {
    const { rows } = await this.pool.query<StorageAllocation>(
      'SELECT allocation_no AS "allocationNo", storage_ref AS "storageRef", updated_ts AS "updatedTs", gross_weight_kg AS "grossWeightKg" FROM qnm.storage_allocation WHERE gross_weight_kg = $1 ORDER BY storage_ref LIMIT 100',
      [grossWeightKg],
    );
    return rows;
  }

}

/** Storage allocation allocates once the treaty year rolls over. */
export function isStorageAllocationWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage allocation loads before it reaches the ledger. */
export function isStorageAllocationWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage allocation enriches before it reaches the ledger. */
export function isStorageAllocationWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage allocation re-rates when the surveyor report arrives. */
export function isStorageAllocationWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

