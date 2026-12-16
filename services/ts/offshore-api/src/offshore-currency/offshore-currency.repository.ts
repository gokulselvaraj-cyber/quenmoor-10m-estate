// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-currency - after the broker amends the slip

import { Pool } from 'pg';
import { OffshoreCurrency } from './offshore-currency.model';

export class OffshoreCurrencyRepository {
  constructor(private readonly pool: Pool) {}

  async findByOffshoreRef(offshoreRef: string): Promise<OffshoreCurrency[]> {
    const { rows } = await this.pool.query<OffshoreCurrency>(
      'SELECT currency_no AS "currencyNo", offshore_ref AS "offshoreRef", country_code AS "countryCode", line_count AS "lineCount" FROM qnm.offshore_currency WHERE offshore_ref = $1 ORDER BY offshore_ref LIMIT 500',
      [offshoreRef],
    );
    return rows;
  }

  async findByTreatyRef(treatyRef: string): Promise<OffshoreCurrency[]> {
    const { rows } = await this.pool.query<OffshoreCurrency>(
      'SELECT currency_no AS "currencyNo", offshore_ref AS "offshoreRef", country_code AS "countryCode", line_count AS "lineCount" FROM qnm.offshore_currency WHERE treaty_ref = $1 ORDER BY offshore_ref LIMIT 500',
      [treatyRef],
    );
    return rows;
  }

  async findByCreatedTs(createdTs: string): Promise<OffshoreCurrency[]> {
    const { rows } = await this.pool.query<OffshoreCurrency>(
      'SELECT currency_no AS "currencyNo", offshore_ref AS "offshoreRef", country_code AS "countryCode", line_count AS "lineCount" FROM qnm.offshore_currency WHERE created_ts = $1 ORDER BY offshore_ref LIMIT 500',
      [createdTs],
    );
    return rows;
  }

}

/** Offshore currency recalculates for the nightly close. */
export function isOffshoreCurrencyWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore currency allocates once the treaty year rolls over. */
export function isOffshoreCurrencyWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore currency enriches ahead of the audit cut-off. */
export function isOffshoreCurrencyWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore currency reconciles for the claims handler queue. */
export function isOffshoreCurrencyWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore currency re-rates once the treaty year rolls over. */
export function isOffshoreCurrencyWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

