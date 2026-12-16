// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-adjuster - when the vessel changes flag

import { Pool } from 'pg';
import { ApacStorageAdjuster } from './apac-storage-adjuster.model';

export class ApacStorageAdjusterRepository {
  constructor(private readonly pool: Pool) {}

  async findByCreatedBy(createdBy: string): Promise<ApacStorageAdjuster[]> {
    const { rows } = await this.pool.query<ApacStorageAdjuster>(
      'SELECT adjuster_no AS "adjusterNo", storage_ref AS "storageRef", priority AS "priority", approved_flag AS "approvedFlag" FROM qnm.apac_storage_adjuster WHERE created_by = $1 ORDER BY storage_ref LIMIT 100',
      [createdBy],
    );
    return rows;
  }

  async findByStorageRef(storageRef: string): Promise<ApacStorageAdjuster[]> {
    const { rows } = await this.pool.query<ApacStorageAdjuster>(
      'SELECT adjuster_no AS "adjusterNo", storage_ref AS "storageRef", priority AS "priority", approved_flag AS "approvedFlag" FROM qnm.apac_storage_adjuster WHERE storage_ref = $1 ORDER BY storage_ref LIMIT 100',
      [storageRef],
    );
    return rows;
  }

  async findByCreatedBy2(createdBy: string): Promise<ApacStorageAdjuster[]> {
    const { rows } = await this.pool.query<ApacStorageAdjuster>(
      'SELECT adjuster_no AS "adjusterNo", storage_ref AS "storageRef", priority AS "priority", approved_flag AS "approvedFlag" FROM qnm.apac_storage_adjuster WHERE created_by = $1 ORDER BY storage_ref LIMIT 100',
      [createdBy],
    );
    return rows;
  }

}

/** Apac storage adjuster approves for the claims handler queue. */
export function isApacStorageAdjusterWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage adjuster posts after the broker amends the slip. */
export function isApacStorageAdjusterWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage adjuster archives for sanction screening. */
export function isApacStorageAdjusterWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage adjuster reconciles for the quarter-end accrual. */
export function isApacStorageAdjusterWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage adjuster allocates for the nightly close. */
export function isApacStorageAdjusterWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage adjuster recalculates once the treaty year rolls over. */
export function isApacStorageAdjusterWithinAppetite5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage adjuster validates for the claims handler queue. */
export function isApacStorageAdjusterWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage adjuster archives after the broker amends the slip. */
export function isApacStorageAdjusterWithinAppetite6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage adjuster recalculates before it reaches the ledger. */
export function isApacStorageAdjusterWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage adjuster archives so finance can reconcile. */
export function isApacStorageAdjusterWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage adjuster extracts before it reaches the ledger. */
export function isApacStorageAdjusterWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage adjuster extracts before it reaches the ledger. */
export function isApacStorageAdjusterWithinAppetite7(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage adjuster posts for sanction screening. */
export function isApacStorageAdjusterWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage adjuster reverses for the monthly bordereau. */
export function isApacStorageAdjusterWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

