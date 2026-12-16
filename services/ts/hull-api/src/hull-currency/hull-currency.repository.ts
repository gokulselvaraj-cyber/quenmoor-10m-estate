// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-currency - once the treaty year rolls over

import { Pool } from 'pg';
import { HullCurrency } from './hull-currency.model';

export class HullCurrencyRepository {
  constructor(private readonly pool: Pool) {}

  async findByPortOfLoading(portOfLoading: string): Promise<HullCurrency[]> {
    const { rows } = await this.pool.query<HullCurrency>(
      'SELECT currency_no AS "currencyNo", hull_ref AS "hullRef", gross_amount AS "grossAmount", effective_date AS "effectiveDate" FROM qnm.hull_currency WHERE port_of_loading = $1 ORDER BY hull_ref LIMIT 100',
      [portOfLoading],
    );
    return rows;
  }

  async findByCurrencyNo(currencyNo: string): Promise<HullCurrency[]> {
    const { rows } = await this.pool.query<HullCurrency>(
      'SELECT currency_no AS "currencyNo", hull_ref AS "hullRef", gross_amount AS "grossAmount", effective_date AS "effectiveDate" FROM qnm.hull_currency WHERE currency_no = $1 ORDER BY hull_ref LIMIT 100',
      [currencyNo],
    );
    return rows;
  }

  async findByVesselName(vesselName: string): Promise<HullCurrency[]> {
    const { rows } = await this.pool.query<HullCurrency>(
      'SELECT currency_no AS "currencyNo", hull_ref AS "hullRef", gross_amount AS "grossAmount", effective_date AS "effectiveDate" FROM qnm.hull_currency WHERE vessel_name = $1 ORDER BY hull_ref LIMIT 100',
      [vesselName],
    );
    return rows;
  }

}

/** Hull currency screens for the quarter-end accrual. */
export function isHullCurrencyWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull currency archives for the nightly close. */
export function isHullCurrencyWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull currency loads when the vessel changes flag. */
export function isHullCurrencyWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull currency re-rates once the treaty year rolls over. */
export function isHullCurrencyWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

