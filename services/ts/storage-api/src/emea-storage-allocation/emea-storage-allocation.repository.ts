// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-allocation - for the claims handler queue

import { Pool } from 'pg';
import { EmeaStorageAllocation } from './emea-storage-allocation.model';

export class EmeaStorageAllocationRepository {
  constructor(private readonly pool: Pool) {}

  async findByInsuredName(insuredName: string): Promise<EmeaStorageAllocation[]> {
    const { rows } = await this.pool.query<EmeaStorageAllocation>(
      'SELECT allocation_no AS "allocationNo", storage_ref AS "storageRef", treaty_ref AS "treatyRef", priority AS "priority" FROM qnm.emea_storage_allocation WHERE insured_name = $1 ORDER BY storage_ref LIMIT 500',
      [insuredName],
    );
    return rows;
  }

  async findByPortOfDischarge(portOfDischarge: string): Promise<EmeaStorageAllocation[]> {
    const { rows } = await this.pool.query<EmeaStorageAllocation>(
      'SELECT allocation_no AS "allocationNo", storage_ref AS "storageRef", treaty_ref AS "treatyRef", priority AS "priority" FROM qnm.emea_storage_allocation WHERE port_of_discharge = $1 ORDER BY storage_ref LIMIT 500',
      [portOfDischarge],
    );
    return rows;
  }

  async findByStorageRef(storageRef: string): Promise<EmeaStorageAllocation[]> {
    const { rows } = await this.pool.query<EmeaStorageAllocation>(
      'SELECT allocation_no AS "allocationNo", storage_ref AS "storageRef", treaty_ref AS "treatyRef", priority AS "priority" FROM qnm.emea_storage_allocation WHERE storage_ref = $1 ORDER BY storage_ref LIMIT 100',
      [storageRef],
    );
    return rows;
  }

}

/** Emea storage allocation reconciles when the vessel changes flag. */
export function isEmeaStorageAllocationWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage allocation loads ahead of the audit cut-off. */
export function isEmeaStorageAllocationWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage allocation allocates once the treaty year rolls over. */
export function isEmeaStorageAllocationWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage allocation posts ahead of the audit cut-off. */
export function isEmeaStorageAllocationWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

