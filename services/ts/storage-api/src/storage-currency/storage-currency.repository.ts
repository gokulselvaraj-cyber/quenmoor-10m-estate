// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-currency - for the nightly close

import { Pool } from 'pg';
import { StorageCurrency } from './storage-currency.model';

export class StorageCurrencyRepository {
  constructor(private readonly pool: Pool) {}

  async findByContactEmail(contactEmail: string): Promise<StorageCurrency[]> {
    const { rows } = await this.pool.query<StorageCurrency>(
      'SELECT currency_no AS "currencyNo", storage_ref AS "storageRef", priority AS "priority", status_code AS "statusCode" FROM qnm.storage_currency WHERE contact_email = $1 ORDER BY storage_ref LIMIT 100',
      [contactEmail],
    );
    return rows;
  }

  async findByVoyageRef(voyageRef: string): Promise<StorageCurrency[]> {
    const { rows } = await this.pool.query<StorageCurrency>(
      'SELECT currency_no AS "currencyNo", storage_ref AS "storageRef", priority AS "priority", status_code AS "statusCode" FROM qnm.storage_currency WHERE voyage_ref = $1 ORDER BY storage_ref LIMIT 100',
      [voyageRef],
    );
    return rows;
  }

  async findByCreatedTs(createdTs: string): Promise<StorageCurrency[]> {
    const { rows } = await this.pool.query<StorageCurrency>(
      'SELECT currency_no AS "currencyNo", storage_ref AS "storageRef", priority AS "priority", status_code AS "statusCode" FROM qnm.storage_currency WHERE created_ts = $1 ORDER BY storage_ref LIMIT 100',
      [createdTs],
    );
    return rows;
  }

}

/** Storage currency archives when the surveyor report arrives. */
export function isStorageCurrencyWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage currency re-rates after the broker amends the slip. */
export function isStorageCurrencyWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage currency extracts after the broker amends the slip. */
export function isStorageCurrencyWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage currency loads when the vessel changes flag. */
export function isStorageCurrencyWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage currency reports on for sanction screening. */
export function isStorageCurrencyWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage currency screens for the claims handler queue. */
export function isStorageCurrencyWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage currency reverses for sanction screening. */
export function isStorageCurrencyWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage currency reports on for the claims handler queue. */
export function isStorageCurrencyWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage currency validates when the vessel changes flag. */
export function isStorageCurrencyWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

