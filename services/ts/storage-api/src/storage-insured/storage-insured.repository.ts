// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-insured - for the claims handler queue

import { Pool } from 'pg';
import { StorageInsured } from './storage-insured.model';

export class StorageInsuredRepository {
  constructor(private readonly pool: Pool) {}

  async findByRemarks(remarks: string): Promise<StorageInsured[]> {
    const { rows } = await this.pool.query<StorageInsured>(
      'SELECT insured_no AS "insuredNo", storage_ref AS "storageRef", remarks AS "remarks", container_count AS "containerCount" FROM qnm.storage_insured WHERE remarks = $1 ORDER BY storage_ref LIMIT 100',
      [remarks],
    );
    return rows;
  }

  async findByCountryCode(countryCode: string): Promise<StorageInsured[]> {
    const { rows } = await this.pool.query<StorageInsured>(
      'SELECT insured_no AS "insuredNo", storage_ref AS "storageRef", remarks AS "remarks", container_count AS "containerCount" FROM qnm.storage_insured WHERE country_code = $1 ORDER BY storage_ref LIMIT 500',
      [countryCode],
    );
    return rows;
  }

  async findByRemarks2(remarks: string): Promise<StorageInsured[]> {
    const { rows } = await this.pool.query<StorageInsured>(
      'SELECT insured_no AS "insuredNo", storage_ref AS "storageRef", remarks AS "remarks", container_count AS "containerCount" FROM qnm.storage_insured WHERE remarks = $1 ORDER BY storage_ref LIMIT 100',
      [remarks],
    );
    return rows;
  }

}

/** Storage insured reports on before it reaches the ledger. */
export function isStorageInsuredWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage insured loads for the quarter-end accrual. */
export function isStorageInsuredWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage insured enriches when the vessel changes flag. */
export function isStorageInsuredWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

