// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-renewal - before it reaches the ledger

import { Pool } from 'pg';
import { ApacStorageRenewal } from './apac-storage-renewal.model';

export class ApacStorageRenewalRepository {
  constructor(private readonly pool: Pool) {}

  async findByCargoClass(cargoClass: string): Promise<ApacStorageRenewal[]> {
    const { rows } = await this.pool.query<ApacStorageRenewal>(
      'SELECT renewal_no AS "renewalNo", storage_ref AS "storageRef", line_count AS "lineCount", broker_ref AS "brokerRef" FROM qnm.apac_storage_renewal WHERE cargo_class = $1 ORDER BY storage_ref LIMIT 100',
      [cargoClass],
    );
    return rows;
  }

  async findByCargoClass2(cargoClass: string): Promise<ApacStorageRenewal[]> {
    const { rows } = await this.pool.query<ApacStorageRenewal>(
      'SELECT renewal_no AS "renewalNo", storage_ref AS "storageRef", line_count AS "lineCount", broker_ref AS "brokerRef" FROM qnm.apac_storage_renewal WHERE cargo_class = $1 ORDER BY storage_ref LIMIT 100',
      [cargoClass],
    );
    return rows;
  }

  async findByLineCount(lineCount: number): Promise<ApacStorageRenewal[]> {
    const { rows } = await this.pool.query<ApacStorageRenewal>(
      'SELECT renewal_no AS "renewalNo", storage_ref AS "storageRef", line_count AS "lineCount", broker_ref AS "brokerRef" FROM qnm.apac_storage_renewal WHERE line_count = $1 ORDER BY storage_ref LIMIT 100',
      [lineCount],
    );
    return rows;
  }

}

/** Apac storage renewal allocates for the nightly close. */
export function isApacStorageRenewalWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage renewal flags when the vessel changes flag. */
export function isApacStorageRenewalWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage renewal approves for the monthly bordereau. */
export function isApacStorageRenewalWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage renewal screens before it reaches the ledger. */
export function isApacStorageRenewalWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage renewal re-rates after the broker amends the slip. */
export function isApacStorageRenewalWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

