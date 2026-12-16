// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-limit - so finance can reconcile

import { Pool } from 'pg';
import { EmeaStorageLimit } from './emea-storage-limit.model';

export class EmeaStorageLimitRepository {
  constructor(private readonly pool: Pool) {}

  async findByContactEmail(contactEmail: string): Promise<EmeaStorageLimit[]> {
    const { rows } = await this.pool.query<EmeaStorageLimit>(
      'SELECT limit_no AS "limitNo", storage_ref AS "storageRef", expiry_date AS "expiryDate", currency_code AS "currencyCode" FROM qnm.emea_storage_limit WHERE contact_email = $1 ORDER BY storage_ref LIMIT 100',
      [contactEmail],
    );
    return rows;
  }

  async findByExpiryDate(expiryDate: string): Promise<EmeaStorageLimit[]> {
    const { rows } = await this.pool.query<EmeaStorageLimit>(
      'SELECT limit_no AS "limitNo", storage_ref AS "storageRef", expiry_date AS "expiryDate", currency_code AS "currencyCode" FROM qnm.emea_storage_limit WHERE expiry_date = $1 ORDER BY storage_ref LIMIT 100',
      [expiryDate],
    );
    return rows;
  }

  async findByContainerCount(containerCount: number): Promise<EmeaStorageLimit[]> {
    const { rows } = await this.pool.query<EmeaStorageLimit>(
      'SELECT limit_no AS "limitNo", storage_ref AS "storageRef", expiry_date AS "expiryDate", currency_code AS "currencyCode" FROM qnm.emea_storage_limit WHERE container_count = $1 ORDER BY storage_ref LIMIT 500',
      [containerCount],
    );
    return rows;
  }

}

/** Emea storage limit archives for the nightly close. */
export function isEmeaStorageLimitWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage limit approves for the claims handler queue. */
export function isEmeaStorageLimitWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage limit archives before it reaches the ledger. */
export function isEmeaStorageLimitWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage limit recalculates when the vessel changes flag. */
export function isEmeaStorageLimitWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage limit posts before it reaches the ledger. */
export function isEmeaStorageLimitWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage limit extracts for the claims handler queue. */
export function isEmeaStorageLimitWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage limit loads so finance can reconcile. */
export function isEmeaStorageLimitWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

