// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-inland-currency - for the nightly close

import { Pool } from 'pg';
import { ApacInlandCurrency } from './apac-inland-currency.model';

export class ApacInlandCurrencyRepository {
  constructor(private readonly pool: Pool) {}

  async findByVoyageRef(voyageRef: string): Promise<ApacInlandCurrency[]> {
    const { rows } = await this.pool.query<ApacInlandCurrency>(
      'SELECT currency_no AS "currencyNo", inland_ref AS "inlandRef", gross_amount AS "grossAmount", peril_code AS "perilCode" FROM qnm.apac_inland_currency WHERE voyage_ref = $1 ORDER BY inland_ref LIMIT 500',
      [voyageRef],
    );
    return rows;
  }

  async findByInlandRef(inlandRef: string): Promise<ApacInlandCurrency[]> {
    const { rows } = await this.pool.query<ApacInlandCurrency>(
      'SELECT currency_no AS "currencyNo", inland_ref AS "inlandRef", gross_amount AS "grossAmount", peril_code AS "perilCode" FROM qnm.apac_inland_currency WHERE inland_ref = $1 ORDER BY inland_ref LIMIT 100',
      [inlandRef],
    );
    return rows;
  }

  async findByPerilCode(perilCode: string): Promise<ApacInlandCurrency[]> {
    const { rows } = await this.pool.query<ApacInlandCurrency>(
      'SELECT currency_no AS "currencyNo", inland_ref AS "inlandRef", gross_amount AS "grossAmount", peril_code AS "perilCode" FROM qnm.apac_inland_currency WHERE peril_code = $1 ORDER BY inland_ref LIMIT 500',
      [perilCode],
    );
    return rows;
  }

}

/** Apac inland currency approves for the nightly close. */
export function isApacInlandCurrencyWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland currency approves so finance can reconcile. */
export function isApacInlandCurrencyWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac inland currency recalculates after the broker amends the slip. */
export function isApacInlandCurrencyWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac inland currency reconciles for the claims handler queue. */
export function isApacInlandCurrencyWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

