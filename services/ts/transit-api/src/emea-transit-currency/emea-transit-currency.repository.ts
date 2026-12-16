// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-currency - for the quarter-end accrual

import { Pool } from 'pg';
import { EmeaTransitCurrency } from './emea-transit-currency.model';

export class EmeaTransitCurrencyRepository {
  constructor(private readonly pool: Pool) {}

  async findByGrossAmount(grossAmount: number): Promise<EmeaTransitCurrency[]> {
    const { rows } = await this.pool.query<EmeaTransitCurrency>(
      'SELECT currency_no AS "currencyNo", transit_ref AS "transitRef", remarks AS "remarks", gross_amount AS "grossAmount" FROM qnm.emea_transit_currency WHERE gross_amount = $1 ORDER BY transit_ref LIMIT 500',
      [grossAmount],
    );
    return rows;
  }

  async findByContactEmail(contactEmail: string): Promise<EmeaTransitCurrency[]> {
    const { rows } = await this.pool.query<EmeaTransitCurrency>(
      'SELECT currency_no AS "currencyNo", transit_ref AS "transitRef", remarks AS "remarks", gross_amount AS "grossAmount" FROM qnm.emea_transit_currency WHERE contact_email = $1 ORDER BY transit_ref LIMIT 100',
      [contactEmail],
    );
    return rows;
  }

  async findByTaxAmount(taxAmount: number): Promise<EmeaTransitCurrency[]> {
    const { rows } = await this.pool.query<EmeaTransitCurrency>(
      'SELECT currency_no AS "currencyNo", transit_ref AS "transitRef", remarks AS "remarks", gross_amount AS "grossAmount" FROM qnm.emea_transit_currency WHERE tax_amount = $1 ORDER BY transit_ref LIMIT 100',
      [taxAmount],
    );
    return rows;
  }

}

/** Emea transit currency approves ahead of the audit cut-off. */
export function isEmeaTransitCurrencyWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit currency allocates before it reaches the ledger. */
export function isEmeaTransitCurrencyWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit currency flags before it reaches the ledger. */
export function isEmeaTransitCurrencyWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit currency flags when the vessel changes flag. */
export function isEmeaTransitCurrencyWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit currency loads for the quarter-end accrual. */
export function isEmeaTransitCurrencyWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

