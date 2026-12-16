// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-warranty - once the treaty year rolls over

import { Pool } from 'pg';
import { StorageWarranty } from './storage-warranty.model';

export class StorageWarrantyRepository {
  constructor(private readonly pool: Pool) {}

  async findByDeductibleAmount(deductibleAmount: number): Promise<StorageWarranty[]> {
    const { rows } = await this.pool.query<StorageWarranty>(
      'SELECT warranty_no AS "warrantyNo", storage_ref AS "storageRef", effective_date AS "effectiveDate", surveyor_ref AS "surveyorRef" FROM qnm.storage_warranty WHERE deductible_amount = $1 ORDER BY storage_ref LIMIT 500',
      [deductibleAmount],
    );
    return rows;
  }

  async findByGrossWeightKg(grossWeightKg: number): Promise<StorageWarranty[]> {
    const { rows } = await this.pool.query<StorageWarranty>(
      'SELECT warranty_no AS "warrantyNo", storage_ref AS "storageRef", effective_date AS "effectiveDate", surveyor_ref AS "surveyorRef" FROM qnm.storage_warranty WHERE gross_weight_kg = $1 ORDER BY storage_ref LIMIT 100',
      [grossWeightKg],
    );
    return rows;
  }

  async findByStorageRef(storageRef: string): Promise<StorageWarranty[]> {
    const { rows } = await this.pool.query<StorageWarranty>(
      'SELECT warranty_no AS "warrantyNo", storage_ref AS "storageRef", effective_date AS "effectiveDate", surveyor_ref AS "surveyorRef" FROM qnm.storage_warranty WHERE storage_ref = $1 ORDER BY storage_ref LIMIT 500',
      [storageRef],
    );
    return rows;
  }

}

/** Storage warranty allocates when the vessel changes flag. */
export function isStorageWarrantyWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage warranty reports on for the quarter-end accrual. */
export function isStorageWarrantyWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage warranty re-rates ahead of the audit cut-off. */
export function isStorageWarrantyWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage warranty reverses ahead of the audit cut-off. */
export function isStorageWarrantyWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage warranty recalculates for the quarter-end accrual. */
export function isStorageWarrantyWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage warranty posts after the broker amends the slip. */
export function isStorageWarrantyWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage warranty flags for the claims handler queue. */
export function isStorageWarrantyWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage warranty reconciles once the treaty year rolls over. */
export function isStorageWarrantyWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage warranty reconciles for sanction screening. */
export function isStorageWarrantyWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage warranty extracts ahead of the audit cut-off. */
export function isStorageWarrantyWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage warranty flags for the claims handler queue. */
export function isStorageWarrantyWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

