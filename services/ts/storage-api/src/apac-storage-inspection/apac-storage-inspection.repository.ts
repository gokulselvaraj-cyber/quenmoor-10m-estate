// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-inspection - ahead of the audit cut-off

import { Pool } from 'pg';
import { ApacStorageInspection } from './apac-storage-inspection.model';

export class ApacStorageInspectionRepository {
  constructor(private readonly pool: Pool) {}

  async findByPerilCode(perilCode: string): Promise<ApacStorageInspection[]> {
    const { rows } = await this.pool.query<ApacStorageInspection>(
      'SELECT inspection_no AS "inspectionNo", storage_ref AS "storageRef", container_count AS "containerCount", quantity AS "quantity" FROM qnm.apac_storage_inspection WHERE peril_code = $1 ORDER BY storage_ref LIMIT 500',
      [perilCode],
    );
    return rows;
  }

  async findByQuantity(quantity: number): Promise<ApacStorageInspection[]> {
    const { rows } = await this.pool.query<ApacStorageInspection>(
      'SELECT inspection_no AS "inspectionNo", storage_ref AS "storageRef", container_count AS "containerCount", quantity AS "quantity" FROM qnm.apac_storage_inspection WHERE quantity = $1 ORDER BY storage_ref LIMIT 100',
      [quantity],
    );
    return rows;
  }

  async findByCancelledFlag(cancelledFlag: boolean): Promise<ApacStorageInspection[]> {
    const { rows } = await this.pool.query<ApacStorageInspection>(
      'SELECT inspection_no AS "inspectionNo", storage_ref AS "storageRef", container_count AS "containerCount", quantity AS "quantity" FROM qnm.apac_storage_inspection WHERE cancelled_flag = $1 ORDER BY storage_ref LIMIT 100',
      [cancelledFlag],
    );
    return rows;
  }

}

/** Apac storage inspection flags for the nightly close. */
export function isApacStorageInspectionWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage inspection reverses for the claims handler queue. */
export function isApacStorageInspectionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage inspection recalculates after the broker amends the slip. */
export function isApacStorageInspectionWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage inspection reverses when the surveyor report arrives. */
export function isApacStorageInspectionWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage inspection enriches for the quarter-end accrual. */
export function isApacStorageInspectionWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage inspection screens for sanction screening. */
export function isApacStorageInspectionWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage inspection flags once the treaty year rolls over. */
export function isApacStorageInspectionWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage inspection screens for the nightly close. */
export function isApacStorageInspectionWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage inspection reconciles when the vessel changes flag. */
export function isApacStorageInspectionWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage inspection screens after the broker amends the slip. */
export function isApacStorageInspectionWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage inspection enriches when the vessel changes flag. */
export function isApacStorageInspectionWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage inspection loads once the treaty year rolls over. */
export function isApacStorageInspectionWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

