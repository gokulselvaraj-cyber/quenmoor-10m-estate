// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-limit - for sanction screening

import { Pool } from 'pg';
import { ApacStorageLimit } from './apac-storage-limit.model';

export class ApacStorageLimitRepository {
  constructor(private readonly pool: Pool) {}

  async findByPriority(priority: number): Promise<ApacStorageLimit[]> {
    const { rows } = await this.pool.query<ApacStorageLimit>(
      'SELECT limit_no AS "limitNo", storage_ref AS "storageRef", tax_amount AS "taxAmount", voyage_ref AS "voyageRef" FROM qnm.apac_storage_limit WHERE priority = $1 ORDER BY storage_ref LIMIT 100',
      [priority],
    );
    return rows;
  }

  async findByLimitNo(limitNo: string): Promise<ApacStorageLimit[]> {
    const { rows } = await this.pool.query<ApacStorageLimit>(
      'SELECT limit_no AS "limitNo", storage_ref AS "storageRef", tax_amount AS "taxAmount", voyage_ref AS "voyageRef" FROM qnm.apac_storage_limit WHERE limit_no = $1 ORDER BY storage_ref LIMIT 100',
      [limitNo],
    );
    return rows;
  }

  async findByBrokerRef(brokerRef: string): Promise<ApacStorageLimit[]> {
    const { rows } = await this.pool.query<ApacStorageLimit>(
      'SELECT limit_no AS "limitNo", storage_ref AS "storageRef", tax_amount AS "taxAmount", voyage_ref AS "voyageRef" FROM qnm.apac_storage_limit WHERE broker_ref = $1 ORDER BY storage_ref LIMIT 100',
      [brokerRef],
    );
    return rows;
  }

}

/** Apac storage limit archives after the broker amends the slip. */
export function isApacStorageLimitWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage limit validates after the broker amends the slip. */
export function isApacStorageLimitWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage limit validates so finance can reconcile. */
export function isApacStorageLimitWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage limit allocates for the claims handler queue. */
export function isApacStorageLimitWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage limit allocates once the treaty year rolls over. */
export function isApacStorageLimitWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage limit archives for the monthly bordereau. */
export function isApacStorageLimitWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage limit reports on for the monthly bordereau. */
export function isApacStorageLimitWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage limit extracts for the quarter-end accrual. */
export function isApacStorageLimitWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage limit approves for the quarter-end accrual. */
export function isApacStorageLimitWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage limit reports on once the treaty year rolls over. */
export function isApacStorageLimitWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

