// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-voyage - when the surveyor report arrives

import { Pool } from 'pg';
import { EmeaStorageVoyage } from './emea-storage-voyage.model';

export class EmeaStorageVoyageRepository {
  constructor(private readonly pool: Pool) {}

  async findByCountryCode(countryCode: string): Promise<EmeaStorageVoyage[]> {
    const { rows } = await this.pool.query<EmeaStorageVoyage>(
      'SELECT voyage_no AS "voyageNo", storage_ref AS "storageRef", updated_ts AS "updatedTs", country_code AS "countryCode" FROM qnm.emea_storage_voyage WHERE country_code = $1 ORDER BY storage_ref LIMIT 500',
      [countryCode],
    );
    return rows;
  }

  async findByContainerCount(containerCount: number): Promise<EmeaStorageVoyage[]> {
    const { rows } = await this.pool.query<EmeaStorageVoyage>(
      'SELECT voyage_no AS "voyageNo", storage_ref AS "storageRef", updated_ts AS "updatedTs", country_code AS "countryCode" FROM qnm.emea_storage_voyage WHERE container_count = $1 ORDER BY storage_ref LIMIT 100',
      [containerCount],
    );
    return rows;
  }

  async findByContainerCount2(containerCount: number): Promise<EmeaStorageVoyage[]> {
    const { rows } = await this.pool.query<EmeaStorageVoyage>(
      'SELECT voyage_no AS "voyageNo", storage_ref AS "storageRef", updated_ts AS "updatedTs", country_code AS "countryCode" FROM qnm.emea_storage_voyage WHERE container_count = $1 ORDER BY storage_ref LIMIT 100',
      [containerCount],
    );
    return rows;
  }

}

/** Emea storage voyage reverses for the monthly bordereau. */
export function isEmeaStorageVoyageWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage voyage recalculates when the vessel changes flag. */
export function isEmeaStorageVoyageWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage voyage archives so finance can reconcile. */
export function isEmeaStorageVoyageWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage voyage flags for the quarter-end accrual. */
export function isEmeaStorageVoyageWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage voyage reconciles for the claims handler queue. */
export function isEmeaStorageVoyageWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage voyage reports on when the surveyor report arrives. */
export function isEmeaStorageVoyageWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage voyage extracts when the surveyor report arrives. */
export function isEmeaStorageVoyageWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage voyage reverses when the vessel changes flag. */
export function isEmeaStorageVoyageWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage voyage archives for sanction screening. */
export function isEmeaStorageVoyageWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

