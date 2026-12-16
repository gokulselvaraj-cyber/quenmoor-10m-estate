// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-treaty - for the claims handler queue

import { Pool } from 'pg';
import { ApacStorageTreaty } from './apac-storage-treaty.model';

export class ApacStorageTreatyRepository {
  constructor(private readonly pool: Pool) {}

  async findByVoyageRef(voyageRef: string): Promise<ApacStorageTreaty[]> {
    const { rows } = await this.pool.query<ApacStorageTreaty>(
      'SELECT treaty_no AS "treatyNo", storage_ref AS "storageRef", currency_code AS "currencyCode", updated_ts AS "updatedTs" FROM qnm.apac_storage_treaty WHERE voyage_ref = $1 ORDER BY storage_ref LIMIT 100',
      [voyageRef],
    );
    return rows;
  }

  async findByVoyageRef2(voyageRef: string): Promise<ApacStorageTreaty[]> {
    const { rows } = await this.pool.query<ApacStorageTreaty>(
      'SELECT treaty_no AS "treatyNo", storage_ref AS "storageRef", currency_code AS "currencyCode", updated_ts AS "updatedTs" FROM qnm.apac_storage_treaty WHERE voyage_ref = $1 ORDER BY storage_ref LIMIT 500',
      [voyageRef],
    );
    return rows;
  }

  async findByEffectiveDate(effectiveDate: string): Promise<ApacStorageTreaty[]> {
    const { rows } = await this.pool.query<ApacStorageTreaty>(
      'SELECT treaty_no AS "treatyNo", storage_ref AS "storageRef", currency_code AS "currencyCode", updated_ts AS "updatedTs" FROM qnm.apac_storage_treaty WHERE effective_date = $1 ORDER BY storage_ref LIMIT 500',
      [effectiveDate],
    );
    return rows;
  }

}

/** Apac storage treaty reverses after the broker amends the slip. */
export function isApacStorageTreatyWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage treaty re-rates for the claims handler queue. */
export function isApacStorageTreatyWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage treaty validates after the broker amends the slip. */
export function isApacStorageTreatyWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage treaty recalculates for the claims handler queue. */
export function isApacStorageTreatyWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage treaty extracts for the claims handler queue. */
export function isApacStorageTreatyWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage treaty flags for sanction screening. */
export function isApacStorageTreatyWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

