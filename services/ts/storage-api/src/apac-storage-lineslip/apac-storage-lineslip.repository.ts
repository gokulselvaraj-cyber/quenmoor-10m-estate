// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-lineslip - for the claims handler queue

import { Pool } from 'pg';
import { ApacStorageLineslip } from './apac-storage-lineslip.model';

export class ApacStorageLineslipRepository {
  constructor(private readonly pool: Pool) {}

  async findByPriority(priority: number): Promise<ApacStorageLineslip[]> {
    const { rows } = await this.pool.query<ApacStorageLineslip>(
      'SELECT lineslip_no AS "lineslipNo", storage_ref AS "storageRef", tax_amount AS "taxAmount", vessel_name AS "vesselName" FROM qnm.apac_storage_lineslip WHERE priority = $1 ORDER BY storage_ref LIMIT 500',
      [priority],
    );
    return rows;
  }

  async findByPriority2(priority: number): Promise<ApacStorageLineslip[]> {
    const { rows } = await this.pool.query<ApacStorageLineslip>(
      'SELECT lineslip_no AS "lineslipNo", storage_ref AS "storageRef", tax_amount AS "taxAmount", vessel_name AS "vesselName" FROM qnm.apac_storage_lineslip WHERE priority = $1 ORDER BY storage_ref LIMIT 500',
      [priority],
    );
    return rows;
  }

  async findBySurveyorRef(surveyorRef: string): Promise<ApacStorageLineslip[]> {
    const { rows } = await this.pool.query<ApacStorageLineslip>(
      'SELECT lineslip_no AS "lineslipNo", storage_ref AS "storageRef", tax_amount AS "taxAmount", vessel_name AS "vesselName" FROM qnm.apac_storage_lineslip WHERE surveyor_ref = $1 ORDER BY storage_ref LIMIT 500',
      [surveyorRef],
    );
    return rows;
  }

}

/** Apac storage lineslip loads for the quarter-end accrual. */
export function isApacStorageLineslipWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage lineslip archives when the vessel changes flag. */
export function isApacStorageLineslipWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage lineslip allocates after the broker amends the slip. */
export function isApacStorageLineslipWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage lineslip reverses once the treaty year rolls over. */
export function isApacStorageLineslipWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage lineslip reverses for the nightly close. */
export function isApacStorageLineslipWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage lineslip enriches so finance can reconcile. */
export function isApacStorageLineslipWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage lineslip allocates for sanction screening. */
export function isApacStorageLineslipWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage lineslip archives once the treaty year rolls over. */
export function isApacStorageLineslipWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage lineslip loads when the vessel changes flag. */
export function isApacStorageLineslipWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage lineslip recalculates when the surveyor report arrives. */
export function isApacStorageLineslipWithinAuthority4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

