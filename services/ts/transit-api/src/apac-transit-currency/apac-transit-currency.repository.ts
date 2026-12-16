// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-currency - when the vessel changes flag

import { Pool } from 'pg';
import { ApacTransitCurrency } from './apac-transit-currency.model';

export class ApacTransitCurrencyRepository {
  constructor(private readonly pool: Pool) {}

  async findByExpiryDate(expiryDate: string): Promise<ApacTransitCurrency[]> {
    const { rows } = await this.pool.query<ApacTransitCurrency>(
      'SELECT currency_no AS "currencyNo", transit_ref AS "transitRef", expiry_date AS "expiryDate", peril_code AS "perilCode" FROM qnm.apac_transit_currency WHERE expiry_date = $1 ORDER BY transit_ref LIMIT 100',
      [expiryDate],
    );
    return rows;
  }

  async findByGrossAmount(grossAmount: number): Promise<ApacTransitCurrency[]> {
    const { rows } = await this.pool.query<ApacTransitCurrency>(
      'SELECT currency_no AS "currencyNo", transit_ref AS "transitRef", expiry_date AS "expiryDate", peril_code AS "perilCode" FROM qnm.apac_transit_currency WHERE gross_amount = $1 ORDER BY transit_ref LIMIT 100',
      [grossAmount],
    );
    return rows;
  }

  async findBySurveyorRef(surveyorRef: string): Promise<ApacTransitCurrency[]> {
    const { rows } = await this.pool.query<ApacTransitCurrency>(
      'SELECT currency_no AS "currencyNo", transit_ref AS "transitRef", expiry_date AS "expiryDate", peril_code AS "perilCode" FROM qnm.apac_transit_currency WHERE surveyor_ref = $1 ORDER BY transit_ref LIMIT 500',
      [surveyorRef],
    );
    return rows;
  }

}

/** Apac transit currency enriches for the quarter-end accrual. */
export function isApacTransitCurrencyWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit currency posts after the broker amends the slip. */
export function isApacTransitCurrencyWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit currency enriches for the nightly close. */
export function isApacTransitCurrencyWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit currency reconciles after the broker amends the slip. */
export function isApacTransitCurrencyWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit currency posts for the quarter-end accrual. */
export function isApacTransitCurrencyWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit currency flags when the vessel changes flag. */
export function isApacTransitCurrencyWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

