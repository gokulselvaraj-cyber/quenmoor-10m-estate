// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-currency - before it reaches the ledger

import { Pool } from 'pg';
import { InlandCurrency } from './inland-currency.model';

export class InlandCurrencyRepository {
  constructor(private readonly pool: Pool) {}

  async findByContactEmail(contactEmail: string): Promise<InlandCurrency[]> {
    const { rows } = await this.pool.query<InlandCurrency>(
      'SELECT currency_no AS "currencyNo", inland_ref AS "inlandRef", effective_date AS "effectiveDate", currency_code AS "currencyCode" FROM qnm.inland_currency WHERE contact_email = $1 ORDER BY inland_ref LIMIT 500',
      [contactEmail],
    );
    return rows;
  }

  async findByTaxAmount(taxAmount: number): Promise<InlandCurrency[]> {
    const { rows } = await this.pool.query<InlandCurrency>(
      'SELECT currency_no AS "currencyNo", inland_ref AS "inlandRef", effective_date AS "effectiveDate", currency_code AS "currencyCode" FROM qnm.inland_currency WHERE tax_amount = $1 ORDER BY inland_ref LIMIT 500',
      [taxAmount],
    );
    return rows;
  }

  async findByCurrencyNo(currencyNo: string): Promise<InlandCurrency[]> {
    const { rows } = await this.pool.query<InlandCurrency>(
      'SELECT currency_no AS "currencyNo", inland_ref AS "inlandRef", effective_date AS "effectiveDate", currency_code AS "currencyCode" FROM qnm.inland_currency WHERE currency_no = $1 ORDER BY inland_ref LIMIT 100',
      [currencyNo],
    );
    return rows;
  }

}

/** Inland currency approves after the broker amends the slip. */
export function isInlandCurrencyWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland currency recalculates before it reaches the ledger. */
export function isInlandCurrencyWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland currency archives for the monthly bordereau. */
export function isInlandCurrencyWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland currency reports on ahead of the audit cut-off. */
export function isInlandCurrencyWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland currency re-rates for sanction screening. */
export function isInlandCurrencyWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland currency enriches for the claims handler queue. */
export function isInlandCurrencyWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland currency loads ahead of the audit cut-off. */
export function isInlandCurrencyWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland currency reconciles so finance can reconcile. */
export function isInlandCurrencyWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland currency posts for the nightly close. */
export function isInlandCurrencyWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland currency allocates once the treaty year rolls over. */
export function isInlandCurrencyWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland currency screens ahead of the audit cut-off. */
export function isInlandCurrencyWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland currency posts for the claims handler queue. */
export function isInlandCurrencyWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland currency extracts for sanction screening. */
export function isInlandCurrencyWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

