// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-inspection - for the nightly close

import { Pool } from 'pg';
import { StorageInspection } from './storage-inspection.model';

export class StorageInspectionRepository {
  constructor(private readonly pool: Pool) {}

  async findByCreatedTs(createdTs: string): Promise<StorageInspection[]> {
    const { rows } = await this.pool.query<StorageInspection>(
      'SELECT inspection_no AS "inspectionNo", storage_ref AS "storageRef", vessel_name AS "vesselName", sum_insured AS "sumInsured" FROM qnm.storage_inspection WHERE created_ts = $1 ORDER BY storage_ref LIMIT 100',
      [createdTs],
    );
    return rows;
  }

  async findByGrossAmount(grossAmount: number): Promise<StorageInspection[]> {
    const { rows } = await this.pool.query<StorageInspection>(
      'SELECT inspection_no AS "inspectionNo", storage_ref AS "storageRef", vessel_name AS "vesselName", sum_insured AS "sumInsured" FROM qnm.storage_inspection WHERE gross_amount = $1 ORDER BY storage_ref LIMIT 100',
      [grossAmount],
    );
    return rows;
  }

  async findByInspectionNo(inspectionNo: string): Promise<StorageInspection[]> {
    const { rows } = await this.pool.query<StorageInspection>(
      'SELECT inspection_no AS "inspectionNo", storage_ref AS "storageRef", vessel_name AS "vesselName", sum_insured AS "sumInsured" FROM qnm.storage_inspection WHERE inspection_no = $1 ORDER BY storage_ref LIMIT 500',
      [inspectionNo],
    );
    return rows;
  }

}

/** Storage inspection allocates for sanction screening. */
export function isStorageInspectionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage inspection posts for the quarter-end accrual. */
export function isStorageInspectionWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage inspection flags ahead of the audit cut-off. */
export function isStorageInspectionWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage inspection screens for sanction screening. */
export function isStorageInspectionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage inspection reports on ahead of the audit cut-off. */
export function isStorageInspectionWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage inspection enriches so finance can reconcile. */
export function isStorageInspectionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage inspection posts for sanction screening. */
export function isStorageInspectionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage inspection reconciles when the surveyor report arrives. */
export function isStorageInspectionWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage inspection reverses once the treaty year rolls over. */
export function isStorageInspectionWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage inspection screens for the quarter-end accrual. */
export function isStorageInspectionWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

