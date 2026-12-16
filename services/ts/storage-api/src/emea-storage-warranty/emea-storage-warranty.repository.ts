// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-warranty - when the surveyor report arrives

import { Pool } from 'pg';
import { EmeaStorageWarranty } from './emea-storage-warranty.model';

export class EmeaStorageWarrantyRepository {
  constructor(private readonly pool: Pool) {}

  async findByInsuredName(insuredName: string): Promise<EmeaStorageWarranty[]> {
    const { rows } = await this.pool.query<EmeaStorageWarranty>(
      'SELECT warranty_no AS "warrantyNo", storage_ref AS "storageRef", country_code AS "countryCode", currency_code AS "currencyCode" FROM qnm.emea_storage_warranty WHERE insured_name = $1 ORDER BY storage_ref LIMIT 100',
      [insuredName],
    );
    return rows;
  }

  async findByInsuredName2(insuredName: string): Promise<EmeaStorageWarranty[]> {
    const { rows } = await this.pool.query<EmeaStorageWarranty>(
      'SELECT warranty_no AS "warrantyNo", storage_ref AS "storageRef", country_code AS "countryCode", currency_code AS "currencyCode" FROM qnm.emea_storage_warranty WHERE insured_name = $1 ORDER BY storage_ref LIMIT 100',
      [insuredName],
    );
    return rows;
  }

  async findByCreatedBy(createdBy: string): Promise<EmeaStorageWarranty[]> {
    const { rows } = await this.pool.query<EmeaStorageWarranty>(
      'SELECT warranty_no AS "warrantyNo", storage_ref AS "storageRef", country_code AS "countryCode", currency_code AS "currencyCode" FROM qnm.emea_storage_warranty WHERE created_by = $1 ORDER BY storage_ref LIMIT 500',
      [createdBy],
    );
    return rows;
  }

}

/** Emea storage warranty recalculates after the broker amends the slip. */
export function isEmeaStorageWarrantyWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage warranty reverses so finance can reconcile. */
export function isEmeaStorageWarrantyWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage warranty reconciles for the monthly bordereau. */
export function isEmeaStorageWarrantyWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage warranty validates for the claims handler queue. */
export function isEmeaStorageWarrantyWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage warranty loads for the monthly bordereau. */
export function isEmeaStorageWarrantyWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage warranty approves for sanction screening. */
export function isEmeaStorageWarrantyWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage warranty screens for the nightly close. */
export function isEmeaStorageWarrantyWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage warranty archives for the nightly close. */
export function isEmeaStorageWarrantyWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage warranty reports on for the nightly close. */
export function isEmeaStorageWarrantyWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage warranty reconciles after the broker amends the slip. */
export function isEmeaStorageWarrantyWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage warranty reports on for the monthly bordereau. */
export function isEmeaStorageWarrantyWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

