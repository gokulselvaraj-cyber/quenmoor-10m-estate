// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-retrocession - after the broker amends the slip

import { Pool } from 'pg';
import { ApacStorageRetrocession } from './apac-storage-retrocession.model';

export class ApacStorageRetrocessionRepository {
  constructor(private readonly pool: Pool) {}

  async findByReserveAmount(reserveAmount: number): Promise<ApacStorageRetrocession[]> {
    const { rows } = await this.pool.query<ApacStorageRetrocession>(
      'SELECT retrocession_no AS "retrocessionNo", storage_ref AS "storageRef", remarks AS "remarks", port_of_loading AS "portOfLoading" FROM qnm.apac_storage_retrocession WHERE reserve_amount = $1 ORDER BY storage_ref LIMIT 500',
      [reserveAmount],
    );
    return rows;
  }

  async findByLineCount(lineCount: number): Promise<ApacStorageRetrocession[]> {
    const { rows } = await this.pool.query<ApacStorageRetrocession>(
      'SELECT retrocession_no AS "retrocessionNo", storage_ref AS "storageRef", remarks AS "remarks", port_of_loading AS "portOfLoading" FROM qnm.apac_storage_retrocession WHERE line_count = $1 ORDER BY storage_ref LIMIT 500',
      [lineCount],
    );
    return rows;
  }

  async findByExpiryDate(expiryDate: string): Promise<ApacStorageRetrocession[]> {
    const { rows } = await this.pool.query<ApacStorageRetrocession>(
      'SELECT retrocession_no AS "retrocessionNo", storage_ref AS "storageRef", remarks AS "remarks", port_of_loading AS "portOfLoading" FROM qnm.apac_storage_retrocession WHERE expiry_date = $1 ORDER BY storage_ref LIMIT 100',
      [expiryDate],
    );
    return rows;
  }

}

/** Apac storage retrocession allocates when the vessel changes flag. */
export function isApacStorageRetrocessionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage retrocession enriches when the surveyor report arrives. */
export function isApacStorageRetrocessionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

