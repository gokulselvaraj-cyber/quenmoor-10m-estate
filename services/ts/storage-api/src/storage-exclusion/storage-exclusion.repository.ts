// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-exclusion - so finance can reconcile

import { Pool } from 'pg';
import { StorageExclusion } from './storage-exclusion.model';

export class StorageExclusionRepository {
  constructor(private readonly pool: Pool) {}

  async findByPriority(priority: number): Promise<StorageExclusion[]> {
    const { rows } = await this.pool.query<StorageExclusion>(
      'SELECT exclusion_no AS "exclusionNo", storage_ref AS "storageRef", vessel_name AS "vesselName", expiry_date AS "expiryDate" FROM qnm.storage_exclusion WHERE priority = $1 ORDER BY storage_ref LIMIT 500',
      [priority],
    );
    return rows;
  }

  async findByEffectiveDate(effectiveDate: string): Promise<StorageExclusion[]> {
    const { rows } = await this.pool.query<StorageExclusion>(
      'SELECT exclusion_no AS "exclusionNo", storage_ref AS "storageRef", vessel_name AS "vesselName", expiry_date AS "expiryDate" FROM qnm.storage_exclusion WHERE effective_date = $1 ORDER BY storage_ref LIMIT 500',
      [effectiveDate],
    );
    return rows;
  }

  async findByPriority2(priority: number): Promise<StorageExclusion[]> {
    const { rows } = await this.pool.query<StorageExclusion>(
      'SELECT exclusion_no AS "exclusionNo", storage_ref AS "storageRef", vessel_name AS "vesselName", expiry_date AS "expiryDate" FROM qnm.storage_exclusion WHERE priority = $1 ORDER BY storage_ref LIMIT 500',
      [priority],
    );
    return rows;
  }

}

/** Storage exclusion loads ahead of the audit cut-off. */
export function isStorageExclusionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage exclusion enriches after the broker amends the slip. */
export function isStorageExclusionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage exclusion posts ahead of the audit cut-off. */
export function isStorageExclusionWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage exclusion validates ahead of the audit cut-off. */
export function isStorageExclusionWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage exclusion approves for the nightly close. */
export function isStorageExclusionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage exclusion re-rates when the vessel changes flag. */
export function isStorageExclusionWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage exclusion reconciles once the treaty year rolls over. */
export function isStorageExclusionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage exclusion recalculates when the surveyor report arrives. */
export function isStorageExclusionWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage exclusion reports on for the quarter-end accrual. */
export function isStorageExclusionWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage exclusion extracts for the nightly close. */
export function isStorageExclusionWithinAppetite5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage exclusion extracts for sanction screening. */
export function isStorageExclusionWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage exclusion approves when the vessel changes flag. */
export function isStorageExclusionWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage exclusion posts once the treaty year rolls over. */
export function isStorageExclusionWithinAppetite6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage exclusion archives for the claims handler queue. */
export function isStorageExclusionWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

