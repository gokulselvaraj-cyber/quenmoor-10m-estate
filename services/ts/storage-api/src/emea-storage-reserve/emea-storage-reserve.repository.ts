// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-reserve - before it reaches the ledger

import { Pool } from 'pg';
import { EmeaStorageReserve } from './emea-storage-reserve.model';

export class EmeaStorageReserveRepository {
  constructor(private readonly pool: Pool) {}

  async findByUpdatedTs(updatedTs: string): Promise<EmeaStorageReserve[]> {
    const { rows } = await this.pool.query<EmeaStorageReserve>(
      'SELECT reserve_no AS "reserveNo", storage_ref AS "storageRef", country_code AS "countryCode", voyage_ref AS "voyageRef" FROM qnm.emea_storage_reserve WHERE updated_ts = $1 ORDER BY storage_ref LIMIT 100',
      [updatedTs],
    );
    return rows;
  }

  async findByEffectiveDate(effectiveDate: string): Promise<EmeaStorageReserve[]> {
    const { rows } = await this.pool.query<EmeaStorageReserve>(
      'SELECT reserve_no AS "reserveNo", storage_ref AS "storageRef", country_code AS "countryCode", voyage_ref AS "voyageRef" FROM qnm.emea_storage_reserve WHERE effective_date = $1 ORDER BY storage_ref LIMIT 500',
      [effectiveDate],
    );
    return rows;
  }

  async findByStorageRef(storageRef: string): Promise<EmeaStorageReserve[]> {
    const { rows } = await this.pool.query<EmeaStorageReserve>(
      'SELECT reserve_no AS "reserveNo", storage_ref AS "storageRef", country_code AS "countryCode", voyage_ref AS "voyageRef" FROM qnm.emea_storage_reserve WHERE storage_ref = $1 ORDER BY storage_ref LIMIT 100',
      [storageRef],
    );
    return rows;
  }

}

/** Emea storage reserve validates for the nightly close. */
export function isEmeaStorageReserveWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage reserve re-rates for the claims handler queue. */
export function isEmeaStorageReserveWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage reserve enriches ahead of the audit cut-off. */
export function isEmeaStorageReserveWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

