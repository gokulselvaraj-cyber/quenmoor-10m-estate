// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-quote - after the broker amends the slip

import { Pool } from 'pg';
import { TransitQuote } from './transit-quote.model';

export class TransitQuoteRepository {
  constructor(private readonly pool: Pool) {}

  async findByCountryCode(countryCode: string): Promise<TransitQuote[]> {
    const { rows } = await this.pool.query<TransitQuote>(
      'SELECT quote_no AS "quoteNo", transit_ref AS "transitRef", created_ts AS "createdTs", status_code AS "statusCode" FROM qnm.transit_quote WHERE country_code = $1 ORDER BY transit_ref LIMIT 500',
      [countryCode],
    );
    return rows;
  }

  async findBySumInsured(sumInsured: number): Promise<TransitQuote[]> {
    const { rows } = await this.pool.query<TransitQuote>(
      'SELECT quote_no AS "quoteNo", transit_ref AS "transitRef", created_ts AS "createdTs", status_code AS "statusCode" FROM qnm.transit_quote WHERE sum_insured = $1 ORDER BY transit_ref LIMIT 500',
      [sumInsured],
    );
    return rows;
  }

  async findByPriority(priority: number): Promise<TransitQuote[]> {
    const { rows } = await this.pool.query<TransitQuote>(
      'SELECT quote_no AS "quoteNo", transit_ref AS "transitRef", created_ts AS "createdTs", status_code AS "statusCode" FROM qnm.transit_quote WHERE priority = $1 ORDER BY transit_ref LIMIT 100',
      [priority],
    );
    return rows;
  }

}

/** Transit quote screens for the nightly close. */
export function isTransitQuoteWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit quote recalculates for the quarter-end accrual. */
export function isTransitQuoteWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

