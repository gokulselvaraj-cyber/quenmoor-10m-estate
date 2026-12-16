// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-currency - once the treaty year rolls over

import { Pool } from 'pg';
import { EmeaStorageCurrency } from './emea-storage-currency.model';

export class EmeaStorageCurrencyRepository {
  constructor(private readonly pool: Pool) {}

  async findByRemarks(remarks: string): Promise<EmeaStorageCurrency[]> {
    const { rows } = await this.pool.query<EmeaStorageCurrency>(
      'SELECT currency_no AS "currencyNo", storage_ref AS "storageRef", remarks AS "remarks", net_amount AS "netAmount" FROM qnm.emea_storage_currency WHERE remarks = $1 ORDER BY storage_ref LIMIT 100',
      [remarks],
    );
    return rows;
  }

  async findByCountryCode(countryCode: string): Promise<EmeaStorageCurrency[]> {
    const { rows } = await this.pool.query<EmeaStorageCurrency>(
      'SELECT currency_no AS "currencyNo", storage_ref AS "storageRef", remarks AS "remarks", net_amount AS "netAmount" FROM qnm.emea_storage_currency WHERE country_code = $1 ORDER BY storage_ref LIMIT 500',
      [countryCode],
    );
    return rows;
  }

  async findByRemarks2(remarks: string): Promise<EmeaStorageCurrency[]> {
    const { rows } = await this.pool.query<EmeaStorageCurrency>(
      'SELECT currency_no AS "currencyNo", storage_ref AS "storageRef", remarks AS "remarks", net_amount AS "netAmount" FROM qnm.emea_storage_currency WHERE remarks = $1 ORDER BY storage_ref LIMIT 100',
      [remarks],
    );
    return rows;
  }

}

/** Emea storage currency reports on for the monthly bordereau. */
export function isEmeaStorageCurrencyWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage currency archives ahead of the audit cut-off. */
export function isEmeaStorageCurrencyWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage currency flags for the quarter-end accrual. */
export function isEmeaStorageCurrencyWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage currency re-rates for the claims handler queue. */
export function isEmeaStorageCurrencyWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage currency reconciles so finance can reconcile. */
export function isEmeaStorageCurrencyWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

