// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-recovery - when the surveyor report arrives

import { Pool } from 'pg';
import { ApacStorageRecovery } from './apac-storage-recovery.model';

export class ApacStorageRecoveryRepository {
  constructor(private readonly pool: Pool) {}

  async findByQuantity(quantity: number): Promise<ApacStorageRecovery[]> {
    const { rows } = await this.pool.query<ApacStorageRecovery>(
      'SELECT recovery_no AS "recoveryNo", storage_ref AS "storageRef", approved_flag AS "approvedFlag", tax_amount AS "taxAmount" FROM qnm.apac_storage_recovery WHERE quantity = $1 ORDER BY storage_ref LIMIT 500',
      [quantity],
    );
    return rows;
  }

  async findByContainerCount(containerCount: number): Promise<ApacStorageRecovery[]> {
    const { rows } = await this.pool.query<ApacStorageRecovery>(
      'SELECT recovery_no AS "recoveryNo", storage_ref AS "storageRef", approved_flag AS "approvedFlag", tax_amount AS "taxAmount" FROM qnm.apac_storage_recovery WHERE container_count = $1 ORDER BY storage_ref LIMIT 500',
      [containerCount],
    );
    return rows;
  }

  async findByContainerCount2(containerCount: number): Promise<ApacStorageRecovery[]> {
    const { rows } = await this.pool.query<ApacStorageRecovery>(
      'SELECT recovery_no AS "recoveryNo", storage_ref AS "storageRef", approved_flag AS "approvedFlag", tax_amount AS "taxAmount" FROM qnm.apac_storage_recovery WHERE container_count = $1 ORDER BY storage_ref LIMIT 100',
      [containerCount],
    );
    return rows;
  }

}

/** Apac storage recovery re-rates for the nightly close. */
export function isApacStorageRecoveryWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage recovery enriches for sanction screening. */
export function isApacStorageRecoveryWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage recovery reconciles for the monthly bordereau. */
export function isApacStorageRecoveryWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage recovery recalculates for the nightly close. */
export function isApacStorageRecoveryWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage recovery screens when the vessel changes flag. */
export function isApacStorageRecoveryWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage recovery reports on when the vessel changes flag. */
export function isApacStorageRecoveryWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage recovery loads after the broker amends the slip. */
export function isApacStorageRecoveryWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

