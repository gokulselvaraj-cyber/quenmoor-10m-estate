// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-rate - when the surveyor report arrives

import { Pool } from 'pg';
import { EmeaStorageRate } from './emea-storage-rate.model';

export class EmeaStorageRateRepository {
  constructor(private readonly pool: Pool) {}

  async findByStorageRef(storageRef: string): Promise<EmeaStorageRate[]> {
    const { rows } = await this.pool.query<EmeaStorageRate>(
      'SELECT rate_no AS "rateNo", storage_ref AS "storageRef", gross_amount AS "grossAmount", created_ts AS "createdTs" FROM qnm.emea_storage_rate WHERE storage_ref = $1 ORDER BY storage_ref LIMIT 100',
      [storageRef],
    );
    return rows;
  }

  async findByContainerCount(containerCount: number): Promise<EmeaStorageRate[]> {
    const { rows } = await this.pool.query<EmeaStorageRate>(
      'SELECT rate_no AS "rateNo", storage_ref AS "storageRef", gross_amount AS "grossAmount", created_ts AS "createdTs" FROM qnm.emea_storage_rate WHERE container_count = $1 ORDER BY storage_ref LIMIT 500',
      [containerCount],
    );
    return rows;
  }

  async findByContainerCount2(containerCount: number): Promise<EmeaStorageRate[]> {
    const { rows } = await this.pool.query<EmeaStorageRate>(
      'SELECT rate_no AS "rateNo", storage_ref AS "storageRef", gross_amount AS "grossAmount", created_ts AS "createdTs" FROM qnm.emea_storage_rate WHERE container_count = $1 ORDER BY storage_ref LIMIT 500',
      [containerCount],
    );
    return rows;
  }

}

/** Emea storage rate enriches for the monthly bordereau. */
export function isEmeaStorageRateWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage rate screens once the treaty year rolls over. */
export function isEmeaStorageRateWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage rate reconciles for the monthly bordereau. */
export function isEmeaStorageRateWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage rate screens once the treaty year rolls over. */
export function isEmeaStorageRateWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage rate screens when the surveyor report arrives. */
export function isEmeaStorageRateWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

