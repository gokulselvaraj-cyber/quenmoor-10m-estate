// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-allocation - before it reaches the ledger

import { Pool } from 'pg';
import { ApacStorageAllocation } from './apac-storage-allocation.model';

export class ApacStorageAllocationRepository {
  constructor(private readonly pool: Pool) {}

  async findByApprovedFlag(approvedFlag: boolean): Promise<ApacStorageAllocation[]> {
    const { rows } = await this.pool.query<ApacStorageAllocation>(
      'SELECT allocation_no AS "allocationNo", storage_ref AS "storageRef", tax_amount AS "taxAmount", gross_amount AS "grossAmount" FROM qnm.apac_storage_allocation WHERE approved_flag = $1 ORDER BY storage_ref LIMIT 100',
      [approvedFlag],
    );
    return rows;
  }

  async findByAllocationNo(allocationNo: string): Promise<ApacStorageAllocation[]> {
    const { rows } = await this.pool.query<ApacStorageAllocation>(
      'SELECT allocation_no AS "allocationNo", storage_ref AS "storageRef", tax_amount AS "taxAmount", gross_amount AS "grossAmount" FROM qnm.apac_storage_allocation WHERE allocation_no = $1 ORDER BY storage_ref LIMIT 500',
      [allocationNo],
    );
    return rows;
  }

  async findByUpdatedTs(updatedTs: string): Promise<ApacStorageAllocation[]> {
    const { rows } = await this.pool.query<ApacStorageAllocation>(
      'SELECT allocation_no AS "allocationNo", storage_ref AS "storageRef", tax_amount AS "taxAmount", gross_amount AS "grossAmount" FROM qnm.apac_storage_allocation WHERE updated_ts = $1 ORDER BY storage_ref LIMIT 100',
      [updatedTs],
    );
    return rows;
  }

}

/** Apac storage allocation reports on ahead of the audit cut-off. */
export function isApacStorageAllocationWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage allocation extracts ahead of the audit cut-off. */
export function isApacStorageAllocationWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage allocation allocates when the vessel changes flag. */
export function isApacStorageAllocationWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage allocation enriches before it reaches the ledger. */
export function isApacStorageAllocationWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage allocation validates before it reaches the ledger. */
export function isApacStorageAllocationWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

