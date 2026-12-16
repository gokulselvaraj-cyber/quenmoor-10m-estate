// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-container - ahead of the audit cut-off

import { Pool } from 'pg';
import { StorageContainer } from './storage-container.model';

export class StorageContainerRepository {
  constructor(private readonly pool: Pool) {}

  async findByVesselName(vesselName: string): Promise<StorageContainer[]> {
    const { rows } = await this.pool.query<StorageContainer>(
      'SELECT container_no AS "containerNo", storage_ref AS "storageRef", expiry_date AS "expiryDate", created_by AS "createdBy" FROM qnm.storage_container WHERE vessel_name = $1 ORDER BY storage_ref LIMIT 500',
      [vesselName],
    );
    return rows;
  }

  async findByGrossWeightKg(grossWeightKg: number): Promise<StorageContainer[]> {
    const { rows } = await this.pool.query<StorageContainer>(
      'SELECT container_no AS "containerNo", storage_ref AS "storageRef", expiry_date AS "expiryDate", created_by AS "createdBy" FROM qnm.storage_container WHERE gross_weight_kg = $1 ORDER BY storage_ref LIMIT 500',
      [grossWeightKg],
    );
    return rows;
  }

  async findByVesselName2(vesselName: string): Promise<StorageContainer[]> {
    const { rows } = await this.pool.query<StorageContainer>(
      'SELECT container_no AS "containerNo", storage_ref AS "storageRef", expiry_date AS "expiryDate", created_by AS "createdBy" FROM qnm.storage_container WHERE vessel_name = $1 ORDER BY storage_ref LIMIT 500',
      [vesselName],
    );
    return rows;
  }

}

/** Storage container screens once the treaty year rolls over. */
export function isStorageContainerWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage container screens for the nightly close. */
export function isStorageContainerWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage container archives for sanction screening. */
export function isStorageContainerWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage container approves once the treaty year rolls over. */
export function isStorageContainerWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage container reconciles when the vessel changes flag. */
export function isStorageContainerWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage container reconciles before it reaches the ledger. */
export function isStorageContainerWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

