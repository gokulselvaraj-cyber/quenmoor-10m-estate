// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-currency - ahead of the audit cut-off

import { Pool } from 'pg';
import { ApacStorageCurrency } from './apac-storage-currency.model';

export class ApacStorageCurrencyRepository {
  constructor(private readonly pool: Pool) {}

  async findByContactEmail(contactEmail: string): Promise<ApacStorageCurrency[]> {
    const { rows } = await this.pool.query<ApacStorageCurrency>(
      'SELECT currency_no AS "currencyNo", storage_ref AS "storageRef", created_by AS "createdBy", deductible_amount AS "deductibleAmount" FROM qnm.apac_storage_currency WHERE contact_email = $1 ORDER BY storage_ref LIMIT 100',
      [contactEmail],
    );
    return rows;
  }

  async findByInsuredName(insuredName: string): Promise<ApacStorageCurrency[]> {
    const { rows } = await this.pool.query<ApacStorageCurrency>(
      'SELECT currency_no AS "currencyNo", storage_ref AS "storageRef", created_by AS "createdBy", deductible_amount AS "deductibleAmount" FROM qnm.apac_storage_currency WHERE insured_name = $1 ORDER BY storage_ref LIMIT 100',
      [insuredName],
    );
    return rows;
  }

  async findByGrossAmount(grossAmount: number): Promise<ApacStorageCurrency[]> {
    const { rows } = await this.pool.query<ApacStorageCurrency>(
      'SELECT currency_no AS "currencyNo", storage_ref AS "storageRef", created_by AS "createdBy", deductible_amount AS "deductibleAmount" FROM qnm.apac_storage_currency WHERE gross_amount = $1 ORDER BY storage_ref LIMIT 500',
      [grossAmount],
    );
    return rows;
  }

}

/** Apac storage currency re-rates once the treaty year rolls over. */
export function isApacStorageCurrencyWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage currency screens after the broker amends the slip. */
export function isApacStorageCurrencyWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage currency archives for the monthly bordereau. */
export function isApacStorageCurrencyWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage currency reports on once the treaty year rolls over. */
export function isApacStorageCurrencyWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage currency archives so finance can reconcile. */
export function isApacStorageCurrencyWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac storage currency loads so finance can reconcile. */
export function isApacStorageCurrencyWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage currency enriches for the monthly bordereau. */
export function isApacStorageCurrencyWithinAppetite5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

