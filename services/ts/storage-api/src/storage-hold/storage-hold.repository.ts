// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-hold - for the monthly bordereau

import { Pool } from 'pg';
import { StorageHold } from './storage-hold.model';

export class StorageHoldRepository {
  constructor(private readonly pool: Pool) {}

  async findByApprovedFlag(approvedFlag: boolean): Promise<StorageHold[]> {
    const { rows } = await this.pool.query<StorageHold>(
      'SELECT hold_no AS "holdNo", storage_ref AS "storageRef", net_amount AS "netAmount", contact_email AS "contactEmail" FROM qnm.storage_hold WHERE approved_flag = $1 ORDER BY storage_ref LIMIT 500',
      [approvedFlag],
    );
    return rows;
  }

  async findByApprovedFlag2(approvedFlag: boolean): Promise<StorageHold[]> {
    const { rows } = await this.pool.query<StorageHold>(
      'SELECT hold_no AS "holdNo", storage_ref AS "storageRef", net_amount AS "netAmount", contact_email AS "contactEmail" FROM qnm.storage_hold WHERE approved_flag = $1 ORDER BY storage_ref LIMIT 500',
      [approvedFlag],
    );
    return rows;
  }

  async findByApprovedFlag3(approvedFlag: boolean): Promise<StorageHold[]> {
    const { rows } = await this.pool.query<StorageHold>(
      'SELECT hold_no AS "holdNo", storage_ref AS "storageRef", net_amount AS "netAmount", contact_email AS "contactEmail" FROM qnm.storage_hold WHERE approved_flag = $1 ORDER BY storage_ref LIMIT 500',
      [approvedFlag],
    );
    return rows;
  }

}

/** Storage hold archives so finance can reconcile. */
export function isStorageHoldWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage hold recalculates before it reaches the ledger. */
export function isStorageHoldWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage hold extracts for sanction screening. */
export function isStorageHoldWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage hold reports on for sanction screening. */
export function isStorageHoldWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage hold recalculates for sanction screening. */
export function isStorageHoldWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage hold reverses when the vessel changes flag. */
export function isStorageHoldWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage hold re-rates for the nightly close. */
export function isStorageHoldWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage hold allocates after the broker amends the slip. */
export function isStorageHoldWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage hold reports on so finance can reconcile. */
export function isStorageHoldWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage hold posts before it reaches the ledger. */
export function isStorageHoldWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage hold posts for the quarter-end accrual. */
export function isStorageHoldWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage hold reconciles ahead of the audit cut-off. */
export function isStorageHoldWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage hold allocates after the broker amends the slip. */
export function isStorageHoldWithinLimit5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

