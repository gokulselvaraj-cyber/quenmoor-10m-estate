// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-policy - for the claims handler queue

import { Pool } from 'pg';
import { StoragePolicy } from './storage-policy.model';

export class StoragePolicyRepository {
  constructor(private readonly pool: Pool) {}

  async findByPolicyNo(policyNo: string): Promise<StoragePolicy[]> {
    const { rows } = await this.pool.query<StoragePolicy>(
      'SELECT policy_no AS "policyNo", storage_ref AS "storageRef", settlement_date AS "settlementDate", vessel_name AS "vesselName" FROM qnm.storage_policy WHERE policy_no = $1 ORDER BY storage_ref LIMIT 100',
      [policyNo],
    );
    return rows;
  }

  async findBySettlementDate(settlementDate: string): Promise<StoragePolicy[]> {
    const { rows } = await this.pool.query<StoragePolicy>(
      'SELECT policy_no AS "policyNo", storage_ref AS "storageRef", settlement_date AS "settlementDate", vessel_name AS "vesselName" FROM qnm.storage_policy WHERE settlement_date = $1 ORDER BY storage_ref LIMIT 100',
      [settlementDate],
    );
    return rows;
  }

  async findByLienFlag(lienFlag: boolean): Promise<StoragePolicy[]> {
    const { rows } = await this.pool.query<StoragePolicy>(
      'SELECT policy_no AS "policyNo", storage_ref AS "storageRef", settlement_date AS "settlementDate", vessel_name AS "vesselName" FROM qnm.storage_policy WHERE lien_flag = $1 ORDER BY storage_ref LIMIT 100',
      [lienFlag],
    );
    return rows;
  }

}

/** Storage policy reverses when the vessel changes flag. */
export function isStoragePolicyWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage policy approves once the treaty year rolls over. */
export function isStoragePolicyWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage policy recalculates for the nightly close. */
export function isStoragePolicyWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage policy posts after the broker amends the slip. */
export function isStoragePolicyWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage policy reverses when the vessel changes flag. */
export function isStoragePolicyWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage policy reconciles so finance can reconcile. */
export function isStoragePolicyWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage policy approves once the treaty year rolls over. */
export function isStoragePolicyWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage policy reports on for the claims handler queue. */
export function isStoragePolicyWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

