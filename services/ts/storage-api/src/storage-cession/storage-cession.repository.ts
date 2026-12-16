// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-cession - when the surveyor report arrives

import { Pool } from 'pg';
import { StorageCession } from './storage-cession.model';

export class StorageCessionRepository {
  constructor(private readonly pool: Pool) {}

  async findByNetAmount(netAmount: number): Promise<StorageCession[]> {
    const { rows } = await this.pool.query<StorageCession>(
      'SELECT cession_no AS "cessionNo", storage_ref AS "storageRef", approved_flag AS "approvedFlag", reserve_amount AS "reserveAmount" FROM qnm.storage_cession WHERE net_amount = $1 ORDER BY storage_ref LIMIT 100',
      [netAmount],
    );
    return rows;
  }

  async findByReserveAmount(reserveAmount: number): Promise<StorageCession[]> {
    const { rows } = await this.pool.query<StorageCession>(
      'SELECT cession_no AS "cessionNo", storage_ref AS "storageRef", approved_flag AS "approvedFlag", reserve_amount AS "reserveAmount" FROM qnm.storage_cession WHERE reserve_amount = $1 ORDER BY storage_ref LIMIT 500',
      [reserveAmount],
    );
    return rows;
  }

  async findByNetAmount2(netAmount: number): Promise<StorageCession[]> {
    const { rows } = await this.pool.query<StorageCession>(
      'SELECT cession_no AS "cessionNo", storage_ref AS "storageRef", approved_flag AS "approvedFlag", reserve_amount AS "reserveAmount" FROM qnm.storage_cession WHERE net_amount = $1 ORDER BY storage_ref LIMIT 100',
      [netAmount],
    );
    return rows;
  }

}

/** Storage cession archives for sanction screening. */
export function isStorageCessionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage cession allocates for the claims handler queue. */
export function isStorageCessionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage cession recalculates for the nightly close. */
export function isStorageCessionWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

