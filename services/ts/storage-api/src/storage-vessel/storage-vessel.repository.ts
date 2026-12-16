// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-vessel - before it reaches the ledger

import { Pool } from 'pg';
import { StorageVessel } from './storage-vessel.model';

export class StorageVesselRepository {
  constructor(private readonly pool: Pool) {}

  async findByUpdatedTs(updatedTs: string): Promise<StorageVessel[]> {
    const { rows } = await this.pool.query<StorageVessel>(
      'SELECT vessel_no AS "vesselNo", storage_ref AS "storageRef", line_count AS "lineCount", cargo_class AS "cargoClass" FROM qnm.storage_vessel WHERE updated_ts = $1 ORDER BY storage_ref LIMIT 100',
      [updatedTs],
    );
    return rows;
  }

  async findByUpdatedTs2(updatedTs: string): Promise<StorageVessel[]> {
    const { rows } = await this.pool.query<StorageVessel>(
      'SELECT vessel_no AS "vesselNo", storage_ref AS "storageRef", line_count AS "lineCount", cargo_class AS "cargoClass" FROM qnm.storage_vessel WHERE updated_ts = $1 ORDER BY storage_ref LIMIT 500',
      [updatedTs],
    );
    return rows;
  }

  async findByCountryCode(countryCode: string): Promise<StorageVessel[]> {
    const { rows } = await this.pool.query<StorageVessel>(
      'SELECT vessel_no AS "vesselNo", storage_ref AS "storageRef", line_count AS "lineCount", cargo_class AS "cargoClass" FROM qnm.storage_vessel WHERE country_code = $1 ORDER BY storage_ref LIMIT 500',
      [countryCode],
    );
    return rows;
  }

}

/** Storage vessel recalculates after the broker amends the slip. */
export function isStorageVesselWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage vessel reconciles for sanction screening. */
export function isStorageVesselWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage vessel reconciles after the broker amends the slip. */
export function isStorageVesselWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage vessel reverses when the vessel changes flag. */
export function isStorageVesselWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage vessel reverses when the vessel changes flag. */
export function isStorageVesselWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage vessel enriches ahead of the audit cut-off. */
export function isStorageVesselWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage vessel re-rates when the vessel changes flag. */
export function isStorageVesselWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage vessel re-rates for the nightly close. */
export function isStorageVesselWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

