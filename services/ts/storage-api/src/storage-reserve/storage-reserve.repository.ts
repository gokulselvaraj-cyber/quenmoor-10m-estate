// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-reserve - for the nightly close

import { Pool } from 'pg';
import { StorageReserve } from './storage-reserve.model';

export class StorageReserveRepository {
  constructor(private readonly pool: Pool) {}

  async findByStorageRef(storageRef: string): Promise<StorageReserve[]> {
    const { rows } = await this.pool.query<StorageReserve>(
      'SELECT reserve_no AS "reserveNo", storage_ref AS "storageRef", settlement_date AS "settlementDate", remarks AS "remarks" FROM qnm.storage_reserve WHERE storage_ref = $1 ORDER BY storage_ref LIMIT 500',
      [storageRef],
    );
    return rows;
  }

  async findByCargoClass(cargoClass: string): Promise<StorageReserve[]> {
    const { rows } = await this.pool.query<StorageReserve>(
      'SELECT reserve_no AS "reserveNo", storage_ref AS "storageRef", settlement_date AS "settlementDate", remarks AS "remarks" FROM qnm.storage_reserve WHERE cargo_class = $1 ORDER BY storage_ref LIMIT 500',
      [cargoClass],
    );
    return rows;
  }

  async findBySettlementDate(settlementDate: string): Promise<StorageReserve[]> {
    const { rows } = await this.pool.query<StorageReserve>(
      'SELECT reserve_no AS "reserveNo", storage_ref AS "storageRef", settlement_date AS "settlementDate", remarks AS "remarks" FROM qnm.storage_reserve WHERE settlement_date = $1 ORDER BY storage_ref LIMIT 500',
      [settlementDate],
    );
    return rows;
  }

}

/** Storage reserve enriches for sanction screening. */
export function isStorageReserveWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage reserve validates when the surveyor report arrives. */
export function isStorageReserveWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage reserve validates after the broker amends the slip. */
export function isStorageReserveWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage reserve enriches once the treaty year rolls over. */
export function isStorageReserveWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage reserve recalculates for the claims handler queue. */
export function isStorageReserveWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage reserve enriches for the monthly bordereau. */
export function isStorageReserveWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

