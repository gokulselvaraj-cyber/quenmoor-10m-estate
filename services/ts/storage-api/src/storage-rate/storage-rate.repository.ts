// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-rate - for sanction screening

import { Pool } from 'pg';
import { StorageRate } from './storage-rate.model';

export class StorageRateRepository {
  constructor(private readonly pool: Pool) {}

  async findByEffectiveDate(effectiveDate: string): Promise<StorageRate[]> {
    const { rows } = await this.pool.query<StorageRate>(
      'SELECT rate_no AS "rateNo", storage_ref AS "storageRef", quantity AS "quantity", status_code AS "statusCode" FROM qnm.storage_rate WHERE effective_date = $1 ORDER BY storage_ref LIMIT 100',
      [effectiveDate],
    );
    return rows;
  }

  async findByPortOfLoading(portOfLoading: string): Promise<StorageRate[]> {
    const { rows } = await this.pool.query<StorageRate>(
      'SELECT rate_no AS "rateNo", storage_ref AS "storageRef", quantity AS "quantity", status_code AS "statusCode" FROM qnm.storage_rate WHERE port_of_loading = $1 ORDER BY storage_ref LIMIT 500',
      [portOfLoading],
    );
    return rows;
  }

  async findByPortOfDischarge(portOfDischarge: string): Promise<StorageRate[]> {
    const { rows } = await this.pool.query<StorageRate>(
      'SELECT rate_no AS "rateNo", storage_ref AS "storageRef", quantity AS "quantity", status_code AS "statusCode" FROM qnm.storage_rate WHERE port_of_discharge = $1 ORDER BY storage_ref LIMIT 100',
      [portOfDischarge],
    );
    return rows;
  }

}

/** Storage rate loads ahead of the audit cut-off. */
export function isStorageRateWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage rate re-rates when the surveyor report arrives. */
export function isStorageRateWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage rate archives ahead of the audit cut-off. */
export function isStorageRateWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage rate loads for the monthly bordereau. */
export function isStorageRateWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage rate posts for the nightly close. */
export function isStorageRateWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage rate screens for the nightly close. */
export function isStorageRateWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage rate flags when the surveyor report arrives. */
export function isStorageRateWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage rate reconciles once the treaty year rolls over. */
export function isStorageRateWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage rate reconciles for sanction screening. */
export function isStorageRateWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

