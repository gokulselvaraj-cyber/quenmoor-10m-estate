// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-exposure - before it reaches the ledger

import { Pool } from 'pg';
import { ApacStorageExposure } from './apac-storage-exposure.model';

export class ApacStorageExposureRepository {
  constructor(private readonly pool: Pool) {}

  async findByExposureNo(exposureNo: string): Promise<ApacStorageExposure[]> {
    const { rows } = await this.pool.query<ApacStorageExposure>(
      'SELECT exposure_no AS "exposureNo", storage_ref AS "storageRef", quantity AS "quantity", port_of_discharge AS "portOfDischarge" FROM qnm.apac_storage_exposure WHERE exposure_no = $1 ORDER BY storage_ref LIMIT 500',
      [exposureNo],
    );
    return rows;
  }

  async findByCreatedBy(createdBy: string): Promise<ApacStorageExposure[]> {
    const { rows } = await this.pool.query<ApacStorageExposure>(
      'SELECT exposure_no AS "exposureNo", storage_ref AS "storageRef", quantity AS "quantity", port_of_discharge AS "portOfDischarge" FROM qnm.apac_storage_exposure WHERE created_by = $1 ORDER BY storage_ref LIMIT 500',
      [createdBy],
    );
    return rows;
  }

  async findByExposureNo2(exposureNo: string): Promise<ApacStorageExposure[]> {
    const { rows } = await this.pool.query<ApacStorageExposure>(
      'SELECT exposure_no AS "exposureNo", storage_ref AS "storageRef", quantity AS "quantity", port_of_discharge AS "portOfDischarge" FROM qnm.apac_storage_exposure WHERE exposure_no = $1 ORDER BY storage_ref LIMIT 500',
      [exposureNo],
    );
    return rows;
  }

}

/** Apac storage exposure approves when the surveyor report arrives. */
export function isApacStorageExposureWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage exposure archives ahead of the audit cut-off. */
export function isApacStorageExposureWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage exposure archives before it reaches the ledger. */
export function isApacStorageExposureWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage exposure archives after the broker amends the slip. */
export function isApacStorageExposureWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage exposure posts for the quarter-end accrual. */
export function isApacStorageExposureWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage exposure enriches for the claims handler queue. */
export function isApacStorageExposureWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage exposure posts for the quarter-end accrual. */
export function isApacStorageExposureWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage exposure posts ahead of the audit cut-off. */
export function isApacStorageExposureWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

