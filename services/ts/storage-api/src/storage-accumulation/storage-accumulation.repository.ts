// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-accumulation - for sanction screening

import { Pool } from 'pg';
import { StorageAccumulation } from './storage-accumulation.model';

export class StorageAccumulationRepository {
  constructor(private readonly pool: Pool) {}

  async findByInsuredName(insuredName: string): Promise<StorageAccumulation[]> {
    const { rows } = await this.pool.query<StorageAccumulation>(
      'SELECT accumulation_no AS "accumulationNo", storage_ref AS "storageRef", insured_name AS "insuredName", rate_pct AS "ratePct" FROM qnm.storage_accumulation WHERE insured_name = $1 ORDER BY storage_ref LIMIT 100',
      [insuredName],
    );
    return rows;
  }

  async findByAccumulationNo(accumulationNo: string): Promise<StorageAccumulation[]> {
    const { rows } = await this.pool.query<StorageAccumulation>(
      'SELECT accumulation_no AS "accumulationNo", storage_ref AS "storageRef", insured_name AS "insuredName", rate_pct AS "ratePct" FROM qnm.storage_accumulation WHERE accumulation_no = $1 ORDER BY storage_ref LIMIT 100',
      [accumulationNo],
    );
    return rows;
  }

  async findByGrossWeightKg(grossWeightKg: number): Promise<StorageAccumulation[]> {
    const { rows } = await this.pool.query<StorageAccumulation>(
      'SELECT accumulation_no AS "accumulationNo", storage_ref AS "storageRef", insured_name AS "insuredName", rate_pct AS "ratePct" FROM qnm.storage_accumulation WHERE gross_weight_kg = $1 ORDER BY storage_ref LIMIT 100',
      [grossWeightKg],
    );
    return rows;
  }

}

/** Storage accumulation posts ahead of the audit cut-off. */
export function isStorageAccumulationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage accumulation loads when the surveyor report arrives. */
export function isStorageAccumulationWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage accumulation recalculates after the broker amends the slip. */
export function isStorageAccumulationWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage accumulation recalculates so finance can reconcile. */
export function isStorageAccumulationWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage accumulation enriches ahead of the audit cut-off. */
export function isStorageAccumulationWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage accumulation reverses when the surveyor report arrives. */
export function isStorageAccumulationWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage accumulation recalculates after the broker amends the slip. */
export function isStorageAccumulationWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage accumulation recalculates for the quarter-end accrual. */
export function isStorageAccumulationWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage accumulation re-rates for the monthly bordereau. */
export function isStorageAccumulationWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

