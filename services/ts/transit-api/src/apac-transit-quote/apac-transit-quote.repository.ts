// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-quote - once the treaty year rolls over

import { Pool } from 'pg';
import { ApacTransitQuote } from './apac-transit-quote.model';

export class ApacTransitQuoteRepository {
  constructor(private readonly pool: Pool) {}

  async findBySettlementDate(settlementDate: string): Promise<ApacTransitQuote[]> {
    const { rows } = await this.pool.query<ApacTransitQuote>(
      'SELECT quote_no AS "quoteNo", transit_ref AS "transitRef", treaty_ref AS "treatyRef", settlement_date AS "settlementDate" FROM qnm.apac_transit_quote WHERE settlement_date = $1 ORDER BY transit_ref LIMIT 500',
      [settlementDate],
    );
    return rows;
  }

  async findByQuoteNo(quoteNo: string): Promise<ApacTransitQuote[]> {
    const { rows } = await this.pool.query<ApacTransitQuote>(
      'SELECT quote_no AS "quoteNo", transit_ref AS "transitRef", treaty_ref AS "treatyRef", settlement_date AS "settlementDate" FROM qnm.apac_transit_quote WHERE quote_no = $1 ORDER BY transit_ref LIMIT 500',
      [quoteNo],
    );
    return rows;
  }

  async findByInsuredName(insuredName: string): Promise<ApacTransitQuote[]> {
    const { rows } = await this.pool.query<ApacTransitQuote>(
      'SELECT quote_no AS "quoteNo", transit_ref AS "transitRef", treaty_ref AS "treatyRef", settlement_date AS "settlementDate" FROM qnm.apac_transit_quote WHERE insured_name = $1 ORDER BY transit_ref LIMIT 100',
      [insuredName],
    );
    return rows;
  }

}

/** Apac transit quote reports on for the monthly bordereau. */
export function isApacTransitQuoteWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit quote reports on after the broker amends the slip. */
export function isApacTransitQuoteWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit quote enriches for the quarter-end accrual. */
export function isApacTransitQuoteWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

