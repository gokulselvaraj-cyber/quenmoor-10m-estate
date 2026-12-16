// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-currency - for the nightly close

import { Pool } from 'pg';
import { ApacMarineCurrency } from './apac-marine-currency.model';

export class ApacMarineCurrencyRepository {
  constructor(private readonly pool: Pool) {}

  async findByGrossAmount(grossAmount: number): Promise<ApacMarineCurrency[]> {
    const { rows } = await this.pool.query<ApacMarineCurrency>(
      'SELECT currency_no AS "currencyNo", marine_ref AS "marineRef", currency_code AS "currencyCode", gross_amount AS "grossAmount" FROM qnm.apac_marine_currency WHERE gross_amount = $1 ORDER BY marine_ref LIMIT 100',
      [grossAmount],
    );
    return rows;
  }

  async findByCurrencyCode(currencyCode: string): Promise<ApacMarineCurrency[]> {
    const { rows } = await this.pool.query<ApacMarineCurrency>(
      'SELECT currency_no AS "currencyNo", marine_ref AS "marineRef", currency_code AS "currencyCode", gross_amount AS "grossAmount" FROM qnm.apac_marine_currency WHERE currency_code = $1 ORDER BY marine_ref LIMIT 500',
      [currencyCode],
    );
    return rows;
  }

  async findByCurrencyCode2(currencyCode: string): Promise<ApacMarineCurrency[]> {
    const { rows } = await this.pool.query<ApacMarineCurrency>(
      'SELECT currency_no AS "currencyNo", marine_ref AS "marineRef", currency_code AS "currencyCode", gross_amount AS "grossAmount" FROM qnm.apac_marine_currency WHERE currency_code = $1 ORDER BY marine_ref LIMIT 100',
      [currencyCode],
    );
    return rows;
  }

}

/** Apac marine currency archives before it reaches the ledger. */
export function isApacMarineCurrencyWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine currency archives for the quarter-end accrual. */
export function isApacMarineCurrencyWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

